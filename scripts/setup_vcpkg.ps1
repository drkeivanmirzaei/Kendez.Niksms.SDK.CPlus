# PowerShell script to setup vcpkg and test the package
# Usage: .\setup_vcpkg.ps1

param(
    [string]$VcpkgPath = "..\vcpkg",
    [string]$GitHubUsername = "drkeivanmirzaei",
    [string]$Version = "1.2.0"
)

Write-Host "Setting up vcpkg for Kendez.NikSms C++ SDK" -ForegroundColor Green

# Check if vcpkg exists
if (-not (Test-Path $VcpkgPath)) {
    Write-Host "Cloning vcpkg..." -ForegroundColor Yellow
    git clone https://github.com/Microsoft/vcpkg.git $VcpkgPath
} else {
    Write-Host "vcpkg already exists" -ForegroundColor Green
}

# Bootstrap vcpkg
Write-Host "Bootstrapping vcpkg..." -ForegroundColor Yellow
Push-Location $VcpkgPath
try {
    .\bootstrap-vcpkg.bat
    Write-Host "vcpkg bootstrapped successfully" -ForegroundColor Green
} catch {
    Write-Host "Failed to bootstrap vcpkg: $($_.Exception.Message)" -ForegroundColor Red
    Pop-Location
    exit 1
}
Pop-Location

# Create port directory
$PortDir = Join-Path (Join-Path $VcpkgPath "ports") "kendez-niksms-sdk"
New-Item -ItemType Directory -Path $PortDir -Force | Out-Null

# Copy port files
Write-Host "Copying port files..." -ForegroundColor Yellow
Copy-Item "vcpkg.json" $PortDir -Force
Copy-Item "portfile.cmake" $PortDir -Force
# Note: We don't copy CONTROL file since we're using vcpkg.json (manifest mode)

# Create portfile.cmake for local testing
$PortfileContent = @'
# Portfile for Kendez.NikSms C++ SDK
# Version: 1.2.0

# Use local source for testing
set(SOURCE_PATH "${CURRENT_BUILDTREES_DIR}/src")

# Copy source files from current directory
file(GLOB_RECURSE SOURCE_FILES 
    "${CMAKE_CURRENT_LIST_DIR}/../../Kendez.Niksms.SDK.CPlus/src/*"
    "${CMAKE_CURRENT_LIST_DIR}/../../Kendez.Niksms.SDK.CPlus/include/*"
    "${CMAKE_CURRENT_LIST_DIR}/../../Kendez.Niksms.SDK.CPlus/CMakeLists.txt"
    "${CMAKE_CURRENT_LIST_DIR}/../../Kendez.Niksms.SDK.CPlus/LICENSE"
)

foreach(FILE ${SOURCE_FILES})
    file(RELATIVE_PATH REL_FILE "${CMAKE_CURRENT_LIST_DIR}/../../Kendez.Niksms.SDK.CPlus" ${FILE})
    get_filename_component(DIR "${REL_FILE}" DIRECTORY)
    file(MAKE_DIRECTORY "${SOURCE_PATH}/${DIR}")
    file(COPY "${FILE}" DESTINATION "${SOURCE_PATH}/${DIR}")
endforeach()

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure CMake
vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DBUILD_TESTS=OFF
        -DBUILD_EXAMPLES=OFF
    OPTIONS_DEBUG
        -DBUILD_TESTS=OFF
        -DBUILD_EXAMPLES=OFF
)

# Build the library
vcpkg_cmake_build()

# Install the library
vcpkg_cmake_install()

# Copy CMake config files
vcpkg_cmake_config_fixup(
    PACKAGE_NAME "KendezNiksmsSDK"
    CONFIG_PATH "lib/cmake/KendezNiksmsSDK"
)

# Remove duplicate files
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/share")

# Handle copyright
file(INSTALL "${SOURCE_PATH}/LICENSE" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}" RENAME copyright)

# Create usage file
file(WRITE "${CURRENT_PACKAGES_DIR}/share/${PORT}/usage" 
"# Kendez.NikSms C++ SDK

## Usage

```cmake
find_package(KendezNiksmsSDK CONFIG REQUIRED)
target_link_libraries(your_target KendezNiksmsSDK)
```

## Features

- REST API client
- gRPC client (optional)
- Modern C++17
- Cross-platform support

## Examples

See the examples directory for usage examples.

## Documentation

Visit https://webservice.niksms.com for full documentation.
")
'@

$PortfilePath = Join-Path $PortDir "portfile.cmake"
$PortfileContent | Set-Content $PortfilePath -Encoding UTF8

Write-Host "Port files copied and updated" -ForegroundColor Green

# Test the package
Write-Host "Testing the package..." -ForegroundColor Yellow

# Check if Visual Studio is available
$vsPaths = @(
    "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat",
    "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvarsall.bat",
    "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat",
    "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
)

$vsFound = $false
foreach ($path in $vsPaths) {
    if (Test-Path $path) {
        $vsFound = $true
        break
    }
}

if (-not $vsFound) {
    Write-Host "Visual Studio not found! Please install Visual Studio 2022 with C++ tools." -ForegroundColor Red
    Write-Host "Download from: https://visualstudio.microsoft.com/downloads/" -ForegroundColor Yellow
    Write-Host "Make sure to install the 'Desktop development with C++' workload." -ForegroundColor Yellow
    Write-Host "Skipping package test..." -ForegroundColor Yellow
} else {
    Push-Location $VcpkgPath
    try {
        # Try to install dependencies first
        Write-Host "Installing dependencies..." -ForegroundColor Cyan
        .\vcpkg.exe install curl nlohmann-json --triplet=x64-windows
        
        if ($LASTEXITCODE -eq 0) {
            # Test our package
            Write-Host "Installing kendez-niksms-sdk..." -ForegroundColor Cyan
            .\vcpkg.exe install kendez-niksms-sdk --triplet=x64-windows
            
            if ($LASTEXITCODE -eq 0) {
                Write-Host "Package test successful!" -ForegroundColor Green
            } else {
                Write-Host "Package test failed!" -ForegroundColor Red
            }
        } else {
            Write-Host "Failed to install dependencies. Check Visual Studio installation." -ForegroundColor Red
        }
    } catch {
        Write-Host "Error testing package: $($_.Exception.Message)" -ForegroundColor Red
        Write-Host "Make sure Visual Studio and CMake are installed" -ForegroundColor Yellow
    } finally {
        Pop-Location
    }
}

Write-Host ""
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "1. GitHub repository is ready: https://github.com/$GitHubUsername/Kendez.Niksms.SDK.CPlus" -ForegroundColor White
Write-Host "2. Update portfile.cmake with GitHub repository URL" -ForegroundColor White
Write-Host "3. Create pull request to vcpkg repository" -ForegroundColor White
Write-Host ""
Write-Host "See VCPKG_COMPLETE_GUIDE.md for detailed instructions" -ForegroundColor Cyan