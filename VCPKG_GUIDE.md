# راهنمای انتشار در vcpkg / VCPKG Publishing Guide

این راهنما نحوه انتشار Kendez.NikSms C++ SDK در vcpkg را توضیح می‌دهد.

## مراحل انتشار

### 1. آماده‌سازی Repository

```bash
# ایجاد repository در GitHub
git init
git add .
git commit -m "Initial commit: Kendez.NikSms C++ SDK v1.2.0"
git branch -M main
git remote add origin https://github.com/kendez/niksms-cpp-sdk.git
git push -u origin main

# ایجاد tag برای نسخه
git tag v1.2.0
git push origin v1.2.0
```

### 2. تست محلی با vcpkg

```bash
# کلون کردن vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap vcpkg
./bootstrap-vcpkg.bat  # Windows
# یا
./bootstrap-vcpkg.sh   # Linux/macOS

# تست پکیج محلی
./vcpkg install kendez-niksms-sdk --triplet=x64-windows
```

### 3. ایجاد Pull Request در vcpkg

1. **Fork کردن vcpkg repository**
2. **ایجاد branch جدید**
   ```bash
   git checkout -b add-kendez-niksms-sdk
   ```

3. **اضافه کردن فایل‌های پکیج**
   ```
   ports/kendez-niksms-sdk/
   ├── vcpkg.json
   ├── portfile.cmake
   └── CONTROL
   ```

4. **تست پکیج**
   ```bash
   ./vcpkg install kendez-niksms-sdk
   ./vcpkg test kendez-niksms-sdk
   ```

5. **ایجاد Pull Request**

### 4. محتوای فایل‌های vcpkg

#### ports/kendez-niksms-sdk/vcpkg.json
```json
{
  "name": "kendez-niksms-sdk",
  "version": "1.2.0",
  "description": "C++ SDK for Kendez.NikSms SMS Web Service (REST & gRPC)",
  "homepage": "https://webservice.niksms.com",
  "license": "MIT",
  "supports": "windows & linux & osx",
  "dependencies": [
    "curl",
    "grpc",
    "protobuf",
    "nlohmann-json"
  ]
}
```

#### ports/kendez-niksms-sdk/portfile.cmake
```cmake
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO kendez/niksms-cpp-sdk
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

### 5. استفاده از پکیج

پس از انتشار، کاربران می‌توانند از پکیج استفاده کنند:

```bash
# نصب پکیج
vcpkg install kendez-niksms-sdk

# استفاده در CMakeLists.txt
find_package(KendezNiksmsSDK CONFIG REQUIRED)
target_link_libraries(your_target KendezNiksmsSDK)
```

### 6. مثال کامل استفاده

```cpp
#include "niksms/niksms.h"
#include <iostream>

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

## نکات مهم

1. **SHA512 Hash**: باید محاسبه شود و در portfile.cmake قرار گیرد
2. **Dependencies**: تمام وابستگی‌ها باید در vcpkg موجود باشند
3. **Cross-platform**: پکیج باید روی Windows، Linux و macOS کار کند
4. **Testing**: پکیج باید تست شود قبل از انتشار
5. **Documentation**: README و examples باید کامل باشند

## لینک‌های مفید

- [vcpkg Documentation](https://vcpkg.readthedocs.io/)
- [vcpkg Portfile Reference](https://vcpkg.readthedocs.io/en/latest/maintainers/portfile-reference/)
- [vcpkg GitHub](https://github.com/Microsoft/vcpkg)
- [Creating a Port](https://vcpkg.readthedocs.io/en/latest/maintainers/create-a-port/)
