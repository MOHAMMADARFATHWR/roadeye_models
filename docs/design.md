# RoadEye v2 — Universal System Architecture & Modular Design

RoadEye v2 is structured into a production-grade, 7-layer modular architecture matching **Autoware** standards and portable across Linux, Windows, macOS, Raspberry Pi 5, and NVIDIA Jetson.

```mermaid
graph TB
    subgraph Layer1["Layer 1 — Hardware Abstraction Layer (HAL)"]
        HAL_Cam["Camera Plugins (ESP32-CAM, USB, RealSense, WebRTC)"]
        HAL_IMU["IMU Plugins (MPU6050, BNO055, ESP32, Phone)"]
        HAL_GPS["GPS Plugins (u-blox NEO-M8N, Android)"]
        HAL_OBD["OBD/CAN Plugins (ELM327, SocketCAN, TWAI)"]
    end

    subgraph Layer2["Layer 2 — Sensor Bridge Node"]
        Bridge["roadeye_sensor_bridge (C++17 Auto-Detection)"]
    end

    subgraph Layer3["Layer 3 — ONNX Perception Engine"]
        Perception["roadeye_perception (CUDA/TensorRT/OpenVINO/CoreML/CPU)"]
    end

    subgraph Layer4["Layer 4 — Spatial EKF Fusion"]
        Fusion["roadeye_sensor_fusion (Multi-Sensor EKF)"]
    end

    subgraph Layer5["Layer 5 — Autoware Interop"]
        Vehicle["roadeye_vehicle_interface (Vehicle Kinematics)"]
    end

    subgraph Layer6["Layer 6 — ADAS Decision Graph & Safety"]
        Decision["roadeye_decision_node (FCW, LDW, LKA, AEB, Potholes)"]
        Emergency["roadeye_emergency (SOS Crash Dispatcher)"]
    end

    subgraph Layer7["Layer 7 — Production Web Dashboard"]
        Dashboard["React 18 + Vite + WebRTC Dashboard"]
    end

    Layer1 --> Layer2
    Layer2 --> Layer3
    Layer2 --> Layer4
    Layer3 --> Layer4
    Layer4 --> Layer5
    Layer4 --> Layer6
    Layer6 --> Layer7
```

## Key Architectural Principles
- **Hardware Abstraction Layer (HAL)**: Decouples physical camera and sensor drivers via unified C++ interfaces (`CameraInterface`, `IMUInterface`, `GPSInterface`, `OBDInterface`) with auto-detection fallback.
- **Dynamic ONNX Provider Chain**: Dynamic fallback across `CUDA` $\rightarrow$ `TensorRT` $\rightarrow$ `OpenVINO` $\rightarrow$ `ROCm` $\rightarrow$ `CoreML` $\rightarrow$ `CPU`.
- **Pothole Severity Engine**: Integrates 2D YOLOv11 segmentation mask with MiDaS monocular depth estimation ($\text{Severity} = \text{Area} \times \text{Depth} \times \text{SpeedWeight}$).
- **Cross-Platform Compatibility**: Out-of-the-box support for Windows 11 PowerShell, Ubuntu 22.04 ROS2 Humble, macOS, and multi-arch Docker containers.
