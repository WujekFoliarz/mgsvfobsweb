#pragma once

#include <nlohmann/json.hpp>
#include "enums.hpp"

#include <array>
#include <string>
#include <vector>

namespace TPPWebAPI
{
    struct NukeResponse
    {
        uint32_t Count = 0;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(NukeResponse, Count)

    struct MotherBase
    {
        uint32_t AreaId = 0;
        uint32_t ConstructParam = 0;
        uint32_t FobIndex  = 0;
        uint32_t MotherBaseId = 0;
        uint32_t PlatformCount = 0;
        uint32_t SecurityRank = 0;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MotherBase, AreaId, ConstructParam, FobIndex, MotherBaseId, PlatformCount, SecurityRank)

    struct Player
    {
        uint64_t SteamId = 0;
        std::string SteamName;
        std::string AvatarUrl;
        uint64_t KonamiId = 0;
        uint32_t Nuclear = 0;
        uint32_t EspionagePoints = 0;
        uint32_t Win = 0;
        uint32_t Lose = 0;
        uint32_t SneakGrade = 0;
        uint32_t SneakRank = 0;
        std::array<MotherBase, 4> MotherBases = {};
        TPPWebAPI::FobStatus FobStatus = TPPWebAPI::FobStatus::UNKNOWN;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Player, SteamId, SteamName, AvatarUrl, KonamiId, Nuclear, EspionagePoints, Win, Lose, SneakGrade, SneakRank, MotherBases, FobStatus)

    struct RandomPickupResponse
    {
        std::vector<Player> Players;
        uint32_t PlayerCount = 0;
        ResponseResult Result = ResponseResult::UNKNOWN;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(RandomPickupResponse, Players, PlayerCount, Result)

    struct MeResponse
    {
        uint64_t SteamId = 0;
        std::string Name = "";
        std::string ProfilePictureUrl = "";
        ResponseResult Result = ResponseResult::UNKNOWN;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MeResponse, SteamId, Name, ProfilePictureUrl, Result)
}