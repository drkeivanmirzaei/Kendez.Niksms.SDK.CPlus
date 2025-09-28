/**
 * @file sms_models.h
 * @brief SMS model classes for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_SMS_MODELS_H
#define NIKSMS_SMS_MODELS_H

#include <string>
#include <vector>
#include <optional>
#include <chrono>

namespace niksms {
namespace models {

    /**
     * @brief SMS recipient model for group and PTP messages
     */
    struct SmsRecipient {
        std::string phone;           ///< Phone number
        std::string message_id;      ///< Unique message identifier
        std::optional<std::string> message;  ///< Message content (for PTP)

        SmsRecipient() = default;
        SmsRecipient(const std::string& phone, const std::string& message_id)
            : phone(phone), message_id(message_id) {}
        SmsRecipient(const std::string& phone, const std::string& message_id, const std::string& message)
            : phone(phone), message_id(message_id), message(message) {}
    };

    /**
     * @brief Single SMS request model
     */
    struct SingleSmsRequest {
        std::string sender_number;   ///< Sender phone number
        std::string phone;           ///< Recipient phone number
        std::string message;         ///< Message content
        std::optional<std::string> message_id;    ///< Unique message identifier
        std::optional<std::string> send_date;     ///< Send date (ISO 8601 format)
        std::optional<int> send_type;             ///< Send type

        SingleSmsRequest() = default;
        SingleSmsRequest(const std::string& sender_number, const std::string& phone, const std::string& message)
            : sender_number(sender_number), phone(phone), message(message) {}
    };

    /**
     * @brief Group SMS request model
     */
    struct GroupSmsRequest {
        std::string sender_number;   ///< Sender phone number
        std::string message;         ///< Message content
        std::vector<SmsRecipient> recipients;  ///< List of recipients
        std::optional<std::string> send_date;  ///< Send date (ISO 8601 format)
        std::optional<int> send_type;          ///< Send type

        GroupSmsRequest() = default;
        GroupSmsRequest(const std::string& sender_number, const std::string& message, const std::vector<SmsRecipient>& recipients)
            : sender_number(sender_number), message(message), recipients(recipients) {}
    };

    /**
     * @brief PTP (Point-to-Point) SMS request model
     */
    struct PtpSmsRequest {
        std::string sender_number;   ///< Sender phone number
        std::vector<SmsRecipient> recipients;  ///< List of recipients with individual messages
        std::optional<std::string> send_date;  ///< Send date (ISO 8601 format)
        std::optional<int> send_type;          ///< Send type

        PtpSmsRequest() = default;
        PtpSmsRequest(const std::string& sender_number, const std::vector<SmsRecipient>& recipients)
            : sender_number(sender_number), recipients(recipients) {}
    };

    /**
     * @brief OTP SMS request model
     */
    struct OtpSmsRequest {
        std::string sender_number;   ///< Sender phone number
        std::string phone;           ///< Recipient phone number
        std::string message;         ///< Message content
        std::optional<std::string> message_id;    ///< Unique message identifier
        std::optional<std::string> send_date;     ///< Send date (ISO 8601 format)
        std::optional<int> send_type;             ///< Send type

        OtpSmsRequest() = default;
        OtpSmsRequest(const std::string& sender_number, const std::string& phone, const std::string& message)
            : sender_number(sender_number), phone(phone), message(message) {}
    };

    /**
     * @brief SMS status request model
     */
    struct SmsStatusRequest {
        std::vector<std::string> message_ids;  ///< List of message IDs to check

        SmsStatusRequest() = default;
        SmsStatusRequest(const std::vector<std::string>& message_ids)
            : message_ids(message_ids) {}
    };

} // namespace models
} // namespace niksms

#endif // NIKSMS_SMS_MODELS_H
