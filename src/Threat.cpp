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
        return;
    }

    const Vec3 prev = pos_;
    const Vec3 accel{0.0, 0.0, -constants::kGravity};
    vel_ += accel * dt;
    pos_ += vel_ * dt;
    ++steps_;
    flightTime_ = steps_ * dt;

    if (pos_.z <= 0.0) {
        // The ground was crossed somewhere inside this step. Interpolating between the
        // last position above ground and the first below it finds where.
        const double drop = prev.z - pos_.z;
        const double frac = drop > 1e-12 ? prev.z / drop : 0.0;   // how far into the step the ground was reached
        impact_ = prev + (pos_ - prev) * frac;
        impact_.z = 0.0;
        pos_ = impact_;
        flightTime_ = (steps_ - 1) * dt + frac * dt;
        status_ = Status::Impacted;
    }
}