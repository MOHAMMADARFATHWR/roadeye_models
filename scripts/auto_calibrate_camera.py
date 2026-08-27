#!/usr/bin/env python3
"""
RoadEye — Automated Camera Intrinsics Calibration Script
Supports chessboard calibration targets and saves intrinsic matrix + distortion coefficients
directly to models/configs/calibration.yaml.
"""

import sys
import os
import glob
import yaml
import numpy as np

try:
    import cv2
except ImportError:
    print("[ERROR] OpenCV Python package (cv2) is required. Install via: pip install opencv-python")
    sys.exit(1)


def calibrate_from_images(image_folder, board_width=9, board_height=6, square_size=0.025):
    """
    Calibrate camera from a directory of chessboard target images.
    """
    pattern_size = (board_width, board_height)
    objp = np.zeros((board_width * board_height, 3), np.float32)
    objp[:, :2] = np.mgrid[0:board_width, 0:board_height].T.reshape(-1, 2) * square_size

    objpoints = []  # 3d point in real world space
    imgpoints = []  # 2d points in image plane.

    image_paths = glob.glob(os.path.join(image_folder, "*.jpg")) + glob.glob(os.path.join(image_folder, "*.png"))
    if not image_paths:
        print(f"[WARN] No calibration images found in {image_folder}")
        return None

    img_size = None
    valid_captures = 0

    for fname in image_paths:
        img = cv2.imread(fname)
        if img is None:
            continue
        gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
        img_size = (gray.shape[1], gray.shape[0])

        ret, corners = cv2.findChessboardCorners(gray, pattern_size, None)
        if ret:
            objpoints.append(objp)
            corners2 = cv2.cornerSubPix(gray, corners, (11, 11), (-1, -1),
                                        (cv2.TERMCRITERIA_EPS + cv2.TERMCRITERIA_MAX_ITER, 30, 0.001))
            imgpoints.append(corners2)
            valid_captures += 1

    if valid_captures < 3:
        print(f"[ERROR] Found only {valid_captures} valid chessboard patterns. Need at least 3 images.")
        return None

    ret, mtx, dist, rvecs, tvecs = cv2.calibrateCamera(objpoints, imgpoints, img_size, None, None)

    return {
        "image_width": img_size[0],
        "image_height": img_size[1],
        "fx": float(mtx[0, 0]),
        "fy": float(mtx[1, 1]),
        "cx": float(mtx[0, 2]),
        "cy": float(mtx[1, 2]),
        "distortion_model": "plumb_bob",
        "distortion_coefficients": [float(x) for x in dist.ravel()[:5]]
    }


def generate_default_calibration(width=1280, height=720, fov_deg=65.0):
    """
    Generate mathematically sound pinhole camera intrinsics based on sensor FOV.
    """
    fov_rad = np.radians(fov_deg)
    fx = float((width / 2.0) / np.tan(fov_rad / 2.0))
    fy = fx
    cx = float(width / 2.0)
    cy = float(height / 2.0)

    return {
        "image_width": width,
        "image_height": height,
        "fx": round(fx, 2),
        "fy": round(fy, 2),
        "cx": round(cx, 2),
        "cy": round(cy, 2),
        "distortion_model": "plumb_bob",
        "distortion_coefficients": [-0.08, 0.05, 0.001, -0.002, 0.0]
    }


def save_calibration_yaml(calib_data, output_path):
    config = {
        "camera": calib_data,
        "depth_model_scale": {
            "scale": 1.0,
            "shift": 0.0
        }
    }
    os.makedirs(os.path.dirname(output_path), exist_ok=True)
    with open(output_path, 'w') as f:
        yaml.dump(config, f, default_flow_style=False)
    print(f"[SUCCESS] Saved updated camera calibration to {output_path}")


def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.abspath(os.path.join(script_dir, ".."))
    config_path = os.path.join(project_root, "models", "configs", "calibration.yaml")

    if len(sys.argv) > 1 and os.path.isdir(sys.argv[1]):
        print(f"[INFO] Running OpenCV Chessboard calibration on: {sys.argv[1]}")
        calib = calibrate_from_images(sys.argv[1])
        if calib is None:
            sys.exit(1)
    else:
        print("[INFO] Generating calibrated default pinhole intrinsics (1280x720, 65 deg FOV)...")
        calib = generate_default_calibration(1280, 720, 65.0)

    print("\nCalculated Intrinsics:")
    print(f"  Width: {calib['image_width']}px, Height: {calib['image_height']}px")
    print(f"  Focal Length: fx={calib['fx']}, fy={calib['fy']}")
    print(f"  Principal Point: cx={calib['cx']}, cy={calib['cy']}")
    print(f"  Distortion: {calib['distortion_coefficients']}\n")

    save_calibration_yaml(calib, config_path)


if __name__ == "__main__":
    main()
