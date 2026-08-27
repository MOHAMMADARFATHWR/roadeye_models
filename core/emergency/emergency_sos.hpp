#pragma once

#include <string>
#include <vector>

namespace roadeye {
namespace core {

struct CrashEvent {
    bool crash_detected{false};
    double impact_g{0.0};
    double speed_drop_kmh{0.0};
    double latitude{0.0};
    double longitude{0.0};
    std::string timestamp;
    std::string sms_payload;
};

class EmergencySOSHandler {
private:
    double crash_g_threshold_{4.0}; // Impact > 4g
    double speed_drop_threshold_kmh_{30.0};

public:
    EmergencySOSHandler() = default;

    bool evaluate_impact(
        double accel_x, double accel_y, double accel_z,
        double speed_before_kmh, double speed_after_kmh,
        double latitude, double longitude,
        CrashEvent& event
    );
};

} // namespace core
} // namespace roadeye
