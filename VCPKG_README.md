# 📦 انتشار در vcpkg

این پروژه آماده انتشار در [vcpkg](https://vcpkg.io/) است - package manager محبوب C++.

## 🚀 نصب سریع

```bash
# نصب پکیج
vcpkg install kendez-niksms-sdk

# نصب با gRPC support
vcpkg install kendez-niksms-sdk[grpc]

# نصب با examples
vcpkg install kendez-niksms-sdk[examples]
```

## 📋 استفاده در پروژه

### CMakeLists.txt
```cmake
find_package(KendezNiksmsSDK CONFIG REQUIRED)
target_link_libraries(your_target KendezNiksmsSDK)
```

### مثال کد
```cpp
#include "niksms/niksms.h"
#include <iostream>

int main() {
    // REST Client
    niksms::NiksmsRestClient rest_client("YOUR_API_KEY");
    
    // gRPC Client (if grpc is available)
    niksms::NiksmsGrpcClient grpc_client("YOUR_API_KEY");
    
    // Send SMS
    niksms::models::SingleSmsRequest request(
        "50004001",
        "09123456789",
        "Hello from vcpkg!"
    );
    
    auto result = rest_client.sendSingle(request);
    if (result.success) {
        std::cout << "SMS sent successfully!" << std::endl;
    }
    
    return 0;
}
```

## 🔧 ویژگی‌ها

- ✅ **REST API Support** - کامل
- ✅ **gRPC Support** - اختیاری
- ✅ **Cross-platform** - Windows, Linux, macOS
- ✅ **Modern C++17** - Type-safe
- ✅ **Easy Integration** - با vcpkg

## 📁 ساختار فایل‌ها

```
Kendez.Niksms.SDK.CPlus/
├── vcpkg.json              # Package manifest
├── portfile.cmake          # Build instructions
├── CONTROL                 # Legacy control file
├── test_vcpkg.cpp         # Test file
├── VCPKG_GUIDE.md         # Detailed guide
└── scripts/               # Automation scripts
    ├── create_vcpkg_port.ps1
    └── create_vcpkg_port.sh
```

## 🛠️ مراحل انتشار

### 1. آماده‌سازی
```bash
# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap
./bootstrap-vcpkg.bat  # Windows
./bootstrap-vcpkg.sh   # Linux/macOS
```

### 2. تست محلی
```bash
# Test installation
./vcpkg install kendez-niksms-sdk

# Test with features
./vcpkg install kendez-niksms-sdk[grpc,examples]
```

### 3. ایجاد Pull Request
1. Fork کردن vcpkg repository
2. ایجاد branch جدید
3. اضافه کردن فایل‌های پکیج به `ports/kendez-niksms-sdk/`
4. تست و ایجاد PR

## 📊 Dependencies

| Package | Purpose | Required |
|---------|---------|----------|
| `curl` | HTTP client | ✅ Yes |
| `nlohmann-json` | JSON parsing | ✅ Yes |
| `grpc` | gRPC support | 🔄 Optional |
| `protobuf` | Protocol buffers | 🔄 Optional |

## 🎯 Features

### REST Client
- Send Single SMS
- Send Group SMS  
- Send PTP SMS
- Send OTP SMS
- Get Credit
- Get Panel Info
- Check SMS Status

### gRPC Client
- Same features as REST
- High-performance
- Binary protocol
- Streaming support

## 📚 مستندات

- [Complete Documentation](README.md)
- [API Reference](docs/api.md)
- [Examples](examples/)
- [Changelog](CHANGELOG.md)

## 🤝 مشارکت

1. Fork کنید
2. Branch ایجاد کنید (`git checkout -b feature/amazing-feature`)
3. Commit کنید (`git commit -m 'Add amazing feature'`)
4. Push کنید (`git push origin feature/amazing-feature`)
5. Pull Request ایجاد کنید

## 📄 License

MIT License - see [LICENSE](LICENSE) file for details.

## 🔗 Links

- [GitHub Repository](https://github.com/kendez/niksms-cpp-sdk)
- [vcpkg Package](https://vcpkg.io/ports/kendez-niksms-sdk)
- [Documentation](https://webservice.niksms.com)
- [Support](mailto:support@niksms.com)
