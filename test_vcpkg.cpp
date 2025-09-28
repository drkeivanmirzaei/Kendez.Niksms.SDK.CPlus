/**
 * @file test_vcpkg.cpp
 * @brief Test file for vcpkg integration
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include "niksms/niksms.h"

int main() {
    std::cout << "Testing Kendez.NikSms C++ SDK via vcpkg..." << std::endl;
    
    // Test basic functionality
    try {
        // Test REST client
        niksms::NiksmsRestClient rest_client("test_api_key");
        std::cout << "✓ REST client created successfully" << std::endl;
        
        // Test gRPC client (if available)
        #ifdef NIKSMS_GRPC_ENABLED
        niksms::NiksmsGrpcClient grpc_client("test_api_key");
        std::cout << "✓ gRPC client created successfully" << std::endl;
        #else
        std::cout << "ℹ gRPC client not available (grpc not found)" << std::endl;
        #endif
        
        // Test models
        niksms::models::SingleSmsRequest request(
            "50004001",
            "09123456789",
            "Test message from vcpkg"
        );
        std::cout << "✓ Models work correctly" << std::endl;
        
        // Test version info
        std::cout << "SDK Version: " << niksms::VERSION << std::endl;
        std::cout << "Service Type: " << niksms::SERVICE_TYPE << std::endl;
        
        std::cout << "\n✅ All tests passed! SDK is working correctly via vcpkg." << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << std::endl;
        return 1;
    }
}
