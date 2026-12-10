#pragma once
#include <cmath>

// Rating curves for the #184 rulings (docs/design/proposals/184-code-changes.md): most rulings give a rate at ratings
// 99 / 75 / 50 / 30. rating_curve passes through all four, straight between them, and carries the end slopes on past
// 99 and below 30 (clamped at 0 when asked) - continuous, no flat tops or zero floors.

#include "footballsim/scalar.h"

namespace fsim {

// #184 item 64: motor, a 1-20 trait (was the 0-99 hustle rating), as a 0-1 effort: h = motor / 20, so 20 / 15 / 10 / 6
// read as the old 99 / 75 / 50 / 30.
inline Scalar motor_h(int motor) { const Scalar h = Scalar(motor) / 20; return h < 0 ? Scalar(0) : h > 1 ? Scalar(1) : h; }

inline Scalar rating_curve(int rating, Scalar at99, Scalar at75, Scalar at50, Scalar at30, bool floor0 = true)
{
    const Scalar r = static_cast<Scalar>(rating < 0 ? 75 : (rating > 120 ? 120 : rating));
    Scalar v;
    if (r >= 75) v = at75 + (at99 - at75) * (r - 75) / 24;
    else if (r >= 50) v = at50 + (at75 - at50) * (r - 50) / 25;
    else v = at30 + (at50 - at30) * (r - 30) / 20;
    return floor0 && v < 0 ? Scalar(0) : v;
}

// A top-heavy multiplier around 75 (the tackling factor in #184 items 114 and 122): e^(-up x (u - 0.75)) above 75,
// e^(down x (0.75 - u)) below. With up 3.8, down 1.05: x0.40 / 1.0 / 1.3 / 1.6 at 99 / 75 / 50 / 30.
inline Scalar top_heavy(int rating, Scalar up, Scalar down)
{
    const Scalar u = static_cast<Scalar>(rating < 0 ? 75 : (rating > 100 ? 100 : rating)) / 100;
    return u >= Scalar(0.75) ? std::exp(-up * (u - Scalar(0.75))) : std::exp(down * (Scalar(0.75) - u));
}

// #184 item 116 (ball security, Locked 2026-12-08): fumbles land about one per 400 / 130 / 70 / 40 touches at 99 / 75 /
// 50 / 30 - this is the factor against a 75 (x0.33 / 1 / 1.86 / 3.25). Every fumble roll scales its 75 chance by it.
inline Scalar fumble_curve(int ball_security)
{
    return rating_curve(ball_security, Scalar(1) / 400, Scalar(1) / 130, Scalar(1) / 70, Scalar(1) / 40) * 130;
}

// #184 item 33 (anticipation, read as trigger; Locked 2026-12-07): one reaction lag for every reaction read, steeper -
// about 0.03 s at 99, 0.12 at 75, 0.25 at 50, 0.35 at 30 - in ticks, at least 1. Fixed delays stay on top at each site.
inline int reaction_lag(int rating) { const int t = static_cast<int>(std::lround(60 * rating_curve(rating, Scalar(0.03), Scalar(0.12), Scalar(0.25), Scalar(0.35)))); return t < 1 ? 1 : t; }
inline int reaction_lag_u(Scalar u) { return reaction_lag(static_cast<int>(std::lround(u * 100))); }

} // namespace fsim
