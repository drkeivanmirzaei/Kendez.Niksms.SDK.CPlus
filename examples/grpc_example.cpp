/**
 * @file grpc_example.cpp
 * @brief gRPC API usage example for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include <string>
#include <vector>
#include "niksms/niksms.h"

int main() {
    // Initialize the gRPC client
    niksms::NiksmsGrpcClient client("YOUR_API_KEY");
    
    std::cout << "=== gRPC API Example ===" << std::endl;
    
    // Example 1: Send single SMS
    std::cout << "\n--- Single SMS via gRPC ---" << std::endl;
    
    niksms::models::SingleSmsRequest single_request(
        "50004001",           // Sender number
        "09123456789",        // Recipient phone
        "سلام! این یک پیام تست از gRPC است."  // Message
    );
    single_request.message_id = "grpc_single_" + std::to_string(time(nullptr));
    single_request.send_type = 1;
    
    auto single_result = client.sendSingle(single_request);
    if (single_result.success) {
        std::cout << "✓ Single SMS sent successfully via gRPC!" << std::endl;
        std::cout << "  Message ID: " << single_result.message_id.value_or("N/A") << std::endl;
        std::cout << "  Cost: " << single_result.cost.value_or(0) << std::endl;
        std::cout << "  Status: " << single_result.status.value_or("N/A") << std::endl;
    } else {
        std::cout << "✗ Failed to send single SMS: " << single_result.message << std::endl;
    }
    
    // Example 2: Send group SMS
    std::cout << "\n--- Group SMS via gRPC ---" << std::endl;
    
    std::vector<niksms::models::SmsRecipient> group_recipients = {
        {"09123456789", "grpc_group_001"},
        {"09123456790", "grpc_group_002"},
        {"09123456791", "grpc_group_003"}
    };
    
    niksms::models::GroupSmsRequest group_request(
        "50004001",
        "پیام گروهی از gRPC - سلام به همه!",
        group_recipients
    );
    group_request.send_type = 1;
    
    auto group_result = client.sendGroup(group_request);
    if (group_result.success) {
        std::cout << "✓ Group SMS sent successfully via gRPC!" << std::endl;
        std::cout << "  Total cost: " << group_result.total_cost.value_or(0) << std::endl;
        std::cout << "  Success count: " << group_result.success_count.value_or(0) << std::endl;
        std::cout << "  Failed count: " << group_result.failed_count.value_or(0) << std::endl;
        std::cout << "  Message IDs:" << std::endl;
        for (const auto& msg_id : group_result.message_ids) {
            std::cout << "    - " << msg_id << std::endl;
        }
    } else {
        std::cout << "✗ Failed to send group SMS: " << group_result.message << std::endl;
    }
    
    // Example 3: Send PTP SMS
    std::cout << "\n--- PTP SMS via gRPC ---" << std::endl;
    
    std::vector<niksms::models::SmsRecipient> ptp_recipients = {
        {"09123456789", "grpc_ptp_001", "سلام علی! پیام شخصی از gRPC"},
        {"09123456790", "grpc_ptp_002", "سلام رضا! پیام شخصی از gRPC"},
        {"09123456791", "grpc_ptp_003", "سلام مریم! پیام شخصی از gRPC"}
    };
    
    niksms::models::PtpSmsRequest ptp_request(
        "50004001",
        ptp_recipients
    );
    ptp_request.send_type = 1;
    
    auto ptp_result = client.sendPtp(ptp_request);
    if (ptp_result.success) {
        std::cout << "✓ PTP SMS sent successfully via gRPC!" << std::endl;
        std::cout << "  Total cost: " << ptp_result.total_cost.value_or(0) << std::endl;
        std::cout << "  Success count: " << ptp_result.success_count.value_or(0) << std::endl;
    } else {
        std::cout << "✗ Failed to send PTP SMS: " << ptp_result.message << std::endl;
    }
    
    // Example 4: Send OTP SMS
    std::cout << "\n--- OTP SMS via gRPC ---" << std::endl;
    
    std::string otp_code = "1234";
    std::string otp_message = "کد تایید شما: " + otp_code + "\nاین کد از طریق gRPC ارسال شده است.";
    
    niksms::models::OtpSmsRequest otp_request(
        "50004001",
        "09123456789",
        otp_message
    );
    otp_request.message_id = "grpc_otp_" + std::to_string(time(nullptr));
    otp_request.send_type = 1;
    
    auto otp_result = client.sendOtp(otp_request);
    if (otp_result.success) {
        std::cout << "✓ OTP SMS sent successfully via gRPC!" << std::endl;
        std::cout << "  Message ID: " << otp_result.message_id.value_or("N/A") << std::endl;
        std::cout << "  Cost: " << otp_result.cost.value_or(0) << std::endl;
        std::cout << "  Status: " << otp_result.status.value_or("N/A") << std::endl;
    } else {
        std::cout << "✗ Failed to send OTP SMS: " << otp_result.message << std::endl;
    }
    
    // Example 5: Get account information
    std::cout << "\n--- Account Information via gRPC ---" << std::endl;
    
    auto credit_result = client.getCredit();
    if (credit_result.success) {
        std::cout << "✓ Credit retrieved via gRPC!" << std::endl;
        std::cout << "  Credit: " << credit_result.credit.value_or(0.0) << std::endl;
        std::cout << "  Currency: " << credit_result.currency.value_or("N/A") << std::endl;
    } else {
        std::cout << "✗ Failed to get credit: " << credit_result.message << std::endl;
    }
    
    auto panel_result = client.getPanelExpireDate();
    if (panel_result.success) {
        std::cout << "✓ Panel info retrieved via gRPC!" << std::endl;
        std::cout << "  Panel expires: " << panel_result.expire_date.value_or("N/A") << std::endl;
    } else {
        std::cout << "✗ Failed to get panel info: " << panel_result.message << std::endl;
    }
    
    // Example 6: Check SMS status
    std::cout << "\n--- SMS Status Check via gRPC ---" << std::endl;
    
    std::vector<std::string> message_ids = {
        single_result.message_id.value_or(""),
        "grpc_group_001",
        "grpc_group_002",
        "grpc_ptp_001",
        "grpc_otp_" + std::to_string(time(nullptr))
    };
    
    // Remove empty message IDs
    message_ids.erase(
        std::remove_if(message_ids.begin(), message_ids.end(),
            [](const std::string& id) { return id.empty(); }),
        message_ids.end()
    );
    
    if (!message_ids.empty()) {
        niksms::models::SmsStatusRequest status_request(message_ids);
        auto status_result = client.getSmsStatus(status_request);
        
        if (status_result.success) {
            std::cout << "✓ Status check completed via gRPC!" << std::endl;
            for (const auto& status : status_result.statuses) {
                std::cout << "  " << status.message_id << " -> " << status.status << std::endl;
            }
        } else {
            std::cout << "✗ Failed to check status: " << status_result.message << std::endl;
        }
    }
    
    // Example 7: gRPC client configuration
    std::cout << "\n--- gRPC Client Configuration ---" << std::endl;
    std::cout << "Current endpoint: " << client.getEndpoint() << std::endl;
    std::cout << "Current API type: " << client.getApiType() << std::endl;
    
    // Change configuration
    client.setApiType(2);  // OTP API type
    std::cout << "Changed API type to: " << client.getApiType() << std::endl;
    
    std::cout << "\n=== gRPC Example Completed ===" << std::endl;
    std::cout << "Thank you for using Kendez.NikSms C++ SDK with gRPC!" << std::endl;
    
    return 0;
}
