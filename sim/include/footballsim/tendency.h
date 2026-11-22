#pragma once
// Tendencies (#74; docs/rulebook.md section 14, "The QB's tendencies"): what a player chooses, never
// how well. They come in on 1..20 like the rest of the person model (10 = neither end) and the sim
// reads them on 0..100 (50 = neither).

#include "footballsim/scalar.h"

namespace fsim {

// 1..20 -> 0..100: 1 -> 0, 10 -> 50, 20 -> 100, straight lines between. Whoever fills a tendency
// field from a 1..20 number converts here.
constexpr int tendency_100(int t20)
{
    const int t = t20 < 1 ? 1 : (t20 > 20 ? 20 : t20);
    return t <= 10 ? (t - 1) * 50 / 9 : 50 + (t - 10) * 5;
}

// 0..100 back to the 1..20 it came from (the nearest).
constexpr int tendency_20(int t100)
{
    const int t = t100 < 0 ? 0 : (t100 > 100 ? 100 : t100);
    return t <= 50 ? 1 + (t * 9 + 25) / 50 : 10 + (t - 50 + 2) / 5;
}

// A game plan's lean (#74 A5; tendencies step 5): the tendency moved `dial` points on 1..20, kept to
// 1..20. A dial of 0 leaves it exactly as it was.
constexpr int tendency_shift(int t100, int dial)
{
    if (dial == 0) return t100;
    return tendency_100(tendency_20(t100) + dial);
}

// A tendency's lean as a multiplier on how often he makes the choice: x0.2 at 0, x1 at 50, x1.8 at 100.
inline Scalar tendency_lean(int t100) { return Scalar(0.2) + Scalar(1.6) * Scalar(t100) / 100; }

} // namespace fsim
