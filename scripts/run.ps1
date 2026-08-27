# RoadEye v2 Universal PowerShell Runner for Windows
$ErrorActionPreference = "Stop"

Write-Host "=== Launching RoadEye v2 Stack (Windows) ===" -ForegroundColor Green

python scripts/doctor.py

Write-Host "Starting Web Dashboard..." -ForegroundColor Yellow
if (Test-Path "dashboard") {
    Start-Process -FilePath "npm" -ArgumentList "run dev" -WorkingDirectory "dashboard"
}

Write-Host "RoadEye v2 Node Running on Windows..." -ForegroundColor Green
