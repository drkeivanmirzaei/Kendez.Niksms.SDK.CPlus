/**
 * @file otp_sms_example.cpp
 * @brief OTP SMS usage example for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include <string>
#include <random>
#include <sstream>
#include "niksms/niksms.h"

std::string generateOTP() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 9999);
    return std::to_string(dis(gen));
}

int main() {
    // Initialize the REST client
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    std::cout << "=== OTP SMS Example ===" << std::endl;
    
    // Generate OTP code
    std::string otp_code = generateOTP();
    std::cout << "Generated OTP: " << otp_code << std::endl;
    
    // Create OTP message
    std::string otp_message = "کد تایید شما: " + otp_code + "\nاین کد تا 5 دقیقه معتبر است.";
    
    // Create OTP SMS request
    niksms::models::OtpSmsRequest otp_request(
        "50004001",           // Sender number
        "09123456789",        // Recipient phone
        otp_message           // OTP message
    );
    otp_request.message_id = "otp_" + std::to_string(time(nullptr));
    otp_request.send_type = 1;
    
    // Send OTP SMS
    auto otp_result = client.sendOtp(otp_request);
    if (otp_result.success) {
        std::cout << "OTP SMS sent successfully!" << std::endl;
        std::cout << "Message ID: " << otp_result.message_id.value_or("N/A") << std::endl;
        std::cout << "Cost: " << otp_result.cost.value_or(0) << std::endl;
        std::cout << "Status: " << otp_result.status.value_or("N/A") << std::endl;
    } else {
        std::cout << "Failed to send OTP SMS: " << otp_result.message << std::endl;
        return 1;
    }
    
    // Check status of OTP message
    if (otp_result.message_id) {
        std::cout << "\n=== Checking OTP Status ===" << std::endl;
        
        std::vector<std::string> message_ids = {*otp_result.message_id};
        niksms::models::SmsStatusRequest status_request(message_ids);
        auto status_result = client.getSmsStatus(status_request);
        
        if (status_result.success) {
            for (const auto& status : status_result.statuses) {
                std::cout << "Message ID: " << status.message_id << std::endl;
                std::cout << "Status: " << status.status << std::endl;
                if (status.description) {
                    std::cout << "Description: " << *status.description << std::endl;
                }
                if (status.delivery_date) {
                    std::cout << "Delivery Date: " << *status.delivery_date << std::endl;
                }
            }
        } else {
            std::cout << "Failed to get status: " << status_result.message << std::endl;
        }
    }
    
    // Simulate user verification
    std::cout << "\n=== User Verification ===" << std::endl;
    std::cout << "Please enter the OTP code you received: ";
    std::string user_input;
    std::cin >> user_input;
    
    if (user_input == otp_code) {
        std::cout << "✓ OTP verification successful!" << std::endl;
    } else {
        std::cout << "✗ OTP verification failed!" << std::endl;
    }
    
    return 0;
}
