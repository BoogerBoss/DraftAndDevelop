#include <doctest/doctest.h>

#include "footballsim/vec.h"

using namespace fsim;

TEST_CASE("Vec2 arithmetic")
{
    const Vec2 a{3, 4};
    const Vec2 b{1, -2};
    CHECK(a + b == Vec2{4, 2});
    CHECK(a - b == Vec2{2, 6});
    CHECK(a * 2 == Vec2{6, 8});
    CHECK(2 * a == Vec2{6, 8});
    CHECK(a / 2 == Vec2{1.5, 2});
    CHECK(-a == Vec2{-3, -4});
    CHECK(dot(a, b) == -5);
    CHECK(cross(Vec2{1, 0}, Vec2{0, 1}) == 1);
    CHECK(perp(Vec2{1, 0}) == Vec2{0, 1});
    CHECK(length(a) == doctest::Approx(5));
}

TEST_CASE("normalized_or falls back on zero vectors")
{
    const Vec2 n = normalized_or(Vec2{3, 4}, Vec2{1, 0});
    CHECK(n.x == doctest::Approx(0.6));
    CHECK(n.y == doctest::Approx(0.8));
    CHECK(normalized_or(Vec2{}, Vec2{0, 1}) == Vec2{0, 1});
}

TEST_CASE("clamp_length only shortens")
{
    CHECK(clamp_length(Vec2{0.3, 0.4}, 1) == Vec2{0.3, 0.4});
    const Vec2 c = clamp_length(Vec2{6, 8}, 5);
    CHECK(c.x == doctest::Approx(3));
    CHECK(c.y == doctest::Approx(4));
}

TEST_CASE("Vec3 basics")
{
    const Vec3 a{1, 2, 3};
    CHECK(a + Vec3{1, 1, 1} == Vec3{2, 3, 4});
    CHECK(dot(a, Vec3{1, 0, 0}) == 1);
    CHECK(cross(Vec3{1, 0, 0}, Vec3{0, 1, 0}) == Vec3{0, 0, 1});
    CHECK(a.xy() == Vec2{1, 2});
    CHECK(length(Vec3{2, 3, 6}) == doctest::Approx(7));
}

TEST_CASE("yards convert to metres")
{
    CHECK(yards(100) == doctest::Approx(91.44));
}
