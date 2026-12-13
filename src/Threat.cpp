#include "Threat.h"

#include <cmath>
#include <stdexcept>

#include "Constants.h"

Threat::Threat(int id, const Vec3& position, const Vec3& velocity, double dragK)
    : id_(id), pos_(position), vel_(velocity), dragK_(dragK) {}

Threat Threat::launch(int id, const Vec3& origin, double speedMs,
                      double elevationDeg, double azimuthDeg, double dragK) {
    // Fail loudly on impossible input, instead of producing a strange path later.
    if (speedMs < 0.0) {
        throw std::invalid_argument("speed must not be negative");
    }
    if (elevationDeg < -90.0 || elevationDeg > 90.0) {
        throw std::invalid_argument("elevation must be between -90 and 90 degrees");
    }
    if (dragK < 0.0) {
        throw std::invalid_argument("drag coefficient must not be negative");
    }

    const double el = constants::degToRad(elevationDeg);
    const double az = constants::degToRad(azimuthDeg);
    const double horizontal = speedMs * std::cos(el);   // the part of the speed along the ground

    const Vec3 v{horizontal * std::sin(az),             // East
                 horizontal * std::cos(az),             // North
                 speedMs * std::sin(el)};               // Up
    return Threat(id, origin, v, dragK);
}

void Threat::update(double dt) {
    if (status_ != Status::InFlight) {
        return;                                         // a landed threat no longer moves
    }
    const Vec3 accel{0.0, 0.0, -constants::kGravity};   // gravity pulls toward -z (Down)
    vel_ += accel * dt;                                 // velocity first ...
    pos_ += vel_ * dt;                                  // ... then position (semi-implicit Euler)
    ++steps_;
    flightTime_ = steps_ * dt;                          // computed, not accumulated
}