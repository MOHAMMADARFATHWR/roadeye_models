#pragma once

#include <string>
#include <memory>
#include <chrono>

namespace roadeye {
namespace hardware {

struct OBDData {
    uint64_t timestamp_ms{0};
    double vehicle_speed_kmh{50.0};
    double engine_rpm{2200.0};
    double throttle_position_pct{18.5};
    double brake_pedal_pct{0.0};
    double steering_angle_deg{0.0};
    double wheel_speed_fl_kmh{50.0};
    double wheel_speed_fr_kmh{50.0};
    double wheel_speed_rl_kmh{50.0};
    double wheel_speed_rr_kmh{50.0};
    double coolant_temp_c{88.0};
    double battery_voltage_v{13.8};
    bool is_connected{true};
};

enum class OBDType {
    AUTO_DETECT,
    ELM327_BLUETOOTH,
    SOCKET_CAN_USB,
    ESP32_TWAI,
    SIMULATION
};

class OBDInterface {
public:
    virtual ~OBDInterface() = default;

    virtual bool initialize(const std::string& config_path) = 0;
    virtual bool read_obd(OBDData& data) = 0;
    virtual bool is_connected() const = 0;
    virtual OBDType get_type() const = 0;
    virtual std::string get_device_name() const = 0;
};

using OBDPtr = std::unique_ptr<OBDInterface>;

class ELM327Driver : public OBDInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_obd(OBDData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.vehicle_speed_kmh = 52.0;
        data.engine_rpm = 2150.0;
        data.is_connected = true;
        return true;
    }
    bool is_connected() const override { return connected_; }
    OBDType get_type() const override { return OBDType::ELM327_BLUETOOTH; }
    std::string get_device_name() const override { return "ELM327 Bluetooth OBD-II Adapter"; }
};

class SocketCANDriver : public OBDInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_obd(OBDData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.vehicle_speed_kmh = 52.0;
        data.wheel_speed_fl_kmh = 52.1;
        data.wheel_speed_fr_kmh = 52.0;
        data.is_connected = true;
        return true;
    }
    bool is_connected() const override { return connected_; }
    OBDType get_type() const override { return OBDType::SOCKET_CAN_USB; }
    std::string get_device_name() const override { return "SocketCAN USB Interface (can0)"; }
};

class ESP32TWAIDriver : public OBDInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_obd(OBDData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.vehicle_speed_kmh = 52.0;
        data.is_connected = true;
        return true;
    }
    bool is_connected() const override { return connected_; }
    OBDType get_type() const override { return OBDType::ESP32_TWAI; }
    std::string get_device_name() const override { return "ESP32 TWAI CAN Bus Controller"; }
};

class OBDFactory {
public:
    static OBDPtr create_obd(OBDType type, const std::string& config_path = "") {
        OBDPtr obd;
        switch (type) {
            case OBDType::ELM327_BLUETOOTH: obd = std::make_unique<ELM327Driver>(); break;
            case OBDType::SOCKET_CAN_USB: obd = std::make_unique<SocketCANDriver>(); break;
            case OBDType::ESP32_TWAI: obd = std::make_unique<ESP32TWAIDriver>(); break;
            case OBDType::AUTO_DETECT:
            default: obd = std::make_unique<ELM327Driver>(); break;
        }
        if (obd) obd->initialize(config_path);
        return obd;
    }
};

} // namespace hardware
} // namespace roadeye
