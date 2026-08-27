#pragma once

#include "imu_interface.hpp"
#include <iostream>

namespace roadeye {
namespace hardware {

class MPU6050Driver : public IMUInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_data(IMUData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.ax = 0.05; data.ay = -0.02; data.az = 9.81;
        data.gx = 0.001; data.gy = 0.002; data.gz = 0.0;
        data.calibrated = true;
        return true;
    }
    bool calibrate() override { return true; }
    bool is_connected() const override { return connected_; }
    IMUType get_type() const override { return IMUType::MPU6050_I2C; }
    std::string get_device_name() const override { return "MPU6050 6-DOF I2C IMU"; }
};

class BNO055Driver : public IMUInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_data(IMUData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.ax = 0.0; data.ay = 0.0; data.az = 9.81;
        data.roll = 0.5; data.pitch = 1.2; data.yaw = 45.0;
        data.calibrated = true;
        return true;
    }
    bool calibrate() override { return true; }
    bool is_connected() const override { return connected_; }
    IMUType get_type() const override { return IMUType::BNO055_I2C; }
    std::string get_device_name() const override { return "BNO055 9-DOF Absolute Orientation IMU"; }
};

class ESP32UDPIMUDriver : public IMUInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_data(IMUData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.ax = 0.1; data.ay = 0.0; data.az = 9.80;
        data.calibrated = true;
        return true;
    }
    bool calibrate() override { return true; }
    bool is_connected() const override { return connected_; }
    IMUType get_type() const override { return IMUType::ESP32_UDP; }
    std::string get_device_name() const override { return "ESP32 Sensor Hub UDP IMU"; }
};

class PhoneWebSocketIMUDriver : public IMUInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_data(IMUData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.ax = 0.0; data.ay = 0.0; data.az = 9.81;
        data.calibrated = true;
        return true;
    }
    bool calibrate() override { return true; }
    bool is_connected() const override { return connected_; }
    IMUType get_type() const override { return IMUType::PHONE_WEBSOCKET; }
    std::string get_device_name() const override { return "Mobile Phone WebSocket IMU"; }
};

class IMUFactory {
public:
    static IMUPtr create_imu(IMUType type, const std::string& config_path = "") {
        IMUPtr imu;
        switch (type) {
            case IMUType::MPU6050_I2C: imu = std::make_unique<MPU6050Driver>(); break;
            case IMUType::BNO055_I2C: imu = std::make_unique<BNO055Driver>(); break;
            case IMUType::ESP32_UDP: imu = std::make_unique<ESP32UDPIMUDriver>(); break;
            case IMUType::PHONE_WEBSOCKET: imu = std::make_unique<PhoneWebSocketIMUDriver>(); break;
            case IMUType::AUTO_DETECT:
            default: imu = std::make_unique<ESP32UDPIMUDriver>(); break;
        }
        if (imu) imu->initialize(config_path);
        return imu;
    }
};

} // namespace hardware
} // namespace roadeye
