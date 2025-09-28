# PowerShell script to create vcpkg port
# Usage: .\create_vcpkg_port.ps1 -VcpkgPath "C:\vcpkg" -Version "1.2.0"

param(
    [Parameter(Mandatory=$true)]
    [string]$VcpkgPath,
    
    [Parameter(Mandatory=$true)]
    [string]$Version,
    
    [string]$PortName = "kendez-niksms-sdk"
)

Write-Host "Creating vcpkg port for $PortName version $Version" -ForegroundColor Green

# Create port directory
$PortDir = Join-Path $VcpkgPath "ports" $PortName
New-Item -ItemType Directory -Path $PortDir -Force | Out-Null

# Copy vcpkg.json
Copy-Item "vcpkg.json" $PortDir -Force
Write-Host "✓ Copied vcpkg.json" -ForegroundColor Green

# Copy portfile.cmake
Copy-Item "portfile.cmake" $PortDir -Force
Write-Host "✓ Copied portfile.cmake" -ForegroundColor Green

# Copy CONTROL file
Copy-Item "CONTROL" $PortDir -Force
Write-Host "✓ Copied CONTROL" -ForegroundColor Green

# Update version in CONTROL
$ControlFile = Join-Path $PortDir "CONTROL"
$ControlContent = Get-Content $ControlFile
$ControlContent = $ControlContent -replace "Version: \d+\.\d+\.\d+", "Version: $Version"
$ControlContent | Set-Content $ControlFile

Write-Host "✓ Updated version in CONTROL to $Version" -ForegroundColor Green

# Test the port
Write-Host "Testing the port..." -ForegroundColor Yellow
Push-Location $VcpkgPath
try {
    .\vcpkg.exe install $PortName --triplet=x64-windows
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✅ Port test successful!" -ForegroundColor Green
    } else {
        Write-Host "❌ Port test failed!" -ForegroundColor Red
    }
} catch {
    Write-Host "❌ Error testing port: $($_.Exception.Message)" -ForegroundColor Red
} finally {
    Pop-Location
}

Write-Host "Port created at: $PortDir" -ForegroundColor Cyan
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "1. Test the port thoroughly" -ForegroundColor White
Write-Host "2. Create a pull request to vcpkg repository" -ForegroundColor White
Write-Host "3. Wait for review and merge" -ForegroundColor White
