cmake_minimum_required(VERSION 3.16)

# Find the KendezNiksmsSDK package
find_package(KendezNiksmsSDK REQUIRED)

# Example 1: Basic REST usage
add_executable(rest_example rest_example.cpp)
target_link_libraries(rest_example KendezNiksmsSDK)

# Example 2: Group SMS
add_executable(group_sms_example group_sms_example.cpp)
target_link_libraries(group_sms_example KendezNiksmsSDK)

# Example 3: PTP SMS
add_executable(ptp_sms_example ptp_sms_example.cpp)
target_link_libraries(ptp_sms_example KendezNiksmsSDK)

# Example 4: OTP SMS
add_executable(otp_sms_example otp_sms_example.cpp)
target_link_libraries(otp_sms_example KendezNiksmsSDK)

# Example 5: gRPC example
add_executable(grpc_example grpc_example.cpp)
target_link_libraries(grpc_example KendezNiksmsSDK)

# Example 6: Complete example
add_executable(complete_example complete_example.cpp)
target_link_libraries(complete_example KendezNiksmsSDK)
