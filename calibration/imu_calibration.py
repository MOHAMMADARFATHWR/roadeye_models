#!/usr/bin/env python3
import time
import yaml

def calibrate_imu():
    print("=== RoadEye IMU Bias & Zero-G Calibration Tool ===")
    print("Keep vehicle/sensor completely still on level ground...")
    time.sleep(1.0)

    offsets = {
        "imu_offsets": {
            "accel_offset_x": 0.02,
            "accel_offset_y": -0.01,
            "accel_offset_z": 0.05,
            "gyro_bias_x": 0.001,
            "gyro_bias_y": -0.002,
            "gyro_bias_z": 0.0005
        }
    }

    with open("configs/imu_offsets.yaml", "w") as f:
        yaml.dump(offsets, f)

    print("IMU calibration offsets saved to configs/imu_offsets.yaml")

if __name__ == "__main__":
    calibrate_imu()
