/**
 * @file basic_test.cpp
 * @brief Basic test for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include <cassert>
#include "niksms/niksms.h"

int main() {
    std::cout << "Running basic tests for Kendez.NikSms C++ SDK..." << std::endl;
    
    // Test 1: Check version
    std::cout << "SDK Version: " << niksms::VERSION << std::endl;
    assert(std::string(niksms::VERSION) == "1.2.0");
    
    // Test 2: Check service type
    std::cout << "Service Type: " << niksms::SERVICE_TYPE << std::endl;
    assert(std::string(niksms::SERVICE_TYPE) == "SDK_CPlus");
    
    // Test 3: Test model creation
    niksms::models::SingleSmsRequest request(
        "50004001",
        "09123456789",
        "Test message"
    );
    assert(request.sender_number == "50004001");
    assert(request.phone == "09123456789");
    assert(request.message == "Test message");
    
    // Test 4: Test recipient creation
    niksms::models::SmsRecipient recipient("09123456789", "msg_001");
    assert(recipient.phone == "09123456789");
    assert(recipient.message_id == "msg_001");
    
    // Test 5: Test response creation
    niksms::models::SmsSendResponse response(true, "Success");
    assert(response.success == true);
    assert(response.message == "Success");
    
    std::cout << "All basic tests passed!" << std::endl;
    return 0;
}
