#pragma once
#include <cmath>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "Constants.h"
#include "Threat.h"

// Everything a run needs, read from a scenario file.
struct Scenario {
    double dt{0.01};
    double maxTime{120.0};
    unsigned long seed{1};          // for the random parts added later: same seed, same run
    std::vector<Threat> threats;
};

namespace config_detail {

// Reads a field that must be a list of exactly three numbers: [x, y, z].
inline Vec3 readVec3(const nlohmann::json& j, const char* field) {
    const auto& a = j.at(field);
    if (!a.is_array() || a.size() != 3) {
        throw std::runtime_error(std::string("'") + field +
                                 "' must be a list of three numbers [x, y, z]");
    }
    return {a[0].get<double>(), a[1].get<double>(), a[2].get<double>()};
}

}  // namespace config_detail

// Builds a Scenario from JSON text. Throws std::runtime_error with a readable message
// when the text is broken, a field is missing, or a value is impossible.
inline Scenario parseScenario(const std::string& jsonText) {
    nlohmann::json j;
    try {
        j = nlohmann::json::parse(jsonText);
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error(std::string("Scenario is not valid JSON: ") + e.what());
    }

    Scenario sc;
    try {
        sc.dt = j.value("dt", 0.01);
        sc.maxTime = j.value("max_time", 120.0);
        sc.seed = j.value("seed", 1UL);
        if (sc.dt <= 0.0) {
            throw std::runtime_error("dt must be greater than 0");
        }
        if (sc.maxTime <= 0.0) {
            throw std::runtime_error("max_time must be greater than 0");
        }

        std::set<int> usedIds;
        std::size_t index = 0;
        for (const auto& t : j.at("threats")) {
            ++index;
            try {
                const int id = t.at("id").get<int>();
                if (!usedIds.insert(id).second) {
                    throw std::runtime_error("id " + std::to_string(id) + " is used more than once");
                }
                const Vec3 launch = config_detail::readVec3(t, "launch");
                const Vec3 target = config_detail::readVec3(t, "target");

                // Azimuth is clockwise from North: atan2(East difference, North difference).
                const double azimuthDeg =
                    constants::radToDeg(std::atan2(target.x - launch.x, target.y - launch.y));
                const double speed = t.at("speed_mach").get<double>() * constants::kMach;
                const double elevationDeg = t.at("angle_deg").get<double>();

                sc.threats.push_back(Threat::launch(id, launch, speed, elevationDeg, azimuthDeg,
                                                    t.value("drag_k", 0.0)));
            } catch (const std::exception& e) {
                throw std::runtime_error("threat #" + std::to_string(index) + ": " + e.what());
            }
        }
    } catch (const nlohmann::json::exception& e) {
        throw std::runtime_error(std::string("Scenario has a missing or wrong field: ") + e.what());
    }

    if (sc.threats.empty()) {
        throw std::runtime_error("Scenario must contain at least one threat");
    }
    return sc;
}

// Reads a scenario file. The path is relative to where the program is run.
inline Scenario loadScenario(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        throw std::runtime_error("Cannot open " + path +
                                 " (run from the project root folder, or pass the path as an argument)");
    }
    std::ostringstream text;
    text << f.rdbuf();
    return parseScenario(text.str());
}