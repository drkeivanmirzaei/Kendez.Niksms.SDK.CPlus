/**
 * @file response_models.h
 * @brief Response model classes for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_RESPONSE_MODELS_H
#define NIKSMS_RESPONSE_MODELS_H

#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace niksms {
namespace models {

    /**
     * @brief Base response model
     */
    struct BaseResponse {
        bool success;                    ///< Operation success status
        std::string message;             ///< Response message
        std::optional<int> error_code;   ///< Error code if failed

        BaseResponse() : success(false) {}
        BaseResponse(bool success, const std::string& message) 
            : success(success), message(message) {}
    };

    /**
     * @brief SMS send response model
     */
    struct SmsSendResponse : public BaseResponse {
        std::optional<std::string> message_id;  ///< Generated message ID
        std::optional<int> cost;                ///< SMS cost
        std::optional<std::string> status;      ///< Send status

        SmsSendResponse() = default;
        SmsSendResponse(bool success, const std::string& message)
            : BaseResponse(success, message) {}
    };

    /**
     * @brief Group SMS send response model
     */
    struct GroupSmsSendResponse : public BaseResponse {
        std::vector<std::string> message_ids;   ///< Generated message IDs
        std::optional<int> total_cost;          ///< Total cost
        std::optional<int> success_count;       ///< Number of successful sends
        std::optional<int> failed_count;        ///< Number of failed sends

        GroupSmsSendResponse() = default;
        GroupSmsSendResponse(bool success, const std::string& message)
            : BaseResponse(success, message) {}
    };

    /**
     * @brief Credit information response model
     */
    struct CreditResponse : public BaseResponse {
        std::optional<double> credit;           ///< Available credit
        std::optional<std::string> currency;    ///< Currency type

        CreditResponse() = default;
        CreditResponse(bool success, const std::string& message)
            : BaseResponse(success, message) {}
    };

    /**
     * @brief Panel expire date response model
     */
    struct PanelExpireDateResponse : public BaseResponse {
        std::optional<std::string> expire_date; ///< Panel expiration date

        PanelExpireDateResponse() = default;
        PanelExpireDateResponse(bool success, const std::string& message)
            : BaseResponse(success, message) {}
    };

    /**
     * @brief SMS status item model
     */
    struct SmsStatusItem {
        std::string message_id;         ///< Message ID
        std::string status;             ///< Message status
        std::optional<std::string> description;  ///< Status description
        std::optional<std::string> delivery_date; ///< Delivery date

        SmsStatusItem() = default;
        SmsStatusItem(const std::string& message_id, const std::string& status)
            : message_id(message_id), status(status) {}
    };

    /**
     * @brief SMS status response model
     */
    struct SmsStatusResponse : public BaseResponse {
        std::vector<SmsStatusItem> statuses;    ///< List of message statuses

        SmsStatusResponse() = default;
        SmsStatusResponse(bool success, const std::string& message)
            : BaseResponse(success, message) {}
    };

} // namespace models
} // namespace niksms

#endif // NIKSMS_RESPONSE_MODELS_H
