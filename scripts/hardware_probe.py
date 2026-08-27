#!/usr/bin/env python3
"""
RoadEye — Hardware Capability & Device Auto-Discovery Tool
Probes GPU acceleration (CUDA/TensorRT/OpenCV DNN), camera devices,
serial ports (GSM/OBD), and network interfaces.
Outputs launch parameters for ROS 2 launch system.
"""

import sys
import os
import glob
import json
import subprocess


def probe_gpu():
    has_cuda = False
    provider = "CPU"

    try:
        import torch
        if torch.cuda.is_available():
            has_cuda = True
            provider = f"CUDA ({torch.cuda.get_device_name(0)})"
    except ImportError:
        pass

    if not has_cuda:
        try:
            res = subprocess.run(["nvidia-smi"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            if res.returncode == 0:
                has_cuda = True
                provider = "CUDA (nvidia-smi detected)"
        except FileNotFoundError:
            pass

    return {
        "cuda_available": has_cuda,
        "execution_provider": provider
    }


def probe_cameras():
    cameras = glob.glob("/dev/video*")
    return {
        "camera_devices": cameras,
        "has_camera": len(cameras) > 0
    }


def probe_serials():
    serials = glob.glob("/dev/ttyUSB*") + glob.glob("/dev/ttyACM*") + glob.glob("/dev/ttyAMA*")
    gsm_port = "/dev/ttyUSB0" if "/dev/ttyUSB0" in serials else (serials[0] if serials else "/dev/ttyUSB0")
    return {
        "serial_ports": serials,
        "gsm_port": gsm_port,
        "has_serial": len(serials) > 0
    }


def main():
    gpu_info = probe_gpu()
    cam_info = probe_cameras()
    serial_info = probe_serials()

    report = {
        "system": {
            "platform": sys.platform,
            "gpu": gpu_info,
            "camera": cam_info,
            "serial": serial_info
        },
        "recommended_ros2_params": {
            "use_sim_camera": not cam_info["has_camera"],
            "use_sim_fallback": True,  # Keep fallback standby for loss of telemetry
            "sim_serial": not serial_info["has_serial"],
            "serial_port": serial_info["gsm_port"]
        }
    }

    if "--json" in sys.argv:
        print(json.dumps(report, indent=2))
    else:
        print("=== RoadEye Hardware Auto-Discovery Report ===")
        print(f"  Platform:           {report['system']['platform']}")
        print(f"  Execution Provider: {gpu_info['execution_provider']}")
        print(f"  Camera Devices:     {cam_info['camera_devices'] if cam_info['camera_devices'] else 'None (Sim camera recommended)'}")
        print(f"  Serial Ports:       {serial_info['serial_ports'] if serial_info['serial_ports'] else 'None (Sim GSM recommended)'}")
        print(f"  GSM Modem Port:     {serial_info['gsm_port']}")
        print("\nRecommended Launch Arguments:")
        for k, v in report['recommended_ros2_params'].items():
            print(f"  {k}:={v}")


if __name__ == "__main__":
    main()
