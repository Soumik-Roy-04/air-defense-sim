#include <gtest/gtest.h>

#include <stdexcept>

#include "Threat.h"

// Decimals carry tiny rounding errors, so compare with a tolerance instead of ==.
static void expectVecNear(const Vec3& a, const Vec3& b, double tol = 1e-9) {
    EXPECT_NEAR(a.x, b.x, tol);
    EXPECT_NEAR(a.y, b.y, tol);
    EXPECT_NEAR(a.z, b.z, tol);
}

// Convention check: x = East, y = North, z = Up, azimuth clockwise from North.
TEST(ThreatLaunch, AzimuthZeroIsNorth) {
    Threat t = Threat::launch(1, {0, 0, 0}, 100.0, 0.0, 0.0);
    expectVecNear(t.velocity(), {0, 100, 0});
}

TEST(ThreatLaunch, AzimuthNinetyIsEast) {
    Threat t = Threat::launch(1, {0, 0, 0}, 100.0, 0.0, 90.0);
    expectVecNear(t.velocity(), {100, 0, 0});
}

TEST(ThreatLaunch, ElevationNinetyIsStraightUp) {
    Threat t = Threat::launch(1, {0, 0, 0}, 100.0, 90.0, 0.0);
    expectVecNear(t.velocity(), {0, 0, 100});
}

TEST(ThreatLaunch, SpeedIsPreserved) {
    Threat t = Threat::launch(1, {0, 0, 0}, 250.0, 30.0, 45.0);
    EXPECT_NEAR(t.speed(), 250.0, 1e-9);
}

TEST(ThreatLaunch, KeepsOriginAndId) {
    Threat t = Threat::launch(7, {10, 20, 30}, 50.0, 10.0, 10.0);
    EXPECT_EQ(t.id(), 7);
    expectVecNear(t.position(), {10, 20, 30});
}

TEST(ThreatLaunch, RejectsNegativeSpeed) {
    EXPECT_THROW(Threat::launch(1, {0, 0, 0}, -1.0, 0.0, 0.0), std::invalid_argument);
}

TEST(ThreatLaunch, RejectsElevationAboveNinety) {
    EXPECT_THROW(Threat::launch(1, {0, 0, 0}, 100.0, 91.0, 0.0), std::invalid_argument);
}

TEST(ThreatUpdate, StraightLineWithoutGravity) {
    Threat t(1, {0, 0, 100}, {100, 0, 0});
    for (int i = 0; i < 500; ++i) {
        t.update(0.01);
    }
    expectVecNear(t.position(), {500, 0, 100});
    EXPECT_NEAR(t.flightTime(), 5.0, 1e-9);
}

TEST(ThreatUpdate, CopyIsIndependent) {
    Threat a(1, {0, 0, 0}, {1, 0, 0});
    Threat b = a;                       // a snapshot: what-if branching will rely on this
    b.update(1.0);
    expectVecNear(a.position(), {0, 0, 0});
    expectVecNear(b.position(), {1, 0, 0});
}