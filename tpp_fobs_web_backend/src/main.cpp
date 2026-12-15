#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <stdexcept>

#include "server.hpp"

int main(int argc, char *argv[])
{
    if (argc > 3)
    {
        std::cerr << "Usage: " << argv[0] << " [ip] [port]\n";
        return 2;
    }

    const std::string ip = argc > 1 ? argv[1] : "localhost";
    uint32_t port = 8080;
    if (argc > 2)
    {
        const std::string portArgument = argv[2];
        const auto [end, error] = std::from_chars(portArgument.data(), portArgument.data() + portArgument.size(), port);
        if (error != std::errc{} || end != portArgument.data() + portArgument.size() || port == 0 || port > 65535)
        {
            std::cerr << "Port must be an integer between 1 and 65535\n";
            return 2;
        }
    }

    const char *sessionKey = std::getenv("TPP_SESSION_KEY");
    const char *cryptoKey = std::getenv("TPP_CRYPTO_KEY");
    if (sessionKey == nullptr || *sessionKey == '\0' ||
        cryptoKey == nullptr || *cryptoKey == '\0')
    {
        throw std::invalid_argument("TPP_SESSION_KEY and TPP_CRYPTO_KEY must be set");
    }

    TPPWebAPI::Server server;
    server.Start(ip, port, sessionKey, cryptoKey);
}