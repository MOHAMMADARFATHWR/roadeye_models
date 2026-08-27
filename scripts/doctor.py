#!/usr/bin/env python3
import sys
import os
import platform
import shutil

def check_component(name, status, details=""):
    try:
        symbol = "[OK]" if status else "[FAIL]"
        print(f"{symbol:<6} {name:<30} {details}")
    except Exception:
        symbol = "[OK]" if status else "[FAIL]"
        print(f"{symbol:<6} {name:<30} {details}")
    return status

def main():
    print("==================================================")
    print("         RoadEye v2 System Diagnostic Doctor       ")
    print("==================================================")
    print(f"OS Platform     : {platform.system()} {platform.release()} ({platform.machine()})")
    print(f"Python Version  : {sys.version.split()[0]}")
    print("--------------------------------------------------")

    all_good = True

    # 1. Check Python Dependencies
    try:
        import onnxruntime as ort
        providers = ort.get_available_providers()
        all_good &= check_component("ONNX Runtime", True, f"Providers: {', '.join(providers)}")
    except ImportError:
        all_good &= check_component("ONNX Runtime", False, "Not installed (pip install onnxruntime)")

    try:
        import cv2
        all_good &= check_component("OpenCV", True, f"v{cv2.__version__}")
    except ImportError:
        all_good &= check_component("OpenCV", False, "Not installed (pip install opencv-python)")

    try:
        import yaml
        all_good &= check_component("PyYAML", True, f"v{yaml.__version__}")
    except ImportError:
        all_good &= check_component("PyYAML", False, "Not installed")

    # 2. Check Build & ROS Tools
    colcon_found = shutil.which("colcon") is not None
    check_component("Colcon Build Tool", colcon_found, "Found" if colcon_found else "Optional (Linux ROS2)")

    ros2_found = shutil.which("ros2") is not None
    check_component("ROS2 Environment", ros2_found, "Active" if ros2_found else "Not sourced or Windows native")

    # 3. Check Configurations
    configs_exist = os.path.exists("configs/camera.yaml") and os.path.exists("configs/detection.yaml")
    all_good &= check_component("Configuration Directory", configs_exist, "Found in ./configs")

    # 4. Check Models
    models_exist = os.path.exists("models/detection")
    all_good &= check_component("Models Directory", models_exist, "Found in ./models")

    print("--------------------------------------------------")
    if all_good:
        print("[SUCCESS] System Status: HEALTHY and ready for RoadEye v2 execution!")
    else:
        print("[NOTICE] System Status: Some components require setup. Run scripts/install_linux.sh or scripts/install_windows.ps1")
    print("==================================================")

if __name__ == "__main__":
    main()
