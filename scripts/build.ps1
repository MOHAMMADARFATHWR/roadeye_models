# RoadEye v2 Universal PowerShell Build Script for Windows
$ErrorActionPreference = "Stop"

Write-Host "=== Building RoadEye v2 Stack (Windows) ===" -ForegroundColor Green

if (Test-Path "build") { Remove-Item -Recurse -Force "build" }
New-Item -ItemType Directory -Path "build" | Out-Null
Set-Location "build"

cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

Set-Location ".."
Write-Host "=== Build Completed Successfully! ===" -ForegroundColor Green
