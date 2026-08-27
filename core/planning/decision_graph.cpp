#include "decision_graph.hpp"
#include <algorithm>
#include <cmath>

namespace roadeye {
namespace core {

ADASDecision DecisionGraph::evaluate(
    const std::vector<DetectionBox>& detections,
    const LaneSpline& lane,
    const PotholeMask& pothole,
    const DriverState& driver_state,
    double vehicle_speed_kmh
) {
    ADASDecision decision;
    double speed_m_s = vehicle_speed_kmh / 3.6;
    if (speed_m_s < 0.5) speed_m_s = 0.5;

    // 1. Evaluate Forward Collision Warning (FCW) & AEB
    for (const auto& obj : detections) {
        if (obj.distance_m > 0.0f) {
            float ttc = obj.distance_m / static_cast<float>(speed_m_s);
            if (ttc < decision.min_ttc_seconds) {
                decision.min_ttc_seconds = ttc;
            }
        }
    }

    if (decision.min_ttc_seconds <= aeb_ttc_threshold_sec_) {
        decision.aeb_recommendation = true;
        decision.fcw_active = true;
        decision.highest_severity = AlertSeverity::CRITICAL;
        decision.primary_warning_message = "EMERGENCY BRAKE RECOMMENDATION";
        decision.active_alerts.push_back("AEB: Imminent Collision");
    } else if (decision.min_ttc_seconds <= fcw_ttc_threshold_sec_) {
        decision.fcw_active = true;
        if (decision.highest_severity < AlertSeverity::WARNING) {
            decision.highest_severity = AlertSeverity::WARNING;
            decision.primary_warning_message = "FORWARD COLLISION WARNING";
        }
        decision.active_alerts.push_back("FCW: Vehicle / Obstacle Ahead");
    }

    // 2. Evaluate Lane Departure Warning (LDW) & Lane Keep Assist (LKA)
    if (std::abs(lane.offset_m) > ldw_offset_threshold_m_) {
        decision.ldw_active = true;
        decision.lka_recommendation = true;
        if (decision.highest_severity < AlertSeverity::WARNING) {
            decision.highest_severity = AlertSeverity::WARNING;
            decision.primary_warning_message = "LANE DEPARTURE WARNING";
        }
        decision.active_alerts.push_back("LDW: Vehicle drifting from lane");
    }

    // 3. Evaluate Pothole Severity
    if (pothole.severity_score >= 5.0f) {
        decision.pothole_warning = true;
        if (decision.highest_severity < AlertSeverity::WARNING) {
            decision.highest_severity = AlertSeverity::WARNING;
            decision.primary_warning_message = "POTHOLE ANOMALY AHEAD";
        }
        decision.active_alerts.push_back("ROAD: High severity pothole detected");
    }

    // 4. Evaluate Driver Monitoring System (DMS)
    if (driver_state.is_drowsy || driver_state.perclos > 0.25f) {
        decision.dms_warning = true;
        decision.highest_severity = AlertSeverity::CRITICAL;
        decision.primary_warning_message = "DRIVER DROWSINESS DETECTED";
        decision.active_alerts.push_back("DMS: Driver Drowsiness Alert");
    } else if (driver_state.is_distracted || driver_state.phone_detected) {
        decision.dms_warning = true;
        if (decision.highest_severity < AlertSeverity::WARNING) {
            decision.highest_severity = AlertSeverity::WARNING;
            decision.primary_warning_message = "DRIVER DISTRACTION DETECTED";
        }
        decision.active_alerts.push_back("DMS: Phone / Distraction Alert");
    }

    // Compute Overall Risk Score (0 - 100%)
    float ttc_risk = (decision.min_ttc_seconds < 5.0f) ? (1.0f - (decision.min_ttc_seconds / 5.0f)) * 50.0f : 0.0f;
    float ldw_risk = static_cast<float>(std::min(1.0, std::abs(lane.offset_m) / 1.0)) * 25.0f;
    float pothole_risk = (pothole.severity_score / 10.0f) * 15.0f;
    float dms_risk = driver_state.perclos * 100.0f * 0.1f;

    decision.risk_score = std::min(100.0f, ttc_risk + ldw_risk + pothole_risk + dms_risk);

    return decision;
}

} // namespace core
} // namespace roadeye
