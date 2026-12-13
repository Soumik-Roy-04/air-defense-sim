#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

#include "Config.h"

static void printReport(const std::vector<Threat>& threats) {
    std::cout << std::fixed << std::setprecision(1);
    for (const auto& th : threats) {
        std::cout << "Threat " << th.id() << ": ";
        if (th.active()) {
            std::cout << "still in flight at " << th.position() << std::endl;
        } else {
            std::cout << "impact " << th.impactPoint() << " after " << th.flightTime()
                      << " s, impact speed " << th.speed() << " m/s" << std::endl;
        }
    }
}

int main(int argc, char* argv[]) {
    // Optional first argument: a scenario file. Default: data/scenario.json
    const std::string path = (argc > 1) ? argv[1] : "data/scenario.json";
    try {
        Scenario sc = loadScenario(path);
        // lround, not a cast: 200 / 0.01 can come out as 19999.999... and lose a step.
        const long maxSteps = std::lround(sc.maxTime / sc.dt);
        for (long step = 0; step < maxSteps; ++step) {
            for (auto& th : sc.threats) {
                th.update(sc.dt);
            }
        }
        printReport(sc.threats);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}