/**
 * @file niksms.h
 * @brief Main header file for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#ifndef NIKSMS_H
#define NIKSMS_H

#include "niksms_client.h"
#include "niksms_rest_client.h"
#include "niksms_grpc_client.h"
#include "models/sms_models.h"
#include "models/response_models.h"

/**
 * @namespace niksms
 * @brief Main namespace for Kendez.NikSms C++ SDK
 */
namespace niksms {

    /**
     * @brief SDK version information
     */
    constexpr const char* VERSION = "1.2.0";
    
    /**
     * @brief Service type identifier for C++ SDK
     */
    constexpr const char* SERVICE_TYPE = "SDK_CPlus";

} // namespace niksms

#endif // NIKSMS_H
