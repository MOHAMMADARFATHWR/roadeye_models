#pragma once

#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <functional>

namespace roadeye {
namespace hardware {

struct CameraFrame {
    uint64_t timestamp_ms{0};
    uint32_t width{0};
    uint32_t height{0};
    uint32_t channels{3};
    std::vector<uint8_t> data;
    std::string frame_id{"camera_link"};
};

struct CameraIntrinsics {
    double fx{600.0};
    double fy{600.0};
    double cx{320.0};
    double cy{240.0};
    double k1{0.0};
    double k2{0.0};
    double p1{0.0};
    double p2{0.0};
    double k3{0.0};
};

enum class CameraType {
    AUTO_DETECT,
    ESP32_CAM,
    USB_WEBCAM,
    REALSENSE,
    WEBRTC_PHONE,
    SIMULATION
};

class CameraInterface {
public:
    virtual ~CameraInterface() = default;

    virtual bool initialize(const std::string& config_path) = 0;
    virtual bool start_stream() = 0;
    virtual bool stop_stream() = 0;
    virtual bool capture_frame(CameraFrame& frame) = 0;
    virtual CameraIntrinsics get_intrinsics() const = 0;
    virtual bool is_connected() const = 0;
    virtual CameraType get_type() const = 0;
    virtual std::string get_device_name() const = 0;
};

using CameraPtr = std::unique_ptr<CameraInterface>;

} // namespace hardware
} // namespace roadeye
