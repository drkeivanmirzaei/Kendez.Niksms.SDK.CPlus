@echo off
REM Build script for Kendez.NikSms C++ SDK
REM Version: 1.2.0

echo Building Kendez.NikSms C++ SDK...

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
echo Configuring with CMake...
cmake .. -DCMAKE_BUILD_TYPE=Release

REM Build the library
echo Building library...
cmake --build . --config Release

REM Build examples
echo Building examples...
cmake --build . --target examples --config Release

REM Run tests if requested
if "%1"=="--test" (
    echo Running tests...
    ctest --config Release
)

echo Build completed successfully!
echo.
echo To install the library:
echo   cmake --install . --config Release
echo.
echo To run examples:
echo   cd examples\Release
echo   rest_example.exe
echo   group_sms_example.exe
echo   ptp_sms_example.exe
echo   otp_sms_example.exe
echo   grpc_example.exe
echo   complete_example.exe
