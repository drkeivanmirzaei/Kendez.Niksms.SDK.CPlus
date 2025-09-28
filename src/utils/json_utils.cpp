/**
 * @file json_utils.cpp
 * @brief JSON utility functions implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/utils/json_utils.h"
#include <sstream>

namespace niksms {
namespace utils {

    std::string JsonUtils::mapToJson(const std::map<std::string, std::string>& data) {
        json j;
        for (const auto& pair : data) {
            j[pair.first] = pair.second;
        }
        return j.dump();
    }

    std::string JsonUtils::mapToJson(const std::map<std::string, json>& data) {
        json j;
        for (const auto& pair : data) {
            j[pair.first] = pair.second;
        }
        return j.dump();
    }

    std::map<std::string, std::string> JsonUtils::jsonToMap(const std::string& json_str) {
        std::map<std::string, std::string> result;
        try {
            json j = json::parse(json_str);
            for (auto& item : j.items()) {
                if (item.value().is_string()) {
                    result[item.key()] = item.value().get<std::string>();
                }
            }
        } catch (const std::exception& e) {
            // Handle JSON parsing error
        }
        return result;
    }

    json JsonUtils::parseJson(const std::string& json_str) {
        try {
            return json::parse(json_str);
        } catch (const std::exception& e) {
            return json::object();
        }
    }

    std::string JsonUtils::jsonToString(const json& json_obj) {
        return json_obj.dump();
    }

    bool JsonUtils::hasKey(const json& json_obj, const std::string& key) {
        return json_obj.contains(key);
    }

    std::string JsonUtils::getString(const json& json_obj, const std::string& key, const std::string& default_value) {
        if (hasKey(json_obj, key) && json_obj[key].is_string()) {
            return json_obj[key].get<std::string>();
        }
        return default_value;
    }

    int JsonUtils::getInt(const json& json_obj, const std::string& key, int default_value) {
        if (hasKey(json_obj, key) && json_obj[key].is_number_integer()) {
            return json_obj[key].get<int>();
        }
        return default_value;
    }

    double JsonUtils::getDouble(const json& json_obj, const std::string& key, double default_value) {
        if (hasKey(json_obj, key) && json_obj[key].is_number()) {
            return json_obj[key].get<double>();
        }
        return default_value;
    }

    bool JsonUtils::getBool(const json& json_obj, const std::string& key, bool default_value) {
        if (hasKey(json_obj, key) && json_obj[key].is_boolean()) {
            return json_obj[key].get<bool>();
        }
        return default_value;
    }

    std::vector<std::string> JsonUtils::getStringArray(const json& json_obj, const std::string& key) {
        std::vector<std::string> result;
        if (hasKey(json_obj, key) && json_obj[key].is_array()) {
            for (const auto& item : json_obj[key]) {
                if (item.is_string()) {
                    result.push_back(item.get<std::string>());
                }
            }
        }
        return result;
    }

    json JsonUtils::createJsonObject(const std::map<std::string, std::string>& data) {
        json j;
        for (const auto& pair : data) {
            j[pair.first] = pair.second;
        }
        return j;
    }

    json JsonUtils::createJsonObject(const std::map<std::string, json>& data) {
        json j;
        for (const auto& pair : data) {
            j[pair.first] = pair.second;
        }
        return j;
    }

} // namespace utils
} // namespace niksms
