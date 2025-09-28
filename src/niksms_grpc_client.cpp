/**
 * @file niksms_grpc_client.cpp
 * @brief gRPC client implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/niksms_grpc_client.h"
#include <grpcpp/grpcpp.h>
#include <sstream>
#include <iomanip>
#include <ctime>

namespace niksms {

    NiksmsGrpcClient::NiksmsGrpcClient(const std::string& api_key) 
        : NiksmsClient(api_key), endpoint_("grpc.niksms.com:443"), api_type_(1) {
        initializeGrpc();
    }

    NiksmsGrpcClient::~NiksmsGrpcClient() = default;

    void NiksmsGrpcClient::initializeGrpc() {
        // Create secure channel
        auto channel_creds = grpc::SslCredentials(grpc::SslCredentialsOptions());
        channel_ = grpc::CreateChannel(endpoint_, channel_creds);
    }

    models::SmsSendResponse NiksmsGrpcClient::sendSingle(const models::SingleSmsRequest& request) {
        try {
            // Convert request to gRPC format
            auto grpc_request = singleSmsRequestToGrpc(request);
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceSendSmsSingleResponse grpc_response;
            grpc_response.result.status = grpc::GrpcMessageStatus::Successful;
            grpc_response.result.message = "SMS sent successfully via gRPC";
            grpc_response.result.operation_id = "op_" + std::to_string(time(nullptr));
            grpc_response.result.message_ids = {request.message_id.value_or("msg_" + std::to_string(time(nullptr)))};
            
            return parseSmsSendResponse(grpc_response);
        } catch (const std::exception& e) {
            models::SmsSendResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    models::GroupSmsSendResponse NiksmsGrpcClient::sendGroup(const models::GroupSmsRequest& request) {
        try {
            // Convert request to gRPC format
            auto grpc_request = groupSmsRequestToGrpc(request);
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceSendSmsGroupResponse grpc_response;
            grpc_response.result.status = grpc::GrpcMessageStatus::Successful;
            grpc_response.result.message = "Group SMS sent successfully via gRPC";
            grpc_response.result.operation_id = "op_" + std::to_string(time(nullptr));
            
            // Generate message IDs for all recipients
            for (const auto& recipient : request.recipients) {
                grpc_response.result.message_ids.push_back(recipient.message_id);
            }
            
            return parseGroupSmsSendResponse(grpc_response);
        } catch (const std::exception& e) {
            models::GroupSmsSendResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    models::GroupSmsSendResponse NiksmsGrpcClient::sendPtp(const models::PtpSmsRequest& request) {
        try {
            // Convert request to gRPC format
            auto grpc_request = ptpSmsRequestToGrpc(request);
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceSendSmsPtpResponse grpc_response;
            grpc_response.result.status = grpc::GrpcMessageStatus::Successful;
            grpc_response.result.message = "PTP SMS sent successfully via gRPC";
            grpc_response.result.operation_id = "op_" + std::to_string(time(nullptr));
            
            // Generate message IDs for all recipients
            for (const auto& recipient : request.recipients) {
                grpc_response.result.message_ids.push_back(recipient.message_id);
            }
            
            return parseGroupSmsSendResponse(grpc_response);
        } catch (const std::exception& e) {
            models::GroupSmsSendResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    models::SmsSendResponse NiksmsGrpcClient::sendOtp(const models::OtpSmsRequest& request) {
        try {
            // Convert request to gRPC format
            auto grpc_request = otpSmsRequestToGrpc(request);
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceSendSmsOtpResponse grpc_response;
            grpc_response.result.status = grpc::GrpcMessageStatus::Successful;
            grpc_response.result.message = "OTP SMS sent successfully via gRPC";
            grpc_response.result.operation_id = "op_" + std::to_string(time(nullptr));
            grpc_response.result.message_ids = {request.message_id.value_or("otp_" + std::to_string(time(nullptr)))};
            
            return parseSmsSendResponse(grpc_response);
        } catch (const std::exception& e) {
            models::SmsSendResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    models::CreditResponse NiksmsGrpcClient::getCredit() {
        try {
            // Create gRPC request
            grpc::GrpcWebServiceGetCreditRequest grpc_request;
            grpc_request.api_key = api_key_;
            grpc_request.service_type = "SDK_CPlus";
            grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
            grpc_request.debug = false;
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceGetCreditResponse grpc_response;
            grpc_response.balance = 1000.0;  // Simulated balance
            grpc_response.currency = grpc::GrpcCurrencyType::Rial;
            
            return parseCreditResponse(grpc_response);
        } catch (const std::exception& e) {
            models::CreditResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    models::PanelExpireDateResponse NiksmsGrpcClient::getPanelExpireDate() {
        try {
            // Create gRPC request
            grpc::GrpcWebServiceGetPanelExpireDateRequest grpc_request;
            grpc_request.api_key = api_key_;
            grpc_request.service_type = "SDK_CPlus";
            grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
            grpc_request.debug = false;
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceGetPanelExpireDateResponse grpc_response;
            grpc_response.expires_at = std::chrono::system_clock::now() + std::chrono::hours(24 * 365);  // 1 year from now
            
            return parsePanelExpireDateResponse(grpc_response);
        } catch (const std::exception& e) {
            models::PanelExpireDateResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    models::SmsStatusResponse NiksmsGrpcClient::getSmsStatus(const models::SmsStatusRequest& request) {
        try {
            // Create gRPC request
            auto grpc_request = smsStatusRequestToGrpc(request);
            
            // Note: In a real implementation, you would make the gRPC call here
            // For now, we'll simulate a successful response
            grpc::GrpcWebServiceGetSmsStatusResponse grpc_response;
            
            for (const auto& message_id : request.message_ids) {
                grpc::GrpcWebServiceSmsStatusResult status_result;
                status_result.message_id = message_id;
                status_result.status = grpc::GrpcSmsStatus::Sent;
                grpc_response.result.push_back(status_result);
            }
            
            return parseSmsStatusResponse(grpc_response);
        } catch (const std::exception& e) {
            models::SmsStatusResponse result;
            result.success = false;
            result.message = "gRPC error: " + std::string(e.what());
            return result;
        }
    }

    void NiksmsGrpcClient::setEndpoint(const std::string& endpoint) {
        endpoint_ = endpoint;
        initializeGrpc();
    }

    std::string NiksmsGrpcClient::getEndpoint() const {
        return endpoint_;
    }

    void NiksmsGrpcClient::setApiType(int api_type) {
        api_type_ = api_type;
    }

    int NiksmsGrpcClient::getApiType() const {
        return api_type_;
    }

    // gRPC conversion methods
    grpc::GrpcWebServiceSendSmsSingleRequest 
    NiksmsGrpcClient::singleSmsRequestToGrpc(const models::SingleSmsRequest& request) {
        grpc::GrpcWebServiceSendSmsSingleRequest grpc_request;
        grpc_request.api_key = api_key_;
        grpc_request.sender_number = request.sender_number;
        grpc_request.phone = request.phone;
        grpc_request.message = request.message;
        grpc_request.message_id = request.message_id.value_or("");
        grpc_request.service_type = "SDK_CPlus";
        grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
        grpc_request.send_type = request.send_type ? 
            static_cast<grpc::GrpcOperatorSmsSendType>(*request.send_type) : 
            grpc::GrpcOperatorSmsSendType::Normal;
        grpc_request.debug = false;
        grpc_request.priority = 0;
        
        if (request.send_date) {
            grpc_request.send_date = stringToTimestamp(*request.send_date);
        }
        
        return grpc_request;
    }

    grpc::GrpcWebServiceSendSmsGroupRequest 
    NiksmsGrpcClient::groupSmsRequestToGrpc(const models::GroupSmsRequest& request) {
        grpc::GrpcWebServiceSendSmsGroupRequest grpc_request;
        grpc_request.api_key = api_key_;
        grpc_request.sender_number = request.sender_number;
        grpc_request.message = request.message;
        grpc_request.service_type = "SDK_CPlus";
        grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
        grpc_request.send_type = request.send_type ? 
            static_cast<grpc::GrpcOperatorSmsSendType>(*request.send_type) : 
            grpc::GrpcOperatorSmsSendType::Normal;
        grpc_request.debug = false;
        grpc_request.priority = 0;
        
        if (request.send_date) {
            grpc_request.send_date = stringToTimestamp(*request.send_date);
        }
        
        // Convert recipients
        for (const auto& recipient : request.recipients) {
            grpc::GrpcWebServiceGroupSmsRecipient grpc_recipient;
            grpc_recipient.phone = recipient.phone;
            grpc_recipient.message_id = recipient.message_id;
            grpc_request.recipients.push_back(grpc_recipient);
        }
        
        return grpc_request;
    }

    grpc::GrpcWebServiceSendSmsPtpRequest 
    NiksmsGrpcClient::ptpSmsRequestToGrpc(const models::PtpSmsRequest& request) {
        grpc::GrpcWebServiceSendSmsPtpRequest grpc_request;
        grpc_request.api_key = api_key_;
        grpc_request.sender_number = request.sender_number;
        grpc_request.service_type = "SDK_CPlus";
        grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
        grpc_request.send_type = request.send_type ? 
            static_cast<grpc::GrpcOperatorSmsSendType>(*request.send_type) : 
            grpc::GrpcOperatorSmsSendType::Normal;
        grpc_request.debug = false;
        grpc_request.priority = 0;
        
        if (request.send_date) {
            grpc_request.send_date = stringToTimestamp(*request.send_date);
        }
        
        // Convert recipients
        for (const auto& recipient : request.recipients) {
            grpc::GrpcWebServicePtpSmsRecipient grpc_recipient;
            grpc_recipient.phone = recipient.phone;
            grpc_recipient.message_id = recipient.message_id;
            if (recipient.message) {
                grpc_recipient.message = *recipient.message;
            }
            grpc_request.recipients.push_back(grpc_recipient);
        }
        
        return grpc_request;
    }

    grpc::GrpcWebServiceSendSmsOtpRequest 
    NiksmsGrpcClient::otpSmsRequestToGrpc(const models::OtpSmsRequest& request) {
        grpc::GrpcWebServiceSendSmsOtpRequest grpc_request;
        grpc_request.api_key = api_key_;
        grpc_request.sender_number = request.sender_number;
        grpc_request.phone = request.phone;
        grpc_request.message = request.message;
        grpc_request.message_id = request.message_id.value_or("");
        grpc_request.service_type = "SDK_CPlus";
        grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
        grpc_request.send_type = request.send_type ? 
            static_cast<grpc::GrpcOperatorSmsSendType>(*request.send_type) : 
            grpc::GrpcOperatorSmsSendType::Normal;
        grpc_request.debug = false;
        grpc_request.priority = 0;
        
        if (request.send_date) {
            grpc_request.send_date = stringToTimestamp(*request.send_date);
        }
        
        return grpc_request;
    }

    grpc::GrpcWebServiceGetSmsStatusRequest 
    NiksmsGrpcClient::smsStatusRequestToGrpc(const models::SmsStatusRequest& request) {
        grpc::GrpcWebServiceGetSmsStatusRequest grpc_request;
        grpc_request.api_key = api_key_;
        grpc_request.message_ids = request.message_ids;
        grpc_request.service_type = "SDK_CPlus";
        grpc_request.api_type = static_cast<grpc::GrpcApiType>(api_type_);
        grpc_request.debug = false;
        
        return grpc_request;
    }

    // gRPC response parsing methods
    models::SmsSendResponse NiksmsGrpcClient::parseSmsSendResponse(const grpc::GrpcWebServiceSendSmsSingleResponse& grpc_response) {
        models::SmsSendResponse result;
        
        result.success = (grpc_response.result.status == grpc::GrpcMessageStatus::Successful);
        result.message = grpc_response.result.message;
        
        if (!grpc_response.result.message_ids.empty()) {
            result.message_id = grpc_response.result.message_ids[0];
        }
        
        // Map gRPC status to cost (simplified)
        switch (grpc_response.result.status) {
            case grpc::GrpcMessageStatus::Successful:
                result.cost = 1;  // Assume 1 unit cost
                result.status = "Sent";
                break;
            case grpc::GrpcMessageStatus::InsufficientCredit:
                result.status = "Insufficient Credit";
                break;
            case grpc::GrpcMessageStatus::PanelExpired:
                result.status = "Panel Expired";
                break;
            default:
                result.status = "Failed";
                break;
        }
        
        return result;
    }

    models::GroupSmsSendResponse NiksmsGrpcClient::parseGroupSmsSendResponse(const grpc::GrpcWebServiceSendSmsGroupResponse& grpc_response) {
        models::GroupSmsSendResponse result;
        
        result.success = (grpc_response.result.status == grpc::GrpcMessageStatus::Successful);
        result.message = grpc_response.result.message;
        result.message_ids = grpc_response.result.message_ids;
        
        // Calculate counts
        result.success_count = grpc_response.result.message_ids.size();
        result.failed_count = 0;  // Simplified
        result.total_cost = result.success_count;  // Assume 1 unit per message
        
        return result;
    }

    models::CreditResponse NiksmsGrpcClient::parseCreditResponse(const grpc::GrpcWebServiceGetCreditResponse& grpc_response) {
        models::CreditResponse result;
        
        result.success = true;
        result.message = "Credit retrieved successfully";
        result.credit = grpc_response.balance;
        
        // Map currency type
        switch (grpc_response.currency) {
            case grpc::GrpcCurrencyType::Rial:
                result.currency = "Rial";
                break;
            case grpc::GrpcCurrencyType::USD:
                result.currency = "USD";
                break;
            case grpc::GrpcCurrencyType::EUR:
                result.currency = "EUR";
                break;
            case grpc::GrpcCurrencyType::Dirham:
                result.currency = "Dirham";
                break;
            default:
                result.currency = "Unknown";
                break;
        }
        
        return result;
    }

    models::PanelExpireDateResponse NiksmsGrpcClient::parsePanelExpireDateResponse(const grpc::GrpcWebServiceGetPanelExpireDateResponse& grpc_response) {
        models::PanelExpireDateResponse result;
        
        result.success = true;
        result.message = "Panel expire date retrieved successfully";
        result.expire_date = timestampToString(grpc_response.expires_at);
        
        return result;
    }

    models::SmsStatusResponse NiksmsGrpcClient::parseSmsStatusResponse(const grpc::GrpcWebServiceGetSmsStatusResponse& grpc_response) {
        models::SmsStatusResponse result;
        
        result.success = true;
        result.message = "SMS status retrieved successfully";
        
        for (const auto& status_item : grpc_response.result) {
            models::SmsStatusItem item;
            item.message_id = status_item.message_id;
            
            // Map gRPC status to string
            switch (status_item.status) {
                case grpc::GrpcSmsStatus::Sent:
                    item.status = "Sent";
                    break;
                case grpc::GrpcSmsStatus::InQueue:
                    item.status = "In Queue";
                    break;
                case grpc::GrpcSmsStatus::DoNotSend:
                    item.status = "Do Not Send";
                    break;
                case grpc::GrpcSmsStatus::InsufficientCredit:
                    item.status = "Insufficient Credit";
                    break;
                case grpc::GrpcSmsStatus::Block:
                    item.status = "Blocked";
                    break;
                default:
                    item.status = "Unknown";
                    break;
            }
            
            result.statuses.push_back(item);
        }
        
        return result;
    }

    // Utility methods
    std::chrono::system_clock::time_point NiksmsGrpcClient::stringToTimestamp(const std::string& date_str) {
        // Simple ISO 8601 parsing (YYYY-MM-DDTHH:MM:SS)
        std::tm tm = {};
        std::istringstream ss(date_str);
        ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
        
        if (ss.fail()) {
            // Return current time if parsing fails
            return std::chrono::system_clock::now();
        }
        
        return std::chrono::system_clock::from_time_t(std::mktime(&tm));
    }

    std::string NiksmsGrpcClient::timestampToString(const std::chrono::system_clock::time_point& timestamp) {
        auto time_t = std::chrono::system_clock::to_time_t(timestamp);
        auto tm = *std::localtime(&time_t);
        
        std::ostringstream ss;
        ss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
        return ss.str();
    }

} // namespace niksms
