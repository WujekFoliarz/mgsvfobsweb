#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stop_token>
#include <chrono>
#include "enums.hpp"
#include "structs.hpp"

namespace TPPWebAPI
{
    class Server
    {
    public:
        Server();
        ~Server();
        void Start(const std::string &ip, uint32_t port, const std::string &tppSessionKey, const std::string &tppCryptoKey);

    private:   

        void DataCollector(std::stop_token st);
        uint64_t GetKonamiIdFromSteamId(uint64_t steamId);
        uint64_t GetSteamIdFromKonamiId(uint64_t konamiId);
        UpdatePlayerInfoResult UpdatePlayerInfo(uint64_t id, IdType idType);
        std::size_t PurgeAllFollowers();
        FobStatus GetFobStatusFromSteamId(uint64_t steamId);
        RandomPickupResponse GetRandomPickup(uint32_t playerCount, uint32_t minSneakGrade, uint32_t maxSneakGrade);
        bool OpenWormhole(uint64_t ownerSteamId, uint64_t targetKonamiId);
        MeResponse Me(const std::string& session);

        void AddIdToDb(uint64_t steamId, uint64_t konamiId);
        void AddMotherBaseToDb(uint64_t konamiId, uint64_t motherBaseId, int64_t fobIndex, int64_t areaId,
                               uint64_t constructParam, int64_t platformCount, int64_t securityRank);
        void AddRankingToDb(uint64_t konamiId, uint32_t win, uint32_t lose, uint32_t sneakGrade, uint32_t sneakRank, uint32_t score);
        void UpdateLastUpdateToDb(uint64_t konamiId);
        void UpdateLastSeenToDb(uint64_t konamiId);
        void DeletePlayersNotSeenRecentlyFromDb();
        std::optional<std::chrono::steady_clock::time_point> GetPlayerLastUpdate(uint64_t konamiId);

        class Impl;
        std::unique_ptr<Impl> pImpl_;
    };
}