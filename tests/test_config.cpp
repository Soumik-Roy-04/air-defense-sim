#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "Analytic.h"
#include "Config.h"
#include "Constants.h"

// Decimals carry tiny rounding errors, so compare with a tolerance instead of ==.
static void expectVecNear(const Vec3& a, const Vec3& b, double tol = 1e-9) {
    EXPECT_NEAR(a.x, b.x, tol);
    EXPECT_NEAR(a.y, b.y, tol);
    EXPECT_NEAR(a.z, b.z, tol);
}

// The same scenario as data/scenario.json, kept here so tests never depend on the working folder.
static const char* kExample = R"json({
  "name": "single shot",
  "dt": 0.01,
  "max_time": 200,
  "seed": 12345,
  "threats": [
    { "id": 1, "launch": [0, 0, 0], "target": [30000, 0, 0],
      "speed_mach": 2.0, "angle_deg": 20, "drag_k": 0.0 }
  ]
})json";

// One level Mach 1 threat with the given id and target, as JSON text.
static std::string threatJson(int id, const std::string& target) {
    return R"json({"id":)json" + std::to_string(id) +
           R"json(,"launch":[0,0,0],"target":)json" + target +
           R"json(,"speed_mach":1.0,"angle_deg":0})json";
}

// A whole scenario: optional header fields (each ending in a comma) plus the threat list.
static std::string scenarioJson(const std::string& header, const std::string& threats) {
    return "{" + header + "\"threats\":[" + threats + "]}";
}

TEST(Config, ParsesTheExampleScenario) {
    Scenario sc = parseScenario(kExample);
    EXPECT_DOUBLE_EQ(sc.dt, 0.01);
    EXPECT_DOUBLE_EQ(sc.maxTime, 200.0);
    EXPECT_EQ(sc.seed, 12345UL);
    ASSERT_EQ(sc.threats.size(), 1u);
    EXPECT_EQ(sc.threats[0].id(), 1);
    EXPECT_NEAR(sc.threats[0].speed(), 2.0 * constants::kMach, 1e-9);   // Mach 2 = 686 m/s
    expectVecNear(sc.threats[0].position(), {0, 0, 0});
}

TEST(Config, DefaultsApplyWhenFieldsAreMissing) {
    Scenario sc = parseScenario(scenarioJson("", threatJson(1, "[0,1000,0]")));
    EXPECT_DOUBLE_EQ(sc.dt, 0.01);
    EXPECT_DOUBLE_EQ(sc.maxTime, 120.0);
    EXPECT_EQ(sc.seed, 1UL);
}

// The target only sets the direction: azimuth clockwise from North.
TEST(Config, TargetDirectionSetsAzimuth) {
    const double mach1 = constants::kMach;
    Vec3 north = parseScenario(scenarioJson("", threatJson(1, "[0,1000,0]"))).threats[0].velocity();
    Vec3 east  = parseScenario(scenarioJson("", threatJson(1, "[1000,0,0]"))).threats[0].velocity();
    Vec3 south = parseScenario(scenarioJson("", threatJson(1, "[0,-1000,0]"))).threats[0].velocity();
    Vec3 west  = parseScenario(scenarioJson("", threatJson(1, "[-1000,0,0]"))).threats[0].velocity();
    expectVecNear(north, {0, mach1, 0});
    expectVecNear(east, {mach1, 0, 0});
    expectVecNear(south, {0, -mach1, 0});
    expectVecNear(west, {-mach1, 0, 0});
}

TEST(Config, RejectsBrokenJson) {
    EXPECT_THROW(parseScenario("{ \"dt\": "), std::runtime_error);
}

TEST(Config, RejectsMissingField) {
    // The threat has no speed_mach.
    const std::string text = scenarioJson(
        "", R"json({"id":1,"launch":[0,0,0],"target":[0,1000,0],"angle_deg":20})json");
    EXPECT_THROW(parseScenario(text), std::runtime_error);
}

TEST(Config, RejectsDuplicateIds) {
    const std::string t = threatJson(1, "[0,1000,0]");
    EXPECT_THROW(parseScenario(scenarioJson("", t + "," + t)), std::runtime_error);
}

TEST(Config, RejectsNonPositiveDt) {
    EXPECT_THROW(parseScenario(scenarioJson("\"dt\":0,", threatJson(1, "[0,1000,0]"))),
                 std::runtime_error);
}

TEST(Config, RejectsEmptyThreatList) {
    EXPECT_THROW(parseScenario(scenarioJson("", "")), std::runtime_error);
}

TEST(Config, MissingFileGivesClearError) {
    EXPECT_THROW(loadScenario("no/such/file.json"), std::runtime_error);
}

// End to end: the file's shot lands close to the exact formula (predicted error about 6.4 m).
TEST(Config, ExampleFlightMatchesFormula) {
    Scenario sc = parseScenario(kExample);
    Threat& th = sc.threats[0];
    long guard = 0;
    while (th.active() && guard++ < 10000000) {
        th.update(sc.dt);
    }
    EXPECT_NEAR(th.impactPoint().x, analytic::range(2.0 * constants::kMach, 20.0), 15.0);
    EXPECT_NEAR(th.flightTime(), analytic::flightTime(2.0 * constants::kMach, 20.0), 0.05);
}