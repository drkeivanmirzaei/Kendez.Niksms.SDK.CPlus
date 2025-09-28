/**
 * @file niksms_grpc_client.h
 * @brief gRPC client implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_GRPC_CLIENT_H
#define NIKSMS_GRPC_CLIENT_H

#include "niksms_client.h"
#include "grpc_types.h"
#include <grpcpp/grpcpp.h>
#include <memory>

namespace niksms {

    /**
     * @brief gRPC client implementation for NikSms SDK
     */
    class NiksmsGrpcClient : public NiksmsClient {
    public:
        /**
         * @brief Constructor
         * @param api_key API key for authentication
         */
        explicit NiksmsGrpcClient(const std::string& api_key);

        /**
         * @brief Destructor
         */
        ~NiksmsGrpcClient() override;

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
         * @brief Set gRPC endpoint
         * @param endpoint gRPC endpoint
         */
        void setEndpoint(const std::string& endpoint);

        /**
         * @brief Get current gRPC endpoint
         * @return gRPC endpoint
         */
        std::string getEndpoint() const;

        /**
         * @brief Set API type
         * @param api_type API type
         */
        void setApiType(int api_type);

        /**
         * @brief Get current API type
         * @return API type
         */
        int getApiType() const;

    private:
        std::string endpoint_;               ///< gRPC endpoint
        int api_type_;                       ///< API type
        std::shared_ptr<grpc::Channel> channel_;  ///< gRPC channel

        /**
         * @brief Initialize gRPC channel and stub
         */
        void initializeGrpc();

        /**
         * @brief Convert single SMS request to gRPC request
         * @param request Single SMS request
         * @return gRPC request
         */
        grpc::GrpcWebServiceSendSmsSingleRequest 
        singleSmsRequestToGrpc(const models::SingleSmsRequest& request);

        /**
         * @brief Convert group SMS request to gRPC request
         * @param request Group SMS request
         * @return gRPC request
         */
        grpc::GrpcWebServiceSendSmsGroupRequest 
        groupSmsRequestToGrpc(const models::GroupSmsRequest& request);

        /**
         * @brief Convert PTP SMS request to gRPC request
         * @param request PTP SMS request
         * @return gRPC request
         */
        grpc::GrpcWebServiceSendSmsPtpRequest 
        ptpSmsRequestToGrpc(const models::PtpSmsRequest& request);

        /**
         * @brief Convert OTP SMS request to gRPC request
         * @param request OTP SMS request
         * @return gRPC request
         */
        grpc::GrpcWebServiceSendSmsOtpRequest 
        otpSmsRequestToGrpc(const models::OtpSmsRequest& request);

        /**
         * @brief Convert SMS status request to gRPC request
         * @param request SMS status request
         * @return gRPC request
         */
        grpc::GrpcWebServiceGetSmsStatusRequest 
        smsStatusRequestToGrpc(const models::SmsStatusRequest& request);

        /**
         * @brief Parse SMS send response from gRPC response
         * @param grpc_response gRPC response
         * @return SMS send response
         */
        models::SmsSendResponse parseSmsSendResponse(const grpc::GrpcWebServiceSendSmsSingleResponse& grpc_response);

        /**
         * @brief Parse group SMS send response from gRPC response
         * @param grpc_response gRPC response
         * @return Group SMS send response
         */
        models::GroupSmsSendResponse parseGroupSmsSendResponse(const grpc::GrpcWebServiceSendSmsGroupResponse& grpc_response);

        /**
         * @brief Parse credit response from gRPC response
         * @param grpc_response gRPC response
         * @return Credit response
         */
        models::CreditResponse parseCreditResponse(const grpc::GrpcWebServiceGetCreditResponse& grpc_response);

        /**
         * @brief Parse panel expire date response from gRPC response
         * @param grpc_response gRPC response
         * @return Panel expire date response
         */
        models::PanelExpireDateResponse parsePanelExpireDateResponse(const grpc::GrpcWebServiceGetPanelExpireDateResponse& grpc_response);

        /**
         * @brief Parse SMS status response from gRPC response
         * @param grpc_response gRPC response
         * @return SMS status response
         */
        models::SmsStatusResponse parseSmsStatusResponse(const grpc::GrpcWebServiceGetSmsStatusResponse& grpc_response);

        /**
         * @brief Convert string to timestamp
         * @param date_str Date string in ISO format
         * @return Timestamp
         */
        std::chrono::system_clock::time_point stringToTimestamp(const std::string& date_str);

        /**
         * @brief Convert timestamp to string
         * @param timestamp Timestamp
         * @return Date string in ISO format
         */
        std::string timestampToString(const std::chrono::system_clock::time_point& timestamp);
    };

} // namespace niksms

#endif // NIKSMS_GRPC_CLIENT_H
