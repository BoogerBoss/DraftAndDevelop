#pragma once

// #125 GM hot seat (docs/design/proposals/125-gm-hot-seat.md; data ai/hot_seat.json). An AI GM whose owner standing is
// Low or Very low feels pressure (more in his contract's last year) and responds by personality and odds: All in, Hold
// steady, Play it safe, or (rarely) a reset into a declared Rebuild. Each response is only a scaled shift of #9's
// value levers (horizon, risk quantile, his own picks) and of his trade activity; owner approval of big deals still
// holds. Pressure ends when his standing is back to Neutral or he's fired. Your team (and your delegated GM) never
// feels it, but a Rebuild declared under pressure buys less patience for everyone (Q6).

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

void hot_seat_daily(World& w);         // pressure from standing; a response rolled when it starts; the soak's daily count
void hot_seat_season_review(World& w); // re-rolled if it lasts into a new season; the soak's season records

// "" (no pressure) | all_in | hold_steady | play_safe | reset
std::string hot_seat_response(const World& w, const std::string& team);
double hot_seat_pressure(const World& w, const std::string& team); // 0.5 at Low, 1 at Very low, +0.25 in his last year (max 1)
double hot_seat_scale(const World& w, const std::string& team);    // pressure x his lean (0-1)

// The levers (neutral without pressure)
double hot_seat_horizon_pull(const World& w, const std::string& team); // share of the way to Win now's horizon weights
double hot_seat_risk_shift(const World& w, const std::string& team);   // added to his risk quantile
double hot_seat_own_pick_factor(const World& w, const std::string& team); // his own picks' value x this
double hot_seat_activity(const World& w, const std::string& team);     // trade-call odds x this
bool hot_seat_buyer(const World& w, const std::string& team);           // All in: a deadline buyer

// Q6: the share of a declared Rebuild's patience that counts, by the standing when it's declared (1; Low 0.5; Very low 0.25)
double rebuild_patience_share(const World& w, const std::string& team);

} // namespace fmgmt
