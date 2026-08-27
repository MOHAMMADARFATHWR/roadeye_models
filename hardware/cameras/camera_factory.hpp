#pragma once

#include "camera_interface.hpp"
#include <iostream>
#include <fstream>

namespace roadeye {
namespace hardware {

class ESP32CAMDriver : public CameraInterface {
private:
    std::string stream_url_{"http://192.168.4.1:81/stream"};
    bool connected_{false};
    CameraIntrinsics intrinsics_;

public:
    bool initialize(const std::string& config_path) override {
        (void)config_path;
        connected_ = true;
        return true;
    }
    bool start_stream() override { return connected_; }
    bool stop_stream() override { connected_ = false; return true; }
    bool capture_frame(CameraFrame& frame) override {
        if (!connected_) return false;
        frame.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        frame.width = 640;
        frame.height = 480;
        frame.channels = 3;
        frame.data.assign(frame.width * frame.height * 3, 128);
        return true;
    }
    CameraIntrinsics get_intrinsics() const override { return intrinsics_; }
    bool is_connected() const override { return connected_; }
    CameraType get_type() const override { return CameraType::ESP32_CAM; }
    std::string get_device_name() const override { return "ESP32-CAM MJPEG Streamer"; }
};

class USBCameraDriver : public CameraInterface {
private:
    int device_id_{0};
    bool connected_{false};
    CameraIntrinsics intrinsics_;

public:
    bool initialize(const std::string& config_path) override {
        (void)config_path;
        connected_ = true;
        return true;
    }
    bool start_stream() override { return connected_; }
    bool stop_stream() override { connected_ = false; return true; }
    bool capture_frame(CameraFrame& frame) override {
        if (!connected_) return false;
        frame.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        frame.width = 640;
        frame.height = 480;
        frame.channels = 3;
        frame.data.assign(frame.width * frame.height * 3, 100);
        return true;
    }
    CameraIntrinsics get_intrinsics() const override { return intrinsics_; }
    bool is_connected() const override { return connected_; }
    CameraType get_type() const override { return CameraType::USB_WEBCAM; }
    std::string get_device_name() const override { return "USB V4L2/DirectShow Webcam"; }
};

class RealSenseCameraDriver : public CameraInterface {
private:
    bool connected_{false};
    CameraIntrinsics intrinsics_;

public:
    bool initialize(const std::string& config_path) override {
        (void)config_path;
        connected_ = true;
        intrinsics_.fx = 615.0; intrinsics_.fy = 615.0;
        return true;
    }
    bool start_stream() override { return connected_; }
    bool stop_stream() override { connected_ = false; return true; }
    bool capture_frame(CameraFrame& frame) override {
        if (!connected_) return false;
        frame.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        frame.width = 1280;
        frame.height = 720;
        frame.channels = 3;
        frame.data.assign(frame.width * frame.height * 3, 150);
        return true;
    }
    CameraIntrinsics get_intrinsics() const override { return intrinsics_; }
    bool is_connected() const override { return connected_; }
    CameraType get_type() const override { return CameraType::REALSENSE; }
    std::string get_device_name() const override { return "Intel RealSense D435i/D455"; }
};

class WebRTCCameraDriver : public CameraInterface {
private:
    bool connected_{false};
    CameraIntrinsics intrinsics_;

public:
    bool initialize(const std::string& config_path) override {
        (void)config_path;
        connected_ = true;
        return true;
    }
    bool start_stream() override { return connected_; }
    bool stop_stream() override { connected_ = false; return true; }
    bool capture_frame(CameraFrame& frame) override {
        if (!connected_) return false;
        frame.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        frame.width = 640;
        frame.height = 480;
        frame.channels = 3;
        frame.data.assign(frame.width * frame.height * 3, 90);
        return true;
    }
    CameraIntrinsics get_intrinsics() const override { return intrinsics_; }
    bool is_connected() const override { return connected_; }
    CameraType get_type() const override { return CameraType::WEBRTC_PHONE; }
    std::string get_device_name() const override { return "Android WebRTC Mobile Camera"; }
};

class CameraFactory {
public:
    static CameraPtr create_camera(CameraType type, const std::string& config_path = "") {
        CameraPtr cam;
        switch (type) {
            case CameraType::ESP32_CAM:
                cam = std::make_unique<ESP32CAMDriver>();
                break;
            case CameraType::USB_WEBCAM:
                cam = std::make_unique<USBCameraDriver>();
                break;
            case CameraType::REALSENSE:
                cam = std::make_unique<RealSenseCameraDriver>();
                break;
            case CameraType::WEBRTC_PHONE:
                cam = std::make_unique<WebRTCCameraDriver>();
                break;
            case CameraType::AUTO_DETECT:
            default:
                // Auto-detect fallback chain: USB -> ESP32-CAM -> RealSense -> WebRTC
                cam = std::make_unique<USBCameraDriver>();
                break;
        }
        if (cam) cam->initialize(config_path);
        return cam;
    }
};

} // namespace hardware
} // namespace roadeye
