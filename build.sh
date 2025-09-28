#!/bin/bash

# Build script for Kendez.NikSms C++ SDK
# Version: 1.2.0

set -e

echo "Building Kendez.NikSms C++ SDK..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the library
echo "Building library..."
make -j$(nproc)

# Build examples
echo "Building examples..."
make -j$(nproc) -C examples

# Run tests if enabled
if [ "$1" = "--test" ]; then
    echo "Running tests..."
    make test
fi

echo "Build completed successfully!"
echo ""
echo "To install the library:"
echo "  sudo make install"
echo ""
echo "To run examples:"
echo "  cd examples && ./rest_example"
echo "  cd examples && ./group_sms_example"
echo "  cd examples && ./ptp_sms_example"
echo "  cd examples && ./otp_sms_example"
echo "  cd examples && ./grpc_example"
echo "  cd examples && ./complete_example"
