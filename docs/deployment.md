# RoadEye v2 — Universal Deployment Guide

RoadEye v2 runs seamlessly across desktop PCs, laptops, and edge hardware using cross-platform installers or Docker containers.

## Target Platform Installation

### 1. Ubuntu 22.04 LTS (Primary ROS2 Execution)
```bash
git clone https://github.com/MOHAMMADARFATHWR/roadeye_models.git RoadEye
cd RoadEye
./scripts/install_linux.sh
./scripts/build.sh
./scripts/run.sh
```

### 2. Windows 11 (PowerShell / Native Execution)
```powershell
git clone https://github.com/MOHAMMADARFATHWR/roadeye_models.git RoadEye
cd RoadEye
.\scripts\install_windows.ps1
.\scripts\build.ps1
.\scripts\run.ps1
```

### 3. macOS (Apple Silicon M1/M2/M3 & Intel)
```bash
git clone https://github.com/MOHAMMADARFATHWR/roadeye_models.git RoadEye
cd RoadEye
./scripts/install_mac.sh
./scripts/build.sh
./scripts/run.sh
```

### 4. Docker Container Setup (All Platforms)
```bash
docker-compose -f docker/docker-compose.yml up --build
```

### 5. Raspberry Pi 5 & NVIDIA Jetson Orin Nano
- **Raspberry Pi 5**: Runs ARM64 ONNX CPU / OpenCV acceleration (12-15 FPS target).
- **Jetson Orin Nano**: Automatically selects **TensorRT + CUDA** ONNX provider for 30+ FPS real-time perception.
