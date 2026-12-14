#pragma once

#include "tpp_client_enums.hpp"
#include <cstdint>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <vector>

namespace TPPAPI::Tpp {
struct CmdActiveSneakMotherBaseRequest {
    int64_t mother_base_id{};
    MsgId msgid = MsgId::CMD_ACTIVE_SNEAK_MOTHER_BASE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdActiveSneakMotherBaseRequest, mother_base_id, msgid, rqid);
struct CmdActiveSneakMotherBaseResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdActiveSneakMotherBaseResponse, crypto_type, flowid, msgid, result,
                                                rqid, xuid);
struct CmdAddFollowRequestNpIdHandler {
    std::string data{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdAddFollowRequestNpIdHandler, data, term);

struct CmdAddFollowRequestNpId {
    CmdAddFollowRequestNpIdHandler handler{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdAddFollowRequestNpId, handler);

struct CmdAddFollowRequest {
    MsgId msgid = MsgId::CMD_ADD_FOLLOW;
    CmdAddFollowRequestNpId np_id{};
    uint64_t player_id{};
    int64_t rqid{};
    uint64_t steam_id{};
    int64_t xu_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdAddFollowRequest, msgid, np_id, player_id, rqid, steam_id, xu_id);
struct CmdAddFollowResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdAddFollowResponse, crypto_type, flowid, msgid, result, rqid, xuid);
struct CmdAuthSteamticketRequest {
    std::string country{};
    std::string lang{};
    MsgId msgid = MsgId::CMD_AUTH_STEAMTICKET;
    int64_t region{};
    int64_t rqid{};
    std::string steam_ticket{};
    int64_t steam_ticket_size{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdAuthSteamticketRequest, country, lang, msgid, region, rqid,
                                                steam_ticket, steam_ticket_size);
struct CmdAuthSteamticketResponse {
    std::string account_id{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::string currency{};
    std::optional<uint64_t> flowid{};
    std::string loginid_password{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<std::string> smart_device_id{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdAuthSteamticketResponse, account_id, crypto_type, currency, flowid,
                                                loginid_password, msgid, result, rqid, smart_device_id, xuid);
struct CmdCalcCostFobDeployReplaceRequestTeamInfo {
    int64_t current_4wd_count{};
    int64_t current_armored_count{};
    std::vector<int64_t> current_staff_counts{};
    int64_t current_tank_count{};
    int64_t current_truck_count{};
    int64_t current_walkergear_count{};
    int64_t need_4wd_count{};
    int64_t need_armored_count{};
    std::vector<int64_t> need_staff_counts{};
    int64_t need_tank_count{};
    int64_t need_truck_count{};
    int64_t need_walkergear_count{};
    std::vector<int64_t> staff_ranks{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCalcCostFobDeployReplaceRequestTeamInfo, current_4wd_count,
                                                current_armored_count, current_staff_counts, current_tank_count,
                                                current_truck_count, current_walkergear_count, need_4wd_count,
                                                need_armored_count, need_staff_counts, need_tank_count,
                                                need_truck_count, need_walkergear_count, staff_ranks);

struct CmdCalcCostFobDeployReplaceRequest {
    MsgId msgid = MsgId::CMD_CALC_COST_FOB_DEPLOY_REPLACE;
    int64_t rqid{};
    CmdCalcCostFobDeployReplaceRequestTeamInfo team_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCalcCostFobDeployReplaceRequest, msgid, rqid, team_info);
struct CmdCalcCostFobDeployReplaceResponse {
    int64_t cost{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCalcCostFobDeployReplaceResponse, cost, crypto_type, flowid, msgid,
                                                result, rqid, xuid);
struct CmdCheckDefenceMotherbaseRequest {
    MsgId msgid = MsgId::CMD_CHECK_DEFENCE_MOTHERBASE;
    int64_t owner_player_id{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCheckDefenceMotherbaseRequest, msgid, owner_player_id, rqid);
struct CmdCheckDefenceMotherbaseResponse {
    int64_t check_result{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCheckDefenceMotherbaseResponse, check_result, crypto_type, flowid,
                                                msgid, result, rqid, xuid);
struct CmdCheckServerItemCorrectRequest {
    std::vector<int64_t> item_list{};
    int64_t item_list_num{};
    MsgId msgid = MsgId::CMD_CHECK_SERVER_ITEM_CORRECT;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCheckServerItemCorrectRequest, item_list, item_list_num, msgid,
                                                rqid);
struct CmdCheckServerItemCorrectResponse {
    int64_t check_result{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCheckServerItemCorrectResponse, check_result, crypto_type, flowid,
                                                msgid, result, rqid, xuid);
struct CmdCheckShortPfleagueEnterableRequest {
    MsgId msgid = MsgId::CMD_CHECK_SHORT_PFLEAGUE_ENTERABLE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCheckShortPfleagueEnterableRequest, msgid, rqid);
struct CmdCheckShortPfleagueEnterableResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t pfleague_date{};
    Result result = Result::UNKNOWN;
    int64_t result_already_read{};
    int64_t rqid{};
    std::string status{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdCheckShortPfleagueEnterableResponse, crypto_type, flowid, msgid,
                                                pfleague_date, result, result_already_read, rqid, status, xuid);
struct CmdDeleteFollowRequest {
    MsgId msgid = MsgId::CMD_DELETE_FOLLOW;
    uint64_t player_id{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeleteFollowRequest, msgid, player_id, rqid);
struct CmdDeleteFollowResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeleteFollowResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdDeployFobAssistRequestDeployExecInfoTeamInfo {
    int64_t current_4wd_count{};
    int64_t current_armored_count{};
    std::vector<int64_t> current_staff_counts{};
    int64_t current_tank_count{};
    int64_t current_truck_count{};
    int64_t current_walkergear_count{};
    int64_t need_4wd_count{};
    int64_t need_armored_count{};
    std::vector<int64_t> need_staff_counts{};
    int64_t need_tank_count{};
    int64_t need_truck_count{};
    int64_t need_walkergear_count{};
    std::vector<int64_t> staff_ranks{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployFobAssistRequestDeployExecInfoTeamInfo, current_4wd_count,
                                                current_armored_count, current_staff_counts, current_tank_count,
                                                current_truck_count, current_walkergear_count, need_4wd_count,
                                                need_armored_count, need_staff_counts, need_tank_count,
                                                need_truck_count, need_walkergear_count, staff_ranks);

struct CmdDeployFobAssistRequestDeployExecInfo {
    int64_t cluster_index{};
    std::vector<int64_t> damage_values{};
    int64_t mother_base_id{};
    CmdDeployFobAssistRequestDeployExecInfoTeamInfo team_info{};
    int64_t win_rate{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployFobAssistRequestDeployExecInfo, cluster_index, damage_values,
                                                mother_base_id, team_info, win_rate);

struct CmdDeployFobAssistRequest {
    CmdDeployFobAssistRequestDeployExecInfo deploy_exec_info{};
    int64_t mb_coin_pay{};
    MsgId msgid = MsgId::CMD_DEPLOY_FOB_ASSIST;
    int64_t rqid{};
    int64_t use_mb_coin{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployFobAssistRequest, deploy_exec_info, mb_coin_pay, msgid, rqid,
                                                use_mb_coin);
struct CmdDeployFobAssistResponseFobDeployDamageParam {
    int64_t cluster_index{};
    std::vector<int64_t> damage_values{};
    int64_t expiration_date{};
    int64_t motherbase_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployFobAssistResponseFobDeployDamageParam, cluster_index,
                                                damage_values, expiration_date, motherbase_id);

struct CmdDeployFobAssistResponseRewardsItem {
    int64_t bottom_type{};
    int64_t mecha_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployFobAssistResponseRewardsItem, bottom_type, mecha_type, rate,
                                                section, type, value);

struct CmdDeployFobAssistResponse {
    int64_t armored_east{};
    int64_t armored_east_rocket{};
    int64_t armored_west{};
    int64_t armored_west_wheeled{};
    int64_t car_east{};
    int64_t car_west{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdDeployFobAssistResponseFobDeployDamageParam fob_deploy_damage_param{};
    int64_t is_win{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    std::vector<CmdDeployFobAssistResponseRewardsItem> rewards{};
    int64_t rqid{};
    int64_t tank_east{};
    int64_t tank_west{};
    int64_t truck_east{};
    int64_t truck_west{};
    int64_t walker_gear_cfa{};
    int64_t walker_gear_cfa_suppot{};
    int64_t walker_gear_proto{};
    int64_t walker_gear_soviet{};
    int64_t walker_gear_soviet_support{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployFobAssistResponse, armored_east, armored_east_rocket,
                                                armored_west, armored_west_wheeled, car_east, car_west, crypto_type,
                                                flowid, fob_deploy_damage_param, is_win, msgid, result, rewards, rqid,
                                                tank_east, tank_west, truck_east, truck_west, walker_gear_cfa,
                                                walker_gear_cfa_suppot, walker_gear_proto, walker_gear_soviet,
                                                walker_gear_soviet_support, xuid);
struct CmdDeployMissionRequestTeam {
    int64_t armored{};
    int64_t battle_gear{};
    int64_t car{};
    int64_t combat_count{};
    int64_t combat_rank_bottom{};
    int64_t combat_rank_top{};
    int64_t dead_rate{};
    int64_t is_valid{};
    int64_t mission_id{};
    int64_t seed{};
    int64_t staff_power{};
    int64_t sub_count{};
    int64_t sub_rank_bottom{};
    int64_t sub_rank_top{};
    int64_t tank{};
    int64_t team_id{};
    int64_t team_power{};
    int64_t time{};
    int64_t truck{};
    int64_t walker_gear{};
    int64_t win_rate{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployMissionRequestTeam, armored, battle_gear, car, combat_count,
                                                combat_rank_bottom, combat_rank_top, dead_rate, is_valid, mission_id,
                                                seed, staff_power, sub_count, sub_rank_bottom, sub_rank_top, tank,
                                                team_id, team_power, time, truck, walker_gear, win_rate);

struct CmdDeployMissionRequest {
    MsgId msgid = MsgId::CMD_DEPLOY_MISSION;
    int64_t rqid{};
    CmdDeployMissionRequestTeam team{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployMissionRequest, msgid, rqid, team);
struct CmdDeployMissionResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDeployMissionResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdDestructNuclearRequest {
    int64_t index{};
    MsgId msgid = MsgId::CMD_DESTRUCT_NUCLEAR;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDestructNuclearRequest, index, msgid, rqid);
struct CmdDestructNuclearResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDestructNuclearResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdDestructOnlineNuclearRequest {
    int64_t count{};
    MsgId msgid = MsgId::CMD_DESTRUCT_ONLINE_NUCLEAR;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDestructOnlineNuclearRequest, count, msgid, rqid);
struct CmdDestructOnlineNuclearResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDestructOnlineNuclearResponse, crypto_type, flowid, msgid, result,
                                                rqid, xuid);
struct CmdDevelopServerItemRequestServerItemPlatformInfo {
    int64_t platform_base_rank{};
    std::vector<int64_t> special_soldier_type_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDevelopServerItemRequestServerItemPlatformInfo, platform_base_rank,
                                                special_soldier_type_list);

struct CmdDevelopServerItemRequest {
    int64_t id{};
    MsgId msgid = MsgId::CMD_DEVELOP_SERVER_ITEM;
    int64_t rqid{};
    CmdDevelopServerItemRequestServerItemPlatformInfo server_item_platform_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDevelopServerItemRequest, id, msgid, rqid,
                                                server_item_platform_info);
struct CmdDevelopServerItemResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdDevelopServerItemResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdEnterShortPfleagueRequest {
    MsgId msgid = MsgId::CMD_ENTER_SHORT_PFLEAGUE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdEnterShortPfleagueRequest, msgid, rqid);
struct CmdEnterShortPfleagueResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t pfleague_date{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::string status{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdEnterShortPfleagueResponse, crypto_type, flowid, msgid,
                                                pfleague_date, result, rqid, status, xuid);
struct CmdExchangeLeaguePoint2Request {
    int64_t common_value{};
    int64_t is_event{};
    MsgId msgid = MsgId::CMD_EXCHANGE_LEAGUE_POINT2;
    int64_t num_to_exchange{};
    int64_t rqid{};
    int64_t type{};
    int64_t unique_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdExchangeLeaguePoint2Request, common_value, is_event, msgid,
                                                num_to_exchange, rqid, type, unique_id);
struct CmdExchangeLeaguePoint2Response {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    int64_t is_event{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t point{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdExchangeLeaguePoint2Response, crypto_type, flowid, is_event, msgid,
                                                point, result, rqid, xuid);
struct CmdGdprCheckRequest {
    std::string authcode{};
    std::string hash{};
    int64_t issuer_id{};
    int64_t lang{};
    MsgId msgid = MsgId::CMD_GDPR_CHECK;
    std::string platform{};
    int64_t rqid{};
    std::string steam_ticket{};
    int64_t steam_ticket_size{};
    std::string user_name{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGdprCheckRequest, authcode, hash, issuer_id, lang, msgid, platform,
                                                rqid, steam_ticket, steam_ticket_size, user_name);
struct CmdGdprCheckResponseAddendumListItemMessageListItem {
    std::string confirm{};
    int64_t lang{};
    std::string text{};
    std::string title{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGdprCheckResponseAddendumListItemMessageListItem, confirm, lang,
                                                text, title);

struct CmdGdprCheckResponseAddendumListItem {
    int64_t index{};
    std::vector<CmdGdprCheckResponseAddendumListItemMessageListItem> message_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGdprCheckResponseAddendumListItem, index, message_list);

struct CmdGdprCheckResponse {
    std::vector<CmdGdprCheckResponseAddendumListItem> addendum_list{};
    int64_t ccpa_state_index{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    int64_t gdpr_country_index{};
    std::string geo_ip_country{};
    std::string geo_ip_state{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGdprCheckResponse, addendum_list, ccpa_state_index, crypto_type,
                                                flowid, gdpr_country_index, geo_ip_country, geo_ip_state, msgid, result,
                                                rqid, xuid);
struct CmdGetAbolitionCountRequest {
    MsgId msgid = MsgId::CMD_GET_ABOLITION_COUNT;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetAbolitionCountRequest, msgid, rqid);
struct CmdGetAbolitionCountResponseInfo {
    int64_t count{};
    int64_t date{};
    int64_t max{};
    int64_t num{};
    int64_t status{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetAbolitionCountResponseInfo, count, date, max, num, status);

struct CmdGetAbolitionCountResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdGetAbolitionCountResponseInfo info{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetAbolitionCountResponse, crypto_type, flowid, info, msgid, result,
                                                rqid, xuid);
struct CmdGetChallengeTaskRewardsRequest {
    MsgId msgid = MsgId::CMD_GET_CHALLENGE_TASK_REWARDS;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetChallengeTaskRewardsRequest, msgid, rqid);
struct CmdGetChallengeTaskRewardsResponseTaskListItemReward {
    int64_t bottom_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetChallengeTaskRewardsResponseTaskListItemReward, bottom_type, rate,
                                                section, type, value);

struct CmdGetChallengeTaskRewardsResponseTaskListItem {
    CmdGetChallengeTaskRewardsResponseTaskListItemReward reward{};
    int64_t task_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetChallengeTaskRewardsResponseTaskListItem, reward, task_id);

struct CmdGetChallengeTaskRewardsResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t task_count{};
    std::vector<CmdGetChallengeTaskRewardsResponseTaskListItem> task_list{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetChallengeTaskRewardsResponse, crypto_type, flowid, msgid, result,
                                                rqid, task_count, task_list, xuid);
struct CmdGetChallengeTaskTargetValuesRequest {
    MsgId msgid = MsgId::CMD_GET_CHALLENGE_TASK_TARGET_VALUES;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetChallengeTaskTargetValuesRequest, msgid, rqid);
struct CmdGetChallengeTaskTargetValuesResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t espionage_rating_grade{};
    std::optional<uint64_t> flowid{};
    int64_t fob_defense_success_count{};
    int64_t fob_deploy_to_supporters_emergency_count{};
    int64_t fob_sneak_count{};
    int64_t fob_sneak_success_count{};
    int64_t fob_supporting_user_count{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t pf_rating_defense_force{};
    int64_t pf_rating_defense_life{};
    int64_t pf_rating_offence_force{};
    int64_t pf_rating_offence_life{};
    int64_t pf_rating_rank{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t total_development_grade{};
    int64_t total_fob_security_level{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetChallengeTaskTargetValuesResponse, crypto_type,
                                                espionage_rating_grade, flowid, fob_defense_success_count,
                                                fob_deploy_to_supporters_emergency_count, fob_sneak_count,
                                                fob_sneak_success_count, fob_supporting_user_count, msgid,
                                                pf_rating_defense_force, pf_rating_defense_life,
                                                pf_rating_offence_force, pf_rating_offence_life, pf_rating_rank, result,
                                                rqid, total_development_grade, total_fob_security_level, xuid);
struct CmdGetCombatDeployListRequest {
    MsgId msgid = MsgId::CMD_GET_COMBAT_DEPLOY_LIST;
    int64_t num{};
    int64_t offset{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployListRequest, msgid, num, offset, rqid);
struct CmdGetCombatDeployListResponseMissionListItemPrimaryRewardItem {
    int64_t bottom_type{};
    int64_t mecha_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployListResponseMissionListItemPrimaryRewardItem,
                                                bottom_type, mecha_type, rate, section, type, value);

struct CmdGetCombatDeployListResponseMissionListItemTeam {
    int64_t armored{};
    int64_t battle_gear{};
    int64_t car{};
    int64_t combat_count{};
    int64_t combat_rank_bottom{};
    int64_t combat_rank_top{};
    int64_t dead_rate{};
    int64_t is_valid{};
    int64_t mission_id{};
    int64_t seed{};
    int64_t staff_power{};
    int64_t sub_count{};
    int64_t sub_rank_bottom{};
    int64_t sub_rank_top{};
    int64_t tank{};
    int64_t team_id{};
    int64_t team_power{};
    int64_t time{};
    int64_t truck{};
    int64_t walker_gear{};
    int64_t win_rate{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployListResponseMissionListItemTeam, armored, battle_gear,
                                                car, combat_count, combat_rank_bottom, combat_rank_top, dead_rate,
                                                is_valid, mission_id, seed, staff_power, sub_count, sub_rank_bottom,
                                                sub_rank_top, tank, team_id, team_power, time, truck, walker_gear,
                                                win_rate);

struct CmdGetCombatDeployListResponseMissionListItem {
    int64_t armored_max{};
    int64_t armored_min{};
    int64_t battle_gear{};
    int64_t car_max{};
    int64_t car_min{};
    int64_t category{};
    int64_t combat_count{};
    int64_t combat_rank{};
    int64_t dead_rate{};
    int64_t is_campaign{};
    int64_t latitude{};
    int64_t longitude{};
    int64_t max_dead_rate{};
    int64_t max_win_rate{};
    int64_t min_dead_rate{};
    int64_t min_win_rate{};
    int64_t mission_id{};
    int64_t name_key{};
    std::vector<CmdGetCombatDeployListResponseMissionListItemPrimaryRewardItem> primary_reward{};
    int64_t reward{};
    int64_t section{};
    int64_t section_count{};
    int64_t section_rank{};
    int64_t seed{};
    int64_t server_text_id{};
    int64_t tank_max{};
    int64_t tank_min{};
    CmdGetCombatDeployListResponseMissionListItemTeam team{};
    int64_t time{};
    int64_t time_random{};
    int64_t truck_max{};
    int64_t truck_min{};
    int64_t walker_gear_max{};
    int64_t walker_gear_min{};
    int64_t win_rate{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployListResponseMissionListItem, armored_max, armored_min,
                                                battle_gear, car_max, car_min, category, combat_count, combat_rank,
                                                dead_rate, is_campaign, latitude, longitude, max_dead_rate,
                                                max_win_rate, min_dead_rate, min_win_rate, mission_id, name_key,
                                                primary_reward, reward, section, section_count, section_rank, seed,
                                                server_text_id, tank_max, tank_min, team, time, time_random, truck_max,
                                                truck_min, walker_gear_max, walker_gear_min, win_rate);

struct CmdGetCombatDeployListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetCombatDeployListResponseMissionListItem> mission_list{};
    int64_t mission_num{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployListResponse, crypto_type, flowid, mission_list,
                                                mission_num, msgid, result, rqid, xuid);
struct CmdGetCombatDeployResultRequest {
    MsgId msgid = MsgId::CMD_GET_COMBAT_DEPLOY_RESULT;
    int64_t rqid{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployResultRequest, msgid, rqid, version);
struct CmdGetCombatDeployResultResponseResultListItemRewardItem {
    int64_t bottom_type{};
    int64_t mecha_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployResultResponseResultListItemRewardItem, bottom_type,
                                                mecha_type, rate, section, type, value);

struct CmdGetCombatDeployResultResponseResultListItem {
    int64_t armored_east{};
    int64_t armored_east_rocket{};
    int64_t armored_west{};
    int64_t armored_west_wheeled{};
    int64_t car_east{};
    int64_t car_west{};
    int64_t combat_rank{};
    int64_t damage_seed{};
    int64_t dead_rate{};
    int64_t id{};
    int64_t is_win{};
    int64_t name_key{};
    std::vector<CmdGetCombatDeployResultResponseResultListItemRewardItem> reward{};
    int64_t staff_count{};
    int64_t tank_east{};
    int64_t tank_west{};
    int64_t team_id{};
    int64_t truck_east{};
    int64_t truck_west{};
    int64_t walker_gear_cfa{};
    int64_t walker_gear_cfa_suppot{};
    int64_t walker_gear_proto{};
    int64_t walker_gear_soviet{};
    int64_t walker_gear_soviet_support{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployResultResponseResultListItem, armored_east,
                                                armored_east_rocket, armored_west, armored_west_wheeled, car_east,
                                                car_west, combat_rank, damage_seed, dead_rate, id, is_win, name_key,
                                                reward, staff_count, tank_east, tank_west, team_id, truck_east,
                                                truck_west, walker_gear_cfa, walker_gear_cfa_suppot, walker_gear_proto,
                                                walker_gear_soviet, walker_gear_soviet_support);

struct CmdGetCombatDeployResultResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    std::vector<CmdGetCombatDeployResultResponseResultListItem> result_list{};
    int64_t result_num{};
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetCombatDeployResultResponse, crypto_type, flowid, msgid, result,
                                                result_list, result_num, rqid, xuid);
struct CmdGetContributePlayerListRequest {
    MsgId msgid = MsgId::CMD_GET_CONTRIBUTE_PLAYER_LIST;
    int64_t num{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetContributePlayerListRequest, msgid, num, rqid);
struct CmdGetContributePlayerListResponseInfoListItemNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetContributePlayerListResponseInfoListItemNpidHandler, data, dummy,
                                                term);

struct CmdGetContributePlayerListResponseInfoListItemNpid {
    CmdGetContributePlayerListResponseInfoListItemNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetContributePlayerListResponseInfoListItemNpid, handler, opt,
                                                reserved);

struct CmdGetContributePlayerListResponseInfoListItem {
    CmdGetContributePlayerListResponseInfoListItemNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetContributePlayerListResponseInfoListItem, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdGetContributePlayerListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetContributePlayerListResponseInfoListItem> info_list{};
    int64_t info_num{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetContributePlayerListResponse, crypto_type, flowid, info_list,
                                                info_num, msgid, result, rqid, xuid);
struct CmdGetDailyRewardRequest {
    MsgId msgid = MsgId::CMD_GET_DAILY_REWARD;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetDailyRewardRequest, msgid, rqid);
struct CmdGetDailyRewardResponse {
    int64_t count{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<nlohmann::json> league_list{};
    int64_t league_num{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<nlohmann::json> personal_list{};
    int64_t personal_num{};
    Result result = Result::UNKNOWN;
    int64_t reward_type{};
    int64_t rqid{};
    int64_t section{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetDailyRewardResponse, count, crypto_type, flowid, league_list,
                                                league_num, msgid, personal_list, personal_num, result, reward_type,
                                                rqid, section, xuid);
struct CmdGetFobDamageRequest {
    MsgId msgid = MsgId::CMD_GET_FOB_DAMAGE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDamageRequest, msgid, rqid);
struct CmdGetFobDamageResponseDamageResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDamageResponseDamageResource, biotic_resource, common_metal,
                                                fuel_resource, minor_metal, precious_metal);

struct CmdGetFobDamageResponseDamage {
    int64_t gmp{};
    CmdGetFobDamageResponseDamageResource resource{};
    int64_t staff{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDamageResponseDamage, gmp, resource, staff);

struct CmdGetFobDamageResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    CmdGetFobDamageResponseDamage damage{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDamageResponse, crypto_type, damage, flowid, msgid, result,
                                                rqid, xuid);
struct CmdGetFobDeployListRequest {
    int64_t cluster_index{};
    int64_t motherbase_id{};
    MsgId msgid = MsgId::CMD_GET_FOB_DEPLOY_LIST;
    int64_t rqid{};
    int64_t security_level{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDeployListRequest, cluster_index, motherbase_id, msgid, rqid,
                                                security_level);
struct CmdGetFobDeployListResponseDeployParamAttackParamsItemGradeParamsItem {
    int64_t armored_count{};
    int64_t car_count{};
    std::vector<int64_t> damage_target{};
    std::vector<int64_t> damage_value{};
    int64_t dead_rate{};
    int64_t info_key_id{};
    int64_t is_valid{};
    int64_t name_key_id{};
    int64_t section{};
    int64_t section_count{};
    int64_t section_rank{};
    int64_t tank_count{};
    int64_t truck_count{};
    int64_t walker_gear_count{};
    int64_t win_rate{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDeployListResponseDeployParamAttackParamsItemGradeParamsItem,
                                                armored_count, car_count, damage_target, damage_value, dead_rate,
                                                info_key_id, is_valid, name_key_id, section, section_count,
                                                section_rank, tank_count, truck_count, walker_gear_count, win_rate);

struct CmdGetFobDeployListResponseDeployParamAttackParamsItem {
    int64_t attack_type{};
    std::vector<CmdGetFobDeployListResponseDeployParamAttackParamsItemGradeParamsItem> grade_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDeployListResponseDeployParamAttackParamsItem, attack_type,
                                                grade_params);

struct CmdGetFobDeployListResponseDeployParamPrimaryRewardItem {
    int64_t bottom_type{};
    int64_t mecha_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDeployListResponseDeployParamPrimaryRewardItem, bottom_type,
                                                mecha_type, rate, section, type, value);

struct CmdGetFobDeployListResponseDeployParam {
    std::vector<CmdGetFobDeployListResponseDeployParamAttackParamsItem> attack_params{};
    int64_t base_dead_rate{};
    int64_t base_win_rate{};
    int64_t free_position_camera_count{};
    int64_t free_position_mine_count{};
    int64_t max_dead_rate{};
    int64_t max_win_rate{};
    int64_t min_dead_rate{};
    int64_t min_grade{};
    int64_t min_guard_soldier_count{};
    int64_t min_security_device_count{};
    int64_t min_win_rate{};
    std::vector<CmdGetFobDeployListResponseDeployParamPrimaryRewardItem> primary_reward{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDeployListResponseDeployParam, attack_params, base_dead_rate,
                                                base_win_rate, free_position_camera_count, free_position_mine_count,
                                                max_dead_rate, max_win_rate, min_dead_rate, min_grade,
                                                min_guard_soldier_count, min_security_device_count, min_win_rate,
                                                primary_reward);

struct CmdGetFobDeployListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    CmdGetFobDeployListResponseDeployParam deploy_param{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobDeployListResponse, crypto_type, deploy_param, flowid, msgid,
                                                result, rqid, xuid);
struct CmdGetFobEventDetailRequest {
    int64_t event_index{};
    MsgId msgid = MsgId::CMD_GET_FOB_EVENT_DETAIL;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailRequest, event_index, msgid, rqid);
struct CmdGetFobEventDetailResponseEventAttackerInfoNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailResponseEventAttackerInfoNpidHandler, data, dummy,
                                                term);

struct CmdGetFobEventDetailResponseEventAttackerInfoNpid {
    CmdGetFobEventDetailResponseEventAttackerInfoNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailResponseEventAttackerInfoNpid, handler, opt,
                                                reserved);

struct CmdGetFobEventDetailResponseEventAttackerInfo {
    CmdGetFobEventDetailResponseEventAttackerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailResponseEventAttackerInfo, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdGetFobEventDetailResponseEventCaptureResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailResponseEventCaptureResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdGetFobEventDetailResponseEvent {
    CmdGetFobEventDetailResponseEventAttackerInfo attacker_info{};
    int64_t attacker_league_grade{};
    int64_t attacker_sneak_grade{};
    int64_t capture_nuclear{};
    CmdGetFobEventDetailResponseEventCaptureResource capture_resource{};
    std::vector<int64_t> capture_soldier_count{};
    int64_t cluster{};
    std::string data{};
    int64_t gmp{};
    int64_t is_win{};
    int64_t layout_code{};
    int64_t position_x{};
    int64_t position_z{};
    int64_t regist_date{};
    int64_t rotate_y{};
    int64_t size{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailResponseEvent, attacker_info, attacker_league_grade,
                                                attacker_sneak_grade, capture_nuclear, capture_resource,
                                                capture_soldier_count, cluster, data, gmp, is_win, layout_code,
                                                position_x, position_z, regist_date, rotate_y, size);

struct CmdGetFobEventDetailResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    CmdGetFobEventDetailResponseEvent event{};
    int64_t event_index{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventDetailResponse, crypto_type, event, event_index, flowid,
                                                msgid, result, rqid, xuid);
struct CmdGetFobEventListRequest {
    MsgId msgid = MsgId::CMD_GET_FOB_EVENT_LIST;
    int64_t rqid{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventListRequest, msgid, rqid, version);
struct CmdGetFobEventListResponseEventListItem {
    int64_t attacker_id{};
    int64_t cluster{};
    int64_t event_index{};
    int64_t fob_index{};
    int64_t is_win{};
    int64_t layout_code{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventListResponseEventListItem, attacker_id, cluster,
                                                event_index, fob_index, is_win, layout_code);

struct CmdGetFobEventListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::vector<CmdGetFobEventListResponseEventListItem> event_list{};
    int64_t event_num{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobEventListResponse, crypto_type, event_list, event_num, flowid,
                                                msgid, result, rqid, xuid);
struct CmdGetFobNoticeRequest {
    MsgId msgid = MsgId::CMD_GET_FOB_NOTICE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeRequest, msgid, rqid);
struct CmdGetFobNoticeResponseLeagueUpdate {
    int64_t get_point{};
    int64_t grade{};
    int64_t now_rank{};
    int64_t point{};
    int64_t prev_grade{};
    int64_t prev_rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeResponseLeagueUpdate, get_point, grade, now_rank, point,
                                                prev_grade, prev_rank, score);

struct CmdGetFobNoticeResponseRecordDefense {
    int64_t lose{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeResponseRecordDefense, lose, win);

struct CmdGetFobNoticeResponseRecordSneak {
    int64_t lose{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeResponseRecordSneak, lose, win);

struct CmdGetFobNoticeResponseRecord {
    CmdGetFobNoticeResponseRecordDefense defense{};
    int64_t insurance{};
    int64_t score{};
    int64_t shield_date{};
    CmdGetFobNoticeResponseRecordSneak sneak{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeResponseRecord, defense, insurance, score, shield_date,
                                                sneak);

struct CmdGetFobNoticeResponseSneakUpdate {
    int64_t get_point{};
    int64_t grade{};
    int64_t now_rank{};
    int64_t point{};
    int64_t prev_grade{};
    int64_t prev_rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeResponseSneakUpdate, get_point, grade, now_rank, point,
                                                prev_grade, prev_rank, score);

struct CmdGetFobNoticeResponse {
    std::string active_event_server_text{};
    std::vector<nlohmann::json> campaign_param_list{};
    std::string common_server_text{};
    std::string common_server_text_title{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t daily{};
    int64_t event_delete_date{};
    int64_t event_end_date{};
    int64_t exists_event_point_combat_deploy{};
    int64_t flag{};
    std::optional<uint64_t> flowid{};
    CmdGetFobNoticeResponseLeagueUpdate league_update{};
    int64_t mb_coin{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t pf_current_season{};
    int64_t pf_finish_num{};
    int64_t pf_finish_num_max{};
    std::string point_exchange_event_server_text{};
    CmdGetFobNoticeResponseRecord record{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t short_pf_current_season{};
    int64_t short_pf_finish_num{};
    int64_t short_pf_finish_num_max{};
    CmdGetFobNoticeResponseSneakUpdate sneak_update{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobNoticeResponse, active_event_server_text, campaign_param_list,
                                                common_server_text, common_server_text_title, crypto_type, daily,
                                                event_delete_date, event_end_date, exists_event_point_combat_deploy,
                                                flag, flowid, league_update, mb_coin, msgid, pf_current_season,
                                                pf_finish_num, pf_finish_num_max, point_exchange_event_server_text,
                                                record, result, rqid, short_pf_current_season, short_pf_finish_num,
                                                short_pf_finish_num_max, sneak_update, xuid);
struct CmdGetFobParamRequest {
    MsgId msgid = MsgId::CMD_GET_FOB_PARAM;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobParamRequest, msgid, rqid);
struct CmdGetFobParamResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<int64_t> params{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobParamResponse, crypto_type, flowid, msgid, params, result,
                                                rqid, xuid);
struct CmdGetFobRewardListRequest {
    int64_t high_rank{};
    MsgId msgid = MsgId::CMD_GET_FOB_REWARD_LIST;
    int64_t rqid{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListRequest, high_rank, msgid, rqid, version);
struct CmdGetFobRewardListResponseRewardInfoItemPlayerInfoNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListResponseRewardInfoItemPlayerInfoNpidHandler, data,
                                                dummy, term);

struct CmdGetFobRewardListResponseRewardInfoItemPlayerInfoNpid {
    CmdGetFobRewardListResponseRewardInfoItemPlayerInfoNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListResponseRewardInfoItemPlayerInfoNpid, handler, opt,
                                                reserved);

struct CmdGetFobRewardListResponseRewardInfoItemPlayerInfo {
    CmdGetFobRewardListResponseRewardInfoItemPlayerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListResponseRewardInfoItemPlayerInfo, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdGetFobRewardListResponseRewardInfoItemRewardInfoItem {
    int64_t bottom_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListResponseRewardInfoItemRewardInfoItem, bottom_type,
                                                rate, section, type, value);

struct CmdGetFobRewardListResponseRewardInfoItem {
    CmdGetFobRewardListResponseRewardInfoItemPlayerInfo player_info{};
    std::vector<CmdGetFobRewardListResponseRewardInfoItemRewardInfoItem> reward_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListResponseRewardInfoItem, player_info, reward_info);

struct CmdGetFobRewardListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t reward_count{};
    std::vector<CmdGetFobRewardListResponseRewardInfoItem> reward_info{};
    int64_t rqid{};
    int64_t version{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobRewardListResponse, crypto_type, flowid, msgid, result,
                                                reward_count, reward_info, rqid, version, xuid);
struct CmdGetFobStatusRequest {
    MsgId msgid = MsgId::CMD_GET_FOB_STATUS;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobStatusRequest, msgid, rqid);
struct CmdGetFobStatusResponseRecordDefense {
    int64_t lose{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobStatusResponseRecordDefense, lose, win);

struct CmdGetFobStatusResponseRecordSneak {
    int64_t lose{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobStatusResponseRecordSneak, lose, win);

struct CmdGetFobStatusResponseRecord {
    CmdGetFobStatusResponseRecordDefense defense{};
    int64_t insurance{};
    int64_t score{};
    int64_t shield_date{};
    CmdGetFobStatusResponseRecordSneak sneak{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobStatusResponseRecord, defense, insurance, score, shield_date,
                                                sneak);

struct CmdGetFobStatusResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    int64_t fob_index{};
    int64_t is_rescue{};
    int64_t is_reward{};
    int64_t kill_count{};
    MsgId msgid = MsgId::UNKNOWN;
    CmdGetFobStatusResponseRecord record{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t sneak_mode{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobStatusResponse, crypto_type, flowid, fob_index, is_rescue,
                                                is_reward, kill_count, msgid, record, result, rqid, sneak_mode, xuid);
struct CmdGetFobTargetDetailRequest {
    int64_t high_rank{};
    int64_t is_event{};
    int64_t is_plus{};
    int64_t is_sneak{};
    std::string mode{};
    int64_t mother_base_id{};
    MsgId msgid = MsgId::CMD_GET_FOB_TARGET_DETAIL;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailRequest, high_rank, is_event, is_plus, is_sneak,
                                                mode, mother_base_id, msgid, rqid);
struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1SecurityVoluntaryCoordCameraParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1SecurityVoluntaryCoordMineParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1Security, antitheft, camera, caution_area,
    decoy, ir_sensor, mine, soldier, uav, voluntary_coord_camera_count, voluntary_coord_camera_params,
    voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2SecurityVoluntaryCoordCameraParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2SecurityVoluntaryCoordMineParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2Security, antitheft, camera, caution_area,
    decoy, ir_sensor, mine, soldier, uav, voluntary_coord_camera_count, voluntary_coord_camera_params,
    voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3SecurityVoluntaryCoordCameraParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3SecurityVoluntaryCoordMineParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3Security, antitheft, camera, caution_area,
    decoy, ir_sensor, mine, soldier, uav, voluntary_coord_camera_count, voluntary_coord_camera_params,
    voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurityVoluntaryCoordCameraParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurityVoluntaryCoordMineParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurity {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<
        CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurity, antitheft, camera, caution_area,
    decoy, ir_sensor, mine, soldier, uav, voluntary_coord_camera_count, voluntary_coord_camera_params,
    voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItem {
    int64_t build{};
    int64_t cluster_security{};
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon1Security common1_security{};
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon2Security common2_security{};
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemCommon3Security common3_security{};
    int64_t soldier_rank{};
    CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItemUniqueSecurity unique_security{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItem,
                                                build, cluster_security, common1_security, common2_security,
                                                common3_security, soldier_rank, unique_security);

struct CmdGetFobTargetDetailResponseDetailMotherBaseParam {
    int64_t area_id{};
    std::vector<CmdGetFobTargetDetailResponseDetailMotherBaseParamClusterParamItem> cluster_param{};
    int64_t construct_param{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t platform_count{};
    int64_t price{};
    int64_t security_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetailMotherBaseParam, area_id,
                                                cluster_param, construct_param, fob_index, mother_base_id,
                                                platform_count, price, security_rank);

struct CmdGetFobTargetDetailResponseDetailPlacement {
    int64_t emplacement_gun_east{};
    int64_t emplacement_gun_west{};
    int64_t gatling_gun{};
    int64_t gatling_gun_east{};
    int64_t gatling_gun_west{};
    int64_t mortar_normal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetailPlacement, emplacement_gun_east,
                                                emplacement_gun_west, gatling_gun, gatling_gun_east, gatling_gun_west,
                                                mortar_normal);

struct CmdGetFobTargetDetailResponseDetailPrimaryRewardItemRewardInfoItem {
    int64_t bottom_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetailPrimaryRewardItemRewardInfoItem,
                                                bottom_type, rate, section, type, value);

struct CmdGetFobTargetDetailResponseDetailPrimaryRewardItem {
    std::vector<CmdGetFobTargetDetailResponseDetailPrimaryRewardItemRewardInfoItem> reward_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetailPrimaryRewardItem, reward_info);

struct CmdGetFobTargetDetailResponseDetailSectionStaffItem {
    int64_t base{};
    int64_t combat{};
    int64_t develop{};
    int64_t medical{};
    int64_t security{};
    int64_t spy{};
    int64_t suport{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetailSectionStaffItem, base, combat,
                                                develop, medical, security, spy, suport);

struct CmdGetFobTargetDetailResponseDetail {
    int64_t captured_rank_bottom{};
    int64_t captured_rank_top{};
    int64_t captured_staff{};
    CmdGetFobTargetDetailResponseDetailMotherBaseParam mother_base_param{};
    int64_t owner_player_id{};
    CmdGetFobTargetDetailResponseDetailPlacement placement{};
    int64_t platform{};
    std::vector<CmdGetFobTargetDetailResponseDetailPrimaryRewardItem> primary_reward{};
    int64_t reward_rate{};
    std::vector<CmdGetFobTargetDetailResponseDetailSectionStaffItem> section_staff{};
    int64_t security_section_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseDetail, captured_rank_bottom,
                                                captured_rank_top, captured_staff, mother_base_param, owner_player_id,
                                                placement, platform, primary_reward, reward_rate, section_staff,
                                                security_section_rank);

struct CmdGetFobTargetDetailResponseSessionNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseSessionNpidHandler, data, dummy, term);

struct CmdGetFobTargetDetailResponseSessionNpid {
    CmdGetFobTargetDetailResponseSessionNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseSessionNpid, handler, opt, reserved);

struct CmdGetFobTargetDetailResponseSession {
    std::string ip{};
    int64_t is_invalid{};
    CmdGetFobTargetDetailResponseSessionNpid npid{};
    int64_t port{};
    std::string secure_device_address{};
    std::optional<int64_t> steamid{};
    std::optional<std::string> xnaddr{};
    std::optional<std::string> xnkey{};
    std::optional<std::string> xnkid{};
    std::optional<int64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponseSession, ip, is_invalid, npid, port,
                                                secure_device_address, steamid, xnaddr, xnkey, xnkid, xuid);

struct CmdGetFobTargetDetailResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    CmdGetFobTargetDetailResponseDetail detail{};
    int64_t event_clear_bit{};
    std::optional<uint64_t> flowid{};
    int64_t is_restrict{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    CmdGetFobTargetDetailResponseSession session{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetFobTargetDetailResponse, crypto_type, detail, event_clear_bit,
                                                flowid, is_restrict, msgid, result, rqid, session, xuid);
struct CmdGetInformationlist2Request {
    int64_t is_mgo{};
    std::string lang{};
    MsgId msgid = MsgId::CMD_GET_INFORMATIONLIST2;
    std::string region{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetInformationlist2Request, is_mgo, lang, msgid, region, rqid);
struct CmdGetInformationlist2ResponseInfoListItem {
    int64_t date{};
    std::string important{};
    int64_t info_id{};
    std::string mes_body{};
    std::string mes_subject{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetInformationlist2ResponseInfoListItem, date, important, info_id,
                                                mes_body, mes_subject);

struct CmdGetInformationlist2Response {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetInformationlist2ResponseInfoListItem> info_list{};
    int64_t info_num{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetInformationlist2Response, crypto_type, flowid, info_list,
                                                info_num, msgid, result, rqid, xuid);
struct CmdGetLeagueResultRequest {
    MsgId msgid = MsgId::CMD_GET_LEAGUE_RESULT;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultRequest, msgid, rqid);
struct CmdGetLeagueResultResponseInfoMatchHistoryItem {
    int64_t attack_durability{};
    int64_t attack_item{};
    int64_t attack_level{};
    int64_t attack_nuclear{};
    int64_t attack_pid{};
    int64_t attack_point{};
    int64_t attack_staff{};
    int64_t cumulative_grade{};
    int64_t defence_durability{};
    int64_t defence_item{};
    int64_t defence_level{};
    int64_t defence_nuclear{};
    int64_t defence_pid{};
    int64_t defence_point{};
    int64_t defence_staff{};
    int64_t match_date{};
    int64_t result{};
    int64_t section{};
    int64_t security_rank{};
    int64_t weather{};
    int64_t win_point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoMatchHistoryItem, attack_durability,
                                                attack_item, attack_level, attack_nuclear, attack_pid, attack_point,
                                                attack_staff, cumulative_grade, defence_durability, defence_item,
                                                defence_level, defence_nuclear, defence_pid, defence_point,
                                                defence_staff, match_date, result, section, security_rank, weather,
                                                win_point);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemMotherBaseParamItem {
    int64_t area_id{};
    std::vector<nlohmann::json> cluster_param{};
    int64_t construct_param{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t platform_count{};
    int64_t price{};
    int64_t security_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemMotherBaseParamItem,
                                                area_id, cluster_param, construct_param, fob_index, mother_base_id,
                                                platform_count, price, security_rank);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem {
    int64_t base_color{};
    int64_t frame_color{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t rotate{};
    int64_t scale{};
    int64_t texture_tag{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem, base_color, frame_color, position_x,
    position_y, rotate, scale, texture_tag);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem {
    std::vector<CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem> parts{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem,
                                                parts);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage {
    int64_t lose{};
    int64_t score{};
    int64_t section{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage,
                                                lose, score, section, win);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank {
    int64_t grade{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank, grade, rank, score);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank {
    int64_t grade{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank,
                                                grade, rank, score);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecord {
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem emblem{};
    int64_t enemy{};
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage espionage{};
    int64_t follow{};
    int64_t follower{};
    int64_t help{};
    int64_t hero{};
    int64_t insurance{};
    int64_t is_security_challenge{};
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank league_rank{};
    int64_t name_plate_id{};
    int64_t nuclear{};
    int64_t online{};
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank sneak_rank{};
    int64_t staff_count{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecord, emblem,
                                                enemy, espionage, follow, follower, help, hero, insurance,
                                                is_security_challenge, league_rank, name_plate_id, nuclear, online,
                                                sneak_rank, staff_count);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler, data,
                                                dummy, term);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfoNpid {
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfoNpid, handler,
                                                opt, reserved);

struct CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfo {
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfo, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdGetLeagueResultResponseInfoPlayerInfoItem {
    int64_t attack_durability{};
    int64_t attack_item{};
    int64_t attack_level{};
    int64_t attack_lose{};
    int64_t attack_nuclear{};
    int64_t attack_point{};
    int64_t attack_staff{};
    int64_t attack_win{};
    int64_t conbat_point{};
    int64_t cumulative_grade{};
    int64_t defence_durability{};
    int64_t defence_item{};
    int64_t defence_level{};
    int64_t defence_nuclear{};
    int64_t defence_point{};
    int64_t defence_staff{};
    int64_t defense_lose{};
    int64_t defense_win{};
    int64_t lose{};
    std::vector<CmdGetLeagueResultResponseInfoPlayerInfoItemMotherBaseParamItem> mother_base_param{};
    int64_t narrow_lose{};
    int64_t narrow_win{};
    int64_t planned_attack_item{};
    int64_t planned_defence_item{};
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerDetailRecord player_detail_record{};
    CmdGetLeagueResultResponseInfoPlayerInfoItemPlayerInfo player_info{};
    int64_t rank{};
    std::vector<int64_t> result_history{};
    int64_t security_rank{};
    int64_t win{};
    int64_t winning_point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfoPlayerInfoItem, attack_durability,
                                                attack_item, attack_level, attack_lose, attack_nuclear, attack_point,
                                                attack_staff, attack_win, conbat_point, cumulative_grade,
                                                defence_durability, defence_item, defence_level, defence_nuclear,
                                                defence_point, defence_staff, defense_lose, defense_win, lose,
                                                mother_base_param, narrow_lose, narrow_win, planned_attack_item,
                                                planned_defence_item, player_detail_record, player_info, rank,
                                                result_history, security_rank, win, winning_point);

struct CmdGetLeagueResultResponseInfo {
    int64_t begin{};
    int64_t current{};
    int64_t day_battle{};
    int64_t end{};
    int64_t history_count{};
    std::vector<CmdGetLeagueResultResponseInfoMatchHistoryItem> match_history{};
    int64_t next{};
    int64_t player_count{};
    std::vector<CmdGetLeagueResultResponseInfoPlayerInfoItem> player_info{};
    int64_t point{};
    int64_t section{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponseInfo, begin, current, day_battle, end,
                                                history_count, match_history, next, player_count, player_info, point,
                                                section);

struct CmdGetLeagueResultResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdGetLeagueResultResponseInfo info{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLeagueResultResponse, crypto_type, flowid, info, msgid, result,
                                                rqid, xuid);
struct CmdGetLoginParamRequestServerItemPlatformInfo {
    int64_t platform_base_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamRequestServerItemPlatformInfo, platform_base_rank);

struct CmdGetLoginParamRequest {
    MsgId msgid = MsgId::CMD_GET_LOGIN_PARAM;
    int64_t rqid{};
    CmdGetLoginParamRequestServerItemPlatformInfo server_item_platform_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamRequest, msgid, rqid, server_item_platform_info);
struct CmdGetLoginParamResponseClusterBuildCostsPerClusterItemClusterBuildCostsPerGradeItemClusterBuildCostsItem {
    int64_t gmp{};
    int64_t resource_a_count{};
    int64_t resource_a_id{};
    int64_t resource_b_count{};
    int64_t resource_b_id{};
    int64_t time_minute{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetLoginParamResponseClusterBuildCostsPerClusterItemClusterBuildCostsPerGradeItemClusterBuildCostsItem, gmp,
    resource_a_count, resource_a_id, resource_b_count, resource_b_id, time_minute);

struct CmdGetLoginParamResponseClusterBuildCostsPerClusterItemClusterBuildCostsPerGradeItem {
    std::vector<
        CmdGetLoginParamResponseClusterBuildCostsPerClusterItemClusterBuildCostsPerGradeItemClusterBuildCostsItem>
        cluster_build_costs{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetLoginParamResponseClusterBuildCostsPerClusterItemClusterBuildCostsPerGradeItem, cluster_build_costs);

struct CmdGetLoginParamResponseClusterBuildCostsPerClusterItem {
    std::vector<CmdGetLoginParamResponseClusterBuildCostsPerClusterItemClusterBuildCostsPerGradeItem>
        cluster_build_costs_per_grade{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseClusterBuildCostsPerClusterItem,
                                                cluster_build_costs_per_grade);

struct CmdGetLoginParamResponseFobEventTaskListNormalDefenseItem {
    int64_t reward{};
    int64_t task_type_id{};
    int64_t threshold{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskListNormalDefenseItem, reward,
                                                task_type_id, threshold);

struct CmdGetLoginParamResponseFobEventTaskListNormalSneakItem {
    int64_t reward{};
    int64_t task_type_id{};
    int64_t threshold{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskListNormalSneakItem, reward,
                                                task_type_id, threshold);

struct CmdGetLoginParamResponseFobEventTaskListOneEventTaskItemEventSneakItem {
    int64_t reward{};
    int64_t task_type_id{};
    int64_t threshold{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskListOneEventTaskItemEventSneakItem,
                                                reward, task_type_id, threshold);

struct CmdGetLoginParamResponseFobEventTaskListOneEventTaskItem {
    int64_t event_id{};
    std::vector<CmdGetLoginParamResponseFobEventTaskListOneEventTaskItemEventSneakItem> event_sneak{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskListOneEventTaskItem, event_id,
                                                event_sneak);

struct CmdGetLoginParamResponseFobEventTaskList {
    std::vector<CmdGetLoginParamResponseFobEventTaskListNormalDefenseItem> normal_defense{};
    std::vector<CmdGetLoginParamResponseFobEventTaskListNormalSneakItem> normal_sneak{};
    std::vector<CmdGetLoginParamResponseFobEventTaskListOneEventTaskItem> one_event_task{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskList, normal_defense, normal_sneak,
                                                one_event_task);

struct CmdGetLoginParamResponseFobEventTaskResultParamOneEventParamItem {
    int64_t event_id{};
    int64_t event_sneak_clear_point_max{};
    int64_t event_sneak_clear_point_min{};
    std::vector<int64_t> event_sneak_same_time_bonus{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskResultParamOneEventParamItem,
                                                event_id, event_sneak_clear_point_max, event_sneak_clear_point_min,
                                                event_sneak_same_time_bonus);

struct CmdGetLoginParamResponseFobEventTaskResultParam {
    std::vector<int64_t> normal_defense_same_time_bonus{};
    std::vector<int64_t> normal_sneak_same_time_bonus{};
    std::vector<CmdGetLoginParamResponseFobEventTaskResultParamOneEventParamItem> one_event_param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseFobEventTaskResultParam,
                                                normal_defense_same_time_bonus, normal_sneak_same_time_bonus,
                                                one_event_param);

struct CmdGetLoginParamResponseOnlineChallengeTaskTaskListItemReward {
    int64_t bottom_type{};
    int64_t rate{};
    int64_t section{};
    int64_t type{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseOnlineChallengeTaskTaskListItemReward,
                                                bottom_type, rate, section, type, value);

struct CmdGetLoginParamResponseOnlineChallengeTaskTaskListItem {
    int64_t mission_id{};
    CmdGetLoginParamResponseOnlineChallengeTaskTaskListItemReward reward{};
    int64_t status{};
    int64_t task_type_id{};
    int64_t threshold{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseOnlineChallengeTaskTaskListItem, mission_id,
                                                reward, status, task_type_id, threshold);

struct CmdGetLoginParamResponseOnlineChallengeTask {
    int64_t end_date{};
    std::vector<CmdGetLoginParamResponseOnlineChallengeTaskTaskListItem> task_list{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseOnlineChallengeTask, end_date, task_list,
                                                version);

struct CmdGetLoginParamResponseServerProductParamsItem {
    int64_t dev_coin{};
    int64_t dev_gmp{};
    int64_t dev_item_1{};
    int64_t dev_item_2{};
    int64_t dev_platlv01{};
    int64_t dev_platlv02{};
    int64_t dev_platlv03{};
    int64_t dev_platlv04{};
    int64_t dev_platlv05{};
    int64_t dev_platlv06{};
    int64_t dev_platlv07{};
    int64_t dev_rescount01_value{};
    int64_t dev_rescount02_value{};
    int64_t dev_resource01_id{};
    int64_t dev_resource02_id{};
    int64_t dev_skil{};
    int64_t dev_special{};
    int64_t dev_time{};
    int64_t id{};
    int64_t open{};
    int64_t type{};
    int64_t use_gmp{};
    int64_t use_rescount01_value{};
    int64_t use_rescount02_value{};
    int64_t use_resource01_id{};
    int64_t use_resource02_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseServerProductParamsItem, dev_coin, dev_gmp,
                                                dev_item_1, dev_item_2, dev_platlv01, dev_platlv02, dev_platlv03,
                                                dev_platlv04, dev_platlv05, dev_platlv06, dev_platlv07,
                                                dev_rescount01_value, dev_rescount02_value, dev_resource01_id,
                                                dev_resource02_id, dev_skil, dev_special, dev_time, id, open, type,
                                                use_gmp, use_rescount01_value, use_rescount02_value, use_resource01_id,
                                                use_resource02_id);

struct CmdGetLoginParamResponseServerTextsItem {
    std::string identifier{};
    std::string language{};
    std::string text{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseServerTextsItem, identifier, language, text);

struct CmdGetLoginParamResponseStaffRankBonusRatesItem {
    std::vector<int64_t> rates{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponseStaffRankBonusRatesItem, rates);

struct CmdGetLoginParamResponse {
    std::vector<CmdGetLoginParamResponseClusterBuildCostsPerClusterItem> cluster_build_costs_per_cluster{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t event_point{};
    std::optional<uint64_t> flowid{};
    CmdGetLoginParamResponseFobEventTaskList fob_event_task_list{};
    CmdGetLoginParamResponseFobEventTaskResultParam fob_event_task_result_param{};
    int64_t hero_threshold_point{};
    int64_t is_able_to_buy_fob4{};
    int64_t is_stuck_rescue{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t not_hero_threshold_point{};
    CmdGetLoginParamResponseOnlineChallengeTask online_challenge_task{};
    std::vector<int64_t> ranking_espi_event_ids{};
    std::vector<int64_t> ranking_pf_event_ids{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::vector<CmdGetLoginParamResponseServerProductParamsItem> server_product_params{};
    std::vector<CmdGetLoginParamResponseServerTextsItem> server_texts{};
    std::vector<CmdGetLoginParamResponseStaffRankBonusRatesItem> staff_rank_bonus_rates{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetLoginParamResponse, cluster_build_costs_per_cluster, crypto_type,
                                                event_point, flowid, fob_event_task_list, fob_event_task_result_param,
                                                hero_threshold_point, is_able_to_buy_fob4, is_stuck_rescue, msgid,
                                                not_hero_threshold_point, online_challenge_task, ranking_espi_event_ids,
                                                ranking_pf_event_ids, result, rqid, server_product_params, server_texts,
                                                staff_rank_bonus_rates, xuid);
struct CmdGetMbcoinRemainderRequest {
    MsgId msgid = MsgId::CMD_GET_MBCOIN_REMAINDER;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetMbcoinRemainderRequest, msgid, rqid);
struct CmdGetMbcoinRemainderResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t remainder{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetMbcoinRemainderResponse, crypto_type, flowid, msgid, remainder,
                                                result, rqid, xuid);
struct CmdGetOnlinePrisonListRequest {
    int64_t is_persuade{};
    MsgId msgid = MsgId::CMD_GET_ONLINE_PRISON_LIST;
    int64_t num{};
    int64_t offset{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOnlinePrisonListRequest, is_persuade, msgid, num, offset, rqid);
struct CmdGetOnlinePrisonListResponsePrisonSoldierParamItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOnlinePrisonListResponsePrisonSoldierParamItem, param);

struct CmdGetOnlinePrisonListResponseRescueListItem {
    int64_t player_id{};
    int64_t value{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOnlinePrisonListResponseRescueListItem, player_id, value);

struct CmdGetOnlinePrisonListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<CmdGetOnlinePrisonListResponsePrisonSoldierParamItem> prison_soldier_param{};
    std::vector<CmdGetOnlinePrisonListResponseRescueListItem> rescue_list{};
    int64_t rescue_num{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t soldier_num{};
    int64_t total_num{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOnlinePrisonListResponse, crypto_type, flowid, msgid,
                                                prison_soldier_param, rescue_list, rescue_num, result, rqid,
                                                soldier_num, total_num, xuid);
struct CmdGetOwnFobListRequest {
    MsgId msgid = MsgId::CMD_GET_OWN_FOB_LIST;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOwnFobListRequest, msgid, rqid);
struct CmdGetOwnFobListResponseFobItem {
    int64_t area_id{};
    std::vector<nlohmann::json> cluster_param{};
    int64_t construct_param{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t platform_count{};
    int64_t price{};
    int64_t security_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOwnFobListResponseFobItem, area_id, cluster_param,
                                                construct_param, fob_index, mother_base_id, platform_count, price,
                                                security_rank);

struct CmdGetOwnFobListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t enable_security_challenge{};
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetOwnFobListResponseFobItem> fob{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetOwnFobListResponse, crypto_type, enable_security_challenge,
                                                flowid, fob, msgid, result, rqid, xuid);
struct CmdGetPfDetailParamsRequest {
    MsgId msgid = MsgId::CMD_GET_PF_DETAIL_PARAMS;
    int64_t rival_player_id{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfDetailParamsRequest, msgid, rival_player_id, rqid);
struct CmdGetPfDetailParamsResponseParamsSidesItemCategoriesItem {
    std::vector<int64_t> elements{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfDetailParamsResponseParamsSidesItemCategoriesItem, elements);

struct CmdGetPfDetailParamsResponseParamsSidesItem {
    std::vector<CmdGetPfDetailParamsResponseParamsSidesItemCategoriesItem> categories{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfDetailParamsResponseParamsSidesItem, categories);

struct CmdGetPfDetailParamsResponseParams {
    std::vector<CmdGetPfDetailParamsResponseParamsSidesItem> sides{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfDetailParamsResponseParams, sides);

struct CmdGetPfDetailParamsResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    CmdGetPfDetailParamsResponseParams params{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfDetailParamsResponse, crypto_type, flowid, msgid, params,
                                                result, rqid, xuid);
struct CmdGetPfPointExchangeParamsRequest {
    int64_t is_event{};
    MsgId msgid = MsgId::CMD_GET_PF_POINT_EXCHANGE_PARAMS;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfPointExchangeParamsRequest, is_event, msgid, rqid);
struct CmdGetPfPointExchangeParamsResponseParamListItem {
    int64_t common_value{};
    int64_t count{};
    int64_t exchange_limit{};
    int64_t info_lang_id{};
    int64_t limited_count{};
    int64_t name_lang_id{};
    int64_t point{};
    int64_t type{};
    int64_t unique_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfPointExchangeParamsResponseParamListItem, common_value, count,
                                                exchange_limit, info_lang_id, limited_count, name_lang_id, point, type,
                                                unique_id);

struct CmdGetPfPointExchangeParamsResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<CmdGetPfPointExchangeParamsResponseParamListItem> param_list{};
    int64_t param_num{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPfPointExchangeParamsResponse, crypto_type, flowid, msgid,
                                                param_list, param_num, result, rqid, xuid);
struct CmdGetPlayerlistRequest {
    MsgId msgid = MsgId::CMD_GET_PLAYERLIST;
    std::vector<int64_t> player_id_list{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerlistRequest, msgid, rqid);
struct CmdGetPlayerlistResponsePlayerListItem {
    int64_t espionage_lose{};
    int64_t espionage_win{};
    int64_t fob_grade{};
    int64_t fob_point{};
    int64_t fob_rank{};
    int64_t index{};
    int64_t is_insurance{};
    int64_t league_grade{};
    int64_t league_rank{};
    std::string name{};
    int64_t playtime{};
    int64_t point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerlistResponsePlayerListItem, espionage_lose, espionage_win,
                                                fob_grade, fob_point, fob_rank, index, is_insurance, league_grade,
                                                league_rank, name, playtime, point);

struct CmdGetPlayerlistResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<CmdGetPlayerlistResponsePlayerListItem> player_list{};
    int64_t player_num{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerlistResponse, crypto_type, flowid, msgid, player_list,
                                                player_num, result, rqid, xuid);
struct CmdGetPlayerPlatformListRequest {
    MsgId msgid = MsgId::CMD_GET_PLAYER_PLATFORM_LIST;
    std::vector<int64_t> player_id_list{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerPlatformListRequest, msgid, player_id_list, rqid);
struct CmdGetPlayerPlatformListResponseInfoListItemNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerPlatformListResponseInfoListItemNpidHandler, data, dummy,
                                                term);

struct CmdGetPlayerPlatformListResponseInfoListItemNpid {
    CmdGetPlayerPlatformListResponseInfoListItemNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerPlatformListResponseInfoListItemNpid, handler, opt,
                                                reserved);

struct CmdGetPlayerPlatformListResponseInfoListItem {
    CmdGetPlayerPlatformListResponseInfoListItemNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerPlatformListResponseInfoListItem, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdGetPlayerPlatformListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetPlayerPlatformListResponseInfoListItem> info_list{};
    int64_t info_num{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPlayerPlatformListResponse, crypto_type, flowid, info_list,
                                                info_num, msgid, result, rqid, xuid);
struct CmdGetPreviousShortPfleagueResultRequest {
    MsgId msgid = MsgId::CMD_GET_PREVIOUS_SHORT_PFLEAGUE_RESULT;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPreviousShortPfleagueResultRequest, msgid, rqid);
struct CmdGetPreviousShortPfleagueResultResponseInfoMatchHistoryItem {
    int64_t attack_durability{};
    int64_t attack_item{};
    int64_t attack_level{};
    int64_t attack_nuclear{};
    int64_t attack_pid{};
    int64_t attack_point{};
    int64_t attack_staff{};
    int64_t cumulative_grade{};
    int64_t defence_durability{};
    int64_t defence_item{};
    int64_t defence_level{};
    int64_t defence_nuclear{};
    int64_t defence_pid{};
    int64_t defence_point{};
    int64_t defence_staff{};
    int64_t match_date{};
    int64_t result{};
    int64_t section{};
    int64_t security_rank{};
    int64_t weather{};
    int64_t win_point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPreviousShortPfleagueResultResponseInfoMatchHistoryItem,
                                                attack_durability, attack_item, attack_level, attack_nuclear,
                                                attack_pid, attack_point, attack_staff, cumulative_grade,
                                                defence_durability, defence_item, defence_level, defence_nuclear,
                                                defence_pid, defence_point, defence_staff, match_date, result, section,
                                                security_rank, weather, win_point);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemMotherBaseParamItem {
    int64_t area_id{};
    std::vector<nlohmann::json> cluster_param{};
    int64_t construct_param{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t platform_count{};
    int64_t price{};
    int64_t security_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemMotherBaseParamItem, area_id, cluster_param,
    construct_param, fob_index, mother_base_id, platform_count, price, security_rank);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem {
    int64_t base_color{};
    int64_t frame_color{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t rotate{};
    int64_t scale{};
    int64_t texture_tag{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem, base_color,
    frame_color, position_x, position_y, rotate, scale, texture_tag);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem {
    std::vector<CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem> parts{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem, parts);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage {
    int64_t lose{};
    int64_t score{};
    int64_t section{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage, lose, score, section, win);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank {
    int64_t grade{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank, grade, rank, score);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank {
    int64_t grade{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank, grade, rank, score);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecord {
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem emblem{};
    int64_t enemy{};
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage espionage{};
    int64_t follow{};
    int64_t follower{};
    int64_t help{};
    int64_t hero{};
    int64_t insurance{};
    int64_t is_security_challenge{};
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank league_rank{};
    int64_t name_plate_id{};
    int64_t nuclear{};
    int64_t online{};
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank sneak_rank{};
    int64_t staff_count{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecord, emblem, enemy, espionage, follow,
    follower, help, hero, insurance, is_security_challenge, league_rank, name_plate_id, nuclear, online, sneak_rank,
    staff_count);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler, data, dummy, term);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpid {
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpid, handler, opt, reserved);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfo {
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfo,
                                                npid, player_id, player_name, ugc, xuid);

struct CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItem {
    int64_t attack_durability{};
    int64_t attack_item{};
    int64_t attack_level{};
    int64_t attack_lose{};
    int64_t attack_nuclear{};
    int64_t attack_point{};
    int64_t attack_staff{};
    int64_t attack_win{};
    int64_t conbat_point{};
    int64_t cumulative_grade{};
    int64_t defence_durability{};
    int64_t defence_item{};
    int64_t defence_level{};
    int64_t defence_nuclear{};
    int64_t defence_point{};
    int64_t defence_staff{};
    int64_t defense_lose{};
    int64_t defense_win{};
    int64_t lose{};
    std::vector<CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemMotherBaseParamItem> mother_base_param{};
    int64_t narrow_lose{};
    int64_t narrow_win{};
    int64_t planned_attack_item{};
    int64_t planned_defence_item{};
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecord player_detail_record{};
    CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfo player_info{};
    int64_t rank{};
    std::vector<int64_t> result_history{};
    int64_t security_rank{};
    int64_t win{};
    int64_t winning_point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItem,
                                                attack_durability, attack_item, attack_level, attack_lose,
                                                attack_nuclear, attack_point, attack_staff, attack_win, conbat_point,
                                                cumulative_grade, defence_durability, defence_item, defence_level,
                                                defence_nuclear, defence_point, defence_staff, defense_lose,
                                                defense_win, lose, mother_base_param, narrow_lose, narrow_win,
                                                planned_attack_item, planned_defence_item, player_detail_record,
                                                player_info, rank, result_history, security_rank, win, winning_point);

struct CmdGetPreviousShortPfleagueResultResponseInfo {
    int64_t begin{};
    int64_t current{};
    int64_t end{};
    int64_t history_count{};
    std::vector<CmdGetPreviousShortPfleagueResultResponseInfoMatchHistoryItem> match_history{};
    int64_t player_count{};
    std::vector<CmdGetPreviousShortPfleagueResultResponseInfoPlayerInfoItem> player_info{};
    int64_t season{};
    int64_t section{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPreviousShortPfleagueResultResponseInfo, begin, current, end,
                                                history_count, match_history, player_count, player_info, season,
                                                section);

struct CmdGetPreviousShortPfleagueResultResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdGetPreviousShortPfleagueResultResponseInfo info{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPreviousShortPfleagueResultResponse, crypto_type, flowid, info,
                                                msgid, result, rqid, xuid);
struct CmdGetPurchaseHistoryRequest {
    int64_t index{};
    MsgId msgid = MsgId::CMD_GET_PURCHASE_HISTORY;
    int64_t num{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPurchaseHistoryRequest, index, msgid, num, rqid);
struct CmdGetPurchaseHistoryResponseListItem {
    int64_t coin_quantity{};
    int64_t date{};
    int64_t event_type{};
    int64_t expire_date{};
    int64_t item_quantity{};
    int64_t item_type{};
    int64_t param1{};
    int64_t remaining_coin{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPurchaseHistoryResponseListItem, coin_quantity, date, event_type,
                                                expire_date, item_quantity, item_type, param1, remaining_coin);

struct CmdGetPurchaseHistoryResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetPurchaseHistoryResponseListItem> list{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPurchaseHistoryResponse, crypto_type, flowid, list, msgid, result,
                                                rqid, xuid);
struct CmdGetPurchaseHistoryNumRequest {
    MsgId msgid = MsgId::CMD_GET_PURCHASE_HISTORY_NUM;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPurchaseHistoryNumRequest, msgid, rqid);
struct CmdGetPurchaseHistoryNumResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t record_num{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetPurchaseHistoryNumResponse, crypto_type, flowid, msgid,
                                                record_num, result, rqid, xuid);
struct CmdGetRankingRequest {
    int64_t event_id{};
    std::string get_type{};
    int64_t index{};
    int64_t is_new{};
    MsgId msgid = MsgId::CMD_GET_RANKING;
    int64_t num{};
    int64_t rqid{};
    std::string type{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetRankingRequest, event_id, get_type, index, is_new, msgid, num,
                                                rqid, type);
struct CmdGetRankingResponseRankingListItemPlayerInfoNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetRankingResponseRankingListItemPlayerInfoNpidHandler, data, dummy,
                                                term);

struct CmdGetRankingResponseRankingListItemPlayerInfoNpid {
    CmdGetRankingResponseRankingListItemPlayerInfoNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetRankingResponseRankingListItemPlayerInfoNpid, handler, opt,
                                                reserved);

struct CmdGetRankingResponseRankingListItemPlayerInfo {
    CmdGetRankingResponseRankingListItemPlayerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetRankingResponseRankingListItemPlayerInfo, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdGetRankingResponseRankingListItem {
    int64_t disp_rank{};
    int64_t fob_grade{};
    int64_t is_grade_top{};
    int64_t league_grade{};
    CmdGetRankingResponseRankingListItemPlayerInfo player_info{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetRankingResponseRankingListItem, disp_rank, fob_grade,
                                                is_grade_top, league_grade, player_info, rank, score);

struct CmdGetRankingResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<CmdGetRankingResponseRankingListItem> ranking_list{};
    int64_t ranking_num{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t update_date{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetRankingResponse, crypto_type, flowid, msgid, ranking_list,
                                                ranking_num, result, rqid, update_date, xuid);
struct CmdGetResourceParamRequest {
    MsgId msgid = MsgId::CMD_GET_RESOURCE_PARAM;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetResourceParamRequest, msgid, rqid);
struct CmdGetResourceParamResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    std::vector<int64_t> nuclear_develop_costs{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetResourceParamResponse, crypto_type, flowid, msgid,
                                                nuclear_develop_costs, result, rqid, xuid);
struct CmdGetSecurityInfoRequest {
    MsgId msgid = MsgId::CMD_GET_SECURITY_INFO;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecurityInfoRequest, msgid, rqid);
struct CmdGetSecurityInfoResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t end_date{};
    std::optional<uint64_t> flowid{};
    int64_t in_contract{};
    int64_t in_interval{};
    int64_t interval_end_date{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecurityInfoResponse, crypto_type, end_date, flowid, in_contract,
                                                in_interval, interval_end_date, msgid, result, rqid, xuid);
struct CmdGetSecurityProductListRequest {
    MsgId msgid = MsgId::CMD_GET_SECURITY_PRODUCT_LIST;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecurityProductListRequest, msgid, rqid);
struct CmdGetSecurityProductListResponseListItem {
    int64_t interval_hour{};
    int64_t is_free{};
    int64_t period_hour{};
    int64_t price{};
    int64_t product_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecurityProductListResponseListItem, interval_hour, is_free,
                                                period_hour, price, product_id);

struct CmdGetSecurityProductListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetSecurityProductListResponseListItem> list{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecurityProductListResponse, crypto_type, flowid, list, msgid,
                                                result, rqid, xuid);
struct CmdGetSecuritySettingParamRequest {
    MsgId msgid = MsgId::CMD_GET_SECURITY_SETTING_PARAM;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecuritySettingParamRequest, msgid, rqid);
struct CmdGetSecuritySettingParamResponseSecuritySettingsItemTypesItem {
    std::vector<int64_t> limit_nums{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecuritySettingParamResponseSecuritySettingsItemTypesItem,
                                                limit_nums);

struct CmdGetSecuritySettingParamResponseSecuritySettingsItem {
    std::vector<CmdGetSecuritySettingParamResponseSecuritySettingsItemTypesItem> types{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecuritySettingParamResponseSecuritySettingsItem, types);

struct CmdGetSecuritySettingParamResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::vector<CmdGetSecuritySettingParamResponseSecuritySettingsItem> security_settings{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSecuritySettingParamResponse, crypto_type, flowid, msgid, result,
                                                rqid, security_settings, xuid);
struct CmdGetServerItemRequestServerItemPlatformInfo {
    int64_t platform_base_rank{};
    std::vector<int64_t> special_soldier_type_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemRequestServerItemPlatformInfo, platform_base_rank,
                                                special_soldier_type_list);

struct CmdGetServerItemRequest {
    int64_t item_id{};
    MsgId msgid = MsgId::CMD_GET_SERVER_ITEM;
    int64_t rqid{};
    CmdGetServerItemRequestServerItemPlatformInfo server_item_platform_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemRequest, item_id, msgid, rqid,
                                                server_item_platform_info);
struct CmdGetServerItemResponseItem {
    int64_t create_date{};
    int64_t develop{};
    int64_t gmp{};
    int64_t id{};
    int64_t left_second{};
    int64_t max_second{};
    int64_t mb_coin{};
    int64_t open{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemResponseItem, create_date, develop, gmp, id,
                                                left_second, max_second, mb_coin, open);

struct CmdGetServerItemResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdGetServerItemResponseItem item{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemResponse, crypto_type, flowid, item, msgid, result,
                                                rqid, xuid);
struct CmdGetServerItemListRequestServerItemPlatformInfo {
    int64_t platform_base_rank{};
    std::vector<int64_t> special_soldier_type_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemListRequestServerItemPlatformInfo, platform_base_rank,
                                                special_soldier_type_list);

struct CmdGetServerItemListRequest {
    int64_t list_max_count{};
    MsgId msgid = MsgId::CMD_GET_SERVER_ITEM_LIST;
    int64_t rqid{};
    CmdGetServerItemListRequestServerItemPlatformInfo server_item_platform_info{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemListRequest, list_max_count, msgid, rqid,
                                                server_item_platform_info);
struct CmdGetServerItemListResponseItemListItem {
    int64_t create_date{};
    int64_t develop{};
    int64_t gmp{};
    int64_t id{};
    int64_t left_second{};
    int64_t max_second{};
    int64_t mb_coin{};
    int64_t open{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemListResponseItemListItem, create_date, develop, gmp, id,
                                                left_second, max_second, mb_coin, open);

struct CmdGetServerItemListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t develop_limit{};
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetServerItemListResponseItemListItem> item_list{};
    int64_t item_num{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetServerItemListResponse, crypto_type, develop_limit, flowid,
                                                item_list, item_num, msgid, result, rqid, xuid);
struct CmdGetShopItemNameListRequest {
    int64_t lang{};
    MsgId msgid = MsgId::CMD_GET_SHOP_ITEM_NAME_LIST;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShopItemNameListRequest, lang, msgid, rqid);
struct CmdGetShopItemNameListResponseItemItem {
    int64_t id{};
    std::string name{};
    int64_t price{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShopItemNameListResponseItemItem, id, name, price);

struct CmdGetShopItemNameListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetShopItemNameListResponseItemItem> item{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShopItemNameListResponse, crypto_type, flowid, item, msgid,
                                                result, rqid, xuid);
struct CmdGetShortPfleagueResultRequest {
    MsgId msgid = MsgId::CMD_GET_SHORT_PFLEAGUE_RESULT;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultRequest, msgid, rqid);
struct CmdGetShortPfleagueResultResponseInfoMatchHistoryItem {
    int64_t attack_durability{};
    int64_t attack_item{};
    int64_t attack_level{};
    int64_t attack_nuclear{};
    int64_t attack_pid{};
    int64_t attack_point{};
    int64_t attack_staff{};
    int64_t cumulative_grade{};
    int64_t defence_durability{};
    int64_t defence_item{};
    int64_t defence_level{};
    int64_t defence_nuclear{};
    int64_t defence_pid{};
    int64_t defence_point{};
    int64_t defence_staff{};
    int64_t match_date{};
    int64_t result{};
    int64_t section{};
    int64_t security_rank{};
    int64_t weather{};
    int64_t win_point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfoMatchHistoryItem,
                                                attack_durability, attack_item, attack_level, attack_nuclear,
                                                attack_pid, attack_point, attack_staff, cumulative_grade,
                                                defence_durability, defence_item, defence_level, defence_nuclear,
                                                defence_pid, defence_point, defence_staff, match_date, result, section,
                                                security_rank, weather, win_point);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemMotherBaseParamItem {
    int64_t area_id{};
    std::vector<nlohmann::json> cluster_param{};
    int64_t construct_param{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t platform_count{};
    int64_t price{};
    int64_t security_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfoPlayerInfoItemMotherBaseParamItem,
                                                area_id, cluster_param, construct_param, fob_index, mother_base_id,
                                                platform_count, price, security_rank);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem {
    int64_t base_color{};
    int64_t frame_color{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t rotate{};
    int64_t scale{};
    int64_t texture_tag{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem, base_color, frame_color,
    position_x, position_y, rotate, scale, texture_tag);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem {
    std::vector<CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblemPartsItem> parts{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem, parts);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage {
    int64_t lose{};
    int64_t score{};
    int64_t section{};
    int64_t win{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage, lose, score, section, win);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank {
    int64_t grade{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank, grade, rank, score);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank {
    int64_t grade{};
    int64_t rank{};
    int64_t score{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank, grade, rank, score);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecord {
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEmblem emblem{};
    int64_t enemy{};
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordEspionage espionage{};
    int64_t follow{};
    int64_t follower{};
    int64_t help{};
    int64_t hero{};
    int64_t insurance{};
    int64_t is_security_challenge{};
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordLeagueRank league_rank{};
    int64_t name_plate_id{};
    int64_t nuclear{};
    int64_t online{};
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecordSneakRank sneak_rank{};
    int64_t staff_count{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecord,
                                                emblem, enemy, espionage, follow, follower, help, hero, insurance,
                                                is_security_challenge, league_rank, name_plate_id, nuclear, online,
                                                sneak_rank, staff_count);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler {
    std::string data{};
    std::vector<int64_t> dummy{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler, data, dummy, term);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpid {
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpidHandler handler{};
    std::vector<int64_t> opt{};
    std::vector<int64_t> reserved{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpid,
                                                handler, opt, reserved);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfo {
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfo, npid,
                                                player_id, player_name, ugc, xuid);

struct CmdGetShortPfleagueResultResponseInfoPlayerInfoItem {
    int64_t attack_durability{};
    int64_t attack_item{};
    int64_t attack_level{};
    int64_t attack_lose{};
    int64_t attack_nuclear{};
    int64_t attack_point{};
    int64_t attack_staff{};
    int64_t attack_win{};
    int64_t conbat_point{};
    int64_t cumulative_grade{};
    int64_t defence_durability{};
    int64_t defence_item{};
    int64_t defence_level{};
    int64_t defence_nuclear{};
    int64_t defence_point{};
    int64_t defence_staff{};
    int64_t defense_lose{};
    int64_t defense_win{};
    int64_t lose{};
    std::vector<CmdGetShortPfleagueResultResponseInfoPlayerInfoItemMotherBaseParamItem> mother_base_param{};
    int64_t narrow_lose{};
    int64_t narrow_win{};
    int64_t planned_attack_item{};
    int64_t planned_defence_item{};
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerDetailRecord player_detail_record{};
    CmdGetShortPfleagueResultResponseInfoPlayerInfoItemPlayerInfo player_info{};
    int64_t rank{};
    std::vector<int64_t> result_history{};
    int64_t security_rank{};
    int64_t win{};
    int64_t winning_point{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfoPlayerInfoItem, attack_durability,
                                                attack_item, attack_level, attack_lose, attack_nuclear, attack_point,
                                                attack_staff, attack_win, conbat_point, cumulative_grade,
                                                defence_durability, defence_item, defence_level, defence_nuclear,
                                                defence_point, defence_staff, defense_lose, defense_win, lose,
                                                mother_base_param, narrow_lose, narrow_win, planned_attack_item,
                                                planned_defence_item, player_detail_record, player_info, rank,
                                                result_history, security_rank, win, winning_point);

struct CmdGetShortPfleagueResultResponseInfo {
    int64_t begin{};
    int64_t current{};
    int64_t end{};
    int64_t history_count{};
    std::vector<CmdGetShortPfleagueResultResponseInfoMatchHistoryItem> match_history{};
    int64_t player_count{};
    std::vector<CmdGetShortPfleagueResultResponseInfoPlayerInfoItem> player_info{};
    int64_t point{};
    int64_t season{};
    int64_t section{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponseInfo, begin, current, end,
                                                history_count, match_history, player_count, player_info, point, season,
                                                section);

struct CmdGetShortPfleagueResultResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdGetShortPfleagueResultResponseInfo info{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetShortPfleagueResultResponse, crypto_type, flowid, info, msgid,
                                                result, rqid, xuid);
struct CmdGetSteamShopItemListRequest {
    std::string lang{};
    MsgId msgid = MsgId::CMD_GET_STEAM_SHOP_ITEM_LIST;
    int64_t region{};
    int64_t rqid{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSteamShopItemListRequest, lang, msgid, region, rqid, version);
struct CmdGetSteamShopItemListResponseListItem {
    std::string product_name{};
    int64_t steam_item_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSteamShopItemListResponseListItem, product_name, steam_item_id);

struct CmdGetSteamShopItemListResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    std::vector<CmdGetSteamShopItemListResponseListItem> list{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSteamShopItemListResponse, crypto_type, flowid, list, msgid,
                                                result, rqid, xuid);
struct CmdGetSvrlistRequest {
    std::string lang{};
    MsgId msgid = MsgId::CMD_GET_SVRLIST;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSvrlistRequest, lang, msgid, rqid);
struct CmdGetSvrlistResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t server_num{};
    std::vector<nlohmann::json> svrlist{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetSvrlistResponse, crypto_type, flowid, msgid, result, rqid,
                                                server_num, svrlist, xuid);
struct CmdGetUrllistRequest {
    std::string lang{};
    MsgId msgid = MsgId::CMD_GET_URLLIST;
    std::string region{};
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetUrllistRequest, lang, msgid, region, rqid);
struct CmdGetUrllistResponseDualLangTexts {
    std::string agree{};
    std::string browse_original{};
    std::string disagree{};
    std::string eula_url{};
    std::string page_title{};
    std::string privacy_title{};
    std::string privacy_url{};
    std::string title{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetUrllistResponseDualLangTexts, agree, browse_original, disagree,
                                                eula_url, page_title, privacy_title, privacy_url, title);

struct CmdGetUrllistResponseUrlListItem {
    std::string type{};
    std::string url{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetUrllistResponseUrlListItem, type, url, version);

struct CmdGetUrllistResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    CmdGetUrllistResponseDualLangTexts dual_lang_texts{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::vector<CmdGetUrllistResponseUrlListItem> url_list{};
    int64_t url_num{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdGetUrllistResponse, crypto_type, dual_lang_texts, flowid, msgid,
                                                result, rqid, url_list, url_num, xuid);
struct CmdMiningResourceRequest {
    int64_t is_force_mining{};
    int64_t is_force_process{};
    MsgId msgid = MsgId::CMD_MINING_RESOURCE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceRequest, is_force_mining, is_force_process, msgid,
                                                rqid);
struct CmdMiningResourceResponseAfterMiningResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseAfterMiningResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseAfterMiningResourceProcessing {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseAfterMiningResourceProcessing, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseAfterMiningResourceUsable {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseAfterMiningResourceUsable, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseAfterProcessResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseAfterProcessResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseAfterProcessResourceProcessing {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseAfterProcessResourceProcessing,
                                                biotic_resource, common_metal, fuel_resource, minor_metal,
                                                precious_metal);

struct CmdMiningResourceResponseAfterProcessResourceUsable {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseAfterProcessResourceUsable, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseBeforeMiningResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseBeforeMiningResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseBeforeProcessResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseBeforeProcessResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseBeforeProcessResourceProcessing {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseBeforeProcessResourceProcessing,
                                                biotic_resource, common_metal, fuel_resource, minor_metal,
                                                precious_metal);

struct CmdMiningResourceResponseBeforeProcessResourceUsable {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseBeforeProcessResourceUsable, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponseLocalProcessResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponseLocalProcessResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdMiningResourceResponse {
    CmdMiningResourceResponseAfterMiningResource after_mining_resource{};
    CmdMiningResourceResponseAfterMiningResourceProcessing after_mining_resource_processing{};
    CmdMiningResourceResponseAfterMiningResourceUsable after_mining_resource_usable{};
    CmdMiningResourceResponseAfterProcessResource after_process_resource{};
    CmdMiningResourceResponseAfterProcessResourceProcessing after_process_resource_processing{};
    CmdMiningResourceResponseAfterProcessResourceUsable after_process_resource_usable{};
    CmdMiningResourceResponseBeforeMiningResource before_mining_resource{};
    CmdMiningResourceResponseBeforeProcessResource before_process_resource{};
    CmdMiningResourceResponseBeforeProcessResourceProcessing before_process_resource_processing{};
    CmdMiningResourceResponseBeforeProcessResourceUsable before_process_resource_usable{};
    int64_t break_time{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    CmdMiningResourceResponseLocalProcessResource local_process_resource{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdMiningResourceResponse, after_mining_resource,
                                                after_mining_resource_processing, after_mining_resource_usable,
                                                after_process_resource, after_process_resource_processing,
                                                after_process_resource_usable, before_mining_resource,
                                                before_process_resource, before_process_resource_processing,
                                                before_process_resource_usable, break_time, crypto_type, flowid,
                                                local_process_resource, msgid, result, rqid, xuid);
struct CmdOpenSteamShopRequest {
    std::string lang{};
    MsgId msgid = MsgId::CMD_OPEN_STEAM_SHOP;
    int64_t rqid{};
    int64_t steam_item_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdOpenSteamShopRequest, lang, msgid, rqid, steam_item_id);
struct CmdOpenSteamShopResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    uint64_t orderid{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t transid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdOpenSteamShopResponse, crypto_type, flowid, msgid, orderid, result,
                                                rqid, transid, xuid);
struct CmdOpenWormholeRequest {
    std::string flag{};
    int64_t is_open{};
    MsgId msgid = MsgId::CMD_OPEN_WORMHOLE;
    uint64_t player_id{};
    int64_t retaliate_score{};
    int64_t rqid{};
    uint64_t to_player_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdOpenWormholeRequest, flag, is_open, msgid, player_id,
                                                retaliate_score, rqid, to_player_id);
struct CmdOpenWormholeResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    int64_t is_new_open{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t player_id{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t to_player_id{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdOpenWormholeResponse, crypto_type, flowid, is_new_open, msgid,
                                                player_id, result, rqid, to_player_id, xuid);
struct CmdPurchaseOnlineDevelopmentCompletionRequest {
    int64_t develop_id{};
    MsgId msgid = MsgId::CMD_PURCHASE_ONLINE_DEVELOPMENT_COMPLETION;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdPurchaseOnlineDevelopmentCompletionRequest, develop_id, msgid, rqid);
struct CmdPurchaseOnlineDevelopmentCompletionResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t paid_coin{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdPurchaseOnlineDevelopmentCompletionResponse, crypto_type, flowid,
                                                msgid, paid_coin, result, rqid, xuid);
struct CmdReqauthHttpsRequest {
    int64_t ccpa_state_index{};
    int64_t gdpr_country_index{};
    std::string hash{};
    int64_t is_tpp{};
    MsgId msgid = MsgId::CMD_REQAUTH_HTTPS;
    std::string platform{};
    int64_t rqid{};
    int64_t ugc{};
    std::string user_name{};
    std::string ver{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdReqauthHttpsRequest, ccpa_state_index, gdpr_country_index, hash,
                                                is_tpp, msgid, platform, rqid, ugc, user_name, ver);
struct CmdReqauthHttpsResponse {
    nlohmann::json aes_key{};
    nlohmann::json cbc_iv{};
    std::optional<std::string> crypto_key{};
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    int64_t heartbeat_sec{};
    nlohmann::json hmac_key{};
    int64_t inquiry_id{};
    int64_t is_use_apr{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::string session{};
    std::optional<std::string> smart_device_id{};
    int64_t timeout_sec{};
    int64_t user_id{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdReqauthHttpsResponse, aes_key, cbc_iv, crypto_key, crypto_type,
                                                flowid, heartbeat_sec, hmac_key, inquiry_id, is_use_apr, msgid, result,
                                                rqid, session, smart_device_id, timeout_sec, user_id, xuid);
struct CmdSaleResourceRequest {
    MsgId msgid = MsgId::CMD_SALE_RESOURCE;
    int64_t num{};
    int64_t resouce_id{};
    int64_t rqid{};
    int64_t unit_price{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSaleResourceRequest, msgid, num, resouce_id, rqid, unit_price);
struct CmdSaleResourceResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t resouce_id{};
    Result result = Result::UNKNOWN;
    int64_t result_gmp{};
    int64_t result_num{};
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSaleResourceResponse, crypto_type, flowid, msgid, resouce_id, result,
                                                result_gmp, result_num, rqid, xuid);
struct CmdSendBootRequestSendRecord {
    std::vector<int64_t> config{};
    std::vector<int64_t> develop_count{};
    std::vector<int64_t> score{};
    std::vector<int64_t> score_limit{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendBootRequestSendRecord, config, develop_count, score,
                                                score_limit);

struct CmdSendBootRequest {
    int64_t is_goty{};
    int64_t is_mbcoin_dlc{};
    MsgId msgid = MsgId::CMD_SEND_BOOT;
    int64_t play_time{};
    int64_t rqid{};
    CmdSendBootRequestSendRecord send_record{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendBootRequest, is_goty, is_mbcoin_dlc, msgid, play_time, rqid,
                                                send_record);
struct CmdSendBootResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t flag{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendBootResponse, crypto_type, flag, flowid, msgid, result, rqid,
                                                xuid);
struct CmdSendDeployInjureRequestInjureListItemDeadSoldierItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendDeployInjureRequestInjureListItemDeadSoldierItem, param);

struct CmdSendDeployInjureRequestInjureListItem {
    int64_t armored_east{};
    int64_t armored_east_rocket{};
    int64_t armored_west{};
    int64_t armored_west_wheeled{};
    int64_t car_east{};
    int64_t car_west{};
    std::vector<CmdSendDeployInjureRequestInjureListItemDeadSoldierItem> dead_soldier{};
    int64_t dead_soldier_num{};
    int64_t id{};
    int64_t name_key_id{};
    int64_t tank_east{};
    int64_t tank_west{};
    int64_t truck_east{};
    int64_t truck_west{};
    int64_t walker_gear_cfa{};
    int64_t walker_gear_cfa_support{};
    int64_t walker_gear_proto{};
    int64_t walker_gear_soviet{};
    int64_t walker_gear_soviet_support{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendDeployInjureRequestInjureListItem, armored_east,
                                                armored_east_rocket, armored_west, armored_west_wheeled, car_east,
                                                car_west, dead_soldier, dead_soldier_num, id, name_key_id, tank_east,
                                                tank_west, truck_east, truck_west, walker_gear_cfa,
                                                walker_gear_cfa_support, walker_gear_proto, walker_gear_soviet,
                                                walker_gear_soviet_support);

struct CmdSendDeployInjureRequest {
    std::vector<CmdSendDeployInjureRequestInjureListItem> injure_list{};
    int64_t injure_num{};
    MsgId msgid = MsgId::CMD_SEND_DEPLOY_INJURE;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendDeployInjureRequest, injure_list, injure_num, msgid, rqid);
struct CmdSendDeployInjureResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendDeployInjureResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdSendIpandportRequest {
    std::string ex_ip{};
    int64_t ex_port{};
    std::string in_ip{};
    int64_t in_port{};
    MsgId msgid = MsgId::CMD_SEND_IPANDPORT;
    std::string nat{};
    int64_t rqid{};
    std::string secure_device_address{};
    std::string xnaddr{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendIpandportRequest, ex_ip, ex_port, in_ip, in_port, msgid, nat,
                                                rqid, secure_device_address, xnaddr);
struct CmdSendIpandportResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendIpandportResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdSendMissionResultRequestSendRecordDemoPlayItem {
    int64_t demo_id{};
    int64_t play_count{};
    int64_t skip_count{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendMissionResultRequestSendRecordDemoPlayItem, demo_id, play_count,
                                                skip_count);

struct CmdSendMissionResultRequestSendRecordMissionEventItem {
    int64_t event{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendMissionResultRequestSendRecordMissionEventItem, event,
                                                position_x, position_y, position_z);

struct CmdSendMissionResultRequestSendRecord {
    int64_t battle_gear_move{};
    std::vector<int64_t> cbox{};
    int64_t crack_climb{};
    int64_t crawl_move{};
    std::vector<CmdSendMissionResultRequestSendRecordDemoPlayItem> demo_play{};
    int64_t espionage_radio{};
    int64_t garbage_box{};
    int64_t horse_move{};
    std::vector<CmdSendMissionResultRequestSendRecordMissionEventItem> mission_event{};
    int64_t optional_Radio{};
    int64_t squat_move{};
    int64_t stand_move{};
    std::vector<int64_t> suit{};
    int64_t toilet{};
    int64_t vehicle_move{};
    int64_t walker_gear_move{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendMissionResultRequestSendRecord, battle_gear_move, cbox,
                                                crack_climb, crawl_move, demo_play, espionage_radio, garbage_box,
                                                horse_move, mission_event, optional_Radio, squat_move, stand_move, suit,
                                                toilet, vehicle_move, walker_gear_move);

struct CmdSendMissionResultRequest {
    int64_t mission_id{};
    MsgId msgid = MsgId::CMD_SEND_MISSION_RESULT;
    int64_t rqid{};
    CmdSendMissionResultRequestSendRecord send_record{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendMissionResultRequest, mission_id, msgid, rqid, send_record);
struct CmdSendMissionResultResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendMissionResultResponse, crypto_type, flowid, msgid, result, rqid,
                                                xuid);
struct CmdSendOnlineChallengeTaskStatusRequest {
    int64_t array_size{};
    MsgId msgid = MsgId::CMD_SEND_ONLINE_CHALLENGE_TASK_STATUS;
    int64_t rqid{};
    std::vector<int64_t> status_list{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendOnlineChallengeTaskStatusRequest, array_size, msgid, rqid,
                                                status_list, version);
struct CmdSendOnlineChallengeTaskStatusResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    std::vector<int64_t> result_status_list{};
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendOnlineChallengeTaskStatusResponse, crypto_type, flowid, msgid,
                                                result, result_status_list, rqid, xuid);
struct CmdSendSneakResultRequestCapturePlacement {
    int64_t emplacement_gun_east{};
    int64_t emplacement_gun_west{};
    int64_t gatling_gun{};
    int64_t gatling_gun_east{};
    int64_t gatling_gun_west{};
    int64_t mortar_normal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestCapturePlacement, emplacement_gun_east,
                                                emplacement_gun_west, gatling_gun, gatling_gun_east, gatling_gun_west,
                                                mortar_normal);

struct CmdSendSneakResultRequestCaptureResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestCaptureResource, biotic_resource, common_metal,
                                                fuel_resource, minor_metal, precious_metal);

struct CmdSendSneakResultRequestCaptureSoldierIdItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestCaptureSoldierIdItem, param);

struct CmdSendSneakResultRequestDestroyPlacement {
    int64_t emplacement_gun_east{};
    int64_t emplacement_gun_west{};
    int64_t gatling_gun{};
    int64_t gatling_gun_east{};
    int64_t gatling_gun_west{};
    int64_t mortar_normal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestDestroyPlacement, emplacement_gun_east,
                                                emplacement_gun_west, gatling_gun, gatling_gun_east, gatling_gun_west,
                                                mortar_normal);

struct CmdSendSneakResultRequestEventAttackerInfoNpidHandler {
    std::string data{};
    int64_t term{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestEventAttackerInfoNpidHandler, data, term);

struct CmdSendSneakResultRequestEventAttackerInfoNpid {
    CmdSendSneakResultRequestEventAttackerInfoNpidHandler handler{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestEventAttackerInfoNpid, handler);

struct CmdSendSneakResultRequestEventAttackerInfo {
    CmdSendSneakResultRequestEventAttackerInfoNpid npid{};
    int64_t player_id{};
    std::string player_name{};
    int64_t ugc{};
    int64_t xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestEventAttackerInfo, npid, player_id,
                                                player_name, ugc, xuid);

struct CmdSendSneakResultRequestEventCaptureResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestEventCaptureResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdSendSneakResultRequestEvent {
    CmdSendSneakResultRequestEventAttackerInfo attacker_info{};
    int64_t attacker_league_grade{};
    int64_t attacker_sneak_grade{};
    int64_t capture_nuclear{};
    CmdSendSneakResultRequestEventCaptureResource capture_resource{};
    int64_t cluster{};
    std::string data{};
    int64_t gmp{};
    int64_t is_win{};
    int64_t layout_code{};
    int64_t position_x{};
    int64_t position_z{};
    int64_t regist_date{};
    int64_t rotate_y{};
    int64_t size{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestEvent, attacker_info, attacker_league_grade,
                                                attacker_sneak_grade, capture_nuclear, capture_resource, cluster, data,
                                                gmp, is_win, layout_code, position_x, position_z, regist_date, rotate_y,
                                                size);

struct CmdSendSneakResultRequestInjureSoldierIdItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestInjureSoldierIdItem, param);

struct CmdSendSneakResultRequestKillSoldierIdItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestKillSoldierIdItem, param);

struct CmdSendSneakResultRequestRecoverResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultRequestRecoverResource, biotic_resource, common_metal,
                                                fuel_resource, minor_metal, precious_metal);

struct CmdSendSneakResultRequest {
    int64_t capture_nuclear{};
    CmdSendSneakResultRequestCapturePlacement capture_placement{};
    int64_t capture_player_soldier_num{};
    CmdSendSneakResultRequestCaptureResource capture_resource{};
    std::vector<int64_t> capture_soldier_count{};
    std::vector<CmdSendSneakResultRequestCaptureSoldierIdItem> capture_soldier_id{};
    int64_t capture_soldier_num{};
    int64_t capture_support_soldier_num{};
    int64_t cleared_plant_count{};
    int64_t count_of_neutralize_intruder{};
    int64_t count_of_neutralized_by_intruder{};
    int64_t damage_point{};
    CmdSendSneakResultRequestDestroyPlacement destroy_placement{};
    CmdSendSneakResultRequestEvent event{};
    int64_t event_point{};
    int64_t event_version{};
    int64_t high_rank{};
    std::vector<CmdSendSneakResultRequestInjureSoldierIdItem> injure_soldier_id{};
    int64_t injure_soldier_num{};
    int64_t injure_support_soldier_num{};
    int64_t is_event{};
    int64_t is_goal{};
    int64_t is_perfect_stealth{};
    int64_t is_plus{};
    int64_t is_sneak{};
    int64_t is_supporter{};
    std::vector<CmdSendSneakResultRequestKillSoldierIdItem> kill_soldier_id{};
    int64_t kill_soldier_num{};
    int64_t kill_support_soldier_num{};
    int64_t mission_task_complete_bits{};
    std::string mode{};
    int64_t mother_base_id{};
    MsgId msgid = MsgId::CMD_SEND_SNEAK_RESULT;
    int64_t open_wormhole{};
    CmdSendSneakResultRequestRecoverResource recover_resource{};
    int64_t result_type{};
    int64_t retaliate_point{};
    int64_t retaliate_wormhole{};
    int64_t rqid{};
    int64_t sneak_point{};
    std::string sneak_result{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSendSneakResultRequest, capture_nuclear, capture_placement, capture_player_soldier_num, capture_resource,
    capture_soldier_count, capture_soldier_id, capture_soldier_num, capture_support_soldier_num, cleared_plant_count,
    count_of_neutralize_intruder, count_of_neutralized_by_intruder, damage_point, destroy_placement, event, event_point,
    event_version, high_rank, injure_soldier_id, injure_soldier_num, injure_support_soldier_num, is_event, is_goal,
    is_perfect_stealth, is_plus, is_sneak, is_supporter, kill_soldier_id, kill_soldier_num, kill_support_soldier_num,
    mission_task_complete_bits, mode, mother_base_id, msgid, open_wormhole, recover_resource, result_type,
    retaliate_point, retaliate_wormhole, rqid, sneak_point, sneak_result, version);
struct CmdSendSneakResultResponseResultReward {
    int64_t african_peach{};
    int64_t biotic{};
    int64_t black_carrot{};
    int64_t common{};
    int64_t digitalis_l{};
    int64_t digitalis_p{};
    int64_t fuel{};
    int64_t gmp{};
    int64_t golden_crescent{};
    int64_t haoma{};
    int64_t is_before{};
    int64_t key_item{};
    int64_t main_type{};
    int64_t minor{};
    int64_t param_id{};
    int64_t precious{};
    int64_t rate{};
    int64_t section{};
    int64_t staff_count{};
    std::vector<int64_t> staff_rank{};
    int64_t staff_type{};
    int64_t tarragon{};
    int64_t wormwood{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultResponseResultReward, african_peach, biotic,
                                                black_carrot, common, digitalis_l, digitalis_p, fuel, gmp,
                                                golden_crescent, haoma, is_before, key_item, main_type, minor, param_id,
                                                precious, rate, section, staff_count, staff_rank, staff_type, tarragon,
                                                wormwood);

struct CmdSendSneakResultResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t event_point{};
    std::optional<uint64_t> flowid{};
    int64_t is_security_challenge{};
    int64_t is_wormhole_open{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    CmdSendSneakResultResponseResultReward result_reward{};
    int64_t rqid{};
    int64_t sneak_point{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSneakResultResponse, crypto_type, event_point, flowid,
                                                is_security_challenge, is_wormhole_open, msgid, result, result_reward,
                                                rqid, sneak_point, xuid);
struct CmdSendSuspicionPlayDataRequest {
    int64_t damage_amount{};
    int64_t dead_count{};
    int64_t invalid_ammocount_count{};
    int64_t invalid_ammomax_count{};
    int64_t invalid_supcount_count{};
    int64_t motion_speed_over_count{};
    int64_t move_distance_over_count{};
    MsgId msgid = MsgId::CMD_SEND_SUSPICION_PLAY_DATA;
    int64_t reload_count{};
    int64_t rqid{};
    int64_t shoot_count{};
    int64_t stamina_damage_amount{};
    int64_t stun_count{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSuspicionPlayDataRequest, damage_amount, dead_count,
                                                invalid_ammocount_count, invalid_ammomax_count, invalid_supcount_count,
                                                motion_speed_over_count, move_distance_over_count, msgid, reload_count,
                                                rqid, shoot_count, stamina_damage_amount, stun_count);
struct CmdSendSuspicionPlayDataResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSendSuspicionPlayDataResponse, crypto_type, flowid, msgid, result,
                                                rqid, xuid);
struct CmdSetCurrentplayerRequest {
    int64_t index{};
    int64_t is_reset{};
    MsgId msgid = MsgId::CMD_SET_CURRENTPLAYER;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSetCurrentplayerRequest, index, is_reset, msgid, rqid);
struct CmdSetCurrentplayerResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t flag{};
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t player_id{};
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSetCurrentplayerResponse, crypto_type, flag, flowid, msgid,
                                                player_id, result, rqid, xuid);
struct CmdSetSecurityChallengeRequest {
    MsgId msgid = MsgId::CMD_SET_SECURITY_CHALLENGE;
    int64_t rqid{};
    std::string status{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSetSecurityChallengeRequest, msgid, rqid, status);
struct CmdSetSecurityChallengeResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSetSecurityChallengeResponse, crypto_type, flowid, msgid, result,
                                                rqid, xuid);
struct CmdSneakMotherBaseRequest {
    int64_t fob_index{};
    int64_t is_event{};
    int64_t is_plus{};
    int64_t is_security_challenge{};
    int64_t is_sneak{};
    std::string mode{};
    int64_t mother_base_id{};
    MsgId msgid = MsgId::CMD_SNEAK_MOTHER_BASE;
    int64_t platform{};
    int64_t player_id{};
    int64_t rqid{};
    int64_t wormhole_player_id{};
    std::string xnkey{};
    std::string xnkid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseRequest, fob_index, is_event, is_plus,
                                                is_security_challenge, is_sneak, mode, mother_base_id, msgid, platform,
                                                player_id, rqid, wormhole_player_id, xnkey, xnkid);
struct CmdSneakMotherBaseResponseFobDeployDamageParam {
    int64_t cluster_index{};
    std::vector<int64_t> damage_values{};
    int64_t expiration_date{};
    int64_t motherbase_id{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseFobDeployDamageParam, cluster_index,
                                                damage_values, expiration_date, motherbase_id);

struct CmdSneakMotherBaseResponseRecoverResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseRecoverResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdSneakMotherBaseResponseRecoverSoldierItem {
    int64_t header{};
    int64_t seed{};
    int64_t status_no_sync{};
    int64_t status_sync{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseRecoverSoldierItem, header, seed,
                                                status_no_sync, status_sync);

struct CmdSneakMotherBaseResponseRewardSoldierItem {
    int64_t header{};
    int64_t seed{};
    int64_t status_no_sync{};
    int64_t status_sync{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseRewardSoldierItem, header, seed,
                                                status_no_sync, status_sync);

struct CmdSneakMotherBaseResponseSecuritySoldierItem {
    int64_t header{};
    int64_t seed{};
    int64_t status_no_sync{};
    int64_t status_sync{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseSecuritySoldierItem, header, seed,
                                                status_no_sync, status_sync);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon1SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamCommon1SecurityVoluntaryCoordCameraParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon1SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamCommon1SecurityVoluntaryCoordMineParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon1Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamCommon1SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamCommon1SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamClusterParamCommon1Security,
                                                antitheft, camera, caution_area, decoy, ir_sensor, mine, soldier, uav,
                                                voluntary_coord_camera_count, voluntary_coord_camera_params,
                                                voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon2SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamCommon2SecurityVoluntaryCoordCameraParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon2SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamCommon2SecurityVoluntaryCoordMineParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon2Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamCommon2SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamCommon2SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamClusterParamCommon2Security,
                                                antitheft, camera, caution_area, decoy, ir_sensor, mine, soldier, uav,
                                                voluntary_coord_camera_count, voluntary_coord_camera_params,
                                                voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon3SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamCommon3SecurityVoluntaryCoordCameraParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon3SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamCommon3SecurityVoluntaryCoordMineParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamCommon3Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamCommon3SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamCommon3SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamClusterParamCommon3Security,
                                                antitheft, camera, caution_area, decoy, ir_sensor, mine, soldier, uav,
                                                voluntary_coord_camera_count, voluntary_coord_camera_params,
                                                voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurityVoluntaryCoordCameraParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurityVoluntaryCoordMineParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurity {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurity,
                                                antitheft, camera, caution_area, decoy, ir_sensor, mine, soldier, uav,
                                                voluntary_coord_camera_count, voluntary_coord_camera_params,
                                                voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdSneakMotherBaseResponseStageParamClusterParam {
    int64_t build{};
    int64_t cluster_security{};
    CmdSneakMotherBaseResponseStageParamClusterParamCommon1Security common1_security{};
    CmdSneakMotherBaseResponseStageParamClusterParamCommon2Security common2_security{};
    CmdSneakMotherBaseResponseStageParamClusterParamCommon3Security common3_security{};
    int64_t soldier_rank{};
    CmdSneakMotherBaseResponseStageParamClusterParamUniqueSecurity unique_security{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamClusterParam, build,
                                                cluster_security, common1_security, common2_security, common3_security,
                                                soldier_rank, unique_security);

struct CmdSneakMotherBaseResponseStageParamPlacement {
    int64_t emplacement_gun_east{};
    int64_t emplacement_gun_west{};
    int64_t gatling_gun{};
    int64_t gatling_gun_east{};
    int64_t gatling_gun_west{};
    int64_t mortar_normal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamPlacement, emplacement_gun_east,
                                                emplacement_gun_west, gatling_gun, gatling_gun_east, gatling_gun_west,
                                                mortar_normal);

struct CmdSneakMotherBaseResponseStageParamProcessingResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamProcessingResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdSneakMotherBaseResponseStageParamSectionLevel {
    int64_t base{};
    int64_t combat{};
    int64_t develop{};
    int64_t medical{};
    int64_t security{};
    int64_t spy{};
    int64_t suport{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamSectionLevel, base, combat, develop,
                                                medical, security, spy, suport);

struct CmdSneakMotherBaseResponseStageParamUsableResource {
    int64_t biotic_resource{};
    int64_t common_metal{};
    int64_t fuel_resource{};
    int64_t minor_metal{};
    int64_t precious_metal{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParamUsableResource, biotic_resource,
                                                common_metal, fuel_resource, minor_metal, precious_metal);

struct CmdSneakMotherBaseResponseStageParam {
    std::vector<int64_t> build{};
    CmdSneakMotherBaseResponseStageParamClusterParam cluster_param{};
    int64_t construct_param{};
    std::vector<int64_t> equip_grade{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t nuclear{};
    int64_t owner_player_id{};
    CmdSneakMotherBaseResponseStageParamPlacement placement{};
    int64_t platform{};
    CmdSneakMotherBaseResponseStageParamProcessingResource processing_resource{};
    CmdSneakMotherBaseResponseStageParamSectionLevel section_level{};
    std::vector<int64_t> security_level{};
    CmdSneakMotherBaseResponseStageParamUsableResource usable_resource{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponseStageParam, build, cluster_param,
                                                construct_param, equip_grade, fob_index, mother_base_id, nuclear,
                                                owner_player_id, placement, platform, processing_resource,
                                                section_level, security_level, usable_resource);

struct CmdSneakMotherBaseResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::vector<nlohmann::json> damage_param{};
    std::vector<int64_t> event_fob_params{};
    std::optional<uint64_t> flowid{};
    CmdSneakMotherBaseResponseFobDeployDamageParam fob_deploy_damage_param{};
    int64_t is_event{};
    int64_t is_security_contract{};
    MsgId msgid = MsgId::UNKNOWN;
    int64_t owner_gmp{};
    CmdSneakMotherBaseResponseRecoverResource recover_resource{};
    std::vector<CmdSneakMotherBaseResponseRecoverSoldierItem> recover_soldier{};
    std::vector<int64_t> recover_soldier_count{};
    int64_t recover_soldier_num{};
    Result result = Result::UNKNOWN;
    int64_t reward_id{};
    std::vector<CmdSneakMotherBaseResponseRewardSoldierItem> reward_soldier{};
    int64_t reward_soldier_num{};
    int64_t reward_soldier_rank{};
    int64_t reward_soldier_type{};
    int64_t rqid{};
    std::vector<CmdSneakMotherBaseResponseSecuritySoldierItem> security_soldier{};
    int64_t security_soldier_num{};
    int64_t security_soldier_rank{};
    CmdSneakMotherBaseResponseStageParam stage_param{};
    int64_t wormhole_player_id{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSneakMotherBaseResponse, crypto_type, damage_param, event_fob_params,
                                                flowid, fob_deploy_damage_param, is_event, is_security_contract, msgid,
                                                owner_gmp, recover_resource, recover_soldier, recover_soldier_count,
                                                recover_soldier_num, result, reward_id, reward_soldier,
                                                reward_soldier_num, reward_soldier_rank, reward_soldier_type, rqid,
                                                security_soldier, security_soldier_num, security_soldier_rank,
                                                stage_param, wormhole_player_id, xuid);
struct CmdSyncLoadoutRequestLoadoutHand {
    int64_t id{};
    std::vector<int64_t> level_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutHand, id, level_list);

struct CmdSyncLoadoutRequestLoadoutPrimary1ChimeraDesc {
    int64_t color{};
    int64_t paint{};
    std::vector<int64_t> parts_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutPrimary1ChimeraDesc, color, paint,
                                                parts_list);

struct CmdSyncLoadoutRequestLoadoutPrimary1 {
    CmdSyncLoadoutRequestLoadoutPrimary1ChimeraDesc chimera_desc{};
    int64_t chimera_slot{};
    int64_t id{};
    int64_t is_chimera{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutPrimary1, chimera_desc, chimera_slot, id,
                                                is_chimera);

struct CmdSyncLoadoutRequestLoadoutPrimary2ChimeraDesc {
    int64_t color{};
    int64_t paint{};
    std::vector<int64_t> parts_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutPrimary2ChimeraDesc, color, paint,
                                                parts_list);

struct CmdSyncLoadoutRequestLoadoutPrimary2 {
    CmdSyncLoadoutRequestLoadoutPrimary2ChimeraDesc chimera_desc{};
    int64_t chimera_slot{};
    int64_t id{};
    int64_t is_chimera{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutPrimary2, chimera_desc, chimera_slot, id,
                                                is_chimera);

struct CmdSyncLoadoutRequestLoadoutSecondaryChimeraDesc {
    int64_t color{};
    int64_t paint{};
    std::vector<int64_t> parts_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutSecondaryChimeraDesc, color, paint,
                                                parts_list);

struct CmdSyncLoadoutRequestLoadoutSecondary {
    CmdSyncLoadoutRequestLoadoutSecondaryChimeraDesc chimera_desc{};
    int64_t chimera_slot{};
    int64_t id{};
    int64_t is_chimera{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutSecondary, chimera_desc, chimera_slot, id,
                                                is_chimera);

struct CmdSyncLoadoutRequestLoadoutSuit {
    int64_t camo{};
    int64_t face{};
    int64_t level{};
    int64_t parts{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadoutSuit, camo, face, level, parts);

struct CmdSyncLoadoutRequestLoadout {
    CmdSyncLoadoutRequestLoadoutHand hand{};
    std::vector<int64_t> item_level_list{};
    std::vector<int64_t> item_list{};
    CmdSyncLoadoutRequestLoadoutPrimary1 primary1{};
    CmdSyncLoadoutRequestLoadoutPrimary2 primary2{};
    CmdSyncLoadoutRequestLoadoutSecondary secondary{};
    CmdSyncLoadoutRequestLoadoutSuit suit{};
    std::vector<int64_t> support_list{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequestLoadout, hand, item_level_list, item_list,
                                                primary1, primary2, secondary, suit, support_list);

struct CmdSyncLoadoutRequest {
    CmdSyncLoadoutRequestLoadout loadout{};
    MsgId msgid = MsgId::CMD_SYNC_LOADOUT;
    int64_t rqid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutRequest, loadout, msgid, rqid);
struct CmdSyncLoadoutResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncLoadoutResponse, crypto_type, flowid, msgid, result, rqid, xuid);
struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1SecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1SecurityVoluntaryCoordCameraParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1SecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1SecurityVoluntaryCoordMineParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1Security {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<
        CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1SecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1SecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1Security, antitheft, camera, caution_area, decoy,
    ir_sensor, mine, soldier, uav, voluntary_coord_camera_count, voluntary_coord_camera_params,
    voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurityVoluntaryCoordCameraParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurityVoluntaryCoordCameraParamsItem,
    placed_index, position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurityVoluntaryCoordMineParamsItem {
    int64_t placed_index{};
    int64_t position_x{};
    int64_t position_y{};
    int64_t position_z{};
    int64_t rotation_w{};
    int64_t rotation_x{};
    int64_t rotation_y{};
    int64_t rotation_z{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurityVoluntaryCoordMineParamsItem, placed_index,
    position_x, position_y, position_z, rotation_w, rotation_x, rotation_y, rotation_z);

struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurity {
    int64_t antitheft{};
    int64_t camera{};
    int64_t caution_area{};
    int64_t decoy{};
    int64_t ir_sensor{};
    int64_t mine{};
    int64_t soldier{};
    int64_t uav{};
    int64_t voluntary_coord_camera_count{};
    std::vector<CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurityVoluntaryCoordCameraParamsItem>
        voluntary_coord_camera_params{};
    int64_t voluntary_coord_mine_count{};
    std::vector<CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurityVoluntaryCoordMineParamsItem>
        voluntary_coord_mine_params{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurity, antitheft, camera, caution_area, decoy,
    ir_sensor, mine, soldier, uav, voluntary_coord_camera_count, voluntary_coord_camera_params,
    voluntary_coord_mine_count, voluntary_coord_mine_params);

struct CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItem {
    int64_t build{};
    int64_t cluster_security{};
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1Security common1_security{};
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1Security common2_security{};
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemCommon1Security common3_security{};
    int64_t soldier_rank{};
    CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItemUniqueSecurity unique_security{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItem, build,
                                                cluster_security, common1_security, common2_security, common3_security,
                                                soldier_rank, unique_security);

struct CmdSyncMotherBaseRequestMotherBaseParamItem {
    int64_t area_id{};
    std::vector<CmdSyncMotherBaseRequestMotherBaseParamItemClusterParamItem> cluster_param{};
    int64_t construct_param{};
    int64_t fob_index{};
    int64_t mother_base_id{};
    int64_t platform_count{};
    int64_t price{};
    int64_t security_rank{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncMotherBaseRequestMotherBaseParamItem, area_id, cluster_param,
                                                construct_param, fob_index, mother_base_id, platform_count, price,
                                                security_rank);

struct CmdSyncMotherBaseRequestPfSkillStaff {
    int64_t all_staff_num{};
    int64_t defender1_num{};
    int64_t defender2_num{};
    int64_t defender3_num{};
    int64_t interceptor_missile1_num{};
    int64_t interceptor_missile2_num{};
    int64_t interceptor_missile3_num{};
    int64_t liquid_carbon_missile1_num{};
    int64_t liquid_carbon_missile2_num{};
    int64_t liquid_carbon_missile3_num{};
    int64_t medic1_num{};
    int64_t medic2_num{};
    int64_t medic3_num{};
    int64_t ranger1_num{};
    int64_t ranger2_num{};
    int64_t ranger3_num{};
    int64_t sentry1_num{};
    int64_t sentry2_num{};
    int64_t sentry3_num{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncMotherBaseRequestPfSkillStaff, all_staff_num, defender1_num,
                                                defender2_num, defender3_num, interceptor_missile1_num,
                                                interceptor_missile2_num, interceptor_missile3_num,
                                                liquid_carbon_missile1_num, liquid_carbon_missile2_num,
                                                liquid_carbon_missile3_num, medic1_num, medic2_num, medic3_num,
                                                ranger1_num, ranger2_num, ranger3_num, sentry1_num, sentry2_num,
                                                sentry3_num);

struct CmdSyncMotherBaseRequest {
    std::vector<int64_t> equip_flag{};
    std::vector<int64_t> equip_grade{};
    std::string flag{};
    int64_t invalid_fob{};
    std::vector<int64_t> local_base_param{};
    std::vector<int64_t> local_base_time{};
    int64_t mother_base_num{};
    std::vector<CmdSyncMotherBaseRequestMotherBaseParamItem> mother_base_param{};
    MsgId msgid = MsgId::CMD_SYNC_MOTHER_BASE;
    int64_t name_plate_id{};
    CmdSyncMotherBaseRequestPfSkillStaff pf_skill_staff{};
    int64_t pickup_open{};
    int64_t rqid{};
    int64_t section_open{};
    std::vector<int64_t> security_level{};
    std::vector<int64_t> tape_flag{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncMotherBaseRequest, equip_flag, equip_grade, flag, invalid_fob,
                                                local_base_param, local_base_time, mother_base_num, mother_base_param,
                                                msgid, name_plate_id, pf_skill_staff, pickup_open, rqid, section_open,
                                                security_level, tape_flag, version);
struct CmdSyncMotherBaseResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t version{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncMotherBaseResponse, crypto_type, flowid, msgid, result, rqid,
                                                version, xuid);
struct CmdSyncResourceRequest {
    std::vector<int64_t> compensate_resource{};
    int64_t cumulative_grade{};
    std::vector<int64_t> diff_resource1{};
    std::vector<int64_t> diff_resource2{};
    int64_t gmp{};
    int64_t hero{};
    int64_t is_force_balance{};
    int64_t is_hero{};
    int64_t is_wallet{};
    MsgId msgid = MsgId::CMD_SYNC_RESOURCE;
    int64_t rqid{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncResourceRequest, compensate_resource, cumulative_grade,
                                                diff_resource1, diff_resource2, gmp, hero, is_force_balance, is_hero,
                                                is_wallet, msgid, rqid, version);
struct CmdSyncResourceResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    int64_t diff_gmp{};
    std::vector<int64_t> diff_resource1{};
    std::vector<int64_t> diff_resource2{};
    std::vector<int64_t> fix_resource1{};
    std::vector<int64_t> fix_resource2{};
    std::optional<uint64_t> flowid{};
    int64_t injury_gmp{};
    int64_t insurance_gmp{};
    int64_t loadout_gmp{};
    int64_t local_gmp{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t server_gmp{};
    int64_t version{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncResourceResponse, crypto_type, diff_gmp, diff_resource1,
                                                diff_resource2, fix_resource1, fix_resource2, flowid, injury_gmp,
                                                insurance_gmp, loadout_gmp, local_gmp, msgid, result, rqid, server_gmp,
                                                version, xuid);
struct CmdSyncSoldierBinRequestSection {
    int64_t base{};
    int64_t combat{};
    int64_t develop{};
    int64_t medical{};
    int64_t security{};
    int64_t spy{};
    int64_t suport{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierBinRequestSection, base, combat, develop, medical,
                                                security, spy, suport);

struct CmdSyncSoldierBinRequestSectionSoldier {
    int64_t base{};
    int64_t combat{};
    int64_t develop{};
    int64_t medical{};
    int64_t security{};
    int64_t spy{};
    int64_t suport{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierBinRequestSectionSoldier, base, combat, develop, medical,
                                                security, spy, suport);

struct CmdSyncSoldierBinRequest {
    std::string flag{};
    int64_t force_sync{};
    MsgId msgid = MsgId::CMD_SYNC_SOLDIER_BIN;
    int64_t rqid{};
    CmdSyncSoldierBinRequestSection section{};
    CmdSyncSoldierBinRequestSectionSoldier section_soldier{};
    int64_t soldier_num{};
    std::string soldier_param{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierBinRequest, flag, force_sync, msgid, rqid, section,
                                                section_soldier, soldier_num, soldier_param, version);
struct CmdSyncSoldierBinResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t soldier_num{};
    std::string soldier_param{};
    int64_t version{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierBinResponse, crypto_type, flowid, msgid, result, rqid,
                                                soldier_num, soldier_param, version, xuid);
struct CmdSyncSoldierDiffRequestRemoverParamItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierDiffRequestRemoverParamItem, param);

struct CmdSyncSoldierDiffRequestSection {
    int64_t base{};
    int64_t combat{};
    int64_t develop{};
    int64_t medical{};
    int64_t security{};
    int64_t spy{};
    int64_t suport{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierDiffRequestSection, base, combat, develop, medical,
                                                security, spy, suport);

struct CmdSyncSoldierDiffRequestSectionSoldier {
    int64_t base{};
    int64_t combat{};
    int64_t develop{};
    int64_t medical{};
    int64_t security{};
    int64_t spy{};
    int64_t suport{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierDiffRequestSectionSoldier, base, combat, develop, medical,
                                                security, spy, suport);

struct CmdSyncSoldierDiffRequestSoldierParamItem {
    std::vector<int64_t> param{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierDiffRequestSoldierParamItem, param);

struct CmdSyncSoldierDiffRequest {
    int64_t force_sync{};
    MsgId msgid = MsgId::CMD_SYNC_SOLDIER_DIFF;
    int64_t remover_num{};
    std::vector<CmdSyncSoldierDiffRequestRemoverParamItem> remover_param{};
    int64_t rqid{};
    CmdSyncSoldierDiffRequestSection section{};
    CmdSyncSoldierDiffRequestSectionSoldier section_soldier{};
    int64_t soldier_num{};
    std::vector<CmdSyncSoldierDiffRequestSoldierParamItem> soldier_param{};
    int64_t version{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierDiffRequest, force_sync, msgid, remover_num,
                                                remover_param, rqid, section, section_soldier, soldier_num,
                                                soldier_param, version);
struct CmdSyncSoldierDiffResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    int64_t version{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdSyncSoldierDiffResponse, crypto_type, flowid, msgid, result, rqid,
                                                version, xuid);
struct CmdUsePfItemRequest {
    int64_t attack_item{};
    int64_t defence_item{};
    MsgId msgid = MsgId::CMD_USE_PF_ITEM;
    int64_t rqid{};
    int64_t section{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdUsePfItemRequest, attack_item, defence_item, msgid, rqid, section);
struct CmdUsePfItemResponse {
    CryptoType crypto_type = CryptoType::UNKNOWN;
    std::optional<uint64_t> flowid{};
    MsgId msgid = MsgId::UNKNOWN;
    Result result = Result::UNKNOWN;
    int64_t rqid{};
    std::optional<uint64_t> xuid{};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(CmdUsePfItemResponse, crypto_type, flowid, msgid, result, rqid, xuid);
} // namespace TPPAPI::Tpp
