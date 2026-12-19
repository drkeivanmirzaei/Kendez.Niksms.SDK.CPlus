/**
 * @file niksms_rest_client.cpp
 * @brief REST client implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/niksms_rest_client.h"
#include "niksms/utils/json_utils.h"
#include <sstream>

namespace niksms {

    NiksmsRestClient::NiksmsRestClient(const std::string& api_key) 
        : NiksmsClient(api_key), base_url_("https://webservice.niksms.com") {
        http_client_ = std::make_unique<utils::HttpUtils>();
    }

    models::SmsSendResponse NiksmsRestClient::sendSingle(const models::SingleSmsRequest& request) {
        try {
            std::string data = singleSmsRequestToJson(request);
            utils::HttpResponse response = makeRequest("sms/send/single", data);
            
            if (response.success) {
                return parseSmsSendResponse(response.body);
            } else {
                models::SmsSendResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::SmsSendResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    models::GroupSmsSendResponse NiksmsRestClient::sendGroup(const models::GroupSmsRequest& request) {
        try {
            std::string data = groupSmsRequestToJson(request);
            utils::HttpResponse response = makeRequest("sms/send/group", data);
            
            if (response.success) {
                return parseGroupSmsSendResponse(response.body);
            } else {
                models::GroupSmsSendResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::GroupSmsSendResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    models::GroupSmsSendResponse NiksmsRestClient::sendPtp(const models::PtpSmsRequest& request) {
        try {
            std::string data = ptpSmsRequestToJson(request);
            utils::HttpResponse response = makeRequest("sms/send/ptp", data);
            
            if (response.success) {
                return parseGroupSmsSendResponse(response.body);
            } else {
                models::GroupSmsSendResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::GroupSmsSendResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    models::SmsSendResponse NiksmsRestClient::sendOtp(const models::OtpSmsRequest& request) {
        try {
            std::string data = otpSmsRequestToJson(request);
            utils::HttpResponse response = makeRequest("sms/send/otp", data);
            
            if (response.success) {
                return parseSmsSendResponse(response.body);
            } else {
                models::SmsSendResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::SmsSendResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    models::CreditResponse NiksmsRestClient::getCredit() {
        try {
            std::map<std::string, utils::json> payload;
            payload["ApiKey"] = api_key_;
            payload["ServiceType"] = "SDK_CPlus";
            std::string data = utils::JsonUtils::serialize(payload);
            utils::HttpResponse response = makeRequest("panel/credit", data);
            
            if (response.success) {
                return parseCreditResponse(response.body);
            } else if (response.status_code == 429) {
                return models::CreditResponse(false, "RATE_LIMIT_EXCEEDED (HTTP 429): " + response.body);
            } else {
                models::CreditResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::CreditResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    models::PanelExpireDateResponse NiksmsRestClient::getPanelExpireDate() {
        try {
            std::map<std::string, utils::json> payload;
            payload["ApiKey"] = api_key_;
            payload["ServiceType"] = "SDK_CPlus";
            std::string data = utils::JsonUtils::serialize(payload);
            utils::HttpResponse response = makeRequest("panel/expire-date", data);
            
            if (response.success) {
                return parsePanelExpireDateResponse(response.body);
            } else if (response.status_code == 429) {
                return models::PanelExpireDateResponse(false, "RATE_LIMIT_EXCEEDED (HTTP 429): " + response.body);
            } else {
                models::PanelExpireDateResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::PanelExpireDateResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    models::SmsStatusResponse NiksmsRestClient::getSmsStatus(const models::SmsStatusRequest& request) {
        try {
            std::string data = smsStatusRequestToJson(request);
            utils::HttpResponse response = makeRequest("sms/status/niksms", data);
            
            if (response.success) {
                return parseSmsStatusResponse(response.body);
            } else {
                models::SmsStatusResponse result(false, "HTTP request failed: " + response.message);
                return result;
            }
        } catch (const std::exception& e) {
            models::SmsStatusResponse result(false, "Exception: " + std::string(e.what()));
            return result;
        }
    }

    void NiksmsRestClient::setBaseUrl(const std::string& base_url) {
        base_url_ = base_url;
    }

    std::string NiksmsRestClient::getBaseUrl() const {
        return base_url_;
    }

    utils::HttpResponse NiksmsRestClient::makeRequest(const std::string& path, const std::string& data) {
        std::string url = base_url_ + "/api/v1/web-service/" + path;
        
        std::map<std::string, std::string> headers;
        headers["Content-Type"] = "application/json";
        headers["Accept"] = "application/json";
        
        return http_client_->post(url, data, headers);
    }

    std::string NiksmsRestClient::singleSmsRequestToJson(const models::SingleSmsRequest& request) {
        std::map<std::string, utils::json> data;
        data["ApiKey"] = api_key_;
        data["ServiceType"] = "SDK_CPlus";
        data["SenderNumber"] = request.sender_number;
        data["Phone"] = request.phone;
        data["Message"] = request.message;
        
        if (request.message_id) {
            data["MessageId"] = *request.message_id;
        }
        if (request.send_date) {
            data["SendDate"] = *request.send_date;
        }
        if (request.send_type) {
            data["SendType"] = *request.send_type;
        }
        
        return utils::JsonUtils::mapToJson(data);
    }

    std::string NiksmsRestClient::groupSmsRequestToJson(const models::GroupSmsRequest& request) {
        std::map<std::string, utils::json> data;
        data["ApiKey"] = api_key_;
        data["ServiceType"] = "SDK_CPlus";
        data["SenderNumber"] = request.sender_number;
        data["Message"] = request.message;
        
        utils::json recipients = utils::json::array();
        for (const auto& recipient : request.recipients) {
            utils::json rec;
            rec["Phone"] = recipient.phone;
            rec["MessageId"] = recipient.message_id;
            recipients.push_back(rec);
        }
        data["Recipients"] = recipients;
        
        if (request.send_date) {
            data["SendDate"] = *request.send_date;
        }
        if (request.send_type) {
            data["SendType"] = *request.send_type;
        }
        
        return utils::JsonUtils::mapToJson(data);
    }

    std::string NiksmsRestClient::ptpSmsRequestToJson(const models::PtpSmsRequest& request) {
        std::map<std::string, utils::json> data;
        data["ApiKey"] = api_key_;
        data["ServiceType"] = "SDK_CPlus";
        data["SenderNumber"] = request.sender_number;
        
        utils::json recipients = utils::json::array();
        for (const auto& recipient : request.recipients) {
            utils::json rec;
            rec["Phone"] = recipient.phone;
            rec["MessageId"] = recipient.message_id;
            if (recipient.message) {
                rec["Message"] = *recipient.message;
            }
            recipients.push_back(rec);
        }
        data["Recipients"] = recipients;
        
        if (request.send_date) {
            data["SendDate"] = *request.send_date;
        }
        if (request.send_type) {
            data["SendType"] = *request.send_type;
        }
        
        return utils::JsonUtils::mapToJson(data);
    }

    std::string NiksmsRestClient::otpSmsRequestToJson(const models::OtpSmsRequest& request) {
        std::map<std::string, utils::json> data;
        data["ApiKey"] = api_key_;
        data["ServiceType"] = "SDK_CPlus";
        data["SenderNumber"] = request.sender_number;
        data["Phone"] = request.phone;
        data["Message"] = request.message;
        
        if (request.message_id) {
            data["MessageId"] = *request.message_id;
        }
        if (request.send_date) {
            data["SendDate"] = *request.send_date;
        }
        if (request.send_type) {
            data["SendType"] = *request.send_type;
        }
        
        return utils::JsonUtils::mapToJson(data);
    }

    std::string NiksmsRestClient::smsStatusRequestToJson(const models::SmsStatusRequest& request) {
        std::map<std::string, utils::json> data;
        data["ApiKey"] = api_key_;
        data["ServiceType"] = "SDK_CPlus";
        data["MessageIds"] = request.message_ids;
        
        return utils::JsonUtils::mapToJson(data);
    }

    models::SmsSendResponse NiksmsRestClient::parseSmsSendResponse(const std::string& json_str) {
        models::SmsSendResponse result;
        
        try {
            utils::json j = utils::JsonUtils::parseJson(json_str);
            
            result.success = utils::JsonUtils::getBool(j, "Success", false);
            result.message = utils::JsonUtils::getString(j, "Message", "");
            result.message_id = utils::JsonUtils::getString(j, "MessageId", "");
            result.cost = utils::JsonUtils::getInt(j, "Cost", 0);
            result.status = utils::JsonUtils::getString(j, "Status", "");
        } catch (const std::exception& e) {
            result.success = false;
            result.message = "JSON parsing error: " + std::string(e.what());
        }
        
        return result;
    }

    models::GroupSmsSendResponse NiksmsRestClient::parseGroupSmsSendResponse(const std::string& json_str) {
        models::GroupSmsSendResponse result;
        
        try {
            utils::json j = utils::JsonUtils::parseJson(json_str);
            
            result.success = utils::JsonUtils::getBool(j, "Success", false);
            result.message = utils::JsonUtils::getString(j, "Message", "");
            result.message_ids = utils::JsonUtils::getStringArray(j, "MessageIds");
            result.total_cost = utils::JsonUtils::getInt(j, "TotalCost", 0);
            result.success_count = utils::JsonUtils::getInt(j, "SuccessCount", 0);
            result.failed_count = utils::JsonUtils::getInt(j, "FailedCount", 0);
        } catch (const std::exception& e) {
            result.success = false;
            result.message = "JSON parsing error: " + std::string(e.what());
        }
        
        return result;
    }

    models::CreditResponse NiksmsRestClient::parseCreditResponse(const std::string& json_str) {
        models::CreditResponse result;
        
        try {
            utils::json j = utils::JsonUtils::parseJson(json_str);
            
            result.success = utils::JsonUtils::getBool(j, "Success", false);
            result.message = utils::JsonUtils::getString(j, "Message", "");
            result.credit = utils::JsonUtils::getDouble(j, "Credit", 0.0);
            result.currency = utils::JsonUtils::getString(j, "Currency", "");
        } catch (const std::exception& e) {
            result.success = false;
            result.message = "JSON parsing error: " + std::string(e.what());
        }
        
        return result;
    }

    models::PanelExpireDateResponse NiksmsRestClient::parsePanelExpireDateResponse(const std::string& json_str) {
        models::PanelExpireDateResponse result;
        
        try {
            utils::json j = utils::JsonUtils::parseJson(json_str);
            
            result.success = utils::JsonUtils::getBool(j, "Success", false);
            result.message = utils::JsonUtils::getString(j, "Message", "");
            result.expire_date = utils::JsonUtils::getString(j, "ExpireDate", "");
        } catch (const std::exception& e) {
            result.success = false;
            result.message = "JSON parsing error: " + std::string(e.what());
        }
        
        return result;
    }

    models::SmsStatusResponse NiksmsRestClient::parseSmsStatusResponse(const std::string& json_str) {
        models::SmsStatusResponse result;
        
        try {
            utils::json j = utils::JsonUtils::parseJson(json_str);
            
            result.success = utils::JsonUtils::getBool(j, "Success", false);
            result.message = utils::JsonUtils::getString(j, "Message", "");
            
            if (utils::JsonUtils::hasKey(j, "Statuses") && j["Statuses"].is_array()) {
                for (const auto& status_item : j["Statuses"]) {
                    models::SmsStatusItem item;
                    item.message_id = utils::JsonUtils::getString(status_item, "MessageId", "");
                    item.status = utils::JsonUtils::getString(status_item, "Status", "");
                    item.description = utils::JsonUtils::getString(status_item, "Description", "");
                    item.delivery_date = utils::JsonUtils::getString(status_item, "DeliveryDate", "");
                    result.statuses.push_back(item);
                }
            }
        } catch (const std::exception& e) {
            result.success = false;
            result.message = "JSON parsing error: " + std::string(e.what());
        }
        
        return result;
    }

} // namespace niksms
