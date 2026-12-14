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
    constexpr std::string UpdatePlayerInfoResultToString(TPPWebAPI::UpdatePlayerInfoResult result)
    {
        switch (result)
        {
        case TPPWebAPI::UpdatePlayerInfoResult::UNKNOWN:
            return "UNKNOWN";
        case TPPWebAPI::UpdatePlayerInfoResult::SUCCESS:
            return "SUCCESS";
        case TPPWebAPI::UpdatePlayerInfoResult::ADD_FOLLOW_NO_DATA:
            return "ADD_FOLLOW_NO_DATA";
        case TPPWebAPI::UpdatePlayerInfoResult::ADD_FOLLOW_NO_FOB:
            return "ADD_FOLLOW_NO_FOB";
        case TPPWebAPI::UpdatePlayerInfoResult::ADD_FOLLOW_LIMIT:
            return "ADD_FOLLOW_LIMIT";
        case TPPWebAPI::UpdatePlayerInfoResult::ADD_FOLLOW_FAIL_UNSPECIFIED:
            return "ADD_FOLLOW_FAIL_UNSPECIFIED";
        case TPPWebAPI::UpdatePlayerInfoResult::FOB_LIST_NO_DATA:
            return "FOB_LIST_NO_DATA";
        case TPPWebAPI::UpdatePlayerInfoResult::FOB_LIST_PLAYER_NOT_FOUND:
            return "FOB_LIST_PLAYER_NOT_FOUND";
        case TPPWebAPI::UpdatePlayerInfoResult::FOB_LIST_FAIL_UNSPECIFIED:
            return "FOB_LIST_FAIL_UNSPECIFIED";
        case TPPWebAPI::UpdatePlayerInfoResult::DELETE_FOLLOW_NO_DATA:
            return "DELETE_FOLLOW_NO_DATA";
        case TPPWebAPI::UpdatePlayerInfoResult::DELETE_FOLLOW_FAIL_UNSPECIFIED:
            return "DELETE_FOLLOW_FAIL_UNSPECIFIED";
        }
        return "UNKNOWN";
    }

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