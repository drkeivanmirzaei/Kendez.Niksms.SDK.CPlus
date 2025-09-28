/**
 * @file group_sms_example.cpp
 * @brief Group SMS usage example for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include <string>
#include <vector>
#include "niksms/niksms.h"

int main() {
    // Initialize the REST client
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    std::cout << "=== Group SMS Example ===" << std::endl;
    
    // Prepare recipients
    std::vector<niksms::models::SmsRecipient> recipients = {
        {"09123456789", "group_001"},
        {"09123456790", "group_002"},
        {"09123456791", "group_003"}
    };
    
    // Create group SMS request
    niksms::models::GroupSmsRequest group_request(
        "50004001",                    // Sender number
        "پیام گروهی برای همه کاربران",    // Message
        recipients                     // Recipients
    );
    group_request.send_type = 1;
    
    // Send group SMS
    auto group_result = client.sendGroup(group_request);
    if (group_result.success) {
        std::cout << "Group SMS sent successfully!" << std::endl;
        std::cout << "Total cost: " << group_result.total_cost.value_or(0) << std::endl;
        std::cout << "Success count: " << group_result.success_count.value_or(0) << std::endl;
        std::cout << "Failed count: " << group_result.failed_count.value_or(0) << std::endl;
        
        std::cout << "Message IDs:" << std::endl;
        for (const auto& msg_id : group_result.message_ids) {
            std::cout << "  - " << msg_id << std::endl;
        }
    } else {
        std::cout << "Failed to send group SMS: " << group_result.message << std::endl;
    }
    
    // Check status of sent messages
    if (!group_result.message_ids.empty()) {
        std::cout << "\n=== Checking Status ===" << std::endl;
        
        niksms::models::SmsStatusRequest status_request(group_result.message_ids);
        auto status_result = client.getSmsStatus(status_request);
        
        if (status_result.success) {
            for (const auto& status : status_result.statuses) {
                std::cout << "Message ID: " << status.message_id << " - Status: " << status.status << std::endl;
            }
        } else {
            std::cout << "Failed to get status: " << status_result.message << std::endl;
        }
    }
    
    return 0;
}
