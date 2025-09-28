/**
 * @file http_utils.h
 * @brief HTTP utility functions for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_HTTP_UTILS_H
#define NIKSMS_HTTP_UTILS_H

#include <string>
#include <map>
#include <vector>
#include <memory>
#include <curl/curl.h>

namespace niksms {
namespace utils {

    /**
     * @brief HTTP response structure
     */
    struct HttpResponse {
        int status_code;                    ///< HTTP status code
        std::string body;                   ///< Response body
        std::map<std::string, std::string> headers;  ///< Response headers
        bool success;                       ///< Request success status

        HttpResponse() : status_code(0), success(false) {}
    };

    /**
     * @brief HTTP utility class for handling HTTP operations
     */
    class HttpUtils {
    public:
        /**
         * @brief Constructor
         */
        HttpUtils();

        /**
         * @brief Destructor
         */
        ~HttpUtils();

        /**
         * @brief Perform HTTP POST request
         * @param url Target URL
         * @param data POST data
         * @param headers Additional headers
         * @return HTTP response
         */
        HttpResponse post(const std::string& url, const std::string& data, 
                         const std::map<std::string, std::string>& headers = {});

        /**
         * @brief Perform HTTP GET request
         * @param url Target URL
         * @param headers Additional headers
         * @return HTTP response
         */
        HttpResponse get(const std::string& url, 
                        const std::map<std::string, std::string>& headers = {});

        /**
         * @brief Set timeout for requests
         * @param timeout_seconds Timeout in seconds
         */
        void setTimeout(int timeout_seconds);

        /**
         * @brief Set user agent
         * @param user_agent User agent string
         */
        void setUserAgent(const std::string& user_agent);

        /**
         * @brief Enable/disable SSL verification
         * @param verify True to verify SSL certificates
         */
        void setSslVerify(bool verify);

        /**
         * @brief URL encode a string
         * @param str String to encode
         * @return URL encoded string
         */
        static std::string urlEncode(const std::string& str);

        /**
         * @brief URL decode a string
         * @param str String to decode
         * @return URL decoded string
         */
        static std::string urlDecode(const std::string& str);

        /**
         * @brief Create query string from parameters
         * @param params Map of parameters
         * @return Query string
         */
        static std::string createQueryString(const std::map<std::string, std::string>& params);

    private:
        CURL* curl_;                        ///< CURL handle
        int timeout_seconds_;               ///< Request timeout
        std::string user_agent_;            ///< User agent string
        bool ssl_verify_;                   ///< SSL verification flag

        /**
         * @brief Initialize CURL handle
         */
        void initializeCurl();

        /**
         * @brief Cleanup CURL handle
         */
        void cleanupCurl();

        /**
         * @brief Static callback function for writing response data
         * @param contents Response data
         * @param size Size of each element
         * @param nmemb Number of elements
         * @param userp User data pointer
         * @return Number of bytes processed
         */
        static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);

        /**
         * @brief Static callback function for writing header data
         * @param contents Header data
         * @param size Size of each element
         * @param nmemb Number of elements
         * @param userp User data pointer
         * @return Number of bytes processed
         */
        static size_t headerCallback(void* contents, size_t size, size_t nmemb, void* userp);
    };

} // namespace utils
} // namespace niksms

#endif // NIKSMS_HTTP_UTILS_H
