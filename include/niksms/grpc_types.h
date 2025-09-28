/**
 * @file grpc_types.h
 * @brief gRPC types and enums for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_GRPC_TYPES_H
#define NIKSMS_GRPC_TYPES_H

#include <string>
#include <vector>
#include <map>
#include <chrono>

namespace niksms {
namespace grpc {

    // Enums
    enum class GrpcOperationResultType {
        Pending = 0,
        UnAuthorized = 1,
        Failed = 2,
        Success = 3,
        NotFound = 4,
        Rejected = 5,
        Duplicate = 6,
        Validation = 7,
        BotUserNotFound = 8,
        Conflict = 9,
        NotAcceptable = 10,
        SecurityIssue = 11,
        UnsupportedMediaType = 12,
        UnKnown = 255
    };

    enum class GrpcOperatorSmsSendType {
        Unknown = 0,
        Normal = 1,
        Flash = 2,
        AudioMessageMinute = 3,
        AudioMessageSecond = 4
    };

    enum class GrpcApiType {
        Unknown = 0,
        Normal = 1,
        OTP = 2
    };

    enum class GrpcCurrencyType {
        UnKnown = 0,
        Rial = 1,
        Dirham = 2,
        USD = 3,
        EUR = 4
    };

    enum class GrpcMessageStatus {
        Unknown = 0,
        Successful = 1,
        UnknownError = 2,
        InsufficientCredit = 3,
        ForbiddenHours = 4,
        Filtered = 5,
        NoFilters = 6,
        PrivateNumberIsDisable = 7,
        ArgumentIsNullOrIncorrect = 8,
        MessageBodyIsNullOrEmpty = 9,
        PrivateNumberIsIncorrect = 10,
        ReceptionNumberIsIncorrect = 11,
        SentTypeIsIncorrect = 12,
        Warning = 13,
        PanelIsBlocked = 14,
        SiteUpdating = 15,
        AudioMessageNotAllowed = 16,
        AudioMessageFileSizeNotAllowed = 17,
        PanelExpired = 18,
        InvalidUserNameOrPass = 19,
        UserIsWaitForApprove = 20,
        UserApiBlocked = 21,
        CheckedByAi = 22,
        HavePendingFilter = 23
    };

    enum class GrpcSmsStatus {
        NotFound = 0,
        DoNotSend = 1,
        InQueue = 2,
        Sent = 3,
        InsufficientCredit = 4,
        Block = 6,
        NotDeliverdCanceled = 8,
        NotDeliverdSmsAdvertisingBlock = 9,
        NotDeliverdBlackList = 10,
        NotDeliverdDelay = 11,
        NotDeliverdNoViber = 13,
        NotDeliverdFiltering = 14,
        WaitingForRecheckInOprator = 15,
        OpratorFault = 16,
        NotDeliveredBlocked = 17,
        SendedButStatusNotUpdated = 18,
        NotDeliveredDuplicate = 19,
        NotDeliveredBlockPanel = 20,
        NotDeliveredUnknownNumber = 21,
        WaitingForDeliveryBeforeSend = 22,
        NotDeliveredUnAccessible = 23,
        NotDeliveredNotAnswered = 24,
        NotDeliveredLineIsBusy = 25,
        NotDeliverTCTFiltering = 26,
        NotDeliverForbiddenTime = 27,
        NotDeliverdSmsAdvertisingBlockOperator = 28,
        Unknown = 29
    };

    // Request/Response structures
    struct GrpcWebServiceGroupSmsRecipient {
        std::string phone;
        std::string message_id;
    };

    struct GrpcWebServicePtpSmsRecipient {
        std::string message;
        std::string phone;
        std::string message_id;
    };

    struct GrpcWebServiceSendSmsResult {
        GrpcMessageStatus status;
        std::string message;
        std::string operation_id;
        std::vector<std::string> message_ids;
    };

    struct GrpcWebServiceSmsStatusResult {
        std::string message_id;
        GrpcSmsStatus status;
    };

    // Request structures
    struct GrpcWebServiceSendSmsSingleRequest {
        std::string api_key;
        std::string sender_number;
        std::optional<std::chrono::system_clock::time_point> send_date;
        std::string phone;
        std::string message_id;
        std::string message;
        GrpcOperatorSmsSendType send_type;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
        int32_t priority;
    };

    struct GrpcWebServiceSendSmsGroupRequest {
        std::string api_key;
        std::string message;
        std::string sender_number;
        std::optional<std::chrono::system_clock::time_point> send_date;
        std::vector<GrpcWebServiceGroupSmsRecipient> recipients;
        GrpcOperatorSmsSendType send_type;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
        int32_t priority;
    };

    struct GrpcWebServiceSendSmsPtpRequest {
        std::string api_key;
        std::string sender_number;
        std::optional<std::chrono::system_clock::time_point> send_date;
        std::vector<GrpcWebServicePtpSmsRecipient> recipients;
        GrpcOperatorSmsSendType send_type;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
        int32_t priority;
    };

    struct GrpcWebServiceSendSmsOtpRequest {
        std::string api_key;
        std::string sender_number;
        std::optional<std::chrono::system_clock::time_point> send_date;
        std::string phone;
        std::string message_id;
        std::string message;
        GrpcOperatorSmsSendType send_type;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
        int32_t priority;
    };

    struct GrpcWebServiceGetCreditRequest {
        std::string api_key;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
    };

    struct GrpcWebServiceGetPanelExpireDateRequest {
        std::string api_key;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
    };

    struct GrpcWebServiceGetSmsStatusRequest {
        std::string api_key;
        std::vector<std::string> message_ids;
        std::string service_type;
        GrpcApiType api_type;
        bool debug;
    };

    // Response structures
    struct GrpcWebServiceSendSmsSingleResponse {
        GrpcWebServiceSendSmsResult result;
    };

    struct GrpcWebServiceSendSmsGroupResponse {
        GrpcWebServiceSendSmsResult result;
    };

    struct GrpcWebServiceSendSmsPtpResponse {
        GrpcWebServiceSendSmsResult result;
    };

    struct GrpcWebServiceSendSmsOtpResponse {
        GrpcWebServiceSendSmsResult result;
    };

    struct GrpcWebServiceGetCreditResponse {
        double balance;
        GrpcCurrencyType currency;
    };

    struct GrpcWebServiceGetPanelExpireDateResponse {
        std::chrono::system_clock::time_point expires_at;
    };

    struct GrpcWebServiceGetSmsStatusResponse {
        std::vector<GrpcWebServiceSmsStatusResult> result;
    };

    // Operation result structures
    template<typename T>
    struct GrpcOperationResult {
        T data;
        std::string message;
        std::string error_code;
        std::map<std::string, std::string> trace;
        GrpcOperationResultType operation_status;
        bool is_success;
    };

} // namespace grpc
} // namespace niksms

#endif // NIKSMS_GRPC_TYPES_H
