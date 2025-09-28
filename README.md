# niksms C++ SDK

این پکیج برای اتصال آسان به وب‌سرویس پیامک Kendez.NikSms (نسخه REST و gRPC) در C++ طراحی شده است.

This package provides an easy-to-use C++ SDK for connecting to the Kendez.NikSms SMS web service (REST & gRPC).

## نصب / Installation

### Prerequisites

- C++17 or later
- CMake 3.16 or later
- libcurl
- gRPC and Protobuf
- nlohmann/json

### Building from Source

```bash
git clone https://github.com/kendez/niksms-cpp-sdk.git
cd niksms-cpp-sdk
mkdir build && cd build
cmake ..
make
sudo make install
```

### Using with CMake

```cmake
find_package(KendezNiksmsSDK REQUIRED)
target_link_libraries(your_target KendezNiksmsSDK)
```

## ویژگی‌ها / Features

- اتصال به REST API و gRPC
- قابل استفاده در پروژه‌های مختلف C++
- استفاده از آدرس‌های ثابت و قابل اعتماد
- پشتیبانی از تمام متدهای ارسال پیامک (تکی، گروهی، PTP، OTP)
- دریافت وضعیت پیامک‌ها و اطلاعات پنل
- Modern C++17 features
- Thread-safe implementation
- Comprehensive error handling

## استفاده سریع / Quick Usage

### REST Example

```cpp
#include "niksms/niksms.h"
#include <iostream>

int main() {
    // Initialize REST client
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    // Send single SMS
    niksms::models::SingleSmsRequest request(
        "50004001",           // Sender number
        "09123456789",        // Recipient phone
        "کد تایید شما: 1234"   // Message
    );
    request.message_id = "unique_id_123";
    
    auto result = client.sendSingle(request);
    if (result.success) {
        std::cout << "SMS sent successfully!" << std::endl;
        std::cout << "Message ID: " << result.message_id.value_or("N/A") << std::endl;
    } else {
        std::cout << "Failed: " << result.message << std::endl;
    }
    
    return 0;
}
```

### gRPC Example

```cpp
#include "niksms/niksms.h"
#include <iostream>

int main() {
    // Initialize gRPC client
    niksms::NiksmsGrpcClient client("YOUR_API_KEY");
    
    // Send single SMS
    niksms::models::SingleSmsRequest request(
        "50004001",
        "09123456789",
        "کد تایید شما: 1234"
    );
    request.message_id = "grpc_msg_001";
    request.send_type = 1;
    
    auto result = client.sendSingle(request);
    if (result.success) {
        std::cout << "SMS sent successfully via gRPC!" << std::endl;
        std::cout << "Message ID: " << result.message_id.value_or("N/A") << std::endl;
        std::cout << "Cost: " << result.cost.value_or(0) << std::endl;
    } else {
        std::cout << "Failed: " << result.message << std::endl;
    }
    
    // Get credit via gRPC
    auto credit = client.getCredit();
    if (credit.success) {
        std::cout << "Credit: " << credit.credit.value_or(0.0) << std::endl;
    }
    
    return 0;
}
```

## مستندات کامل / Complete Documentation

### متدهای ارسال پیامک / SMS Sending Methods

#### 1. ارسال پیامک تکی / Send Single SMS

**REST:**
```cpp
niksms::NiksmsRestClient client("YOUR_API_KEY");

niksms::models::SingleSmsRequest request(
    "50004001",                    // Sender number
    "09123456789",                 // Recipient phone
    "سلام! این یک پیام تست است."     // Message
);
request.message_id = "unique_id_123";
request.send_date = "2024-01-01T10:30:00";
request.send_type = 1;

auto result = client.sendSingle(request);
if (result.success) {
    std::cout << "Success: " << result.message << std::endl;
    std::cout << "Message ID: " << result.message_id.value_or("N/A") << std::endl;
    std::cout << "Cost: " << result.cost.value_or(0) << std::endl;
}
```

**gRPC:**
```cpp
niksms::NiksmsGrpcClient client("YOUR_API_KEY");

niksms::models::SingleSmsRequest request(
    "50004001",
    "09123456789", 
    "سلام! این یک پیام تست است."
);
request.message_id = "unique_id_123";
request.send_type = 1;

auto result = client.sendSingle(request);
```

#### 2. ارسال پیامک گروهی / Send Group SMS

```cpp
// Prepare recipients
std::vector<niksms::models::SmsRecipient> recipients = {
    {"09123456789", "msg_001"},
    {"09123456790", "msg_002"},
    {"09123456791", "msg_003"}
};

niksms::models::GroupSmsRequest request(
    "50004001",                    // Sender number
    "پیام گروهی برای همه کاربران",    // Message
    recipients                     // Recipients
);
request.send_type = 1;

auto result = client.sendGroup(request);
if (result.success) {
    std::cout << "Group SMS sent!" << std::endl;
    std::cout << "Total cost: " << result.total_cost.value_or(0) << std::endl;
    std::cout << "Success count: " << result.success_count.value_or(0) << std::endl;
}
```

#### 3. ارسال PTP (هر نفر پیام متفاوت) / Send PTP SMS

```cpp
// Prepare recipients with individual messages
std::vector<niksms::models::SmsRecipient> recipients = {
    {"09123456789", "ptp_001", "سلام علی"},
    {"09123456790", "ptp_002", "سلام رضا"},
    {"09123456791", "ptp_003", "سلام مریم"}
};

niksms::models::PtpSmsRequest request(
    "50004001",    // Sender number
    recipients     // Recipients with individual messages
);
request.send_type = 1;

auto result = client.sendPtp(request);
```

#### 4. ارسال پیامک OTP / Send OTP SMS

```cpp
niksms::models::OtpSmsRequest request(
    "50004001",                    // Sender number
    "09123456789",                 // Recipient phone
    "کد تایید شما: 1234"           // OTP message
);
request.message_id = "otp_001";
request.send_type = 1;

auto result = client.sendOtp(request);
```

### متدهای دریافت اطلاعات / Information Methods

#### 1. دریافت اعتبار / Get Credit

```cpp
auto credit = client.getCredit();
if (credit.success) {
    std::cout << "Credit: " << credit.credit.value_or(0.0) << std::endl;
    std::cout << "Currency: " << credit.currency.value_or("N/A") << std::endl;
}
```

#### 2. دریافت تاریخ انقضای پنل / Get Panel Expire Date

```cpp
auto expire_date = client.getPanelExpireDate();
if (expire_date.success) {
    std::cout << "Panel expires: " << expire_date.expire_date.value_or("N/A") << std::endl;
}
```

#### 3. دریافت وضعیت پیامک‌ها / Get SMS Status

```cpp
std::vector<std::string> message_ids = {"msg_001", "msg_002", "msg_003"};
niksms::models::SmsStatusRequest request(message_ids);

auto status = client.getSmsStatus(request);
if (status.success) {
    for (const auto& status_item : status.statuses) {
        std::cout << "Message ID: " << status_item.message_id << std::endl;
        std::cout << "Status: " << status_item.status << std::endl;
        if (status_item.description) {
            std::cout << "Description: " << *status_item.description << std::endl;
        }
    }
}
```

## مثال کامل / Complete Example

```cpp
#include "niksms/niksms.h"
#include <iostream>
#include <vector>

int main() {
    // Initialize client
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    // 1. Send single SMS
    niksms::models::SingleSmsRequest single_request(
        "50004001",
        "09123456789",
        "سلام! این یک پیام تست از C++ SDK است."
    );
    single_request.message_id = "single_001";
    
    auto single_result = client.sendSingle(single_request);
    if (single_result.success) {
        std::cout << "Single SMS sent successfully!" << std::endl;
    }
    
    // 2. Send group SMS
    std::vector<niksms::models::SmsRecipient> recipients = {
        {"09123456789", "group_001"},
        {"09123456790", "group_002"}
    };
    
    niksms::models::GroupSmsRequest group_request(
        "50004001",
        "پیام گروهی از C++ SDK",
        recipients
    );
    
    auto group_result = client.sendGroup(group_request);
    if (group_result.success) {
        std::cout << "Group SMS sent successfully!" << std::endl;
    }
    
    // 3. Get credit
    auto credit = client.getCredit();
    if (credit.success) {
        std::cout << "Credit: " << credit.credit.value_or(0.0) << std::endl;
    }
    
    // 4. Check status
    std::vector<std::string> message_ids = {"single_001", "group_001", "group_002"};
    niksms::models::SmsStatusRequest status_request(message_ids);
    
    auto status = client.getSmsStatus(status_request);
    if (status.success) {
        for (const auto& status_item : status.statuses) {
            std::cout << status_item.message_id << " -> " << status_item.status << std::endl;
        }
    }
    
    return 0;
}
```

## مدیریت خطا / Error Handling

```cpp
#include "niksms/niksms.h"
#include <iostream>
#include <exception>

int main() {
    try {
        niksms::NiksmsRestClient client("YOUR_API_KEY");
        
        niksms::models::SingleSmsRequest request(
            "50004001",
            "09123456789",
            "پیام تست"
        );
        
        auto result = client.sendSingle(request);
        if (result.success) {
            std::cout << "Success: " << result.message << std::endl;
        } else {
            std::cout << "Error: " << result.message << std::endl;
            if (result.error_code) {
                std::cout << "Error Code: " << *result.error_code << std::endl;
            }
        }
        
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    
    return 0;
}
```

## Configuration

### REST Client Configuration

```cpp
niksms::NiksmsRestClient client("YOUR_API_KEY");

// Set custom base URL
client.setBaseUrl("https://custom-api.example.com");

// Get current base URL
std::string base_url = client.getBaseUrl();
```

### gRPC Client Configuration

```cpp
niksms::NiksmsGrpcClient client("YOUR_API_KEY");

// Set custom endpoint
client.setEndpoint("custom-grpc.example.com:443");

// Set API type
client.setApiType(2);

// Get current settings
std::string endpoint = client.getEndpoint();
int api_type = client.getApiType();
```

## Building Examples

```bash
cd examples
mkdir build && cd build
cmake ..
make

# Run examples
./rest_example
./group_sms_example
./ptp_sms_example
./otp_sms_example
./complete_example
```

## نکات مهم / Important Notes

1. **API Key**: کلید API خود را از پنل کاربری دریافت کنید
2. **شماره فرستنده**: شماره فرستنده باید از شماره‌های مجاز پنل شما باشد
3. **نوع ارسال**: مقادیر مختلف `send_type` برای انواع مختلف پیامک
4. **تاریخ ارسال**: فرمت تاریخ باید `YYYY-MM-DDTHH:MM:SS` باشد
5. **شناسه پیام**: برای پیگیری وضعیت پیامک‌ها، شناسه یکتا تعیین کنید
6. **Service Type**: این SDK از `SDK_CPlus` به عنوان ServiceType استفاده می‌کند

## Dependencies

- **libcurl**: HTTP client library
- **gRPC**: High-performance RPC framework
- **Protobuf**: Data serialization
- **nlohmann/json**: JSON parsing and generation

## پشتیبانی / Support

برای پشتیبانی و راهنمایی بیشتر با تیم فنی تماس بگیرید.
021-74552000

---

**نسخه / Version:** 1.2.0  
**آخرین به‌روزرسانی / Last Update:** 2024  
**Service Type:** SDK_CPlus
