#pragma once

#include "../perception/onnx_runtime_engine.hpp"
#include <string>
#include <vector>

namespace roadeye {
namespace core {

enum class AlertSeverity {
    NONE = 0,
    INFO = 1,
    WARNING = 2,
    CRITICAL = 3
};

struct ADASDecision {
    bool fcw_active{false};
    bool ldw_active{false};
    bool lka_recommendation{false};
    bool aeb_recommendation{false};
    bool pothole_warning{false};
    bool dms_warning{false};
    
    float min_ttc_seconds{99.0f};
    float risk_score{0.0f}; // 0.0 to 100.0%
    
    AlertSeverity highest_severity{AlertSeverity::NONE};
    std::string primary_warning_message{"System Nominal"};
    std::vector<std::string> active_alerts;
};

class DecisionGraph {
private:
    float fcw_ttc_threshold_sec_{2.5f};
    float aeb_ttc_threshold_sec_{1.2f};
    float ldw_offset_threshold_m_{0.3f};

public:
    DecisionGraph() = default;
    ~DecisionGraph() = default;

    ADASDecision evaluate(
        const std::vector<DetectionBox>& detections,
        const LaneSpline& lane,
        const PotholeMask& pothole,
        const DriverState& driver_state,
        double vehicle_speed_kmh
    );
};

} // namespace core
} // namespace roadeye
