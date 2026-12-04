#include <gtest/gtest.h>
#include "Vec3.h"

static void expectVecNear(const Vec3& a, const Vec3& b, double tol = 1e-9) {
    EXPECT_NEAR(a.x, b.x, tol);
    EXPECT_NEAR(a.y, b.y, tol);
    EXPECT_NEAR(a.z, b.z, tol);
}

TEST(Vec3, DefaultIsZero)       { expectVecNear(Vec3{}, {0, 0, 0}); }
TEST(Vec3, Addition)            { expectVecNear(Vec3{1, 2, 3} + Vec3{4, 5, 6}, {5, 7, 9}); }
TEST(Vec3, Subtraction)         { expectVecNear(Vec3{4, 5, 6} - Vec3{1, 2, 3}, {3, 3, 3}); }
TEST(Vec3, ScalarBothOrders)    { expectVecNear(2.0 * Vec3{1, 2, 3}, Vec3{1, 2, 3} * 2.0); }
TEST(Vec3, DotPerpendicular)    { EXPECT_DOUBLE_EQ(Vec3(1, 0, 0).dot({0, 1, 0}), 0.0); }
TEST(Vec3, DotValue)            { EXPECT_DOUBLE_EQ(Vec3(1, 2, 3).dot({4, 5, 6}), 33.0); }
TEST(Vec3, CrossXY_isZ)         { expectVecNear(Vec3(1, 0, 0).cross({0, 1, 0}), {0, 0, 1}); }
TEST(Vec3, CrossAntiCommutes)   {
    Vec3 a{1, 2, 3}, b{4, 5, 6};
    expectVecNear(a.cross(b), b.cross(a) * -1.0);
}
TEST(Vec3, Length345)           { EXPECT_DOUBLE_EQ(Vec3(3, 4, 0).length(), 5.0); }
TEST(Vec3, NormalizedLengthOne) { EXPECT_NEAR(Vec3(2, -7, 4).normalized().length(), 1.0, 1e-12); }
TEST(Vec3, NormalizeZeroSafe)   { expectVecNear(Vec3{}.normalized(), {0, 0, 0}); }