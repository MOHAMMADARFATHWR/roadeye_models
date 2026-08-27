# RoadEye v2 Universal PowerShell Installer for Windows 11
$ErrorActionPreference = "Stop"

Write-Host "=== RoadEye v2 Universal Installer (Windows 11) ===" -ForegroundColor Green

# Check Python installation
if (-not (Get-Command "python" -ErrorAction SilentlyContinue)) {
    Write-Host "Python not found. Please install Python 3.10+ and re-run." -ForegroundColor Red
    exit 1
}

Write-Host "Installing Python dependencies (ONNX Runtime, OpenCV, PyYAML, WebSockets)..." -ForegroundColor Yellow
python -m pip install --upgrade pip
python -m pip install onnxruntime opencv-python numpy pyyaml matplotlib websockets flask

Write-Host "Downloading ONNX AI models..." -ForegroundColor Yellow
python scripts/download_models.py

Write-Host "=== RoadEye Windows Setup Completed Successfully! ===" -ForegroundColor Green
