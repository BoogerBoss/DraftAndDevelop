#include "footballcall/winprob.h"

#include <algorithm>
#include <cmath>

namespace fcall {

double win_prob(int margin, double seconds_left, int yardline)
{
    // Expected points of the possession, by field position (about -0.8 at the own 1, +5.5 at the 1 to go).
    const double ep = 0.065 * yardline - 0.9;
    const double t = std::max(seconds_left, 0.0) / 3600.0;
    const double sigma = 13.0 * std::sqrt(t) + 0.6; // points still to come, one standard deviation
    const double z = (margin + ep * std::min(1.0, 0.4 + t)) / sigma;
    return 0.5 * std::erfc(-z / std::sqrt(2.0));
}

double game_seconds_left(int quarter, double clock, int quarters, double quarter_seconds)
{
    if (quarter > quarters) return clock; // overtime: its own period
    return (quarters - quarter) * quarter_seconds + clock;
}

} // namespace fcall
