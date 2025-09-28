cmake_minimum_required(VERSION 3.16)
project(KendezNiksmsSDK VERSION 1.2.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler-specific options
if(MSVC)
    add_compile_options(/W4)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find required packages
find_package(Threads REQUIRED)

# Find libcurl
find_package(CURL REQUIRED)

# Find nlohmann/json
find_package(nlohmann_json REQUIRED)

# Find gRPC and Protobuf (optional)
find_package(grpc QUIET)
find_package(Protobuf QUIET)

# Check if gRPC is available
if(grpc_FOUND AND Protobuf_FOUND)
    set(GRPC_AVAILABLE TRUE)
    message(STATUS "gRPC support enabled")
else()
    set(GRPC_AVAILABLE FALSE)
    message(STATUS "gRPC support disabled - grpc or protobuf not found")
endif()

# Find PkgConfig for gRPC (fallback)
if(GRPC_AVAILABLE)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(GRPC grpc++)
        pkg_check_modules(PROTOBUF protobuf)
    endif()
endif()

# Include directories
include_directories(include)
include_directories(${CURL_INCLUDE_DIRS})

if(GRPC_AVAILABLE)
    include_directories(${GRPC_INCLUDE_DIRS})
    include_directories(${PROTOBUF_INCLUDE_DIRS})
endif()

# Source files
set(SOURCES
    src/niksms_rest_client.cpp
    src/niksms_grpc_client.cpp
    src/niksms_client.cpp
    src/models/sms_models.cpp
    src/models/response_models.cpp
    src/utils/json_utils.cpp
    src/utils/http_utils.cpp
)

# Header files
set(HEADERS
    include/niksms/niksms_rest_client.h
    include/niksms/niksms_grpc_client.h
    include/niksms/niksms_client.h
    include/niksms/models/sms_models.h
    include/niksms/models/response_models.h
    include/niksms/utils/json_utils.h
    include/niksms/utils/http_utils.h
    include/niksms/niksms.h
)

# Create the library
add_library(${PROJECT_NAME} STATIC ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    ${CURL_LIBRARIES}
    nlohmann_json::nlohmann_json
    Threads::Threads
)

# Add gRPC libraries if available
if(GRPC_AVAILABLE)
    target_link_libraries(${PROJECT_NAME}
        ${GRPC_LIBRARIES}
        ${PROTOBUF_LIBRARIES}
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE NIKSMS_GRPC_ENABLED)
endif()

# Compiler definitions
target_compile_definitions(${PROJECT_NAME} PRIVATE
    NIKSMS_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    NIKSMS_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    NIKSMS_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

# Install configuration
install(TARGETS ${PROJECT_NAME}
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)

# Examples
add_subdirectory(examples)

# Tests (optional)
option(BUILD_TESTS "Build tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Package configuration
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/KendezNiksmsSDKConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/KendezNiksmsSDKConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/KendezNiksmsSDKConfig.cmake"
    INSTALL_DESTINATION lib/cmake/KendezNiksmsSDK
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/KendezNiksmsSDKConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/KendezNiksmsSDKConfigVersion.cmake"
    DESTINATION lib/cmake/KendezNiksmsSDK
)
)