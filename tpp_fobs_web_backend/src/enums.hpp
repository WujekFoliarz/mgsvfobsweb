#pragma once

#include <nlohmann/json.hpp>

namespace TPPWebAPI
{
    enum class UpdatePlayerInfoResult
    {
        UNKNOWN,
        SUCCESS,
        ADD_FOLLOW_NO_DATA,
        ADD_FOLLOW_NO_FOB,
        ADD_FOLLOW_LIMIT,
        ADD_FOLLOW_FAIL_UNSPECIFIED,
        FOB_LIST_NO_DATA,
        FOB_LIST_PLAYER_NOT_FOUND,
        FOB_LIST_FAIL_UNSPECIFIED,
        DELETE_FOLLOW_NO_DATA,
        DELETE_FOLLOW_FAIL_UNSPECIFIED
    };

    enum class FobStatus
    {
        UNKNOWN,
        OK,
        ALREADY_SNEAK,
        BLOCKADE,
        ERROR,
    };
    NLOHMANN_JSON_SERIALIZE_ENUM(FobStatus, {
        {FobStatus::UNKNOWN, "UNKNOWN"},
        {FobStatus::OK, "OK"},
        {FobStatus::ALREADY_SNEAK, "ALREADY_SNEAK"},
        {FobStatus::BLOCKADE, "BLOCKADE"}, 
        {FobStatus::ERROR, "ERROR"},
    })
    constexpr std::string FobStatusToString(FobStatus status)
    {
        if (status == FobStatus::UNKNOWN)
            return "UNKNOWN";
        if (status == FobStatus::OK)
            return "OK";
        if (status == FobStatus::ALREADY_SNEAK)
            return "ALREADY_SNEAK";
        if (status == FobStatus::BLOCKADE)
            return "BLOCKADE";
        if (status == FobStatus::ERROR)
            return "ERROR";
        return "UNKNOWN";
    }

    enum class IdType
    {
        UNKNOWN,
        STEAM,
        KONAMI
    };

    enum class ResponseResult
    {
        UNKNOWN,
        OK,
        ERROR,
    };
    NLOHMANN_JSON_SERIALIZE_ENUM(ResponseResult, {
        {ResponseResult::UNKNOWN, "UNKNOWN"},
        {ResponseResult::OK, "OK"},
        {ResponseResult::ERROR, "ERROR"},
    })
}