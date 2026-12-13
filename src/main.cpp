#include <iomanip>
#include <iostream>

#include "Analytic.h"
#include "Threat.h"

int main() {
    const double dt = 0.01;
    const double speed = 300.0;
    const double elevation = 45.0;

    Threat th = Threat::launch(1, {0, 0, 0}, speed, elevation, 90.0);

    long step = 0;
    while (th.active() && step < 1000000) {   // the limit protects against an endless loop
        th.update(dt);
        ++step;
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Impact at " << th.impactPoint() << " after " << th.flightTime() << " s" << std::endl;
    std::cout << "Formula:   range " << analytic::range(speed, elevation)
              << " m, flight time " << analytic::flightTime(speed, elevation) << " s" << std::endl;
    return 0;
}