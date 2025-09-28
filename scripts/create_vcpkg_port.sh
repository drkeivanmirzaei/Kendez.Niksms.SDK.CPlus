#!/bin/bash
# Bash script to create vcpkg port
# Usage: ./create_vcpkg_port.sh /path/to/vcpkg 1.2.0

set -e

VCPKG_PATH="$1"
VERSION="$2"
PORT_NAME="kendez-niksms-sdk"

if [ -z "$VCPKG_PATH" ] || [ -z "$VERSION" ]; then
    echo "Usage: $0 <vcpkg_path> <version>"
    echo "Example: $0 /home/user/vcpkg 1.2.0"
    exit 1
fi

echo "Creating vcpkg port for $PORT_NAME version $VERSION" | grep -E "Creating|version"

# Create port directory
PORT_DIR="$VCPKG_PATH/ports/$PORT_NAME"
mkdir -p "$PORT_DIR"

# Copy files
cp vcpkg.json "$PORT_DIR/"
echo "✓ Copied vcpkg.json"

cp portfile.cmake "$PORT_DIR/"
echo "✓ Copied portfile.cmake"

cp CONTROL "$PORT_DIR/"
echo "✓ Copied CONTROL"

# Update version in CONTROL
sed -i "s/Version: [0-9]\+\.[0-9]\+\.[0-9]\+/Version: $VERSION/" "$PORT_DIR/CONTROL"
echo "✓ Updated version in CONTROL to $VERSION"

# Test the port
echo "Testing the port..."
cd "$VCPKG_PATH"
if ./vcpkg install "$PORT_NAME" --triplet=x64-linux; then
    echo "✅ Port test successful!"
else
    echo "❌ Port test failed!"
    exit 1
fi

echo "Port created at: $PORT_DIR"
echo "Next steps:"
echo "1. Test the port thoroughly"
echo "2. Create a pull request to vcpkg repository"
echo "3. Wait for review and merge"
