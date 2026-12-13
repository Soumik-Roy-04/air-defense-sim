#pragma once
#include <cmath>

#include "Constants.h"

// Exact textbook answers for flat ground, no drag, launched from height zero.
// The simulation is checked against these, so every number has a reference.
namespace analytic {

inline double range(double speed, double elevationDeg, double g = constants::kGravity) {
    return speed * speed * std::sin(2.0 * constants::degToRad(elevationDeg)) / g;
}

inline double flightTime(double speed, double elevationDeg, double g = constants::kGravity) {
    return 2.0 * speed * std::sin(constants::degToRad(elevationDeg)) / g;
}

inline double maxHeight(double speed, double elevationDeg, double g = constants::kGravity) {
    const double vz = speed * std::sin(constants::degToRad(elevationDeg));
    return vz * vz / (2.0 * g);
}

}  // namespace analytic