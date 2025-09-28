/**
 * @file niksms_client.cpp
 * @brief Main client interface implementation for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include "niksms/niksms_client.h"

namespace niksms {

    NiksmsClient::NiksmsClient(const std::string& api_key) : api_key_(api_key) {
    }

} // namespace niksms
