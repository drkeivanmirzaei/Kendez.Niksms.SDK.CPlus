/**
 * @file response_models.cpp
 * @brief Response model classes implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/models/response_models.h"

namespace niksms {
namespace models {

    // BaseResponse implementation
    BaseResponse::BaseResponse() : success(false) {}

    BaseResponse::BaseResponse(bool success, const std::string& message) 
        : success(success), message(message) {}

    // SmsSendResponse implementation
    SmsSendResponse::SmsSendResponse() = default;

    SmsSendResponse::SmsSendResponse(bool success, const std::string& message)
        : BaseResponse(success, message) {}

    // GroupSmsSendResponse implementation
    GroupSmsSendResponse::GroupSmsSendResponse() = default;

    GroupSmsSendResponse::GroupSmsSendResponse(bool success, const std::string& message)
        : BaseResponse(success, message) {}

    // CreditResponse implementation
    CreditResponse::CreditResponse() = default;

    CreditResponse::CreditResponse(bool success, const std::string& message)
        : BaseResponse(success, message) {}

    // PanelExpireDateResponse implementation
    PanelExpireDateResponse::PanelExpireDateResponse() = default;

    PanelExpireDateResponse::PanelExpireDateResponse(bool success, const std::string& message)
        : BaseResponse(success, message) {}

    // SmsStatusItem implementation
    SmsStatusItem::SmsStatusItem() = default;

    SmsStatusItem::SmsStatusItem(const std::string& message_id, const std::string& status)
        : message_id(message_id), status(status) {}

    // SmsStatusResponse implementation
    SmsStatusResponse::SmsStatusResponse() = default;

    SmsStatusResponse::SmsStatusResponse(bool success, const std::string& message)
        : BaseResponse(success, message) {}

} // namespace models
} // namespace niksms
