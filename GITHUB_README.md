# 📦 Kendez.NikSms C++ SDK

[![vcpkg](https://img.shields.io/badge/vcpkg-available-blue.svg)](https://vcpkg.io/ports/kendez-niksms-sdk)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C++17](https://img.shields.io/badge/C++-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)](https://github.com/kendez/niksms-cpp-sdk)

Modern C++17 SDK for Kendez.NikSms SMS Web Service with REST and gRPC support.

## 🚀 Quick Start

### Install via vcpkg
```bash
vcpkg install kendez-niksms-sdk
```

### Use in your project
```cmake
find_package(KendezNiksmsSDK CONFIG REQUIRED)
target_link_libraries(your_target KendezNiksmsSDK)
```

### Example code
```cpp
#include "niksms/niksms.h"
#include <iostream>

int main() {
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    niksms::models::SingleSmsRequest request(
        "50004001",           // Sender
        "09123456789",        // Phone
        "Hello from C++!"     // Message
    );
    
    auto result = client.sendSingle(request);
    if (result.success) {
        std::cout << "SMS sent! ID: " << result.message_id.value_or("N/A") << std::endl;
    }
    
    return 0;
}
```

## ✨ Features

- 🔄 **REST API Support** - Complete REST client implementation
- ⚡ **gRPC Support** - High-performance gRPC client (optional)
- 📱 **All SMS Types** - Single, Group, PTP, OTP SMS
- 💳 **Account Management** - Credit, Panel info, Status checking
- 🛡️ **Type Safety** - Modern C++17 with optional types
- 🌍 **Cross-platform** - Windows, Linux, macOS support
- 📦 **Easy Integration** - Available via vcpkg package manager

## 📋 Requirements

- C++17 or later
- CMake 3.16+
- libcurl
- nlohmann/json
- gRPC (optional)
- protobuf (optional)

## 🛠️ Installation

### Method 1: vcpkg (Recommended)
```bash
vcpkg install kendez-niksms-sdk
```

### Method 2: From source
```bash
git clone https://github.com/kendez/niksms-cpp-sdk.git
cd niksms-cpp-sdk
mkdir build && cd build
cmake ..
make
sudo make install
```

## 📚 Documentation

- [Complete Documentation](README.md)
- [vcpkg Guide](VCPKG_GUIDE.md)
- [API Reference](docs/api.md)
- [Examples](examples/)

## 🎯 Usage Examples

### REST Client
```cpp
#include "niksms/niksms.h"

// Initialize client
niksms::NiksmsRestClient client("YOUR_API_KEY");

// Send single SMS
niksms::models::SingleSmsRequest request(
    "50004001",
    "09123456789",
    "Hello World!"
);
auto result = client.sendSingle(request);

// Send group SMS
std::vector<niksms::models::SmsRecipient> recipients = {
    {"09123456789", "msg_001"},
    {"09123456790", "msg_002"}
};
niksms::models::GroupSmsRequest group_request(
    "50004001",
    "Group message",
    recipients
);
auto group_result = client.sendGroup(group_request);

// Get credit
auto credit = client.getCredit();
```

### gRPC Client
```cpp
#include "niksms/niksms.h"

// Initialize gRPC client
niksms::NiksmsGrpcClient grpc_client("YOUR_API_KEY");

// Same API as REST client
auto result = grpc_client.sendSingle(request);
```

## 🔧 Configuration

### REST Client
```cpp
niksms::NiksmsRestClient client("YOUR_API_KEY");

// Set custom base URL
client.setBaseUrl("https://custom-api.example.com");

// Get current URL
std::string url = client.getBaseUrl();
```

### gRPC Client
```cpp
niksms::NiksmsGrpcClient client("YOUR_API_KEY");

// Set custom endpoint
client.setEndpoint("custom-grpc.example.com:443");

// Set API type
client.setApiType(2);  // OTP API type
```

## 🧪 Testing

```bash
# Run tests
mkdir build && cd build
cmake -DBUILD_TESTS=ON ..
make
ctest

# Run examples
./examples/rest_example
./examples/grpc_example
./examples/complete_example
```

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🔗 Links

- [Website](https://webservice.niksms.com)
- [Documentation](https://webservice.niksms.com/docs)
- [Support](mailto:support@niksms.com)
- [vcpkg Package](https://vcpkg.io/ports/kendez-niksms-sdk)

## 📊 Service Type

This SDK uses `SDK_CPlus` as the ServiceType identifier for API requests.

---

**Made with ❤️ by Kendez Team**
