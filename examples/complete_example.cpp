/**
 * @file complete_example.cpp
 * @brief Complete usage example for Kendez.NikSms C++ SDK
 * @version 1.2.0
 * @author Kendez
 * @date 2024
 */

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include "niksms/niksms.h"

void printSeparator(const std::string& title) {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " " << title << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}

int main() {
    // Initialize the REST client
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    printSeparator("Kendez.NikSms C++ SDK Complete Example");
    
    // 1. Get account information
    printSeparator("Account Information");
    
    auto credit_result = client.getCredit();
    if (credit_result.success) {
        std::cout << "✓ Credit: " << credit_result.credit.value_or(0.0) << " " 
                  << credit_result.currency.value_or("Toman") << std::endl;
    } else {
        std::cout << "✗ Failed to get credit: " << credit_result.message << std::endl;
    }
    
    auto panel_result = client.getPanelExpireDate();
    if (panel_result.success) {
        std::cout << "✓ Panel expires: " << panel_result.expire_date.value_or("N/A") << std::endl;
    } else {
        std::cout << "✗ Failed to get panel info: " << panel_result.message << std::endl;
    }
    
    // 2. Send single SMS
    printSeparator("Single SMS");
    
    niksms::models::SingleSmsRequest single_request(
        "50004001",
        "09123456789",
        "سلام! این یک پیام تست از C++ SDK است."
    );
    single_request.message_id = "single_" + std::to_string(time(nullptr));
    single_request.send_type = 1;
    
    auto single_result = client.sendSingle(single_request);
    if (single_result.success) {
        std::cout << "✓ Single SMS sent successfully!" << std::endl;
        std::cout << "  Message ID: " << single_result.message_id.value_or("N/A") << std::endl;
        std::cout << "  Cost: " << single_result.cost.value_or(0) << std::endl;
    } else {
        std::cout << "✗ Failed to send single SMS: " << single_result.message << std::endl;
    }
    
    // 3. Send group SMS
    printSeparator("Group SMS");
    
    std::vector<niksms::models::SmsRecipient> group_recipients = {
        {"09123456789", "group_001"},
        {"09123456790", "group_002"},
        {"09123456791", "group_003"}
    };
    
    niksms::models::GroupSmsRequest group_request(
        "50004001",
        "پیام گروهی از C++ SDK - سلام به همه!",
        group_recipients
    );
    group_request.send_type = 1;
    
    auto group_result = client.sendGroup(group_request);
    if (group_result.success) {
        std::cout << "✓ Group SMS sent successfully!" << std::endl;
        std::cout << "  Total cost: " << group_result.total_cost.value_or(0) << std::endl;
        std::cout << "  Success: " << group_result.success_count.value_or(0) << std::endl;
        std::cout << "  Failed: " << group_result.failed_count.value_or(0) << std::endl;
    } else {
        std::cout << "✗ Failed to send group SMS: " << group_result.message << std::endl;
    }
    
    // 4. Send PTP SMS
    printSeparator("PTP SMS");
    
    std::vector<niksms::models::SmsRecipient> ptp_recipients = {
        {"09123456789", "ptp_001", "سلام علی! پیام شخصی برای شما."},
        {"09123456790", "ptp_002", "سلام رضا! پیام شخصی برای شما."},
        {"09123456791", "ptp_003", "سلام مریم! پیام شخصی برای شما."}
    };
    
    niksms::models::PtpSmsRequest ptp_request(
        "50004001",
        ptp_recipients
    );
    ptp_request.send_type = 1;
    
    auto ptp_result = client.sendPtp(ptp_request);
    if (ptp_result.success) {
        std::cout << "✓ PTP SMS sent successfully!" << std::endl;
        std::cout << "  Total cost: " << ptp_result.total_cost.value_or(0) << std::endl;
        std::cout << "  Success: " << ptp_result.success_count.value_or(0) << std::endl;
        std::cout << "  Failed: " << ptp_result.failed_count.value_or(0) << std::endl;
    } else {
        std::cout << "✗ Failed to send PTP SMS: " << ptp_result.message << std::endl;
    }
    
    // 5. Send OTP SMS
    printSeparator("OTP SMS");
    
    std::string otp_code = "1234";
    std::string otp_message = "کد تایید شما: " + otp_code + "\nاین کد تا 5 دقیقه معتبر است.";
    
    niksms::models::OtpSmsRequest otp_request(
        "50004001",
        "09123456789",
        otp_message
    );
    otp_request.message_id = "otp_" + std::to_string(time(nullptr));
    otp_request.send_type = 1;
    
    auto otp_result = client.sendOtp(otp_request);
    if (otp_result.success) {
        std::cout << "✓ OTP SMS sent successfully!" << std::endl;
        std::cout << "  Message ID: " << otp_result.message_id.value_or("N/A") << std::endl;
        std::cout << "  Cost: " << otp_result.cost.value_or(0) << std::endl;
    } else {
        std::cout << "✗ Failed to send OTP SMS: " << otp_result.message << std::endl;
    }
    
    // 6. Collect all message IDs for status check
    std::vector<std::string> all_message_ids;
    if (single_result.message_id) {
        all_message_ids.push_back(*single_result.message_id);
    }
    all_message_ids.insert(all_message_ids.end(), group_result.message_ids.begin(), group_result.message_ids.end());
    all_message_ids.insert(all_message_ids.end(), ptp_result.message_ids.begin(), ptp_result.message_ids.end());
    if (otp_result.message_id) {
        all_message_ids.push_back(*otp_result.message_id);
    }
    
    // 7. Check status of all messages
    if (!all_message_ids.empty()) {
        printSeparator("Status Check");
        
        // Wait a bit before checking status
        std::cout << "Waiting 3 seconds before checking status..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        
        niksms::models::SmsStatusRequest status_request(all_message_ids);
        auto status_result = client.getSmsStatus(status_request);
        
        if (status_result.success) {
            std::cout << "✓ Status check completed!" << std::endl;
            for (const auto& status : status_result.statuses) {
                std::cout << "  " << status.message_id << " -> " << status.status;
                if (status.description) {
                    std::cout << " (" << *status.description << ")";
                }
                std::cout << std::endl;
            }
        } else {
            std::cout << "✗ Failed to check status: " << status_result.message << std::endl;
        }
    }
    
    // 8. Final account information
    printSeparator("Final Account Information");
    
    auto final_credit = client.getCredit();
    if (final_credit.success) {
        std::cout << "✓ Final credit: " << final_credit.credit.value_or(0.0) << " " 
                  << final_credit.currency.value_or("Toman") << std::endl;
    }
    
    printSeparator("Example Completed");
    std::cout << "Thank you for using Kendez.NikSms C++ SDK!" << std::endl;
    
    return 0;
}
