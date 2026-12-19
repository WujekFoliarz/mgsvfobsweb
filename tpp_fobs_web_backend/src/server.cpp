#include "server.hpp"

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cpr/cpr.h>
#include <deque>
#include <filesystem>
#include <httplib.h>
#include <sqlpp23/sqlpp23.h>
#include <nlohmann/json.hpp>
#include <sqlpp23/sqlite3/sqlite3.h>
#include <tpp_client.hpp>
#include <openssl/rand.h>
#include <atomic>
#include <cstdlib>
#include <mutex>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <iomanip>

#include "sql/ids.hpp"
#include "sql/last_update.hpp"
#include "sql/motherbases.hpp"
#include "sql/names.hpp"
#include "sql/rankings.hpp"
#include "sql/steam_avatars.hpp"

namespace
{
    const std::string STEAM_ENDPOINT = "https://steamcommunity.com/openid/login";

    std::string SessionTokenFromRequest(const httplib::Request &request)
    {
        if (!request.has_header("Cookie"))
            return {};

        const auto cookieHeader = request.get_header_value("Cookie");
        size_t start = 0;
        while (start < cookieHeader.size())
        {
            const auto end = cookieHeader.find(';', start);
            const auto itemEnd = end == std::string::npos ? cookieHeader.size() : end;
            auto item = cookieHeader.substr(start, itemEnd - start);
            const auto trimStart = item.find_first_not_of(" \t");
            if (trimStart != std::string::npos)
                item.erase(0, trimStart);

            constexpr std::string_view sessionPrefix = "session=";
            if (item.rfind(sessionPrefix, 0) == 0)
                return item.substr(sessionPrefix.size());

            start = itemEnd == cookieHeader.size() ? cookieHeader.size() : itemEnd + 1;
        }

        return {};
    }

    std::string CallbackUrl()
    {
        if (const char *callback = std::getenv("STEAM_CALLBACK_URL"))
        {
            if (*callback)
                return callback;
        }

        return "http://localhost:8080/auth/callback";
    }

    std::string RealmUrl(const std::string &callback)
    {
        const auto schemeEnd = callback.find("://");
        if (schemeEnd == std::string::npos)
            return callback;

        const auto pathStart = callback.find('/', schemeEnd + 3);
        return pathStart == std::string::npos
                   ? callback + "/"
                   : callback.substr(0, pathStart) + "/";
    }

    std::string UrlEncode(const std::string &value)
    {
        std::ostringstream escaped;
        escaped << std::hex << std::uppercase;

        for (unsigned char c : value)
        {
            if (std::isalnum(c) ||
                c == '-' || c == '_' ||
                c == '.' || c == '~')
            {
                escaped << c;
            }
            else
            {
                escaped << '%' << std::setw(2)
                        << std::setfill('0')
                        << static_cast<int>(c);
            }
        }

        return escaped.str();
    }

    std::string GenerateToken()
    {
        unsigned char buffer[32];

        if (RAND_bytes(buffer, sizeof(buffer)) != 1)
            throw std::runtime_error("Failed to generate secure token");

        static const char hex[] = "0123456789abcdef";

        std::string token;
        token.reserve(64);

        for (unsigned char byte : buffer)
        {
            token += hex[byte >> 4];
            token += hex[byte & 0x0F];
        }

        return token;
    }
}

class TPPWebAPI::Server::Impl
{
public:
    TPPWebAPI::Server *server_ = nullptr;
    httplib::Server httpSvr_;
    sqlpp::sqlite3::connection db_;
    std::shared_ptr<sqlpp::sqlite3::connection_config> dbConfig_;
    TPPAPI::Client tppClient_;
    std::string steamApiKey_;
    std::jthread backgroundThread_;
    std::mutex dbMutex_;
    std::mutex tppClientMutex_;
    std::mutex fobStatusMutex_;
    std::mutex rateLimitMutex_;
    std::mutex sessionsMutex_;
    std::unordered_map<std::string, std::string> sessions_;
    std::unordered_set<std::string> usedNonces_;

    static constexpr size_t rateLimitMaxRequests_ = 60;
    static constexpr auto rateLimitWindow_ = std::chrono::minutes{1};

    struct RateLimitState
    {
        std::deque<std::chrono::steady_clock::time_point> requests;
        std::chrono::steady_clock::time_point lastAcceptedRequest;
    };

    std::unordered_map<std::string, RateLimitState> rateLimitStates_;
    std::chrono::steady_clock::time_point nextRateLimitCleanup_{};

    bool IsRateLimited(const std::string &clientIp, std::chrono::seconds &retryAfter)
    {
        const auto now = std::chrono::steady_clock::now();
        std::lock_guard lock(rateLimitMutex_);

        if (now >= nextRateLimitCleanup_)
        {
            for (auto entry = rateLimitStates_.begin(); entry != rateLimitStates_.end();)
            {
                if (now - entry->second.lastAcceptedRequest >= rateLimitWindow_)
                {
                    entry = rateLimitStates_.erase(entry);
                }
                else
                {
                    ++entry;
                }
            }
            nextRateLimitCleanup_ = now + rateLimitWindow_;
        }

        auto &state = rateLimitStates_[clientIp];
        while (!state.requests.empty() && now - state.requests.front() >= rateLimitWindow_)
        {
            state.requests.pop_front();
        }

        if (state.requests.size() >= rateLimitMaxRequests_)
        {
            retryAfter = std::chrono::ceil<std::chrono::seconds>(
                rateLimitWindow_ - (now - state.requests.front()));
            return true;
        }

        state.requests.push_back(now);
        state.lastAcceptedRequest = now;
        return false;
    }

    void ResolveSteamNames(std::vector<Player> &players, bool forceRefresh = false)
    {
        const auto namesTable = Tables::Names{};
        const auto avatarsTable = Tables::SteamAvatars{};
        std::vector<size_t> unresolvedPlayers;
        for (auto &player : players)
        {
            player.SteamName = "[unknown]";
            player.AvatarUrl.clear();
        }

        if (players.empty())
        {
            return;
        }

        {
            std::lock_guard dbLock(dbMutex_);
            for (size_t index = 0; index < players.size(); ++index)
            {
                for (const auto &row : db_(
                         sqlpp::select(namesTable.playername)
                             .from(namesTable)
                             .where(namesTable.playerid == players[index].KonamiId)))
                {
                    if (!row.playername.empty() && row.playername != "[unknown]")
                    {
                        players[index].SteamName = std::string(row.playername);
                    }
                    break;
                }

                for (const auto &row : db_(
                         sqlpp::select(avatarsTable.avatarurl)
                             .from(avatarsTable)
                             .where(avatarsTable.steamid == players[index].SteamId)))
                {
                    if (!row.avatarurl.empty())
                    {
                        players[index].AvatarUrl = std::string(row.avatarurl);
                    }
                    break;
                }

                if (forceRefresh || players[index].SteamName == "[unknown]" || players[index].AvatarUrl.empty())
                {
                    unresolvedPlayers.push_back(index);
                }
            }
        }

        if (unresolvedPlayers.empty())
        {
            return;
        }
        if (steamApiKey_.empty())
        {
            std::println("Steam profile lookup skipped: STEAM_WEB_API_KEY is not set");
            return;
        }

        constexpr size_t maxSteamIdsPerRequest = 100;
        constexpr auto steamApiUrl = "https://api.steampowered.com/ISteamUser/GetPlayerSummaries/v2/";

        for (size_t start = 0; start < unresolvedPlayers.size(); start += maxSteamIdsPerRequest)
        {
            const auto end = std::min(start + maxSteamIdsPerRequest, unresolvedPlayers.size());
            std::string steamIds;
            for (size_t index = start; index < end; ++index)
            {
                if (!steamIds.empty())
                {
                    steamIds += ',';
                }
                steamIds += std::to_string(players[unresolvedPlayers[index]].SteamId);
            }

            const auto response = cpr::Get(
                cpr::Url{steamApiUrl},
                cpr::Parameters{{"key", steamApiKey_}, {"steamids", steamIds}},
                cpr::Timeout{std::chrono::seconds(10)});

            if (response.error)
            {
                std::println("Steam profile lookup failed: {}", response.error.message);
                continue;
            }
            if (response.status_code != 200)
            {
                std::println("Steam profile lookup returned HTTP {}", response.status_code);
                continue;
            }

            const auto payload = nlohmann::json::parse(response.text, nullptr, false);

            if (payload.is_discarded() ||
                !payload.contains("response") ||
                !payload["response"].is_object() ||
                !payload["response"].contains("players") ||
                !payload["response"]["players"].is_array())
            {
                std::println("Steam profile lookup returned an invalid player response");
                continue;
            }

            std::unordered_map<uint64_t, std::pair<std::string, std::string>> profiles;
            for (const auto &steamPlayer : payload["response"]["players"])
            {
                if (!steamPlayer.is_object() ||
                    !steamPlayer.contains("steamid") ||
                    !steamPlayer["steamid"].is_string() ||
                    !steamPlayer.contains("personaname") ||
                    !steamPlayer["personaname"].is_string())
                {
                    continue;
                }

                const auto steamIdText = steamPlayer["steamid"].get<std::string>();
                uint64_t steamId = 0;
                const auto [parsedEnd, parseError] =
                    std::from_chars(steamIdText.data(), steamIdText.data() + steamIdText.size(), steamId);
                if (parseError != std::errc{} || parsedEnd != steamIdText.data() + steamIdText.size())
                {
                    continue;
                }

                std::string avatarUrl;
                if (steamPlayer.contains("avatarfull") && steamPlayer["avatarfull"].is_string())
                {
                    avatarUrl = steamPlayer["avatarfull"].get<std::string>();
                }
                profiles.emplace(steamId, std::pair{
                                              steamPlayer["personaname"].get<std::string>(),
                                              std::move(avatarUrl)});
            }

            for (size_t index = start; index < end; ++index)
            {
                auto &player = players[unresolvedPlayers[index]];
                if (const auto profile = profiles.find(player.SteamId); profile != profiles.end())
                {
                    player.SteamName = profile->second.first;
                    player.AvatarUrl = profile->second.second;
                    CacheSteamName(player.KonamiId, profile->second.first);
                    if (!profile->second.second.empty())
                    {
                        CacheSteamAvatar(player.SteamId, profile->second.second);
                    }
                }
            }
        }
    }

    void CacheSteamName(uint64_t konamiId, const std::string &name)
    {
        const auto namesTable = Tables::Names{};
        std::lock_guard dbLock(dbMutex_);
        db_(
            sqlpp::sqlite3::insert_into(namesTable)
                .set(namesTable.playerid = static_cast<int64_t>(konamiId),
                     namesTable.playername = name)
                .on_conflict(namesTable.playerid)
                .do_update(namesTable.playername = name));
    }

    void CacheSteamAvatar(uint64_t steamId, const std::string &avatarUrl)
    {
        const auto avatarsTable = Tables::SteamAvatars{};
        std::lock_guard dbLock(dbMutex_);
        db_(
            sqlpp::sqlite3::insert_into(avatarsTable)
                .set(avatarsTable.steamid = steamId,
                     avatarsTable.avatarurl = avatarUrl)
                .on_conflict(avatarsTable.steamid)
                .do_update(avatarsTable.avatarurl = avatarUrl));
    }

    void HandleNukes(httplib::Response &res)
    {
        std::optional<TPPAPI::Tpp::CmdGetAbolitionCountResponse> abolitionInfo;
        {
            std::lock_guard lock(tppClientMutex_);
            abolitionInfo = tppClient_.CmdGetAbolitionCount();
        }

        if (abolitionInfo.has_value())
        {
            res.status = httplib::StatusCode::OK_200;
            res.set_content(nlohmann::json(abolitionInfo.value().info).dump(2), "text/json");
            return;
        }

        res.status = httplib::StatusCode::NoContent_204;
        res.set_content("", "text/plain");
    }

    void HandleGetKonamiIdFromSteamId(const httplib::Request &req, httplib::Response &res)
    {
        if (!req.has_param("id"))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Missing required query parameter: id", "text/plain");
            return;
        }

        const auto idValue = req.get_param_value("id");
        uint64_t steamId = std::stoull(idValue);

        auto result = server_->GetKonamiIdFromSteamId(steamId);

        if (result == 0)
        {
            res.status = httplib::StatusCode::NotFound_404;
            res.set_content("", "text/plain");
            return;
        }

        res.status = httplib::StatusCode::OK_200;
        res.set_content(std::to_string(result), "text/plain");
    }

    void HandleGetSteamIdFromKonamiId(const httplib::Request &req, httplib::Response &res)
    {
        if (!req.has_param("id"))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Missing required query parameter: id", "text/plain");
            return;
        }

        const auto idValue = req.get_param_value("id");
        uint64_t steamId = std::stoull(idValue);

        auto result = server_->GetSteamIdFromKonamiId(steamId);

        if (result == 0)
        {
            res.status = httplib::StatusCode::NotFound_404;
            res.set_content("", "text/plain");
            return;
        }

        res.status = httplib::StatusCode::OK_200;
        res.set_content(std::to_string(result), "text/plain");
    }

    void HandleGetFobStatusFromSteamId(const httplib::Request &req, httplib::Response &res)
    {
        if (!req.has_param("id"))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Missing required query parameter: id", "text/plain");
            return;
        }

        const auto idValue = req.get_param_value("id");
        uint64_t steamId = std::stoull(idValue);

        auto result = server_->GetFobStatusFromSteamId(steamId);

        res.status = httplib::StatusCode::OK_200;
        res.set_content(FobStatusToString(result), "text/plain");
    }

    void HandleGetRandomPickup(const httplib::Request &req, httplib::Response &res)
    {
        if (!req.has_param("playerCount") || !req.has_param("minSneakGrade") || !req.has_param("maxSneakGrade"))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Required query parameters: playerCount, minSneakGrade, maxSneakGrade", "text/plain");
            return;
        }

        const auto parseUint32Param = [&req](const char *name, uint32_t &value)
        {
            const auto param = req.get_param_value(name);
            const auto [end, error] = std::from_chars(param.data(), param.data() + param.size(), value);
            return error == std::errc{} && end == param.data() + param.size();
        };

        uint32_t playerCount = 0;
        uint32_t minSneakGrade = 0;
        uint32_t maxSneakGrade = 0;
        if (!parseUint32Param("playerCount", playerCount) ||
            !parseUint32Param("minSneakGrade", minSneakGrade) ||
            !parseUint32Param("maxSneakGrade", maxSneakGrade))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Query parameters must be unsigned 32-bit integers", "text/plain");
            return;
        }

        if (playerCount > 20)
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("playerCount must not exceed 20", "text/plain");
            return;
        }

        if (minSneakGrade > maxSneakGrade)
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("minSneakGrade must not exceed maxSneakGrade", "text/plain");
            return;
        }

        try
        {
            const auto result = server_->GetRandomPickup(playerCount, minSneakGrade, maxSneakGrade);
            res.status = httplib::StatusCode::OK_200;
            res.set_content(nlohmann::json(result).dump(2), "application/json");
        }
        catch (const sqlpp::sqlite3::exception &error)
        {
            res.status = httplib::StatusCode::InternalServerError_500;
            res.set_content(error.what(), "text/plain");
        }
        catch (const std::runtime_error &error)
        {
            res.status = httplib::StatusCode::InternalServerError_500;
            res.set_content(error.what(), "text/plain");
        }
    }

    void HandleOpenWormhole(const httplib::Request &req, httplib::Response &res)
    {
        if (!req.has_param("targetKonamiId"))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Required query parameter: targetKonamiId", "text/plain");
            return;
        }

        const auto parseUint64Param = [&req](const char *name, uint64_t &value)
        {
            const auto param = req.get_param_value(name);
            const auto [end, error] = std::from_chars(param.data(), param.data() + param.size(), value);
            return error == std::errc{} && end == param.data() + param.size();
        };

        uint64_t targetKonamiId = 0;
        if (!parseUint64Param("targetKonamiId", targetKonamiId))
        {
            res.status = httplib::StatusCode::BadRequest_400;
            res.set_content("Query parameters must be unsigned 64-bit integers", "text/plain");
            return;
        }

        const auto sessionToken = SessionTokenFromRequest(req);
        uint64_t ownerSteamId = 0;
        {
            std::lock_guard<std::mutex> lock(sessionsMutex_);
            const auto session = sessions_.find(sessionToken);
            if (session == sessions_.end())
            {
                res.status = httplib::StatusCode::Unauthorized_401;
                res.set_content("Sign in with Steam first", "text/plain");
                return;
            }

            const auto &steamIdText = session->second;
            const auto [end, error] = std::from_chars(
                steamIdText.data(), steamIdText.data() + steamIdText.size(), ownerSteamId);
            if (error != std::errc{} || end != steamIdText.data() + steamIdText.size())
            {
                res.status = httplib::StatusCode::Unauthorized_401;
                res.set_content("Invalid Steam session", "text/plain");
                return;
            }
        }

        try
        {
            if (!server_->OpenWormhole(ownerSteamId, targetKonamiId))
            {
                res.status = httplib::StatusCode::BadGateway_502;
                res.set_content("Failed to open wormhole", "text/plain");
                return;
            }

            res.status = httplib::StatusCode::OK_200;
            res.set_content("Wormhole opened", "text/plain");
        }
        catch (const sqlpp::sqlite3::exception &error)
        {
            res.status = httplib::StatusCode::InternalServerError_500;
            res.set_content(error.what(), "text/plain");
        }
        catch (const std::runtime_error &error)
        {
            res.status = httplib::StatusCode::InternalServerError_500;
            res.set_content(error.what(), "text/plain");
        }
    }

    void HandleAuthSession(const httplib::Request &req, httplib::Response &res)
    {
        const auto sessionToken = SessionTokenFromRequest(req);
        std::lock_guard<std::mutex> lock(sessionsMutex_);
        const auto session = sessions_.find(sessionToken);
        if (session == sessions_.end())
        {
            res.status = httplib::StatusCode::Unauthorized_401;
            res.set_content("Sign in with Steam first", "application/json");
            return;
        }

        nlohmann::json response = {{"steamId", session->second}};
        res.set_content(response.dump(), "application/json");
    }

    void HandleAuthLogout(const httplib::Request &req, httplib::Response &res)
    {
        const auto sessionToken = SessionTokenFromRequest(req);
        {
            std::lock_guard<std::mutex> lock(sessionsMutex_);
            sessions_.erase(sessionToken);
        }

        res.set_header(
            "Set-Cookie",
            "session=; HttpOnly; SameSite=Lax; Path=/; Max-Age=0");
        res.set_redirect("/");
    }

    void HandleAuthCallback(const httplib::Request &req, httplib::Response &res)
    {
        if (!req.has_param("openid.mode") ||
            req.get_param_value("openid.mode") != "id_res")
        {
            res.status = 401;
            res.set_content("Steam authentication failed", "text/plain");
            return;
        }

        const auto get = [&](const std::string &key)
        {
            return req.has_param(key) ? req.get_param_value(key) : std::string{};
        };

        const std::string claimedId = get("openid.claimed_id");
        const std::string identity = get("openid.identity");
        const std::string returnTo = get("openid.return_to");
        const std::string endpoint = get("openid.op_endpoint");
        const std::string nonce = get("openid.response_nonce");
        const std::string signedFields = get("openid.signed");

        if (claimedId.empty() || identity.empty() || nonce.empty() || signedFields.empty())
        {
            res.status = 400;
            res.set_content("Invalid OpenID response: required fields missing", "text/plain");
            return;
        }

        if (endpoint != STEAM_ENDPOINT)
        {
            res.status = 401;
            res.set_content("Invalid OpenID response: unexpected provider endpoint", "text/plain");
            return;
        }

        if (returnTo != CallbackUrl())
        {
            res.status = 401;
            res.set_content("Invalid OpenID response: return_to mismatch", "text/plain");
            return;
        }

        if (identity != claimedId)
        {
            res.status = 401;
            res.set_content("Invalid OpenID response: identity mismatch", "text/plain");
            return;
        }

        constexpr std::string_view prefix = "https://steamcommunity.com/openid/id/";
        if (claimedId.rfind(prefix, 0) != 0)
        {
            res.status = 401;
            res.set_content("Invalid Steam ID", "text/plain");
            return;
        }

        const std::string steamId = claimedId.substr(prefix.size());
        if (!std::regex_match(steamId, std::regex("[0-9]{17}")))
        {
            res.status = 401;
            res.set_content("Invalid Steam ID format", "text/plain");
            return;
        }

        const auto isSigned = [&](const std::string &field)
        {
            std::istringstream stream(signedFields);
            std::string item;
            while (std::getline(stream, item, ','))
            {
                if (item == field)
                    return true;
            }
            return false;
        };

        if (!isSigned("claimed_id") ||
            !isSigned("identity") ||
            !isSigned("return_to") ||
            !isSigned("response_nonce"))
        {
            res.status = 401;
            res.set_content("Required fields are not signed", "text/plain");
            return;
        }

        {
            std::lock_guard<std::mutex> lock(sessionsMutex_);
            if (!usedNonces_.insert(nonce).second)
            {
                res.status = 401;
                res.set_content("Replayed authentication response", "text/plain");
                return;
            }
        }

        httplib::SSLClient steam("steamcommunity.com");
        steam.set_connection_timeout(5, 0);
        steam.set_read_timeout(10, 0);
        steam.set_write_timeout(10, 0);

        httplib::Params params;
        for (const auto &p : req.params)
        {
            if (p.first.rfind("openid.", 0) == 0 &&
                p.first != "openid.mode")
            {
                params.emplace(p.first, p.second);
            }
        }
        params.emplace("openid.mode", "check_authentication");

        const auto response = steam.Post("/openid/login", params);
        if (!response || response->status != 200 ||
            response->body.find("is_valid:true") == std::string::npos)
        {
            res.status = 401;
            res.set_content("Steam verification failed", "text/plain");
            return;
        }

        const std::string token = GenerateToken();
        {
            std::lock_guard<std::mutex> lock(sessionsMutex_);
            sessions_[token] = steamId;
        }

        res.set_header(
            "Set-Cookie",
            "session=" + token +
                "; HttpOnly; SameSite=Lax; Path=/; Max-Age=31536000");
        res.set_redirect("/");
    }

    void HandleAuth(const httplib::Request &, httplib::Response &res)
    {
        const std::string callback = CallbackUrl();
        const std::string realm = RealmUrl(callback);

        const std::string url =
            "https://steamcommunity.com/openid/login?"
            "openid.ns=http://specs.openid.net/auth/2.0"
            "&openid.mode=checkid_setup"
            "&openid.return_to=" +
            UrlEncode(callback) +
            "&openid.realm=" + UrlEncode(realm) +
            "&openid.identity=http://specs.openid.net/auth/2.0/identifier_select"
            "&openid.claimed_id=http://specs.openid.net/auth/2.0/identifier_select";

        res.set_redirect(url);
    }

    void HandleMe(const httplib::Request &req, httplib::Response &res)
    {
        std::string sessionToken = SessionTokenFromRequest(req);
        auto result = this->server_->Me(sessionToken);
        res.set_content(nlohmann::json(result).dump(2), "application/json");
    }
};

TPPWebAPI::Server::Server() : pImpl_(std::make_unique<Impl>())
{
    this->pImpl_->server_ = this;
    this->pImpl_->dbConfig_ = std::make_shared<sqlpp::sqlite3::connection_config>();
    this->pImpl_->dbConfig_->path_to_database = "tppwebapi.db";
    this->pImpl_->dbConfig_->flags = SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE;
    this->pImpl_->db_.connect_using(this->pImpl_->dbConfig_);
    this->pImpl_->db_(
        R"(CREATE TABLE IF NOT EXISTS ids (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        steamid BIGINT NOT NULL UNIQUE,
        konamid BIGINT NOT NULL UNIQUE
    ))");
    this->pImpl_->db_(R"(CREATE TABLE IF NOT EXISTS motherbases (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        motherbaseid INTEGER UNSIGNED UNIQUE,
        fobindex INTEGER UNSIGNED,
        ownerplayerid INTEGER UNSIGNED,
        areaid INTEGER UNSIGNED,
        constructparam INTEGER UNSIGNED,
        platformcount INTEGER UNSIGNED,
        securityrank INTEGER UNSIGNED
    ))");
    this->pImpl_->db_(R"(CREATE TABLE IF NOT EXISTS rankings (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        playerid INTEGER UNSIGNED UNIQUE,
        win INTEGER UNSIGNED,
        lose INTEGER UNSIGNED,
        sneakgrade INTEGER UNSIGNED,
        sneakrank INTEGER UNSIGNED,
        score INTEGER UNSIGNED
    ))");
    this->pImpl_->db_(R"(CREATE TABLE IF NOT EXISTS last_update (
        playerid INTEGER PRIMARY KEY,
        updatedat TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,
        lastseen TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
    ))");
    this->pImpl_->db_(R"(
        CREATE TABLE IF NOT EXISTS names (
        playerid INTEGER PRIMARY KEY,
        playername TEXT NOT NULL DEFAULT '[unknown]'
    ))");
    this->pImpl_->db_(R"(
        CREATE TABLE IF NOT EXISTS steam_avatars (
        steamid BIGINT PRIMARY KEY,
        avatarurl TEXT NOT NULL
    ))");
}

TPPWebAPI::Server::~Server()
{
    this->pImpl_->backgroundThread_.request_stop();
    this->pImpl_->backgroundThread_.join();
}

void TPPWebAPI::Server::Start(const std::string &ip, uint32_t port, const std::string &tppSessionKey, const std::string &tppCryptoKey)
{
    if (const char *steamApiKey = std::getenv("STEAM_WEB_API_KEY"))
    {
        this->pImpl_->steamApiKey_ = steamApiKey;
    }

    if (auto loginResult = this->pImpl_->tppClient_.Login({
            .SessionKey = tppSessionKey,
            .CryptoKey = tppCryptoKey,
        });
        loginResult != TPPAPI::LoginResult::SUCCESS)
    {
        throw std::invalid_argument("Login to TPP failed");
    }

    std::error_code executablePathError;
    const auto executablePath = std::filesystem::read_symlink("/proc/self/exe", executablePathError);
    if (executablePathError)
    {
        throw std::runtime_error("Failed to determine executable path: " + executablePathError.message());
    }

    const auto resourcesPath = executablePath.parent_path() / "res";
    const auto assetsPath = resourcesPath / "assets";
    this->pImpl_->httpSvr_.set_default_headers({
        {"Cache-Control", "no-cache"},
    });
    if (!this->pImpl_->httpSvr_.set_mount_point("/assets", assetsPath.string()))
    {
        throw std::runtime_error("Failed to mount web assets from '" + assetsPath.string() + "'");
    }

    if (!this->pImpl_->httpSvr_.set_mount_point("/", resourcesPath.string()))
    {
        throw std::runtime_error("Failed to mount web resources from '" + resourcesPath.string() + "'");
    }

    this->pImpl_->backgroundThread_ = std::jthread([this](std::stop_token st)
                                                   { this->DataCollector(st); });

    this->pImpl_->httpSvr_.set_pre_routing_handler(
        [this](const httplib::Request &req, httplib::Response &res)
        {
            std::chrono::seconds retryAfter;
            if (!this->pImpl_->IsRateLimited(req.remote_addr, retryAfter))
            {
                return httplib::Server::HandlerResponse::Unhandled;
            }

            res.status = httplib::StatusCode::TooManyRequests_429;
            res.set_header("Retry-After", std::to_string(retryAfter.count()));
            res.set_content("Rate limit exceeded: maximum 60 requests per minute per IP", "text/plain");
            return httplib::Server::HandlerResponse::Handled;
        });

    this->pImpl_->httpSvr_.Get("/nukes", [this](const httplib::Request &, httplib::Response &res)
                               { this->pImpl_->HandleNukes(res); });

    this->pImpl_->httpSvr_.Get("/get-konami-id-from-steam-id", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleGetKonamiIdFromSteamId(req, res); });

    this->pImpl_->httpSvr_.Get("/get-steam-id-from-konami-id", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleGetSteamIdFromKonamiId(req, res); });

    this->pImpl_->httpSvr_.Get("/get-fob-status-from-steam-id", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleGetFobStatusFromSteamId(req, res); });

    this->pImpl_->httpSvr_.Get("/random-pickup", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleGetRandomPickup(req, res); });

    this->pImpl_->httpSvr_.Get("/open-wormhole", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleOpenWormhole(req, res); });

    this->pImpl_->httpSvr_.Get("/auth/session", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleAuthSession(req, res); });

    this->pImpl_->httpSvr_.Get("/auth/logout", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleAuthLogout(req, res); });

    this->pImpl_->httpSvr_.Get("/auth/callback", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleAuthCallback(req, res); });

    this->pImpl_->httpSvr_.Get("/auth", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleAuth(req, res); });

    this->pImpl_->httpSvr_.Get("/me", [this](const httplib::Request &req, httplib::Response &res)
                               { this->pImpl_->HandleMe(req, res); });

    this->pImpl_->httpSvr_.listen(ip, port);
}

void TPPWebAPI::Server::DataCollector(std::stop_token st)
{
    auto nextStalePlayerCleanup = std::chrono::steady_clock::now() + std::chrono::hours(24);

    try
    {
        const auto deletedCount = PurgeAllFollowers();
        std::println("Purged {} followers", deletedCount);
    }
    catch (const std::exception &error)
    {
        std::println("Failed to purge followers: {}", error.what());
    }

    uint32_t currentRankingIndex = 1;
    TPPAPI::Tpp::CmdGetRankingRequest rankingRequest = {
        .event_id = 3, // Cored (no intruder)
        .get_type = "BEST",
        .index = currentRankingIndex,
        .is_new = 0,
        .num = 12,
        .type = "SNEAK_EVENT"};

    uint32_t currentRankingFobEventIndex = 1;
    TPPAPI::Tpp::CmdGetRankingRequest rankingRequestFobEvent = {
        .event_id = 14, // Fob Event Points
        .get_type = "BEST",
        .index = currentRankingFobEventIndex,
        .is_new = 0,
        .num = 12,
        .type = "SNEAK_EVENT"};

    auto processRequest = [this](TPPAPI::Tpp::CmdGetRankingRequest &request, uint32_t &index)
    {
        request.index = index;
        std::optional<TPPAPI::Tpp::CmdGetRankingResponse> result;
        {
            std::lock_guard lock(this->pImpl_->tppClientMutex_);
            result = this->pImpl_->tppClient_.CmdGetRanking(request);
        }
        index += request.num;

        if (result.has_value())
        {
            int64_t highestSeenScore = 0;
            for (auto &player : result.value().ranking_list)
            {
                highestSeenScore = std::max(highestSeenScore, player.score);

                // If scores are all zeros, that means we reached the end.
                if (player.score > 0)
                {
                    AddIdToDb(player.player_info.xuid, player.player_info.player_id);
                    UpdateLastSeenToDb(player.player_info.player_id);
                }
            }

            if (highestSeenScore <= 0)
            {
                index = 1;
            }
        }
        else
        {
            index = 1;
        }
    };

    while (!st.stop_requested())
    {
        if (std::chrono::steady_clock::now() >= nextStalePlayerCleanup)
        {
            DeletePlayersNotSeenRecentlyFromDb();
            nextStalePlayerCleanup = std::chrono::steady_clock::now() + std::chrono::hours(24);
        }

        processRequest(rankingRequest, currentRankingIndex);
        processRequest(rankingRequestFobEvent, currentRankingFobEventIndex);

        std::this_thread::sleep_for(std::chrono::seconds(90));
    }
}

uint64_t TPPWebAPI::Server::GetKonamiIdFromSteamId(uint64_t steamId)
{
    const auto ids = Tables::Ids{};

    {
        std::lock_guard lock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(sqlpp::select(ids.konamid).from(ids).where(ids.steamid == steamId)))
        {
            return row.konamid;
        }
    }

    const auto updateResult = UpdatePlayerInfo(steamId, IdType::STEAM);
    if (updateResult != UpdatePlayerInfoResult::SUCCESS)
    {
        std::println("Could not resolve Steam ID {} to a Konami ID; UpdatePlayerInfo result: {}",
                     steamId,
                     UpdatePlayerInfoResultToString(updateResult));
    }

    {
        std::lock_guard lock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(sqlpp::select(ids.konamid).from(ids).where(ids.steamid == steamId)))
        {
            return row.konamid;
        }
    }

    return 0;
}

uint64_t TPPWebAPI::Server::GetSteamIdFromKonamiId(uint64_t konamiId)
{
    const auto ids = Tables::Ids{};

    {
        std::lock_guard lock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(sqlpp::select(ids.steamid).from(ids).where(ids.konamid == konamiId)))
        {
            return row.steamid;
        }
    }

    std::println("{}", (int)UpdatePlayerInfo(konamiId, IdType::KONAMI));

    {
        std::lock_guard lock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(sqlpp::select(ids.steamid).from(ids).where(ids.konamid == konamiId)))
        {
            return row.steamid;
        }
    }

    return 0;
}

TPPWebAPI::UpdatePlayerInfoResult TPPWebAPI::Server::UpdatePlayerInfo(uint64_t id, IdType idType)
{
    std::unique_lock tppClientLock(this->pImpl_->tppClientMutex_);

    // Stage 1 - Add user to followers
    auto addFollowResult = this->pImpl_->tppClient_.CmdAddFollow({.player_id = idType == IdType::KONAMI ? id : 0,
                                                                  .steam_id = idType == IdType::STEAM ? id : 0});

    if (!addFollowResult.has_value())
    {
        return UpdatePlayerInfoResult::ADD_FOLLOW_NO_DATA;
    }

    switch (addFollowResult.value().result)
    {
    case TPPAPI::Tpp::Result::ERR_MOTHER_BASE_NOTFOUND:
        return UpdatePlayerInfoResult::ADD_FOLLOW_NO_FOB;
    case TPPAPI::Tpp::Result::ERR_OVER_CAPACITY:
        return UpdatePlayerInfoResult::ADD_FOLLOW_LIMIT;
    case TPPAPI::Tpp::Result::ERR_ALREADY_BELONG:
    case TPPAPI::Tpp::Result::NOERR:
        break;
    default:
        return UpdatePlayerInfoResult::ADD_FOLLOW_FAIL_UNSPECIFIED;
    }

    // Stage 2 - Get info from CMD_GET_FOB_TARGET_LIST type FOLLOW
    auto getFobTargetListResult = this->pImpl_->tppClient_.CmdGetFobTargetList({.num = 30, .type = TPPAPI::Tpp::TargetListType::FOLLOW});

    if (!getFobTargetListResult.has_value())
    {
        return UpdatePlayerInfoResult::FOB_LIST_NO_DATA;
    }

    if (getFobTargetListResult.value().result != TPPAPI::Tpp::Result::NOERR && getFobTargetListResult.value().result != TPPAPI::Tpp::Result::ERR_ALREADY_BELONG)
    {
        return UpdatePlayerInfoResult::FOB_LIST_FAIL_UNSPECIFIED;
    }

    const auto &targetList = getFobTargetListResult.value().target_list;
    auto it = std::find_if(targetList.begin(), targetList.end(),
                           [id, idType](const TPPAPI::Tpp::FobTarget &target)
                           {
                               switch (idType)
                               {
                               case IdType::STEAM:
                                   return target.owner_info.xuid == id;
                               case IdType::KONAMI:
                                   return target.owner_info.player_id == id;
                               case IdType::UNKNOWN:
                                   return false;
                               }
                               return false;
                           });

    if (it == targetList.end())
    {
        return UpdatePlayerInfoResult::FOB_LIST_PLAYER_NOT_FOUND;
    }

    AddIdToDb(it->owner_info.xuid, it->owner_info.player_id);
    AddRankingToDb(it->owner_info.player_id,
                   it->owner_detail_record.espionage.win,
                   it->owner_detail_record.espionage.lose,
                   it->owner_detail_record.sneak_rank.grade,
                   it->owner_detail_record.sneak_rank.rank,
                   it->owner_detail_record.espionage.score);

    for (auto &motherBaseParam : it->mother_base_param)
    {
        AddMotherBaseToDb(it->owner_info.player_id,
                          motherBaseParam.mother_base_id,
                          motherBaseParam.fob_index,
                          motherBaseParam.area_id,
                          motherBaseParam.construct_param,
                          motherBaseParam.platform_count,
                          motherBaseParam.security_rank);
    }
    UpdateLastUpdateToDb(it->owner_info.player_id);

    // Stage 3 - Delete follow
    auto deleteFollowResult = this->pImpl_->tppClient_.CmdDeleteFollow({.player_id = it->owner_info.player_id});

    if (!deleteFollowResult.has_value())
    {
        return UpdatePlayerInfoResult::DELETE_FOLLOW_NO_DATA;
    }

    if (deleteFollowResult.value().result != TPPAPI::Tpp::Result::NOERR)
    {
        return UpdatePlayerInfoResult::DELETE_FOLLOW_FAIL_UNSPECIFIED;
    }

    tppClientLock.unlock();
    std::vector<Player> updatedPlayer{Player{
        .SteamId = it->owner_info.xuid,
        .KonamiId = it->owner_info.player_id,
    }};
    this->pImpl_->ResolveSteamNames(updatedPlayer, true);

    return UpdatePlayerInfoResult::SUCCESS;
}

std::size_t TPPWebAPI::Server::PurgeAllFollowers()
{
    std::lock_guard tppClientLock(this->pImpl_->tppClientMutex_);
    std::size_t deletedCount = 0;
    std::unordered_set<uint64_t> deletedPlayerIds;

    for (;;)
    {
        const auto followList = this->pImpl_->tppClient_.CmdGetFobTargetList({
            .index = 0,
            .num = 30,
            .type = TPPAPI::Tpp::TargetListType::FOLLOW,
        });
        if (!followList)
        {
            throw std::runtime_error("Failed to retrieve the FOLLOW list while purging followers");
        }
        if (followList->result != TPPAPI::Tpp::Result::NOERR &&
            followList->result != TPPAPI::Tpp::Result::ERR_ALREADY_BELONG)
        {
            throw std::runtime_error("The server rejected the FOLLOW list request while purging followers");
        }
        if (followList->target_list.empty())
        {
            return deletedCount;
        }

        for (const auto &target : followList->target_list)
        {
            const auto playerId = target.owner_info.player_id;
            if (playerId <= 0)
            {
                throw std::runtime_error("The FOLLOW list contained an invalid player ID");
            }
            if (!deletedPlayerIds.insert(static_cast<uint64_t>(playerId)).second)
            {
                throw std::runtime_error(
                    "The FOLLOW list did not make progress while purging player " + std::to_string(playerId));
            }

            const auto deleteResult = this->pImpl_->tppClient_.CmdDeleteFollow({
                .player_id = static_cast<uint64_t>(playerId),
            });
            if (!deleteResult || deleteResult->result != TPPAPI::Tpp::Result::NOERR)
            {
                throw std::runtime_error(
                    "Failed to remove player " + std::to_string(playerId) + " while purging followers");
            }
            ++deletedCount;
        }
    }
}

TPPWebAPI::FobStatus TPPWebAPI::Server::GetFobStatusFromSteamId(uint64_t steamId)
{
    std::lock_guard lock(this->pImpl_->fobStatusMutex_);

    auto konamiId = GetKonamiIdFromSteamId(steamId);
    if (konamiId == 0)
        return FobStatus::ERROR;

    uint32_t motherBaseId = 0;
    const auto mbs = Tables::Motherbases{};
    {
        std::lock_guard dbLock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(sqlpp::select(mbs.motherbaseid).from(mbs).where(mbs.ownerplayerid == konamiId)))
        {
            if (row.motherbaseid.has_value())
            {
                motherBaseId = static_cast<uint32_t>(row.motherbaseid.value());
                break;
            }
        }
    }

    if (motherBaseId == 0)
        return FobStatus::ERROR;

    std::optional<TPPAPI::Tpp::CmdGetFobTargetDetailResponse> fobTargetDetailResult;
    {
        std::lock_guard tppClientLock(this->pImpl_->tppClientMutex_);
        fobTargetDetailResult = this->pImpl_->tppClient_.CmdGetFobTargetDetail({.high_rank = 0, .is_sneak = 1, .mode = "ACTUAL", .mother_base_id = motherBaseId});
        this->pImpl_->tppClient_.CmdAbortMotherBase();
    }

    if (!fobTargetDetailResult.has_value())
    {
        return FobStatus::ERROR;
    }

    switch (fobTargetDetailResult.value().result)
    {
    case TPPAPI::Tpp::Result::NOERR:
        return FobStatus::OK;
    case TPPAPI::Tpp::Result::ERR_ALREADY_SNEAK:
        return FobStatus::ALREADY_SNEAK;
    case TPPAPI::Tpp::Result::ERR_SNEAK_RESTRICTION:
        return FobStatus::BLOCKADE;
    }

    return FobStatus::UNKNOWN;
}

TPPWebAPI::RandomPickupResponse TPPWebAPI::Server::GetRandomPickup(uint32_t playerCount, uint32_t minSneakGrade, uint32_t maxSneakGrade)
{
    RandomPickupResponse response;
    if (minSneakGrade > maxSneakGrade)
    {
        response.Result = ResponseResult::ERROR;
        return response;
    }
    if (playerCount == 0)
    {
        response.Result = ResponseResult::OK;
        return response;
    }

    const auto ids = Tables::Ids{};
    const auto rankings = Tables::Rankings{};
    const auto mbs = Tables::Motherbases{};

    const auto makePlayer = [](const auto &row)
    {
        Player player;
        player.KonamiId = row.playerid.value();
        player.SteamId = row.steamid;
        player.Win = static_cast<uint32_t>(row.win.value_or(0));
        player.Lose = static_cast<uint32_t>(row.lose.value_or(0));
        player.SneakGrade = static_cast<uint32_t>(row.sneakgrade.value_or(0));
        player.SneakRank = static_cast<uint32_t>(row.sneakrank.value_or(0));
        player.EspionagePoints = static_cast<uint32_t>(row.score.value_or(0));
        return player;
    };

    const auto appendPlayer = [&](Player player)
    {
        uint32_t motherBaseIndex = 0;
        {
            std::lock_guard dbLock(this->pImpl_->dbMutex_);
            for (const auto &motherBaseRow : this->pImpl_->db_(
                     sqlpp::select(mbs.motherbaseid,
                                   mbs.fobindex,
                                   mbs.areaid,
                                   mbs.constructparam,
                                   mbs.platformcount,
                                   mbs.securityrank)
                         .from(mbs)
                         .where(mbs.ownerplayerid == player.KonamiId)
                         .order_by(mbs.fobindex.asc())))
            {
                if (motherBaseIndex >= 4)
                {
                    break;
                }

                auto &motherBase = player.MotherBases[motherBaseIndex++];
                motherBase.AreaId = static_cast<uint32_t>(motherBaseRow.areaid.value_or(0));
                motherBase.ConstructParam = static_cast<uint32_t>(motherBaseRow.constructparam.value_or(0));
                motherBase.FobIndex = static_cast<uint32_t>(motherBaseRow.fobindex.value_or(0));
                motherBase.MotherBaseId = static_cast<uint32_t>(motherBaseRow.motherbaseid.value_or(0));
                motherBase.PlatformCount = static_cast<uint32_t>(motherBaseRow.platformcount.value_or(0));
                motherBase.SecurityRank = static_cast<uint32_t>(motherBaseRow.securityrank.value_or(0));

                if (player.FobStatus == FobStatus::UNKNOWN)
                {
                    // player.FobStatus = GetFobStatusFromSteamId(player.SteamId);
                }
            }
        }

        response.Players.push_back(std::move(player));
    };

    std::vector<uint64_t> candidateIds;
    {
        std::lock_guard dbLock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(
                 sqlpp::select(ids.konamid)
                     .from(ids)
                     .order_by(sqlpp::asc(sqlpp::verbatim<sqlpp::integral>("RANDOM()")))))
        {
            candidateIds.push_back(row.konamid);
        }
    }

    for (const auto konamiId : candidateIds)
    {
        if (response.Players.size() >= playerCount)
        {
            break;
        }

        const auto lastUpdate = GetPlayerLastUpdate(konamiId);
        bool hasRanking = false;
        {
            std::lock_guard dbLock(this->pImpl_->dbMutex_);
            for (const auto &row : this->pImpl_->db_(
                     sqlpp::select(rankings.playerid)
                         .from(rankings)
                         .where(rankings.playerid == konamiId)))
            {
                hasRanking = true;
                break;
            }
        }

        const bool updateRequired = !hasRanking ||
                                    !lastUpdate.has_value() ||
                                    std::chrono::steady_clock::now() - lastUpdate.value() >= std::chrono::hours(24);
        bool refreshSucceeded = true;

        if (updateRequired)
        {
            const auto updateResult = UpdatePlayerInfo(konamiId, IdType::KONAMI);
            std::println("UpdatePlayerInfo result for {}: {}", konamiId, static_cast<int>(updateResult));
            if (updateResult != UpdatePlayerInfoResult::SUCCESS)
            {
                refreshSucceeded = false;
            }
        }

        std::vector<Player> updatedPlayers;
        {
            std::lock_guard dbLock(this->pImpl_->dbMutex_);
            for (const auto &updatedRow : this->pImpl_->db_(
                     sqlpp::select(rankings.playerid,
                                   ids.steamid,
                                   rankings.win,
                                   rankings.lose,
                                   rankings.sneakgrade,
                                   rankings.sneakrank,
                                   rankings.score)
                         .from(rankings.join(ids).on(rankings.playerid == ids.konamid))
                         .where((rankings.playerid == konamiId) &&
                                (rankings.sneakgrade >= minSneakGrade) &&
                                (rankings.sneakgrade <= maxSneakGrade))))
            {
                if (refreshSucceeded)
                {
                    updatedPlayers.push_back(makePlayer(updatedRow));
                }
            }
        }
        for (auto &player : updatedPlayers)
        {
            appendPlayer(std::move(player));
        }
    }

    response.PlayerCount = static_cast<uint32_t>(response.Players.size());
    response.Result = ResponseResult::OK;
    this->pImpl_->ResolveSteamNames(response.Players);
    return response;
}

bool TPPWebAPI::Server::OpenWormhole(uint64_t ownerSteamId, uint64_t targetKonamiId)
{
    const auto ownerKonamiId = GetKonamiIdFromSteamId(ownerSteamId);
    if (ownerKonamiId == 0)
    {
        return false;
    }

    std::lock_guard tppClientLock(this->pImpl_->tppClientMutex_);

    // Needs to be send multiple times for some reason
    for (int i = 0; i < 10; i++)
    {
        auto result = this->pImpl_->tppClient_.CmdOpenWormhole({
            .flag = "BLACK",
            .is_open = 1,
            .player_id = ownerKonamiId,
            .retaliate_score = 10,
            .to_player_id = targetKonamiId,
        });

        if (!result.has_value() || result.value().result != TPPAPI::Tpp::Result::NOERR)
        {
            return false;
        }
    }

    return true;
}

TPPWebAPI::MeResponse TPPWebAPI::Server::Me(const std::string &session)
{
    MeResponse response = {};

    std::string steamId = "";
    {
        std::lock_guard tppClientLock(this->pImpl_->sessionsMutex_);
        auto steamIdIt = this->pImpl_->sessions_.find(session);

        if (steamIdIt == this->pImpl_->sessions_.end())
        {
            response.Result = ResponseResult::ERROR;
            return response;
        }

        steamId = steamIdIt->second;
    }

    if (steamId.empty())
    {
        response.Result = ResponseResult::ERROR;
        return response;
    }

    auto steamIdInt = static_cast<uint64_t>(std::stoull(steamId));
    const auto avatarsTable = Tables::SteamAvatars{};
    for (const auto &row : this->pImpl_->db_(
             sqlpp::select(avatarsTable.avatarurl)
                 .from(avatarsTable)
                 .where(avatarsTable.steamid == steamIdInt)))
    {
        if (!row.avatarurl.empty())
        {
            response.ProfilePictureUrl = std::string(row.avatarurl);
        }
        break;
    }

    const auto namesTable = Tables::Names{};
    for (const auto &row : this->pImpl_->db_(
             sqlpp::select(namesTable.playername)
                 .from(namesTable)
                 .where(namesTable.playerid == GetKonamiIdFromSteamId(steamIdInt))))
    {
        if (!row.playername.empty())
        {
            response.Name = std::string(row.playername);
        }
        else
        {
            response.Name = "[unknown]";
        }
        break;
    }

    if (response.ProfilePictureUrl.empty() || response.Name == "[unknown]")
    {
        UpdatePlayerInfo(steamIdInt, IdType::STEAM);
    }

    response.SteamId = steamIdInt;
    response.Result = ResponseResult::OK;
    return response;
}

void TPPWebAPI::Server::AddIdToDb(uint64_t steamId, uint64_t konamiId)
{
    const auto ids = Tables::Ids{};

    std::lock_guard dbLock(this->pImpl_->dbMutex_);
    this->pImpl_->db_(
        sqlpp::sqlite3::insert_into(ids)
            .set(
                ids.steamid = steamId,
                ids.konamid = konamiId)
            .on_conflict(ids.steamid)
            .do_update(
                ids.konamid = konamiId));
}

void TPPWebAPI::Server::AddMotherBaseToDb(uint64_t konamiId, uint64_t motherBaseId, int64_t fobIndex, int64_t areaId,
                                          uint64_t constructParam, int64_t platformCount, int64_t securityRank)
{
    const auto mbs = Tables::Motherbases{};

    std::lock_guard dbLock(this->pImpl_->dbMutex_);
    this->pImpl_->db_(
        sqlpp::sqlite3::insert_into(mbs)
            .set(mbs.motherbaseid = motherBaseId,
                 mbs.fobindex = fobIndex,
                 mbs.ownerplayerid = konamiId,
                 mbs.areaid = areaId,
                 mbs.constructparam = constructParam,
                 mbs.platformcount = platformCount,
                 mbs.securityrank = securityRank)
            .on_conflict(mbs.motherbaseid)
            .do_update(
                mbs.fobindex = fobIndex,
                mbs.ownerplayerid = konamiId,
                mbs.areaid = areaId,
                mbs.constructparam = constructParam,
                mbs.platformcount = platformCount,
                mbs.securityrank = securityRank));
}

void TPPWebAPI::Server::AddRankingToDb(uint64_t konamiId, uint32_t win, uint32_t lose, uint32_t sneakGrade, uint32_t sneakRank, uint32_t score)
{
    const auto rankings = Tables::Rankings{};

    std::lock_guard dbLock(this->pImpl_->dbMutex_);
    this->pImpl_->db_(
        sqlpp::sqlite3::insert_into(rankings)
            .set(rankings.playerid = konamiId,
                 rankings.win = win,
                 rankings.lose = lose,
                 rankings.sneakgrade = sneakGrade,
                 rankings.sneakrank = sneakRank,
                 rankings.score = score)
            .on_conflict(rankings.playerid)
            .do_update(
                rankings.win = win,
                rankings.lose = lose,
                rankings.sneakgrade = sneakGrade,
                rankings.sneakrank = sneakRank,
                rankings.score = score));
}

void TPPWebAPI::Server::UpdateLastUpdateToDb(uint64_t konamiId)
{
    const auto lastUpdate = Tables::LastUpdate{};

    const auto now = std::format(
        "{:%Y-%m-%d %H:%M:%S}",
        std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now()));

    std::lock_guard dbLock(this->pImpl_->dbMutex_);
    this->pImpl_->db_(
        sqlpp::sqlite3::insert_into(lastUpdate)
            .set(lastUpdate.playerid = static_cast<int64_t>(konamiId),
                 lastUpdate.updatedat = now)
            .on_conflict(lastUpdate.playerid)
            .do_update(lastUpdate.updatedat = now));
}

void TPPWebAPI::Server::UpdateLastSeenToDb(uint64_t konamiId)
{
    const auto lastUpdate = Tables::LastUpdate{};
    const auto now = std::format(
        "{:%Y-%m-%d %H:%M:%S}",
        std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now()));

    std::lock_guard dbLock(this->pImpl_->dbMutex_);
    this->pImpl_->db_(
        sqlpp::sqlite3::insert_into(lastUpdate)
            .set(lastUpdate.playerid = static_cast<int64_t>(konamiId),
                 lastUpdate.lastseen = now)
            .on_conflict(lastUpdate.playerid)
            .do_update(lastUpdate.lastseen = now));
}

void TPPWebAPI::Server::DeletePlayersNotSeenRecentlyFromDb()
{
    const auto ids = Tables::Ids{};
    const auto lastUpdate = Tables::LastUpdate{};
    const auto cutoff = std::format(
        "{:%Y-%m-%d %H:%M:%S}",
        std::chrono::floor<std::chrono::seconds>(
            std::chrono::system_clock::now() - std::chrono::hours(24 * 14)));

    std::lock_guard dbLock(this->pImpl_->dbMutex_);
    this->pImpl_->db_(
        sqlpp::sqlite3::delete_from(ids)
            .where(ids.konamid.in(
                sqlpp::select(lastUpdate.playerid)
                    .from(lastUpdate)
                    .where(lastUpdate.lastseen < cutoff))));
}

std::optional<std::chrono::steady_clock::time_point> TPPWebAPI::Server::GetPlayerLastUpdate(uint64_t konamiId)
{
    const auto lastUpdate = Tables::LastUpdate{};

    {
        std::lock_guard dbLock(this->pImpl_->dbMutex_);
        for (const auto &row : this->pImpl_->db_(
                 sqlpp::select(lastUpdate.updatedat)
                     .from(lastUpdate)
                     .where(lastUpdate.playerid == static_cast<int64_t>(konamiId))))
        {
            std::chrono::sys_seconds updatedAt;
            std::istringstream timestampStream{std::string(row.updatedat)};
            timestampStream >> std::chrono::parse("%F %T", updatedAt);
            timestampStream >> std::ws;
            if (timestampStream.fail() || !timestampStream.eof())
            {
                throw std::runtime_error("Invalid last_update timestamp for player " + std::to_string(konamiId));
            }

            const auto age = std::chrono::system_clock::now() - updatedAt;
            return std::chrono::steady_clock::now() -
                   std::chrono::duration_cast<std::chrono::steady_clock::duration>(age);
        }
    }

    return std::nullopt;
}