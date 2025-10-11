# PowerShell script to create vcpkg pull request
# Usage: .\create_vcpkg_pr.ps1

param(
    [string]$VcpkgPath = "..\vcpkg",
    [string]$PackageName = "kendez-niksms-sdk",
    [string]$Version = "1.2.0"
)

Write-Host "Creating vcpkg pull request for $PackageName v$Version" -ForegroundColor Green

# Check if vcpkg exists
if (-not (Test-Path $VcpkgPath)) {
    Write-Host "vcpkg not found at $VcpkgPath" -ForegroundColor Red
    Write-Host "Please run setup_vcpkg.ps1 first" -ForegroundColor Yellow
    exit 1
}

# Check if we're in a git repository
if (-not (Test-Path ".git")) {
    Write-Host "Not in a git repository. Initializing..." -ForegroundColor Yellow
    git init
    git add .
    git commit -m "Initial commit for vcpkg port"
}

# Create a new branch for the vcpkg port
$BranchName = "vcpkg-$PackageName-$Version"
Write-Host "Creating branch: $BranchName" -ForegroundColor Yellow

try {
    git checkout -b $BranchName
} catch {
    Write-Host "Branch already exists or error creating branch" -ForegroundColor Yellow
}

# Copy port files to vcpkg
$PortDir = Join-Path (Join-Path $VcpkgPath "ports") $PackageName
Write-Host "Copying port files to: $PortDir" -ForegroundColor Yellow

# Create port directory
New-Item -ItemType Directory -Path $PortDir -Force | Out-Null

# Copy files
Copy-Item "vcpkg.json" $PortDir -Force
Copy-Item "portfile.cmake" $PortDir -Force

Write-Host "Port files copied successfully" -ForegroundColor Green

# Create commit
Write-Host "Creating commit..." -ForegroundColor Yellow
git add .
$CommitMessage = "Add $PackageName port v$Version

- Add vcpkg.json manifest
- Add portfile.cmake with build instructions
- Dependencies: curl, grpc, protobuf, nlohmann-json
- Supports Windows, Linux, macOS
- C++17 compatible

Homepage: https://webservice.niksms.com
Repository: https://github.com/drkeivanmirzaei/Kendez.Niksms.SDK.CPlus"

git commit -m $CommitMessage

Write-Host ""
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "1. Push the branch to your fork:" -ForegroundColor White
Write-Host "   git push origin $BranchName" -ForegroundColor Cyan
Write-Host ""
Write-Host "2. Create pull request at:" -ForegroundColor White
Write-Host "   https://github.com/Microsoft/vcpkg/compare" -ForegroundColor Cyan
Write-Host ""
Write-Host "3. Use this title:" -ForegroundColor White
Write-Host "   Add $PackageName port v$Version" -ForegroundColor Cyan
Write-Host ""
Write-Host "4. Use this description:" -ForegroundColor White
Write-Host $CommitMessage -ForegroundColor Cyan
Write-Host ""
Write-Host "See VCPKG_COMPLETE_GUIDE.md for detailed instructions" -ForegroundColor Yellow
