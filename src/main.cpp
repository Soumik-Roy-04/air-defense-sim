#include <iomanip>
#include <iostream>

int main() {
    const double dt = 0.01;        // seconds per step
    const double maxTime = 10.0;   // simulated seconds
    const long steps = static_cast<long>(maxTime / dt);

    std::cout << std::fixed << std::setprecision(2);
    for (long step = 0; step <= steps; ++step) {
        double t = step * dt;      // computed, not accumulated
        if (step % 100 == 0) {     // once per simulated second
            std::cout << "t = " << t << " s" << std::endl;
        }
        // later: update threats, radar, tracker, interceptors here
    }
        double added = 0.0;
    for (long i = 0; i < 1000; ++i) added += dt;
    std::cout << std::setprecision(17);
    std::cout << "added    = " << added << std::endl;
    std::cout << "computed = " << 1000 * dt << std::endl;
    return 0;
}