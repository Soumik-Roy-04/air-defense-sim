#pragma once
#include "Vec3.h"

// One synthetic object moving through the simulated world.
// Deliberately a plain value type: copyable, no pointers, no globals.
// That lets us snapshot the whole world later and branch a what-if run.
class Threat {
public:
    enum class Status { InFlight, Impacted };

    Threat() = default;
    Threat(int id, const Vec3& position, const Vec3& velocity, double dragK = 0.0);

    // Build a threat from user-friendly inputs.
    // speedMs is in m/s. Elevation is degrees up from horizontal (-90 to 90).
    // Azimuth is degrees clockwise from North (0 = North, 90 = East).
    // Throws std::invalid_argument for impossible inputs.
    static Threat launch(int id, const Vec3& origin, double speedMs,
                         double elevationDeg, double azimuthDeg, double dragK = 0.0);

    // Advance by dt seconds. Assumes the same dt for the whole run.
    void update(double dt);

    int id() const { return id_; }
    const Vec3& position() const { return pos_; }
    const Vec3& velocity() const { return vel_; }
    double speed() const { return vel_.length(); }
    Status status() const { return status_; }
    bool active() const { return status_ == Status::InFlight; }
    double flightTime() const { return flightTime_; }
    const Vec3& impactPoint() const { return impact_; }
    void setDrag(double k) { dragK_ = k; }

private:
    int id_{0};
    Vec3 pos_;
    Vec3 vel_;
    Vec3 impact_;              // filled in when the threat reaches the ground (Day 9)
    double dragK_{0.0};
    double flightTime_{0.0};
    long steps_{0};
    Status status_{Status::InFlight};
};