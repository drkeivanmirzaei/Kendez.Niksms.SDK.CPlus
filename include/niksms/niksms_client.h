/**
 * @file niksms_client.h
 * @brief Main client interface for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_CLIENT_H
#define NIKSMS_CLIENT_H

#include <string>
#include <memory>
#include "models/sms_models.h"
#include "models/response_models.h"

namespace niksms {

    /**
     * @brief Main client interface for NikSms SDK
     */
    class NiksmsClient {
    public:
        /**
         * @brief Constructor
         * @param api_key API key for authentication
         */
        explicit NiksmsClient(const std::string& api_key);

        /**
         * @brief Destructor
         */
        virtual ~NiksmsClient() = default;

        /**
         * @brief Send single SMS
         * @param request Single SMS request
         * @return SMS send response
         */
        virtual models::SmsSendResponse sendSingle(const models::SingleSmsRequest& request) = 0;

        /**
         * @brief Send group SMS
         * @param request Group SMS request
         * @return Group SMS send response
         */
        virtual models::GroupSmsSendResponse sendGroup(const models::GroupSmsRequest& request) = 0;

        /**
         * @brief Send PTP (Point-to-Point) SMS
         * @param request PTP SMS request
         * @return Group SMS send response
         */
        virtual models::GroupSmsSendResponse sendPtp(const models::PtpSmsRequest& request) = 0;

        /**
         * @brief Send OTP SMS
         * @param request OTP SMS request
         * @return SMS send response
         */
        virtual models::SmsSendResponse sendOtp(const models::OtpSmsRequest& request) = 0;

        /**
         * @brief Get account credit
         * @return Credit response
         */
        virtual models::CreditResponse getCredit() = 0;

        /**
         * @brief Get panel expiration date
         * @return Panel expire date response
         */
        virtual models::PanelExpireDateResponse getPanelExpireDate() = 0;

        /**
         * @brief Get SMS status
         * @param request SMS status request
         * @return SMS status response
         */
        virtual models::SmsStatusResponse getSmsStatus(const models::SmsStatusRequest& request) = 0;

    protected:
        std::string api_key_;  ///< API key for authentication
    };

} // namespace niksms

#endif // NIKSMS_CLIENT_H
