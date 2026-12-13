#pragma once

namespace constants {

inline constexpr double kGravity = 9.81;                  // m/s^2, standard gravity (rounded)
inline constexpr double kMach = 343.0;                    // m/s, speed of sound at about 20 C
inline constexpr double kPi = 3.14159265358979323846;

// Angles arrive in degrees at the edges of the program (inputs, screens).
// Converting in one place means the maths inside always uses radians.
constexpr double degToRad(double deg) { return deg * kPi / 180.0; }
constexpr double radToDeg(double rad) { return rad * 180.0 / kPi; }

}  // namespace constants