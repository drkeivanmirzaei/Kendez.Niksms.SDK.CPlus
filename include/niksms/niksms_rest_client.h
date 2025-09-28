/**
 * @file niksms_rest_client.h
 * @brief REST client implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_REST_CLIENT_H
#define NIKSMS_REST_CLIENT_H

#include "niksms_client.h"
#include "utils/http_utils.h"
#include "utils/json_utils.h"
#include <memory>

namespace niksms {

    /**
     * @brief REST client implementation for NikSms SDK
     */
    class NiksmsRestClient : public NiksmsClient {
    public:
        /**
         * @brief Constructor
         * @param api_key API key for authentication
         */
        explicit NiksmsRestClient(const std::string& api_key);

        /**
         * @brief Destructor
         */
        ~NiksmsRestClient() override = default;

        /**
         * @brief Send single SMS
         * @param request Single SMS request
         * @return SMS send response
         */
        models::SmsSendResponse sendSingle(const models::SingleSmsRequest& request) override;

        /**
         * @brief Send group SMS
         * @param request Group SMS request
         * @return Group SMS send response
         */
        models::GroupSmsSendResponse sendGroup(const models::GroupSmsRequest& request) override;

        /**
         * @brief Send PTP (Point-to-Point) SMS
         * @param request PTP SMS request
         * @return Group SMS send response
         */
        models::GroupSmsSendResponse sendPtp(const models::PtpSmsRequest& request) override;

        /**
         * @brief Send OTP SMS
         * @param request OTP SMS request
         * @return SMS send response
         */
        models::SmsSendResponse sendOtp(const models::OtpSmsRequest& request) override;

        /**
         * @brief Get account credit
         * @return Credit response
         */
        models::CreditResponse getCredit() override;

        /**
         * @brief Get panel expiration date
         * @return Panel expire date response
         */
        models::PanelExpireDateResponse getPanelExpireDate() override;

        /**
         * @brief Get SMS status
         * @param request SMS status request
         * @return SMS status response
         */
        models::SmsStatusResponse getSmsStatus(const models::SmsStatusRequest& request) override;

        /**
         * @brief Set base URL for REST API
         * @param base_url Base URL
         */
        void setBaseUrl(const std::string& base_url);

        /**
         * @brief Get current base URL
         * @return Base URL
         */
        std::string getBaseUrl() const;

    private:
        std::string base_url_;              ///< Base URL for REST API
        std::unique_ptr<utils::HttpUtils> http_client_;  ///< HTTP client

        /**
         * @brief Make HTTP POST request to API
         * @param path API path
         * @param data Request data
         * @return HTTP response
         */
        utils::HttpResponse makeRequest(const std::string& path, const std::string& data);

        /**
         * @brief Convert single SMS request to JSON
         * @param request Single SMS request
         * @return JSON string
         */
        std::string singleSmsRequestToJson(const models::SingleSmsRequest& request);

        /**
         * @brief Convert group SMS request to JSON
         * @param request Group SMS request
         * @return JSON string
         */
        std::string groupSmsRequestToJson(const models::GroupSmsRequest& request);

        /**
         * @brief Convert PTP SMS request to JSON
         * @param request PTP SMS request
         * @return JSON string
         */
        std::string ptpSmsRequestToJson(const models::PtpSmsRequest& request);

        /**
         * @brief Convert OTP SMS request to JSON
         * @param request OTP SMS request
         * @return JSON string
         */
        std::string otpSmsRequestToJson(const models::OtpSmsRequest& request);

        /**
         * @brief Convert SMS status request to JSON
         * @param request SMS status request
         * @return JSON string
         */
        std::string smsStatusRequestToJson(const models::SmsStatusRequest& request);

        /**
         * @brief Parse SMS send response from JSON
         * @param json_str JSON response string
         * @return SMS send response
         */
        models::SmsSendResponse parseSmsSendResponse(const std::string& json_str);

        /**
         * @brief Parse group SMS send response from JSON
         * @param json_str JSON response string
         * @return Group SMS send response
         */
        models::GroupSmsSendResponse parseGroupSmsSendResponse(const std::string& json_str);

        /**
         * @brief Parse credit response from JSON
         * @param json_str JSON response string
         * @return Credit response
         */
        models::CreditResponse parseCreditResponse(const std::string& json_str);

        /**
         * @brief Parse panel expire date response from JSON
         * @param json_str JSON response string
         * @return Panel expire date response
         */
        models::PanelExpireDateResponse parsePanelExpireDateResponse(const std::string& json_str);

        /**
         * @brief Parse SMS status response from JSON
         * @param json_str JSON response string
         * @return SMS status response
         */
        models::SmsStatusResponse parseSmsStatusResponse(const std::string& json_str);
    };

} // namespace niksms

#endif // NIKSMS_REST_CLIENT_H
