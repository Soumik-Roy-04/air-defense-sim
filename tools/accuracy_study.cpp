#include <iomanip>
#include <iostream>

#include "Analytic.h"
#include "Threat.h"

namespace {

// Flies one threat to the ground with a fixed dt and returns where it landed (x, East).
double simulatedRange(double speed, double elevationDeg, double dt) {
    Threat th = Threat::launch(1, {0, 0, 0}, speed, elevationDeg, 90.0);
    long steps = 0;
    while (th.active() && steps < 100000000) {      // the limit protects against an endless loop
        th.update(dt);
        ++steps;
    }
    return th.impactPoint().x;
}

}  // namespace

int main() {
    const double speed = 300.0;
    const double elevation = 45.0;
    const double exact = analytic::range(speed, elevation);

    std::cout << std::fixed;
    std::cout << "Exact range from the formula: " << std::setprecision(1) << exact << " m\n\n";
    std::cout << "| dt | simulated range (m) | error (m) | error (%) | previous error / this error |\n";
    std::cout << "|---|---|---|---|---|\n";

    double previousError = 0.0;
    for (double dt : {0.1, 0.01, 0.001, 0.0001}) {
        const double range = simulatedRange(speed, elevation, dt);
        const double error = range - exact;                 // negative means it landed short

        std::cout << " | " << std::setprecision(4) << dt
                  << " | " << std::setprecision(2) << range
                  << " | " << error
                  << " | " << std::setprecision(4) << 100.0 * error / exact
                  << " | ";
        if (previousError != 0.0) {
            std::cout << std::setprecision(1) << previousError / error;
        } else {
            std::cout << "-";
        }
        std::cout << " |\n";
        previousError = error;
    }
    return 0;
}