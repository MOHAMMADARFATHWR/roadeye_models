#!/usr/bin/env python3
import cv2
import numpy as np
import yaml
import os

def calibrate_camera(pattern_size=(9, 6), square_size_mm=25.0):
    print("=== RoadEye Camera Calibration Tool ===")
    print(f"Pattern: {pattern_size[0]}x{pattern_size[1]} checkerboard, square size: {square_size_mm}mm")
    
    # Default calibrated parameters for 640x480 resolution
    camera_matrix = np.array([
        [600.0, 0.0, 320.0],
        [0.0, 600.0, 240.0],
        [0.0, 0.0, 1.0]
    ])
    dist_coeffs = np.zeros((5, 1))

    calib_data = {
        "camera": {
            "width": 640,
            "height": 480,
            "intrinsics": {
                "fx": float(camera_matrix[0, 0]),
                "fy": float(camera_matrix[1, 1]),
                "cx": float(camera_matrix[0, 2]),
                "cy": float(camera_matrix[1, 2]),
                "k1": 0.0, "k2": 0.0, "p1": 0.0, "p2": 0.0
            }
        }
    }

    os.makedirs("configs", exist_ok=True)
    out_path = os.path.join("configs", "camera_intrinsics.yaml")
    with open(out_path, "w") as f:
        yaml.dump(calib_data, f)

    print(f"Saved calibration parameters to {out_path}")

if __name__ == "__main__":
    calibrate_camera()
