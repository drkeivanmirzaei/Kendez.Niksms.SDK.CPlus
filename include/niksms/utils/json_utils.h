/**
 * @file json_utils.h
 * @brief JSON utility functions for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_JSON_UTILS_H
#define NIKSMS_JSON_UTILS_H

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <nlohmann/json.hpp>

namespace niksms {
namespace utils {

    using json = nlohmann::json;

    /**
     * @brief JSON utility class for handling JSON operations
     */
    class JsonUtils {
    public:
        /**
         * @brief Convert a map to JSON string
         * @param data Map of key-value pairs
         * @return JSON string
         */
        static std::string mapToJson(const std::map<std::string, std::string>& data);

        /**
         * @brief Convert a map to JSON string (with mixed types)
         * @param data Map of key-value pairs with mixed types
         * @return JSON string
         */
        static std::string mapToJson(const std::map<std::string, json>& data);

        /**
         * @brief Parse JSON string to map
         * @param json_str JSON string
         * @return Map of key-value pairs
         */
        static std::map<std::string, std::string> jsonToMap(const std::string& json_str);

        /**
         * @brief Parse JSON string to JSON object
         * @param json_str JSON string
         * @return JSON object
         */
        static json parseJson(const std::string& json_str);

        /**
         * @brief Convert JSON object to string
         * @param json_obj JSON object
         * @return JSON string
         */
        static std::string jsonToString(const json& json_obj);

        /**
         * @brief Check if JSON contains a key
         * @param json_obj JSON object
         * @param key Key to check
         * @return True if key exists
         */
        static bool hasKey(const json& json_obj, const std::string& key);

        /**
         * @brief Get string value from JSON with default
         * @param json_obj JSON object
         * @param key Key to get
         * @param default_value Default value if key not found
         * @return String value
         */
        static std::string getString(const json& json_obj, const std::string& key, const std::string& default_value = "");

        /**
         * @brief Get integer value from JSON with default
         * @param json_obj JSON object
         * @param key Key to get
         * @param default_value Default value if key not found
         * @return Integer value
         */
        static int getInt(const json& json_obj, const std::string& key, int default_value = 0);

        /**
         * @brief Get double value from JSON with default
         * @param json_obj JSON object
         * @param key Key to get
         * @param default_value Default value if key not found
         * @return Double value
         */
        static double getDouble(const json& json_obj, const std::string& key, double default_value = 0.0);

        /**
         * @brief Get boolean value from JSON with default
         * @param json_obj JSON object
         * @param key Key to get
         * @param default_value Default value if key not found
         * @return Boolean value
         */
        static bool getBool(const json& json_obj, const std::string& key, bool default_value = false);

        /**
         * @brief Get array from JSON
         * @param json_obj JSON object
         * @param key Key to get
         * @return Vector of strings
         */
        static std::vector<std::string> getStringArray(const json& json_obj, const std::string& key);

        /**
         * @brief Create JSON object from map
         * @param data Map of key-value pairs
         * @return JSON object
         */
        static json createJsonObject(const std::map<std::string, std::string>& data);

        /**
         * @brief Create JSON object from map with mixed types
         * @param data Map of key-value pairs with mixed types
         * @return JSON object
         */
        static json createJsonObject(const std::map<std::string, json>& data);
    };

} // namespace utils
} // namespace niksms

#endif // NIKSMS_JSON_UTILS_H
