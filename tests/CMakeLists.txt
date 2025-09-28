cmake_minimum_required(VERSION 3.16)

# Find the KendezNiksmsSDK package
find_package(KendezNiksmsSDK REQUIRED)

# Basic test
add_executable(basic_test basic_test.cpp)
target_link_libraries(basic_test KendezNiksmsSDK)

# Add test to CTest
add_test(NAME BasicTest COMMAND basic_test)
