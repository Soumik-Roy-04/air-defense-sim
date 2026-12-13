#include <iomanip>
#include <iostream>

#include "Threat.h"

int main() {
    const double dt = 0.01;

    // Starts 100 m up and flies level, due East (azimuth 90), at 100 m/s.
    Threat th = Threat::launch(1, {0, 0, 100}, 100.0, 0.0, 90.0);

    std::cout << std::fixed << std::setprecision(2);
    for (long step = 1; step <= 500; ++step) {
        th.update(dt);
        if (step % 100 == 0) {
            std::cout << "t = " << step * dt << " s  pos = " << th.position() << std::endl;
        }
    }
    return 0;
}