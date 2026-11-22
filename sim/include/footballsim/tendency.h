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

// A tendency's lean as a multiplier on how often he makes the choice: x0.2 at 0, x1 at 50, x1.8 at 100.
inline Scalar tendency_lean(int t100) { return Scalar(0.2) + Scalar(1.6) * Scalar(t100) / 100; }

} // namespace fsim
