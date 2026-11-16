#include <doctest/doctest.h>

#include <array>
#include <cstdint>

#include "footballsim/rng.h"

using namespace fsim;

TEST_CASE("PCG32 matches the reference implementation")
{
    // pcg32_srandom_r(&rng, 42, 54) from the PCG reference demo.
    Pcg32 rng(42, 54);
    const std::array<std::uint32_t, 6> expected = {
        0xa15c02b7u, 0x7b47f409u, 0xba1d3330u, 0x83d2f293u, 0xbfa4784bu, 0xcbed606eu};
    for (std::uint32_t e : expected) CHECK(rng.next_u32() == e);
}

TEST_CASE("same seed gives the same sequence, different seed a different one")
{
    Pcg32 a(1234), b(1234), c(1235);
    bool any_diff = false;
    for (int i = 0; i < 100; ++i) {
        const auto va = a.next_u32();
        CHECK(va == b.next_u32());
        any_diff |= (va != c.next_u32());
    }
    CHECK(any_diff);
}

TEST_CASE("next_below stays in range and hits every value")
{
    Pcg32 rng(7);
    std::array<int, 6> counts{};
    for (int i = 0; i < 6000; ++i) {
        const auto v = rng.next_below(6);
        REQUIRE(v < 6u);
        ++counts[v];
    }
    for (int c : counts) {
        CHECK(c > 850); // expected 1000 each
        CHECK(c < 1150);
    }
}

TEST_CASE("next_unit is in [0, 1) and averages about 0.5")
{
    Pcg32 rng(99);
    double sum = 0;
    for (int i = 0; i < 10000; ++i) {
        const Scalar u = rng.next_unit();
        REQUIRE(u >= 0);
        REQUIRE(u < 1);
        sum += u;
    }
    CHECK(sum / 10000 == doctest::Approx(0.5).epsilon(0.02));
}
