#include "tpp_client.hpp"
#include "tpp_client_constants.hpp"
#include "base64.hpp"
#include "cpr/cpr.h"

#include <zlib.h>
#include <chrono>
#include <cstdio>
#include <print>

static inline uint32_t BSwap32(uint32_t x)
{
    return ((x & 0xFF000000) >> 24) |
           ((x & 0x00FF0000) >> 8) |
           ((x & 0x0000FF00) << 8) |
           ((x & 0x000000FF) << 24);
}

static inline std::vector<uint8_t> AddPadding(const std::vector<uint8_t> &data)
{
    std::vector<uint8_t> out = data;
    size_t rem = data.size() % 8;
    if (rem != 0)
    {
        uint8_t pad_len = (uint8_t)(8 - rem);
        for (uint8_t i = 0; i < pad_len; i++)
            out.push_back(pad_len);
    }
    return out;
}

static inline std::string Base64EncodeCrlf(const std::vector<uint8_t> &data)
{
    std::string flat = base64::to_base64(
        std::string_view(reinterpret_cast<const char *>(data.data()), data.size()));
    std::string out;
    for (size_t i = 0; i < flat.size(); i++)
    {
        if (i > 0 && i % 76 == 0)
            out += "\r\n";
        out += flat[i];
    }
    while (out.size() >= 2 && out.substr(out.size() - 2) == "\r\n")
        out.erase(out.size() - 2);
    return out;
}

static inline std::string ReplaceAll(std::string str, const std::string &from, const std::string &to)
{
    auto &&pos = str.find(from, size_t{});
    while (pos != std::string::npos)
    {
        str.replace(pos, from.length(), to);
        pos = str.find(from, pos + to.length());
    }
    return str;
}

static inline void RemoveBlowfishPadding(std::vector<uint8_t> &bytes)
{
    if (bytes.empty())
        return;

    const uint8_t padding_size = bytes.back();
    if (padding_size == 0 || padding_size > 8 || padding_size > bytes.size())
        return;

    const auto padding_begin = bytes.end() - padding_size;
    if (std::all_of(padding_begin, bytes.end(), [padding_size](uint8_t byte)
                    { return byte == padding_size; }))
    {
        bytes.resize(bytes.size() - padding_size);
    }
}

static inline std::string ZlibDecompress(const std::string &compressed)
{
    z_stream stream{};
    stream.next_in = reinterpret_cast<Bytef *>(const_cast<char *>(compressed.data()));
    stream.avail_in = static_cast<uInt>(compressed.size());

    if (inflateInit(&stream) != Z_OK)
        throw std::runtime_error("zlib inflateInit failed");

    std::string output;
    output.reserve(4096);
    std::array<char, 4096> chunk{};
    int status = Z_OK;

    do
    {
        stream.next_out = reinterpret_cast<Bytef *>(chunk.data());
        stream.avail_out = static_cast<uInt>(chunk.size());
        status = inflate(&stream, Z_NO_FLUSH);

        if (status != Z_OK && status != Z_STREAM_END)
        {
            inflateEnd(&stream);
            throw std::runtime_error("zlib inflate failed");
        }

        output.append(chunk.data(), chunk.size() - stream.avail_out);
    } while (status != Z_STREAM_END);

    inflateEnd(&stream);
    return output;
}

static inline std::string ZlibCompress(const std::string &data)
{
    const uLong sourceSize = static_cast<uLong>(data.size());
    if (static_cast<size_t>(sourceSize) != data.size())
        throw std::length_error("request is too large to compress");

    uLongf compressedSize = compressBound(sourceSize);
    std::string compressed(compressedSize, '\0');
    const int status = compress2(
        reinterpret_cast<Bytef *>(compressed.data()),
        &compressedSize,
        reinterpret_cast<const Bytef *>(data.data()),
        sourceSize,
        Z_DEFAULT_COMPRESSION);
    if (status != Z_OK)
        throw std::runtime_error("zlib compress2 failed");

    compressed.resize(compressedSize);
    return compressed;
}

// ---------------------------------------

TPPAPI::LoginResult TPPAPI::Client::Login(const LoginParamRaw& loginParam)
{
    staticBlow_.SetKey(TPP_STATIC_KEY, GET_STATIC_KEY_LENGTH());
    std::string decodedCryptoKey = base64::from_base64(loginParam.CryptoKey);
    this->cryptoKey_ = CryptoKey(std::vector<uint8_t>(decodedCryptoKey.begin(), decodedCryptoKey.end()));
    sessionBlow_.SetKey(cryptoKey_.Value().data(), static_cast<int>(cryptoKey_.Value().size()));
    this->sessionId_ = loginParam.SessionKey;

    auto cmdResult = CmdUpdateSession();
    if (cmdResult.has_value() && cmdResult.value().result == Tpp::Result::NOERR)
    {
        return LoginResult::SUCCESS;
    }

    return LoginResult::FAIL;
}

nlohmann::json TPPAPI::Client::ExecuteCommand(const CommandHeader &commandHeader)
{
    nlohmann::json message;
    message["compress"] = commandHeader.Compress;
    message["session_crypto"] = commandHeader.SessionCrypto;
    message["session_key"] = commandHeader.SessionKey;

    std::string data = commandHeader.Data;

    if (commandHeader.Compress)
    {
        data = ZlibCompress(data);
    }
    std::println("Sending cmd {}", commandHeader.Data);
    std::fflush(stdout);
    if (commandHeader.SessionCrypto)
        message["data"] = BlowfishEncrypt(data, true);
    else if (commandHeader.Compress)
        message["data"] = base64::to_base64(std::string_view(data.data(), data.size()));
    else
        message["data"] = std::move(data);

    message["original_size"] = commandHeader.OriginalSize;

    const std::string message_str = message.dump();
    const std::string encrypted = BlowfishEncrypt(message_str, false);

    auto response = cpr::Post(
        cpr::Url{TPP_MAIN_URL},
        cpr::Header{
            {"Connection", "Keep-Alive"},
            {"Content-Type", "application/x-www-form-urlencoded"},
        },
        cpr::Payload{{"httpMsg", encrypted}},
        cpr::ConnectTimeout{std::chrono::seconds(10)},
        cpr::Timeout{std::chrono::seconds(30)});

    if (response.text.empty())
    {
        //std::println("Server returned an empty response body; request bytes sent: {}, response bytes received: {}", response.uploaded_bytes, response.downloaded_bytes);
        return {};
    }

    try
    {
        const std::string outerPlaintext = BlowfishDecrypt(response.text, false);
        auto json = nlohmann::json::parse(outerPlaintext);
        std::println("Response envelope: compress={}, session_crypto={}, original_size={}",json.value("compress", false), json.value("session_crypto", false),json.value("original_size", 0));
        std::fflush(stdout);

        if (json.contains("data") && json["data"].is_string())
        {
            std::string data = json["data"].get<std::string>();
            data = ReplaceAll(data, "\r\n", "");
            data = ReplaceAll(data, "\n", "");

            const bool session_crypto = json.value("session_crypto", false);
            const bool compressed = json.value("compress", false);

            if (session_crypto)
            {
                data = BlowfishDecrypt(data, true);
            }
            else
            {
                try
                {
                    std::println("{}", data);
                    std::fflush(stdout);
                    data = base64::from_base64(data);
                }
                catch (const std::exception &error)
                {
                    //std::println("[tpp_client] Failed to decode base64: {}", error.what());
                }
            }

            if (compressed)
            {
                data = ZlibDecompress(data);
            }

            json["data"] = nlohmann::json::parse(data);
        }

        return json;
    }
    catch (const std::exception &error)
    {
        std::println("[tpp_client] Failed to decode server response: {}", error.what());
        std::fflush(stdout);
        return {};
    }
}

std::string TPPAPI::Client::BlowfishEncrypt(const std::string &input, bool session)
{
    std::vector<uint8_t> bytes(input.begin(), input.end());
    bytes = AddPadding(bytes);

    for (size_t i = 0; i + 4 <= bytes.size(); i += 4)
    {
        uint32_t *word = reinterpret_cast<uint32_t *>(&bytes[i]);
        *word = BSwap32(*word);
    }

    if (session)
    {
        this->sessionBlow_.Encrypt(bytes.data(), bytes.data(), (int)bytes.size());
    }
    else
    {
        this->staticBlow_.Encrypt(bytes.data(), bytes.data(), (int)bytes.size());
    }

    for (size_t i = 0; i + 4 <= bytes.size(); i += 4)
    {
        uint32_t *word = reinterpret_cast<uint32_t *>(&bytes[i]);
        *word = BSwap32(*word);
    }

    std::string encoded = Base64EncodeCrlf(bytes);
    return encoded;
}

std::string TPPAPI::Client::BlowfishDecrypt(const std::string &input, bool session)
{
    std::string fixed = ReplaceAll(input, "%2B", "+");
    fixed = ReplaceAll(fixed, "\r\n", "");
    fixed = ReplaceAll(fixed, "\n", "");

    std::string decoded = base64::from_base64(fixed);
    std::vector<uint8_t> bytes(decoded.begin(), decoded.end());

    for (size_t i = 0; i + 4 <= bytes.size(); i += 4)
    {
        uint32_t *word = reinterpret_cast<uint32_t *>(&bytes[i]);
        *word = BSwap32(*word);
    }

    if (session)
    {
        this->sessionBlow_.Decrypt(bytes.data(), bytes.data(), (int)bytes.size());
    }
    else
    {
        this->staticBlow_.Decrypt(bytes.data(), bytes.data(), (int)bytes.size());
    }

    for (size_t i = 0; i + 4 <= bytes.size(); i += 4)
    {
        uint32_t *word = reinterpret_cast<uint32_t *>(&bytes[i]);
        *word = BSwap32(*word);
    }
    
    RemoveBlowfishPadding(bytes);
    return std::string(bytes.begin(), bytes.end());
}
