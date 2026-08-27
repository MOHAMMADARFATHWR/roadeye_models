#pragma once

#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace roadeye {
namespace hardware {

struct IMUData {
    uint64_t timestamp_ms{0};
    double ax{0.0}, ay{0.0}, az{9.81}; // m/s^2
    double gx{0.0}, gy{0.0}, gz{0.0};  // rad/s
    double mx{0.0}, my{0.0}, mz{0.0};  // uT
    double roll{0.0}, pitch{0.0}, yaw{0.0}; // deg
    bool calibrated{false};
};

enum class IMUType {
    AUTO_DETECT,
    MPU6050_I2C,
    BNO055_I2C,
    ESP32_UDP,
    PHONE_WEBSOCKET,
    SIMULATION
};

class IMUInterface {
public:
    virtual ~IMUInterface() = default;

    virtual bool initialize(const std::string& config_path) = 0;
    virtual bool read_data(IMUData& data) = 0;
    virtual bool calibrate() = 0;
    virtual bool is_connected() const = 0;
    virtual IMUType get_type() const = 0;
    virtual std::string get_device_name() const = 0;
};

using IMUPtr = std::unique_ptr<IMUInterface>;

} // namespace hardware
} // namespace roadeye
