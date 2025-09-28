# Changelog

All notable changes to the Kendez.NikSms C++ SDK will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.2.0] - 2024-09-28

### Added
- Initial release of Kendez.NikSms C++ SDK
- REST API client implementation
- gRPC client framework (basic structure)
- Support for all SMS types:
  - Single SMS
  - Group SMS
  - PTP (Point-to-Point) SMS
  - OTP SMS
- Account management features:
  - Get credit information
  - Get panel expiration date
  - Check SMS status
- Modern C++17 implementation
- Comprehensive error handling
- Thread-safe design
- CMake build system
- Complete documentation in Persian and English
- Example applications for all features
- Unit tests framework
- Service type: SDK_CPlus

### Features
- **REST Client**: Full implementation with HTTP/HTTPS support
- **gRPC Client**: Basic framework (full implementation pending)
- **Models**: Complete data models for all SMS types
- **Utilities**: JSON and HTTP utility classes
- **Examples**: 5 comprehensive example applications
- **Documentation**: Complete README with usage examples
- **Build System**: CMake with cross-platform support
- **Testing**: Basic test framework

### Dependencies
- C++17 or later
- CMake 3.16+
- libcurl
- gRPC and Protobuf
- nlohmann/json

### Service Type
This SDK uses `SDK_CPlus` as the ServiceType identifier for API requests.
