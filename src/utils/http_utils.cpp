/**
 * @file http_utils.cpp
 * @brief HTTP utility functions implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/utils/http_utils.h"
#include <sstream>
#include <algorithm>
#include <cctype>

namespace niksms {
namespace utils {

    HttpUtils::HttpUtils() : timeout_seconds_(30), ssl_verify_(true) {
        initializeCurl();
    }

    HttpUtils::~HttpUtils() {
        cleanupCurl();
    }

    void HttpUtils::initializeCurl() {
        curl_ = curl_easy_init();
        if (curl_) {
            curl_easy_setopt(curl_, CURLOPT_USERAGENT, "Kendez.NikSms C++ SDK/1.2.0");
            curl_easy_setopt(curl_, CURLOPT_TIMEOUT, timeout_seconds_);
            curl_easy_setopt(curl_, CURLOPT_SSL_VERIFYPEER, ssl_verify_ ? 1L : 0L);
            curl_easy_setopt(curl_, CURLOPT_SSL_VERIFYHOST, ssl_verify_ ? 2L : 0L);
            curl_easy_setopt(curl_, CURLOPT_FOLLOWLOCATION, 1L);
        }
    }

    void HttpUtils::cleanupCurl() {
        if (curl_) {
            curl_easy_cleanup(curl_);
            curl_ = nullptr;
        }
    }

    HttpResponse HttpUtils::post(const std::string& url, const std::string& data, 
                                const std::map<std::string, std::string>& headers) {
        HttpResponse response;
        
        if (!curl_) {
            response.success = false;
            response.message = "CURL not initialized";
            return response;
        }

        // Reset CURL handle
        curl_easy_reset(curl_);

        // Set URL
        curl_easy_setopt(curl_, CURLOPT_URL, url.c_str());

        // Set POST data
        curl_easy_setopt(curl_, CURLOPT_POSTFIELDS, data.c_str());
        curl_easy_setopt(curl_, CURLOPT_POSTFIELDSIZE, data.length());

        // Set headers
        struct curl_slist* header_list = nullptr;
        for (const auto& header : headers) {
            std::string header_str = header.first + ": " + header.second;
            header_list = curl_slist_append(header_list, header_str.c_str());
        }
        if (header_list) {
            curl_easy_setopt(curl_, CURLOPT_HTTPHEADER, header_list);
        }

        // Set callbacks
        curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &response.body);
        curl_easy_setopt(curl_, CURLOPT_HEADERFUNCTION, headerCallback);
        curl_easy_setopt(curl_, CURLOPT_HEADERDATA, &response.headers);

        // Perform request
        CURLcode res = curl_easy_perform(curl_);
        
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl_, CURLINFO_RESPONSE_CODE, &response.status_code);
            response.success = (response.status_code >= 200 && response.status_code < 300);
        } else {
            response.success = false;
            response.message = curl_easy_strerror(res);
        }

        // Cleanup headers
        if (header_list) {
            curl_slist_free_all(header_list);
        }

        return response;
    }

    HttpResponse HttpUtils::get(const std::string& url, 
                               const std::map<std::string, std::string>& headers) {
        HttpResponse response;
        
        if (!curl_) {
            response.success = false;
            response.message = "CURL not initialized";
            return response;
        }

        // Reset CURL handle
        curl_easy_reset(curl_);

        // Set URL
        curl_easy_setopt(curl_, CURLOPT_URL, url.c_str());

        // Set headers
        struct curl_slist* header_list = nullptr;
        for (const auto& header : headers) {
            std::string header_str = header.first + ": " + header.second;
            header_list = curl_slist_append(header_list, header_str.c_str());
        }
        if (header_list) {
            curl_easy_setopt(curl_, CURLOPT_HTTPHEADER, header_list);
        }

        // Set callbacks
        curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &response.body);
        curl_easy_setopt(curl_, CURLOPT_HEADERFUNCTION, headerCallback);
        curl_easy_setopt(curl_, CURLOPT_HEADERDATA, &response.headers);

        // Perform request
        CURLcode res = curl_easy_perform(curl_);
        
        if (res == CURLE_OK) {
            curl_easy_getinfo(curl_, CURLINFO_RESPONSE_CODE, &response.status_code);
            response.success = (response.status_code >= 200 && response.status_code < 300);
        } else {
            response.success = false;
            response.message = curl_easy_strerror(res);
        }

        // Cleanup headers
        if (header_list) {
            curl_slist_free_all(header_list);
        }

        return response;
    }

    void HttpUtils::setTimeout(int timeout_seconds) {
        timeout_seconds_ = timeout_seconds;
        if (curl_) {
            curl_easy_setopt(curl_, CURLOPT_TIMEOUT, timeout_seconds_);
        }
    }

    void HttpUtils::setUserAgent(const std::string& user_agent) {
        user_agent_ = user_agent;
        if (curl_) {
            curl_easy_setopt(curl_, CURLOPT_USERAGENT, user_agent_.c_str());
        }
    }

    void HttpUtils::setSslVerify(bool verify) {
        ssl_verify_ = verify;
        if (curl_) {
            curl_easy_setopt(curl_, CURLOPT_SSL_VERIFYPEER, ssl_verify_ ? 1L : 0L);
            curl_easy_setopt(curl_, CURLOPT_SSL_VERIFYHOST, ssl_verify_ ? 2L : 0L);
        }
    }

    std::string HttpUtils::urlEncode(const std::string& str) {
        if (!curl_) {
            return str;
        }
        
        char* encoded = curl_easy_escape(nullptr, str.c_str(), str.length());
        if (encoded) {
            std::string result(encoded);
            curl_free(encoded);
            return result;
        }
        return str;
    }

    std::string HttpUtils::urlDecode(const std::string& str) {
        if (!curl_) {
            return str;
        }
        
        char* decoded = curl_easy_unescape(nullptr, str.c_str(), str.length(), nullptr);
        if (decoded) {
            std::string result(decoded);
            curl_free(decoded);
            return result;
        }
        return str;
    }

    std::string HttpUtils::createQueryString(const std::map<std::string, std::string>& params) {
        std::stringstream ss;
        bool first = true;
        
        for (const auto& param : params) {
            if (!first) {
                ss << "&";
            }
            ss << urlEncode(param.first) << "=" << urlEncode(param.second);
            first = false;
        }
        
        return ss.str();
    }

    size_t HttpUtils::writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
        size_t total_size = size * nmemb;
        std::string* response_body = static_cast<std::string*>(userp);
        response_body->append(static_cast<char*>(contents), total_size);
        return total_size;
    }

    size_t HttpUtils::headerCallback(void* contents, size_t size, size_t nmemb, void* userp) {
        size_t total_size = size * nmemb;
        std::map<std::string, std::string>* headers = static_cast<std::map<std::string, std::string>*>(userp);
        
        std::string header_line(static_cast<char*>(contents), total_size);
        
        // Remove trailing newline
        if (!header_line.empty() && header_line.back() == '\n') {
            header_line.pop_back();
        }
        if (!header_line.empty() && header_line.back() == '\r') {
            header_line.pop_back();
        }
        
        // Parse header line
        size_t colon_pos = header_line.find(':');
        if (colon_pos != std::string::npos) {
            std::string key = header_line.substr(0, colon_pos);
            std::string value = header_line.substr(colon_pos + 1);
            
            // Trim whitespace
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            
            (*headers)[key] = value;
        }
        
        return total_size;
    }

} // namespace utils
} // namespace niksms
