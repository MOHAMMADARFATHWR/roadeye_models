#pragma once

#include <cmath>

namespace roadeye {
namespace core {
namespace utils {

constexpr double PI = 3.14159265358979323846;

inline double deg2rad(double deg) {
    return deg * PI / 180.0;
}

inline double rad2deg(double rad) {
    return rad * 180.0 / PI;
}

inline double haversine_distance_m(double lat1, double lon1, double lat2, double lon2) {
    double R = 6371000.0; // Earth radius in meters
    double dLat = deg2rad(lat2 - lat1);
    double dLon = deg2rad(lon2 - lon1);
    double a = std::sin(dLat / 2.0) * std::sin(dLat / 2.0) +
               std::cos(deg2rad(lat1)) * std::cos(deg2rad(lat2)) *
               std::sin(dLon / 2.0) * std::sin(dLon / 2.0);
    double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
    return R * c;
}

} // namespace utils
} // namespace core
} // namespace roadeye
