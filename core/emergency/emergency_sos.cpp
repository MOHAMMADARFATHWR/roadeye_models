#include "emergency_sos.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace roadeye {
namespace core {

bool EmergencySOSHandler::evaluate_impact(
    double accel_x, double accel_y, double accel_z,
    double speed_before_kmh, double speed_after_kmh,
    double latitude, double longitude,
    CrashEvent& event
) {
    double total_g = std::sqrt(accel_x * accel_x + accel_y * accel_y + accel_z * accel_z) / 9.81;
    double speed_drop = speed_before_kmh - speed_after_kmh;

    event.impact_g = total_g;
    event.speed_drop_kmh = speed_drop;
    event.latitude = latitude;
    event.longitude = longitude;

    if (total_g >= crash_g_threshold_ && speed_drop >= speed_drop_threshold_kmh_) {
        event.crash_detected = true;
        std::stringstream ss;
        ss << "EMERGENCY SOS: Severe collision detected! Impact: " << std::fixed << std::setprecision(1) << total_g
           << "g. Location: https://maps.google.com/?q=" << latitude << "," << longitude;
        event.sms_payload = ss.str();
        return true;
    }

    event.crash_detected = false;
    return false;
}

} // namespace core
} // namespace roadeye
