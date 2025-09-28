/**
 * @file rest_example.cpp
 * @brief Basic REST API usage example for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include <string>
#include "niksms/niksms.h"

int main() {
    // Initialize the REST client
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    // Example 1: Send single SMS
    std::cout << "=== Single SMS Example ===" << std::endl;
    
    niksms::models::SingleSmsRequest single_request(
        "50004001",           // Sender number
        "09123456789",        // Recipient phone
        "سلام! این یک پیام تست است."  // Message
    );
    single_request.message_id = "unique_id_123";
    single_request.send_type = 1;
    
    auto single_result = client.sendSingle(single_request);
    if (single_result.success) {
        std::cout << "SMS sent successfully!" << std::endl;
        std::cout << "Message ID: " << single_result.message_id.value_or("N/A") << std::endl;
        std::cout << "Cost: " << single_result.cost.value_or(0) << std::endl;
    } else {
        std::cout << "Failed to send SMS: " << single_result.message << std::endl;
    }
    
    // Example 2: Get account credit
    std::cout << "\n=== Credit Information ===" << std::endl;
    
    auto credit_result = client.getCredit();
    if (credit_result.success) {
        std::cout << "Credit: " << credit_result.credit.value_or(0.0) << std::endl;
        std::cout << "Currency: " << credit_result.currency.value_or("N/A") << std::endl;
    } else {
        std::cout << "Failed to get credit: " << credit_result.message << std::endl;
    }
    
    // Example 3: Get panel expiration date
    std::cout << "\n=== Panel Information ===" << std::endl;
    
    auto panel_result = client.getPanelExpireDate();
    if (panel_result.success) {
        std::cout << "Panel expires: " << panel_result.expire_date.value_or("N/A") << std::endl;
    } else {
        std::cout << "Failed to get panel info: " << panel_result.message << std::endl;
    }
    
    // Example 4: Check SMS status
    std::cout << "\n=== SMS Status Check ===" << std::endl;
    
    std::vector<std::string> message_ids = {"unique_id_123"};
    niksms::models::SmsStatusRequest status_request(message_ids);
    
    auto status_result = client.getSmsStatus(status_request);
    if (status_result.success) {
        for (const auto& status : status_result.statuses) {
            std::cout << "Message ID: " << status.message_id << std::endl;
            std::cout << "Status: " << status.status << std::endl;
            if (status.description) {
                std::cout << "Description: " << *status.description << std::endl;
            }
        }
    } else {
        std::cout << "Failed to get status: " << status_result.message << std::endl;
    }
    
    return 0;
}
