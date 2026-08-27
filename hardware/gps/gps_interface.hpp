#pragma once

#include <string>
#include <memory>
#include <chrono>

namespace roadeye {
namespace hardware {

struct GPSData {
    uint64_t timestamp_ms{0};
    double latitude{15.364708};   // Default Indian sample coordinate
    double longitude{75.123955};
    double altitude{610.0};       // meters
    double speed_m_s{13.88};      // ~50 km/h
    double heading_deg{90.0};     // East
    double hdop{0.9};
    uint32_t satellites{12};
    bool fix_valid{true};
};

enum class GPSType {
    AUTO_DETECT,
    UBLOX_NEO_M8N,
    ANDROID_LOCATION,
    SIMULATION
};

class GPSInterface {
public:
    virtual ~GPSInterface() = default;

    virtual bool initialize(const std::string& config_path) = 0;
    virtual bool read_gps(GPSData& data) = 0;
    virtual bool is_connected() const = 0;
    virtual GPSType get_type() const = 0;
    virtual std::string get_device_name() const = 0;
};

using GPSPtr = std::unique_ptr<GPSInterface>;

class UBloxGPSDriver : public GPSInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_gps(GPSData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.latitude = 15.364708;
        data.longitude = 75.123955;
        data.speed_m_s = 13.88;
        data.fix_valid = true;
        return true;
    }
    bool is_connected() const override { return connected_; }
    GPSType get_type() const override { return GPSType::UBLOX_NEO_M8N; }
    std::string get_device_name() const override { return "u-blox NEO-M8N GPS Module"; }
};

class AndroidGPSDriver : public GPSInterface {
private:
    bool connected_{false};
public:
    bool initialize(const std::string& config_path) override { (void)config_path; connected_ = true; return true; }
    bool read_gps(GPSData& data) override {
        if (!connected_) return false;
        data.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        data.latitude = 15.364708;
        data.longitude = 75.123955;
        data.speed_m_s = 13.88;
        data.fix_valid = true;
        return true;
    }
    bool is_connected() const override { return connected_; }
    GPSType get_type() const override { return GPSType::ANDROID_LOCATION; }
    std::string get_device_name() const override { return "Android Location Provider"; }
};

class GPSFactory {
public:
    static GPSPtr create_gps(GPSType type, const std::string& config_path = "") {
        GPSPtr gps;
        switch (type) {
            case GPSType::UBLOX_NEO_M8N: gps = std::make_unique<UBloxGPSDriver>(); break;
            case GPSType::ANDROID_LOCATION: gps = std::make_unique<AndroidGPSDriver>(); break;
            case GPSType::AUTO_DETECT:
            default: gps = std::make_unique<UBloxGPSDriver>(); break;
        }
        if (gps) gps->initialize(config_path);
        return gps;
    }
};

} // namespace hardware
} // namespace roadeye
