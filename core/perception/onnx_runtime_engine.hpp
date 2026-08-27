#pragma once

#include <string>
#include <vector>
#include <memory>

namespace roadeye {
namespace core {

enum class ExecutionProvider {
    AUTO,
    CUDA,
    TENSORRT,
    OPENVINO,
    ROCM,
    COREML,
    CPU
};

struct DetectionBox {
    float x1{0.0f}, y1{0.0f}, x2{0.0f}, y2{0.0f};
    float confidence{0.0f};
    int class_id{0};
    std::string label{"object"};
    float distance_m{0.0f};
};

struct LaneSpline {
    std::vector<float> points_x;
    std::vector<float> points_y;
    double offset_m{0.0};
    double curvature{0.0};
    double heading_angle_deg{0.0};
    float confidence{0.0f};
};

struct PotholeMask {
    std::vector<DetectionBox> bounding_boxes;
    float total_area_m2{0.0f};
    float max_depth_m{0.0f};
    float severity_score{0.0f}; // 0.0 - 10.0
};

struct DriverState {
    float ear_score{0.3f};        // Eye Aspect Ratio (>0.25 is open)
    float perclos{0.05f};         // Eye closure percentage
    float head_yaw_deg{0.0f};
    float head_pitch_deg{0.0f};
    float head_roll_deg{0.0f};
    bool phone_detected{false};
    bool seatbelt_fastened{true};
    bool is_drowsy{false};
    bool is_distracted{false};
};

class ONNXRuntimeEngine {
private:
    std::string model_path_;
    ExecutionProvider active_provider_{ExecutionProvider::CPU};
    bool initialized_{false};

public:
    ONNXRuntimeEngine() = default;
    ~ONNXRuntimeEngine() = default;

    bool load_model(const std::string& model_path, ExecutionProvider provider = ExecutionProvider::AUTO);
    bool run_object_detection(const std::vector<uint8_t>& image_data, int width, int height, std::vector<DetectionBox>& detections);
    bool run_lane_segmentation(const std::vector<uint8_t>& image_data, int width, int height, LaneSpline& lane);
    bool run_pothole_analysis(const std::vector<uint8_t>& image_data, int width, int height, double speed_kmh, PotholeMask& pothole);
    bool run_driver_monitoring(const std::vector<uint8_t>& face_image_data, int width, int height, DriverState& driver_state);

    ExecutionProvider get_active_provider() const { return active_provider_; }
    std::string get_provider_name() const;
};

} // namespace core
} // namespace roadeye
