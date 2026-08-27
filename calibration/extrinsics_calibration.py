#!/usr/bin/env python3
import yaml

def calibrate_extrinsics():
    print("=== RoadEye Camera-to-Vehicle Extrinsic Calibration Tool ===")
    
    extrinsics = {
        "transform": {
            "parent_frame": "base_link",
            "child_frame": "camera_link",
            "translation": {"x": 1.2, "y": 0.0, "z": 1.4}, # meters from rear axle/center
            "rotation_deg": {"roll": 0.0, "pitch": 3.5, "yaw": 0.0}
        }
    }

    with open("configs/extrinsics.yaml", "w") as f:
        yaml.dump(extrinsics, f)

    print("Saved extrinsic transforms to configs/extrinsics.yaml")

if __name__ == "__main__":
    calibrate_extrinsics()
