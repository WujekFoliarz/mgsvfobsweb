#pragma once

#include "tpp_client_enums.hpp"
#include "tpp_client_structs.hpp"
#include "blowfish.h"

#include <nlohmann/json.hpp>
#include <memory>
#include <optional>
#include <print>
#include <vector>

namespace TPPAPI
{
    class Client
    {

    public:
        LoginResult Login(const LoginParamRaw &loginParam);

        std::optional<Tpp::CmdGetSvrTimeResponse> CmdGetSvrtime()
        {
            return SendCommand<Tpp::CmdGetSvrTimeRequest, Tpp::CmdGetSvrTimeResponse>(Tpp::CmdGetSvrTimeRequest{}, false);
        }

        std::optional<Tpp::CmdUpdateSessionResponse> CmdUpdateSession()
        {
            return SendCommand<Tpp::CmdUpdateSessionRequest, Tpp::CmdUpdateSessionResponse>(Tpp::CmdUpdateSessionRequest{},
                                                                                            true);
        }

        std::optional<Tpp::CmdGetFobTargetListResponse>
        CmdGetFobTargetList(const Tpp::CmdGetFobTargetListRequest &request)
        {
            return SendCommand<Tpp::CmdGetFobTargetListRequest, Tpp::CmdGetFobTargetListResponse>(request, true);
        }

        std::optional<Tpp::CmdAbortMotherBaseResponse> CmdAbortMotherBase()
        {
            return SendCommand<Tpp::CmdAbortMotherBaseRequest, Tpp::CmdAbortMotherBaseResponse>(
                Tpp::CmdAbortMotherBaseRequest{}, true);
        }

        std::optional<Tpp::CmdActiveSneakMotherBaseResponse>
        CmdActiveSneakMotherBase(const Tpp::CmdActiveSneakMotherBaseRequest &request = {})
        {
            return SendCommand<Tpp::CmdActiveSneakMotherBaseRequest, Tpp::CmdActiveSneakMotherBaseResponse>(request, true);
        }

        std::optional<Tpp::CmdAddFollowResponse> CmdAddFollow(const Tpp::CmdAddFollowRequest &request = {})
        {
            return SendCommand<Tpp::CmdAddFollowRequest, Tpp::CmdAddFollowResponse>(request, true);
        }

        std::optional<Tpp::CmdAuthSteamticketResponse>
        CmdAuthSteamticket(const Tpp::CmdAuthSteamticketRequest &request = {})
        {
            return SendCommand<Tpp::CmdAuthSteamticketRequest, Tpp::CmdAuthSteamticketResponse>(request, false);
        }

        std::optional<Tpp::CmdCalcCostFobDeployReplaceResponse>
        CmdCalcCostFobDeployReplace(const Tpp::CmdCalcCostFobDeployReplaceRequest &request = {})
        {
            return SendCommand<Tpp::CmdCalcCostFobDeployReplaceRequest, Tpp::CmdCalcCostFobDeployReplaceResponse>(request,
                                                                                                                  true);
        }

        std::optional<Tpp::CmdCheckDefenceMotherbaseResponse>
        CmdCheckDefenceMotherbase(const Tpp::CmdCheckDefenceMotherbaseRequest &request = {})
        {
            return SendCommand<Tpp::CmdCheckDefenceMotherbaseRequest, Tpp::CmdCheckDefenceMotherbaseResponse>(request,
                                                                                                              true);
        }

        std::optional<Tpp::CmdCheckServerItemCorrectResponse>
        CmdCheckServerItemCorrect(const Tpp::CmdCheckServerItemCorrectRequest &request = {})
        {
            return SendCommand<Tpp::CmdCheckServerItemCorrectRequest, Tpp::CmdCheckServerItemCorrectResponse>(request,
                                                                                                              true);
        }

        std::optional<Tpp::CmdCheckShortPfleagueEnterableResponse>
        CmdCheckShortPfleagueEnterable(const Tpp::CmdCheckShortPfleagueEnterableRequest &request = {})
        {
            return SendCommand<Tpp::CmdCheckShortPfleagueEnterableRequest, Tpp::CmdCheckShortPfleagueEnterableResponse>(
                request, true);
        }

        std::optional<Tpp::CmdDeleteFollowResponse> CmdDeleteFollow(const Tpp::CmdDeleteFollowRequest &request = {})
        {
            return SendCommand<Tpp::CmdDeleteFollowRequest, Tpp::CmdDeleteFollowResponse>(request, true);
        }

        std::optional<Tpp::CmdDeployFobAssistResponse>
        CmdDeployFobAssist(const Tpp::CmdDeployFobAssistRequest &request = {})
        {
            return SendCommand<Tpp::CmdDeployFobAssistRequest, Tpp::CmdDeployFobAssistResponse>(request, true);
        }

        std::optional<Tpp::CmdDeployMissionResponse> CmdDeployMission(const Tpp::CmdDeployMissionRequest &request = {})
        {
            return SendCommand<Tpp::CmdDeployMissionRequest, Tpp::CmdDeployMissionResponse>(request, true);
        }

        std::optional<Tpp::CmdDestructNuclearResponse>
        CmdDestructNuclear(const Tpp::CmdDestructNuclearRequest &request = {})
        {
            return SendCommand<Tpp::CmdDestructNuclearRequest, Tpp::CmdDestructNuclearResponse>(request, true);
        }

        std::optional<Tpp::CmdDestructOnlineNuclearResponse>
        CmdDestructOnlineNuclear(const Tpp::CmdDestructOnlineNuclearRequest &request = {})
        {
            return SendCommand<Tpp::CmdDestructOnlineNuclearRequest, Tpp::CmdDestructOnlineNuclearResponse>(request, true);
        }

        std::optional<Tpp::CmdDevelopServerItemResponse>
        CmdDevelopServerItem(const Tpp::CmdDevelopServerItemRequest &request = {})
        {
            return SendCommand<Tpp::CmdDevelopServerItemRequest, Tpp::CmdDevelopServerItemResponse>(request, true);
        }

        std::optional<Tpp::CmdEnterShortPfleagueResponse>
        CmdEnterShortPfleague(const Tpp::CmdEnterShortPfleagueRequest &request = {})
        {
            return SendCommand<Tpp::CmdEnterShortPfleagueRequest, Tpp::CmdEnterShortPfleagueResponse>(request, true);
        }

        std::optional<Tpp::CmdExchangeLeaguePoint2Response>
        CmdExchangeLeaguePoint2(const Tpp::CmdExchangeLeaguePoint2Request &request = {})
        {
            return SendCommand<Tpp::CmdExchangeLeaguePoint2Request, Tpp::CmdExchangeLeaguePoint2Response>(request, true);
        }

        std::optional<Tpp::CmdGdprCheckResponse> CmdGdprCheck(const Tpp::CmdGdprCheckRequest &request = {})
        {
            return SendCommand<Tpp::CmdGdprCheckRequest, Tpp::CmdGdprCheckResponse>(request, false);
        }

        std::optional<Tpp::CmdGetAbolitionCountResponse>
        CmdGetAbolitionCount(const Tpp::CmdGetAbolitionCountRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetAbolitionCountRequest, Tpp::CmdGetAbolitionCountResponse>(request, false);
        }

        std::optional<Tpp::CmdGetChallengeTaskRewardsResponse>
        CmdGetChallengeTaskRewards(const Tpp::CmdGetChallengeTaskRewardsRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetChallengeTaskRewardsRequest, Tpp::CmdGetChallengeTaskRewardsResponse>(request,
                                                                                                                true);
        }

        std::optional<Tpp::CmdGetChallengeTaskTargetValuesResponse>
        CmdGetChallengeTaskTargetValues(const Tpp::CmdGetChallengeTaskTargetValuesRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetChallengeTaskTargetValuesRequest, Tpp::CmdGetChallengeTaskTargetValuesResponse>(
                request, true);
        }

        std::optional<Tpp::CmdGetCombatDeployListResponse>
        CmdGetCombatDeployList(const Tpp::CmdGetCombatDeployListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetCombatDeployListRequest, Tpp::CmdGetCombatDeployListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetCombatDeployResultResponse>
        CmdGetCombatDeployResult(const Tpp::CmdGetCombatDeployResultRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetCombatDeployResultRequest, Tpp::CmdGetCombatDeployResultResponse>(request, true);
        }

        std::optional<Tpp::CmdGetContributePlayerListResponse>
        CmdGetContributePlayerList(const Tpp::CmdGetContributePlayerListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetContributePlayerListRequest, Tpp::CmdGetContributePlayerListResponse>(request,
                                                                                                                true);
        }

        std::optional<Tpp::CmdGetDailyRewardResponse> CmdGetDailyReward(const Tpp::CmdGetDailyRewardRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetDailyRewardRequest, Tpp::CmdGetDailyRewardResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobDamageResponse> CmdGetFobDamage(const Tpp::CmdGetFobDamageRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobDamageRequest, Tpp::CmdGetFobDamageResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobDeployListResponse>
        CmdGetFobDeployList(const Tpp::CmdGetFobDeployListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobDeployListRequest, Tpp::CmdGetFobDeployListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobEventDetailResponse>
        CmdGetFobEventDetail(const Tpp::CmdGetFobEventDetailRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobEventDetailRequest, Tpp::CmdGetFobEventDetailResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobEventListResponse>
        CmdGetFobEventList(const Tpp::CmdGetFobEventListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobEventListRequest, Tpp::CmdGetFobEventListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobNoticeResponse> CmdGetFobNotice(const Tpp::CmdGetFobNoticeRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobNoticeRequest, Tpp::CmdGetFobNoticeResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobParamResponse> CmdGetFobParam(const Tpp::CmdGetFobParamRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobParamRequest, Tpp::CmdGetFobParamResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobRewardListResponse>
        CmdGetFobRewardList(const Tpp::CmdGetFobRewardListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobRewardListRequest, Tpp::CmdGetFobRewardListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobStatusResponse> CmdGetFobStatus(const Tpp::CmdGetFobStatusRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobStatusRequest, Tpp::CmdGetFobStatusResponse>(request, true);
        }

        std::optional<Tpp::CmdGetFobTargetDetailResponse>
        CmdGetFobTargetDetail(const Tpp::CmdGetFobTargetDetailRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetFobTargetDetailRequest, Tpp::CmdGetFobTargetDetailResponse>(request, true);
        }

        std::optional<Tpp::CmdGetInformationlist2Response>
        CmdGetInformationlist2(const Tpp::CmdGetInformationlist2Request &request = {})
        {
            return SendCommand<Tpp::CmdGetInformationlist2Request, Tpp::CmdGetInformationlist2Response>(request, true);
        }

        std::optional<Tpp::CmdGetLeagueResultResponse>
        CmdGetLeagueResult(const Tpp::CmdGetLeagueResultRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetLeagueResultRequest, Tpp::CmdGetLeagueResultResponse>(request, true);
        }

        std::optional<Tpp::CmdGetLoginParamResponse> CmdGetLoginParam(const Tpp::CmdGetLoginParamRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetLoginParamRequest, Tpp::CmdGetLoginParamResponse>(request, true);
        }

        std::optional<Tpp::CmdGetMbcoinRemainderResponse>
        CmdGetMbcoinRemainder(const Tpp::CmdGetMbcoinRemainderRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetMbcoinRemainderRequest, Tpp::CmdGetMbcoinRemainderResponse>(request, true);
        }

        std::optional<Tpp::CmdGetOnlinePrisonListResponse>
        CmdGetOnlinePrisonList(const Tpp::CmdGetOnlinePrisonListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetOnlinePrisonListRequest, Tpp::CmdGetOnlinePrisonListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetOwnFobListResponse> CmdGetOwnFobList(const Tpp::CmdGetOwnFobListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetOwnFobListRequest, Tpp::CmdGetOwnFobListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetPfDetailParamsResponse>
        CmdGetPfDetailParams(const Tpp::CmdGetPfDetailParamsRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPfDetailParamsRequest, Tpp::CmdGetPfDetailParamsResponse>(request, true);
        }

        std::optional<Tpp::CmdGetPfPointExchangeParamsResponse>
        CmdGetPfPointExchangeParams(const Tpp::CmdGetPfPointExchangeParamsRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPfPointExchangeParamsRequest, Tpp::CmdGetPfPointExchangeParamsResponse>(request,
                                                                                                                  true);
        }

        std::optional<Tpp::CmdGetPlayerlistResponse> CmdGetPlayerlist(const Tpp::CmdGetPlayerlistRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPlayerlistRequest, Tpp::CmdGetPlayerlistResponse>(request, true);
        }

        std::optional<Tpp::CmdGetPlayerPlatformListResponse>
        CmdGetPlayerPlatformList(const Tpp::CmdGetPlayerPlatformListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPlayerPlatformListRequest, Tpp::CmdGetPlayerPlatformListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetPreviousShortPfleagueResultResponse>
        CmdGetPreviousShortPfleagueResult(const Tpp::CmdGetPreviousShortPfleagueResultRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPreviousShortPfleagueResultRequest,
                               Tpp::CmdGetPreviousShortPfleagueResultResponse>(request, true);
        }

        std::optional<Tpp::CmdGetPurchaseHistoryResponse>
        CmdGetPurchaseHistory(const Tpp::CmdGetPurchaseHistoryRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPurchaseHistoryRequest, Tpp::CmdGetPurchaseHistoryResponse>(request, true);
        }

        std::optional<Tpp::CmdGetPurchaseHistoryNumResponse>
        CmdGetPurchaseHistoryNum(const Tpp::CmdGetPurchaseHistoryNumRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetPurchaseHistoryNumRequest, Tpp::CmdGetPurchaseHistoryNumResponse>(request, true);
        }

        std::optional<Tpp::CmdGetRankingResponse> CmdGetRanking(const Tpp::CmdGetRankingRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetRankingRequest, Tpp::CmdGetRankingResponse>(request, true, true);
        }

        std::optional<Tpp::CmdGetResourceParamResponse>
        CmdGetResourceParam(const Tpp::CmdGetResourceParamRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetResourceParamRequest, Tpp::CmdGetResourceParamResponse>(request, true);
        }

        std::optional<Tpp::CmdGetSecurityInfoResponse>
        CmdGetSecurityInfo(const Tpp::CmdGetSecurityInfoRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetSecurityInfoRequest, Tpp::CmdGetSecurityInfoResponse>(request, true);
        }

        std::optional<Tpp::CmdGetSecurityProductListResponse>
        CmdGetSecurityProductList(const Tpp::CmdGetSecurityProductListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetSecurityProductListRequest, Tpp::CmdGetSecurityProductListResponse>(request,
                                                                                                              true);
        }

        std::optional<Tpp::CmdGetSecuritySettingParamResponse>
        CmdGetSecuritySettingParam(const Tpp::CmdGetSecuritySettingParamRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetSecuritySettingParamRequest, Tpp::CmdGetSecuritySettingParamResponse>(request,
                                                                                                                true);
        }

        std::optional<Tpp::CmdGetServerItemResponse> CmdGetServerItem(const Tpp::CmdGetServerItemRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetServerItemRequest, Tpp::CmdGetServerItemResponse>(request, true);
        }

        std::optional<Tpp::CmdGetServerItemListResponse>
        CmdGetServerItemList(const Tpp::CmdGetServerItemListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetServerItemListRequest, Tpp::CmdGetServerItemListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetShopItemNameListResponse>
        CmdGetShopItemNameList(const Tpp::CmdGetShopItemNameListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetShopItemNameListRequest, Tpp::CmdGetShopItemNameListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetShortPfleagueResultResponse>
        CmdGetShortPfleagueResult(const Tpp::CmdGetShortPfleagueResultRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetShortPfleagueResultRequest, Tpp::CmdGetShortPfleagueResultResponse>(request,
                                                                                                              true);
        }

        std::optional<Tpp::CmdGetSteamShopItemListResponse>
        CmdGetSteamShopItemList(const Tpp::CmdGetSteamShopItemListRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetSteamShopItemListRequest, Tpp::CmdGetSteamShopItemListResponse>(request, true);
        }

        std::optional<Tpp::CmdGetSvrlistResponse> CmdGetSvrlist(const Tpp::CmdGetSvrlistRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetSvrlistRequest, Tpp::CmdGetSvrlistResponse>(request, false);
        }

        std::optional<Tpp::CmdGetUrllistResponse> CmdGetUrllist(const Tpp::CmdGetUrllistRequest &request = {})
        {
            return SendCommand<Tpp::CmdGetUrllistRequest, Tpp::CmdGetUrllistResponse>(request, false);
        }

        std::optional<Tpp::CmdMiningResourceResponse> CmdMiningResource(const Tpp::CmdMiningResourceRequest &request = {})
        {
            return SendCommand<Tpp::CmdMiningResourceRequest, Tpp::CmdMiningResourceResponse>(request, true);
        }

        std::optional<Tpp::CmdOpenSteamShopResponse> CmdOpenSteamShop(const Tpp::CmdOpenSteamShopRequest &request = {})
        {
            return SendCommand<Tpp::CmdOpenSteamShopRequest, Tpp::CmdOpenSteamShopResponse>(request, true);
        }

        std::optional<Tpp::CmdOpenWormholeResponse> CmdOpenWormhole(const Tpp::CmdOpenWormholeRequest &request = {})
        {
            return SendCommand<Tpp::CmdOpenWormholeRequest, Tpp::CmdOpenWormholeResponse>(request, false);
        }

        std::optional<Tpp::CmdPurchaseOnlineDevelopmentCompletionResponse>
        CmdPurchaseOnlineDevelopmentCompletion(const Tpp::CmdPurchaseOnlineDevelopmentCompletionRequest &request = {})
        {
            return SendCommand<Tpp::CmdPurchaseOnlineDevelopmentCompletionRequest,
                               Tpp::CmdPurchaseOnlineDevelopmentCompletionResponse>(request, true);
        }

        std::optional<Tpp::CmdReqauthHttpsResponse> CmdReqauthHttps(const Tpp::CmdReqauthHttpsRequest &request = {})
        {
            return SendCommand<Tpp::CmdReqauthHttpsRequest, Tpp::CmdReqauthHttpsResponse>(request, false);
        }

        std::optional<Tpp::CmdSaleResourceResponse> CmdSaleResource(const Tpp::CmdSaleResourceRequest &request = {})
        {
            return SendCommand<Tpp::CmdSaleResourceRequest, Tpp::CmdSaleResourceResponse>(request, true);
        }

        std::optional<Tpp::CmdSendBootResponse> CmdSendBoot(const Tpp::CmdSendBootRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendBootRequest, Tpp::CmdSendBootResponse>(request, true);
        }

        std::optional<Tpp::CmdSendDeployInjureResponse>
        CmdSendDeployInjure(const Tpp::CmdSendDeployInjureRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendDeployInjureRequest, Tpp::CmdSendDeployInjureResponse>(request, true);
        }

        std::optional<Tpp::CmdSendIpandportResponse> CmdSendIpandport(const Tpp::CmdSendIpandportRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendIpandportRequest, Tpp::CmdSendIpandportResponse>(request, true);
        }

        std::optional<Tpp::CmdSendMissionResultResponse>
        CmdSendMissionResult(const Tpp::CmdSendMissionResultRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendMissionResultRequest, Tpp::CmdSendMissionResultResponse>(request, true);
        }

        std::optional<Tpp::CmdSendOnlineChallengeTaskStatusResponse>
        CmdSendOnlineChallengeTaskStatus(const Tpp::CmdSendOnlineChallengeTaskStatusRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendOnlineChallengeTaskStatusRequest, Tpp::CmdSendOnlineChallengeTaskStatusResponse>(
                request, true);
        }

        std::optional<Tpp::CmdSendSneakResultResponse>
        CmdSendSneakResult(const Tpp::CmdSendSneakResultRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendSneakResultRequest, Tpp::CmdSendSneakResultResponse>(request, true, true);
        }

        std::optional<Tpp::CmdSendSuspicionPlayDataResponse>
        CmdSendSuspicionPlayData(const Tpp::CmdSendSuspicionPlayDataRequest &request = {})
        {
            return SendCommand<Tpp::CmdSendSuspicionPlayDataRequest, Tpp::CmdSendSuspicionPlayDataResponse>(request, true);
        }

        std::optional<Tpp::CmdSetCurrentplayerResponse>
        CmdSetCurrentplayer(const Tpp::CmdSetCurrentplayerRequest &request = {})
        {
            return SendCommand<Tpp::CmdSetCurrentplayerRequest, Tpp::CmdSetCurrentplayerResponse>(request, true);
        }

        std::optional<Tpp::CmdSetSecurityChallengeResponse>
        CmdSetSecurityChallenge(const Tpp::CmdSetSecurityChallengeRequest &request = {})
        {
            return SendCommand<Tpp::CmdSetSecurityChallengeRequest, Tpp::CmdSetSecurityChallengeResponse>(request, true);
        }

        std::optional<Tpp::CmdSneakMotherBaseResponse>
        CmdSneakMotherBase(const Tpp::CmdSneakMotherBaseRequest &request = {})
        {
            return SendCommand<Tpp::CmdSneakMotherBaseRequest, Tpp::CmdSneakMotherBaseResponse>(request, true);
        }

        std::optional<Tpp::CmdSyncLoadoutResponse> CmdSyncLoadout(const Tpp::CmdSyncLoadoutRequest &request = {})
        {
            return SendCommand<Tpp::CmdSyncLoadoutRequest, Tpp::CmdSyncLoadoutResponse>(request, true);
        }

        std::optional<Tpp::CmdSyncMotherBaseResponse> CmdSyncMotherBase(const Tpp::CmdSyncMotherBaseRequest &request = {})
        {
            return SendCommand<Tpp::CmdSyncMotherBaseRequest, Tpp::CmdSyncMotherBaseResponse>(request, true);
        }

        std::optional<Tpp::CmdSyncResourceResponse> CmdSyncResource(const Tpp::CmdSyncResourceRequest &request = {})
        {
            return SendCommand<Tpp::CmdSyncResourceRequest, Tpp::CmdSyncResourceResponse>(request, true);
        }

        std::optional<Tpp::CmdSyncSoldierBinResponse> CmdSyncSoldierBin(const Tpp::CmdSyncSoldierBinRequest &request = {})
        {
            return SendCommand<Tpp::CmdSyncSoldierBinRequest, Tpp::CmdSyncSoldierBinResponse>(request, true);
        }

        std::optional<Tpp::CmdSyncSoldierDiffResponse>
        CmdSyncSoldierDiff(const Tpp::CmdSyncSoldierDiffRequest &request = {})
        {
            return SendCommand<Tpp::CmdSyncSoldierDiffRequest, Tpp::CmdSyncSoldierDiffResponse>(request, true);
        }

        std::optional<Tpp::CmdUsePfItemResponse> CmdUsePfItem(const Tpp::CmdUsePfItemRequest &request = {})
        {
            return SendCommand<Tpp::CmdUsePfItemRequest, Tpp::CmdUsePfItemResponse>(request, true);
        }

    private:
        std::string BlowfishEncrypt(const std::string &input, bool session);
        std::string BlowfishDecrypt(const std::string &input, bool session);

        struct CommandHeader
        {
            bool Compress = false;
            bool SessionCrypto = false;
            std::string SessionKey = "";
            std::string Data = "";
            uint32_t OriginalSize = 0;
        };

        nlohmann::json ExecuteCommand(const CommandHeader &commandHeader);

        template <typename Request, typename Response>
        std::optional<Response> SendCommand(const Request &request, bool sessionCrypto, bool compress = false)
        {
            const auto data = nlohmann::json(request).dump();
            const CommandHeader commandHeader{
                .Compress = compress,
                .SessionCrypto = sessionCrypto,
                .SessionKey = sessionCrypto ? sessionId_ : "",
                .Data = data,
                .OriginalSize = static_cast<uint32_t>(data.size()),
            };

            const auto responseJson = ExecuteCommand(commandHeader);

            if (!responseJson.is_object() || !responseJson.contains("data") || !responseJson["data"].is_object())
            {
                std::println("Server response did not contain a command data object");
                return std::nullopt;
            }

            return responseJson.at("data").get<Response>();
        }

        Blowfish staticBlow_;
        Blowfish sessionBlow_;
        CryptoKey cryptoKey_{std::vector<uint8_t>{}};
        std::string sessionId_;
    };
} // namespace TPPAPI