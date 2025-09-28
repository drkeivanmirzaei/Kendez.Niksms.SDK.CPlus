/**
 * @file sms_models.cpp
 * @brief SMS model classes implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/models/sms_models.h"

namespace niksms {
namespace models {

    // SmsRecipient implementation
    SmsRecipient::SmsRecipient() = default;

    SmsRecipient::SmsRecipient(const std::string& phone, const std::string& message_id)
        : phone(phone), message_id(message_id) {}

    SmsRecipient::SmsRecipient(const std::string& phone, const std::string& message_id, const std::string& message)
        : phone(phone), message_id(message_id), message(message) {}

    // SingleSmsRequest implementation
    SingleSmsRequest::SingleSmsRequest() = default;

    SingleSmsRequest::SingleSmsRequest(const std::string& sender_number, const std::string& phone, const std::string& message)
        : sender_number(sender_number), phone(phone), message(message) {}

    // GroupSmsRequest implementation
    GroupSmsRequest::GroupSmsRequest() = default;

    GroupSmsRequest::GroupSmsRequest(const std::string& sender_number, const std::string& message, const std::vector<SmsRecipient>& recipients)
        : sender_number(sender_number), message(message), recipients(recipients) {}

    // PtpSmsRequest implementation
    PtpSmsRequest::PtpSmsRequest() = default;

    PtpSmsRequest::PtpSmsRequest(const std::string& sender_number, const std::vector<SmsRecipient>& recipients)
        : sender_number(sender_number), recipients(recipients) {}

    // OtpSmsRequest implementation
    OtpSmsRequest::OtpSmsRequest() = default;

    OtpSmsRequest::OtpSmsRequest(const std::string& sender_number, const std::string& phone, const std::string& message)
        : sender_number(sender_number), phone(phone), message(message) {}

    // SmsStatusRequest implementation
    SmsStatusRequest::SmsStatusRequest() = default;

    SmsStatusRequest::SmsStatusRequest(const std::vector<std::string>& message_ids)
        : message_ids(message_ids) {}

} // namespace models
} // namespace niksms
