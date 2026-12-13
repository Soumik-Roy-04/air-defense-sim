#include <iomanip>
#include <iostream>

#include "Analytic.h"
#include "Threat.h"

int main() {
    const double dt = 0.01;
    const double speed = 300.0;
    const double elevation = 45.0;

    // From the ground, 300 m/s, 45 degrees up, flying due East (azimuth 90).
    Threat th = Threat::launch(1, {0, 0, 0}, speed, elevation, 90.0);
    double maxZ = 0.0;

    std::cout << std::fixed << std::setprecision(2);
    for (long step = 1; step <= 5000; ++step) {
        th.update(dt);
        if (th.position().z > maxZ) maxZ = th.position().z;
        if (step % 100 == 0) {
            std::cout << "t = " << step * dt << " s  pos = " << th.position()
                      << "  speed = " << th.speed() << std::endl;
        }
        if (th.position().z < 0.0) break;     // temporary ground check; Day 10 does it properly
    }

    const double exact = analytic::maxHeight(speed, elevation);
    std::cout << "max altitude (simulated) = " << maxZ << " m" << std::endl;
    std::cout << "max altitude (formula)   = " << exact << " m" << std::endl;
    std::cout << "difference               = " << 100.0 * (maxZ - exact) / exact << " %" << std::endl;
    return 0;
}