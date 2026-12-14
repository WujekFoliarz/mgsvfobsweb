#pragma once

#include <string>
#include <cstdint>
#include <vector>
#include <optional>
#include "tpp_client_enums.hpp"
#include <nlohmann/json.hpp>

template <typename T>
class Tag
{
public:
    explicit constexpr Tag(T object) : object_(object) {};
    [[nodiscard]] constexpr T Value() const { return object_; }
    friend constexpr bool operator==(Tag, Tag) = default;

private:
    T object_;
};

namespace TPPAPI
{
    using CryptoKey = Tag<std::vector<uint8_t>>;

    struct LoginParamRaw
    {
        std::string SessionKey = "";
        std::string CryptoKey = "";
    };

    namespace Tpp
    {
        struct CmdGetSvrTimeRequest
        {
            Tpp::MsgId msgid = Tpp::MsgId::CMD_GET_SVRTIME;
            int32_t rqid = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdGetSvrTimeRequest, msgid, rqid);

        struct CmdGetSvrTimeResponse
        {
            Tpp::CryptoType crypto_type = Tpp::CryptoType::UNKNOWN;
            int32_t date = 0;
            std::optional<uint32_t> flowid;
            Tpp::MsgId msgid = Tpp::MsgId::UNKNOWN;
            Tpp::Result result = Tpp::Result::UNKNOWN;
            int32_t rqid = 0;
            std::optional<uint32_t> xuid;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSvrTimeResponse, crypto_type, date, flowid,
                                                       msgid, result, rqid, xuid);

        struct CmdUpdateSessionRequest
        {
            Tpp::MsgId msgid = Tpp::MsgId::CMD_UPDATE_SESSION;
            int32_t rqid = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdUpdateSessionRequest, msgid, rqid);

        struct CmdUpdateSessionResponse
        {
            Tpp::CryptoType crypto_type = Tpp::CryptoType::UNKNOWN;
            std::optional<uint32_t> flowid;
            int32_t fob_index = 0;
            Tpp::MsgId msgid = Tpp::MsgId::UNKNOWN;
            Tpp::Result result = Tpp::Result::UNKNOWN;
            int32_t rqid = 0;
            int32_t sneak_mode = -1;
            std::optional<uint32_t> xuid;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdUpdateSessionResponse, crypto_type, flowid, fob_index,
                                           msgid, result, rqid, sneak_mode, xuid);

        struct CmdGetFobTargetListRequest
        {
            uint32_t index = 0;
            Tpp::MsgId msgid = Tpp::MsgId::CMD_GET_FOB_TARGET_LIST;
            uint32_t num = 0;
            uint32_t rqid = 0;
            TargetListType type = TargetListType::UNKNOWN;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdGetFobTargetListRequest, index, msgid, num, rqid, type);

        struct FobDeployDamageParam
        {
            int64_t cluster_index = 0;
            std::vector<int64_t> damage_values;
            int64_t expiration_date = 0;
            int64_t motherbase_id = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FobDeployDamageParam, cluster_index, damage_values,
                                           expiration_date, motherbase_id);

        struct EmblemPart
        {
            int64_t base_color = 0;
            int64_t frame_color = 0;
            int64_t position_x = 0;
            int64_t position_y = 0;
            int64_t rotate = 0;
            int64_t scale = 0;
            uint64_t texture_tag = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(EmblemPart, base_color, frame_color, position_x,
                                           position_y, rotate, scale, texture_tag);

        struct Emblem
        {
            std::vector<EmblemPart> parts;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Emblem, parts);

        struct Espionage
        {
            int64_t lose = 0;
            int64_t score = 0;
            int64_t section = 0;
            int64_t win = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Espionage, lose, score, section, win);

        struct NpidHandler
        {
            std::string data;
            std::vector<int64_t> dummy;
            int64_t term = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NpidHandler, data, dummy, term);

        struct Npid
        {
            NpidHandler handler;
            std::vector<int64_t> opt;
            std::vector<int64_t> reserved;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Npid, handler, opt, reserved);

        struct PlayerInfo
        {
            Npid npid;
            uint64_t player_id = 0;
            std::string player_name;
            int64_t ugc = 0;
            uint64_t xuid = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlayerInfo, npid, player_id, player_name, ugc, xuid);

        struct MotherBaseParam
        {
            int64_t area_id = 0;
            std::vector<nlohmann::json> cluster_param;
            uint64_t construct_param = 0;
            int64_t fob_index = 0;
            uint64_t mother_base_id = 0;
            int64_t platform_count = 0;
            int64_t price = 0;
            int64_t security_rank = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MotherBaseParam, area_id, cluster_param, construct_param,
                                           fob_index, mother_base_id, platform_count, price, security_rank);

        struct Rank
        {
            int64_t grade = 0;
            int64_t rank = 0;
            int64_t score = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Rank, grade, rank, score);

        struct OwnerDetailRecord
        {
            Emblem emblem;
            int64_t enemy = 0;
            Espionage espionage;
            int64_t follow = 0;
            int64_t follower = 0;
            int64_t help = 0;
            int64_t hero = 0;
            int64_t insurance = 0;
            int64_t is_security_challenge = 0;
            Rank league_rank;
            int64_t name_plate_id = 0;
            int64_t nuclear = 0;
            int64_t online = 0;
            Rank sneak_rank;
            int64_t staff_count = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(OwnerDetailRecord, emblem, enemy, espionage, follow, follower,
                                           help, hero, insurance, is_security_challenge, league_rank,
                                           name_plate_id, nuclear, online, sneak_rank, staff_count);

        struct Resource
        {
            int64_t biotic_resource = 0;
            int64_t common_metal = 0;
            int64_t fuel_resource = 0;
            int64_t minor_metal = 0;
            int64_t precious_metal = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Resource, biotic_resource, common_metal, fuel_resource,
                                           minor_metal, precious_metal);

        struct OwnerFobRecord
        {
            int64_t attack_count = 0;
            int64_t attack_gmp = 0;
            int64_t capture_nuclear = 0;
            Resource capture_resource;
            int64_t capture_resource_count = 0;
            int64_t capture_staff = 0;
            std::vector<int64_t> capture_staff_count;
            int64_t date_time = 0;
            std::vector<int64_t> injury_staff_count;
            int64_t left_hour = 0;
            int64_t name_plate_id = 0;
            int64_t nuclear = 0;
            Resource processing_resource;
            std::vector<int64_t> staff_count;
            int64_t support_count = 0;
            int64_t supported_count = 0;
            Resource usable_resource;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(OwnerFobRecord, attack_count, attack_gmp, capture_nuclear,
                                           capture_resource, capture_resource_count, capture_staff,
                                           capture_staff_count, date_time, injury_staff_count, left_hour,
                                           name_plate_id, nuclear, processing_resource, staff_count,
                                           support_count, supported_count, usable_resource);

        struct FobTarget
        {
            Emblem attacker_emblem;
            Espionage attacker_espionage;
            PlayerInfo attacker_info;
            int64_t attacker_sneak_rank_grade = 0;
            int64_t cluster = 0;
            int64_t is_sneak_restriction = 0;
            int64_t is_win = 0;
            std::vector<MotherBaseParam> mother_base_param;
            OwnerDetailRecord owner_detail_record;
            OwnerFobRecord owner_fob_record;
            PlayerInfo owner_info;
            int64_t sneak_mode = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FobTarget, attacker_emblem, attacker_espionage, attacker_info,
                                           attacker_sneak_rank_grade, cluster, is_sneak_restriction, is_win,
                                           mother_base_param, owner_detail_record, owner_fob_record,
                                           owner_info, sneak_mode);

        struct CmdGetFobTargetListResponse
        {
            CryptoType crypto_type = CryptoType::UNKNOWN;
            int64_t enable_security_challenge = 0;
            int64_t esp_point = 0;
            int64_t event_point = 0;
            std::optional<uint64_t> flowid;
            FobDeployDamageParam fob_deploy_damage_param;
            int64_t lose = 0;
            MsgId msgid = MsgId::UNKNOWN;
            Result result = Result::UNKNOWN;
            int64_t rqid = 0;
            int64_t shield_date = 0;
            std::vector<FobTarget> target_list;
            int64_t target_num = 0;
            TargetListType type = TargetListType::UNKNOWN;
            int64_t win = 0;
            std::optional<uint64_t> xuid;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdGetFobTargetListResponse, crypto_type,
                                           enable_security_challenge, esp_point, event_point, flowid,
                                           fob_deploy_damage_param, lose, msgid, result, rqid,
                                           shield_date, target_list, target_num, type, win, xuid);

        struct CmdAbortMotherBaseResponse
        {
            Tpp::CryptoType crypto_type = Tpp::CryptoType::UNKNOWN;
            std::optional<uint32_t> flowid;
            Tpp::MsgId msgid = Tpp::MsgId::CMD_ABORT_MOTHER_BASE;
            Tpp::Result result = Tpp::Result::UNKNOWN;
            int32_t rqid = 0;
            std::optional<uint32_t> xuid;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdAbortMotherBaseResponse, crypto_type, flowid, msgid, result, rqid, xuid);

        struct CmdAbortMotherBaseRequest
        {
            Tpp::MsgId msgid = Tpp::MsgId::CMD_ABORT_MOTHER_BASE;
            int32_t rqid = 0;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CmdAbortMotherBaseRequest, msgid, rqid);
    }
}

#include "tpp_client_generated_structs.hpp"
