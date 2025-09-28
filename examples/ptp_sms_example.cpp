/**
 * @file ptp_sms_example.cpp
 * @brief PTP (Point-to-Point) SMS usage example for Kendez.NikSms C++ SDK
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
    
    std::cout << "=== PTP SMS Example ===" << std::endl;
    
    // Prepare recipients with individual messages
    std::vector<niksms::models::SmsRecipient> recipients = {
        {"09123456789", "ptp_001", "سلام علی! کد تایید شما: 1234"},
        {"09123456790", "ptp_002", "سلام رضا! کد تایید شما: 5678"},
        {"09123456791", "ptp_003", "سلام مریم! کد تایید شما: 9012"}
    };
    
    // Create PTP SMS request
    niksms::models::PtpSmsRequest ptp_request(
        "50004001",    // Sender number
        recipients     // Recipients with individual messages
    );
    ptp_request.send_type = 1;
    
    // Send PTP SMS
    auto ptp_result = client.sendPtp(ptp_request);
    if (ptp_result.success) {
        std::cout << "PTP SMS sent successfully!" << std::endl;
        std::cout << "Total cost: " << ptp_result.total_cost.value_or(0) << std::endl;
        std::cout << "Success count: " << ptp_result.success_count.value_or(0) << std::endl;
        std::cout << "Failed count: " << ptp_result.failed_count.value_or(0) << std::endl;
        
        std::cout << "Message IDs:" << std::endl;
        for (const auto& msg_id : ptp_result.message_ids) {
            std::cout << "  - " << msg_id << std::endl;
        }
    } else {
        std::cout << "Failed to send PTP SMS: " << ptp_result.message << std::endl;
    }
    
    // Check status of sent messages
    if (!ptp_result.message_ids.empty()) {
        std::cout << "\n=== Checking Status ===" << std::endl;
        
        niksms::models::SmsStatusRequest status_request(ptp_result.message_ids);
        auto status_result = client.getSmsStatus(status_request);
        
        if (status_result.success) {
            for (const auto& status : status_result.statuses) {
                std::cout << "Message ID: " << status.message_id << " - Status: " << status.status << std::endl;
                if (status.description) {
                    std::cout << "  Description: " << *status.description << std::endl;
                }
            }
        } else {
            std::cout << "Failed to get status: " << status_result.message << std::endl;
        }
    }
    
    return 0;
}
