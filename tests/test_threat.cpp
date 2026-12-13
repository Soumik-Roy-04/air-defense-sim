#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "Analytic.h"
#include "Constants.h"
#include "Threat.h"

// Decimals carry tiny rounding errors, so compare with a tolerance instead of ==.
static void expectVecNear(const Vec3& a, const Vec3& b, double tol = 1e-9) {
    EXPECT_NEAR(a.x, b.x, tol);
    EXPECT_NEAR(a.y, b.y, tol);
    EXPECT_NEAR(a.z, b.z, tol);
}

// ---------- launch ----------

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

// ---------- gravity ----------

// Semi-implicit Euler has an exact closed form after n steps of size dt (t = n * dt):
//   z = z0 + v0*t + 0.5*a*t^2 + 0.5*a*dt*t
// The last term is the method's own error. If the code matches it, the code does what I think.
TEST(ThreatGravity, FreeFallMatchesIntegratorFormula) {
    const double dt = 0.01;
    const int n = 100;
    const double t = n * dt;
    const double g = constants::kGravity;

    Threat th(1, {0, 0, 100}, {0, 0, 0});
    for (int i = 0; i < n; ++i) {
        th.update(dt);
    }
    EXPECT_NEAR(th.position().z, 100.0 - 0.5 * g * t * t - 0.5 * g * dt * t, 1e-9);
    EXPECT_NEAR(th.velocity().z, -g * t, 1e-9);
    EXPECT_NEAR(th.flightTime(), t, 1e-9);
}

TEST(ThreatGravity, HorizontalSpeedIsUnchanged) {
    Threat th = Threat::launch(1, {0, 0, 1000}, 100.0, 0.0, 90.0);   // level, due East
    const double vx = th.velocity().x;
    for (int i = 0; i < 100; ++i) {
        th.update(0.01);
    }
    EXPECT_NEAR(th.velocity().x, vx, 1e-12);
    EXPECT_NEAR(th.velocity().y, 0.0, 1e-9);
}

TEST(ThreatGravity, PeakHeightIsCloseToFormula) {
    Threat th = Threat::launch(1, {0, 0, 0}, 300.0, 45.0, 90.0);
    double maxZ = 0.0;
    for (int i = 0; i < 3000; ++i) {
        th.update(0.01);
        maxZ = std::max(maxZ, th.position().z);
    }
    const double exact = analytic::maxHeight(300.0, 45.0);
    EXPECT_NEAR(maxZ, exact, 0.01 * exact);                          // within 1 percent
}

TEST(ThreatGravity, CopyIsIndependent) {
    Threat a(1, {0, 0, 1000}, {1, 0, 0});
    Threat b = a;                                                    // a snapshot: what-if branching relies on this
    b.update(1.0);
    expectVecNear(a.position(), {0, 0, 1000});
    EXPECT_NEAR(b.position().x, 1.0, 1e-9);
}

// impact

// Flies one threat to the ground at a fixed dt and returns the landing x (East).
static double simulatedRange(double dt) {
    Threat th = Threat::launch(1, {0, 0, 0}, 300.0, 45.0, 90.0);
    long guard = 0;
    while (th.active() && guard++ < 100000000) {      // the limit protects against an endless loop
        th.update(dt);
    }
    return th.impactPoint().x;
}

TEST(ThreatImpact, LandsOnTheGround) {
    Threat th = Threat::launch(1, {0, 0, 0}, 300.0, 45.0, 90.0);
    long guard = 0;
    while (th.active() && guard++ < 1000000) {
        th.update(0.01);
    }
    EXPECT_FALSE(th.active());
    EXPECT_EQ(th.status(), Threat::Status::Impacted);
    EXPECT_DOUBLE_EQ(th.impactPoint().z, 0.0);
    expectVecNear(th.position(), th.impactPoint());
}

TEST(ThreatImpact, RangeAndTimeAreCloseToFormula) {
    Threat th = Threat::launch(1, {0, 0, 0}, 300.0, 45.0, 90.0);
    long guard = 0;
    while (th.active() && guard++ < 1000000) {
        th.update(0.01);
    }
    EXPECT_NEAR(th.impactPoint().x, analytic::range(300.0, 45.0), 5.0);        // predicted error about 2.1 m
    EXPECT_NEAR(th.flightTime(), analytic::flightTime(300.0, 45.0), 0.05);     // predicted error about 0.01 s
}

TEST(ThreatImpact, FreeFallTimeMatchesFormula) {
    Threat th(1, {0, 0, 10}, {0, 0, 0});                                       // dropped from 10 m
    long guard = 0;
    while (th.active() && guard++ < 1000000) {
        th.update(0.001);
    }
    EXPECT_NEAR(th.flightTime(), std::sqrt(2.0 * 10.0 / constants::kGravity), 0.005);
}

TEST(ThreatImpact, StopsMovingAfterImpact) {
    Threat th(1, {0, 0, 1}, {0, 0, 0});
    long guard = 0;
    while (th.active() && guard++ < 1000000) {
        th.update(0.01);
    }
    const Vec3 landed = th.position();
    const double time = th.flightTime();
    for (int i = 0; i < 10; ++i) {
        th.update(0.01);
    }
    expectVecNear(th.position(), landed);
    EXPECT_DOUBLE_EQ(th.flightTime(), time);
}

// First-order method: dividing dt by 10 should divide the error by about 10.
TEST(ThreatImpact, ErrorShrinksLinearlyWithDt) {
    const double exact = analytic::range(300.0, 45.0);
    const double e1 = std::abs(simulatedRange(0.1) - exact);
    const double e2 = std::abs(simulatedRange(0.01) - exact);
    const double e3 = std::abs(simulatedRange(0.001) - exact);
    EXPECT_NEAR(e1 / e2, 10.0, 2.0);
    EXPECT_NEAR(e2 / e3, 10.0, 2.0);
}    
