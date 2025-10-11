# 🚀 راهنمای کامل انتشار در vcpkg

این راهنما تمام مراحل انتشار Kendez.NikSms C++ SDK در vcpkg را به صورت کامل توضیح می‌دهد.

## 📋 پیش‌نیازها

### 1. نصب Visual Studio
```bash
# دانلود و نصب Visual Studio 2022 Community (رایگان)
# https://visualstudio.microsoft.com/vs/community/
# یا Visual Studio Build Tools
```

### 2. نصب CMake
```bash
# دانلود از: https://cmake.org/download/
# یا با Chocolatey:
choco install cmake

# یا با vcpkg:
vcpkg install cmake
```

### 3. نصب Git
```bash
# دانلود از: https://git-scm.com/downloads
# یا با Chocolatey:
choco install git
```

## 🔧 مرحله 1: آماده‌سازی Repository

### 1.1 ایجاد GitHub Repository
```bash
# در GitHub.com یک repository جدید ایجاد کنید:
# Repository name: niksms-cpp-sdk
# Description: C++ SDK for Kendez.NikSms SMS Web Service (REST & gRPC)
# Public/Private: Public
# Initialize with README: No
```

### 1.2 Push کردن کد
```bash
cd Kendez.Niksms.SDK.CPlus

# اضافه کردن remote
git remote add origin https://github.com/YOUR_USERNAME/niksms-cpp-sdk.git

# Push کردن کد
git push -u origin main

# ایجاد tag
git tag v1.2.0
git push origin v1.2.0
```

## 🔧 مرحله 2: تست محلی با vcpkg

### 2.1 کلون کردن vcpkg
```bash
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
```

### 2.2 Bootstrap کردن vcpkg
```bash
# Windows
.\bootstrap-vcpkg.bat

# Linux/macOS
./bootstrap-vcpkg.sh
```

### 2.3 نصب وابستگی‌ها
```bash
# نصب پکیج‌های مورد نیاز
.\vcpkg.exe install curl grpc protobuf nlohmann-json --triplet=x64-windows

# یا برای Linux
./vcpkg install curl grpc protobuf nlohmann-json --triplet=x64-linux
```

### 2.4 اضافه کردن پکیج خودمان
```bash
# ایجاد پوشه پکیج
mkdir ports\kendez-niksms-sdk

# کپی کردن فایل‌ها
copy ..\Kendez.Niksms.SDK.CPlus\vcpkg.json ports\kendez-niksms-sdk\
copy ..\Kendez.Niksms.SDK.CPlus\portfile.cmake ports\kendez-niksms-sdk\
copy ..\Kendez.Niksms.SDK.CPlus\CONTROL ports\kendez-niksms-sdk\
```

### 2.5 تست پکیج
```bash
# تست نصب
.\vcpkg.exe install kendez-niksms-sdk --triplet=x64-windows

# تست با features
.\vcpkg.exe install kendez-niksms-sdk[grpc] --triplet=x64-windows
```

## 🔧 مرحله 3: ایجاد Pull Request در vcpkg

### 3.1 Fork کردن vcpkg
1. به https://github.com/Microsoft/vcpkg بروید
2. روی "Fork" کلیک کنید
3. Repository را clone کنید:
```bash
git clone https://github.com/YOUR_USERNAME/vcpkg.git
cd vcpkg
```

### 3.2 ایجاد branch جدید
```bash
git checkout -b add-kendez-niksms-sdk
```

### 3.3 اضافه کردن فایل‌های پکیج
```bash
# ایجاد پوشه پکیج
mkdir ports\kendez-niksms-sdk

# کپی کردن فایل‌ها
copy ..\Kendez.Niksms.SDK.CPlus\vcpkg.json ports\kendez-niksms-sdk\
copy ..\Kendez.Niksms.SDK.CPlus\portfile.cmake ports\kendez-niksms-sdk\
copy ..\Kendez.Niksms.SDK.CPlus\CONTROL ports\kendez-niksms-sdk\
```

### 3.4 به‌روزرسانی portfile.cmake
فایل `ports/kendez-niksms-sdk/portfile.cmake` را به این صورت به‌روزرسانی کنید:

```cmake
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO YOUR_USERNAME/niksms-cpp-sdk
    REF v1.2.0
    SHA512 [HASH]  # محاسبه شده توسط vcpkg
    HEAD_REF main
)

vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DBUILD_TESTS=OFF
        -DBUILD_EXAMPLES=OFF
)

vcpkg_cmake_build()
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(
    PACKAGE_NAME "KendezNiksmsSDK"
    CONFIG_PATH "lib/cmake/KendezNiksmsSDK"
)

file(INSTALL "${SOURCE_PATH}/LICENSE" 
     DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}" 
     RENAME copyright)
```

### 3.5 محاسبه SHA512 Hash
```bash
# دانلود source code
.\vcpkg.exe install kendez-niksms-sdk --triplet=x64-windows --dry-run

# یا دستی:
# دانلود ZIP از GitHub و محاسبه hash
```

### 3.6 Commit و Push
```bash
git add ports\kendez-niksms-sdk\
git commit -m "Add kendez-niksms-sdk port"
git push origin add-kendez-niksms-sdk
```

### 3.7 ایجاد Pull Request
1. به https://github.com/Microsoft/vcpkg بروید
2. روی "Compare & pull request" کلیک کنید
3. عنوان: "Add kendez-niksms-sdk port"
4. توضیحات:
```markdown
## Description
Add Kendez.NikSms C++ SDK port

## What does your PR do?
- Adds kendez-niksms-sdk port
- Supports REST and gRPC APIs
- Cross-platform support (Windows, Linux, macOS)
- Modern C++17 implementation

## Which triplets are supported/not supported?
- x64-windows ✅
- x64-linux ✅  
- x64-osx ✅

## Does your PR follow the [maintainer guide](https://github.com/Microsoft/vcpkg/blob/master/docs/maintainers/maintainer-guide.md)?
Yes

## Additional context
This is a C++ SDK for Kendez.NikSms SMS Web Service with both REST and gRPC support.
```

## 🔧 مرحله 4: پس از تایید PR

### 4.1 تست نهایی
```bash
# تست پکیج در vcpkg اصلی
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg.exe install kendez-niksms-sdk
```

### 4.2 مستندسازی
- README را به‌روزرسانی کنید
- مثال‌های استفاده اضافه کنید
- Changelog را به‌روزرسانی کنید

## 🎯 استفاده از پکیج

### نصب
```bash
vcpkg install kendez-niksms-sdk
```

### استفاده در CMakeLists.txt
```cmake
find_package(KendezNiksmsSDK CONFIG REQUIRED)
target_link_libraries(your_target KendezNiksmsSDK)
```

### مثال کد
```cpp
#include "niksms/niksms.h"

int main() {
    niksms::NiksmsRestClient client("YOUR_API_KEY");
    
    niksms::models::SingleSmsRequest request(
        "50004001",
        "09123456789",
        "Hello from vcpkg!"
    );
    
    auto result = client.sendSingle(request);
    if (result.success) {
        std::cout << "SMS sent successfully!" << std::endl;
    }
    
    return 0;
}
```

## 🚨 نکات مهم

1. **SHA512 Hash**: باید دقیق محاسبه شود
2. **Dependencies**: تمام وابستگی‌ها باید در vcpkg موجود باشند
3. **Cross-platform**: پکیج باید روی تمام پلتفرم‌ها کار کند
4. **Testing**: پکیج باید کاملاً تست شود
5. **Documentation**: مستندات باید کامل باشد

## 📞 پشتیبانی

اگر مشکلی داشتید:
- GitHub Issues در repository اصلی
- vcpkg GitHub Issues
- Email: support@niksms.com

## 🎉 نتیجه

پس از تایید PR، پکیج شما در vcpkg منتشر می‌شود و کاربران می‌توانند با دستور ساده `vcpkg install kendez-niksms-sdk` آن را نصب کنند!
