#pragma once

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

// The weekly development step for the franchise (progression.md sections 5-9, #26, #3, #27): every week of the year
// every player's ratings grow and decline from that week's practice, snaps, grade, staff and facilities; position
// proficiency and scheme knowledge grow in the same step. Run once a week (the last day of each league week).
void development_week(World& w);
// The day of the league week the step runs on (every 7th day from the league-year start).
bool development_day(const World& w);

// The column multipliers (progression 5e) a team's staff and facilities give: S&C and the weight room (size / speed),
// the training facility (all practice growth), the film facility (mental), staff stability, season wear.
std::array<double, kColumns> development_multipliers(const World& w, const Player& p);

// Season end: clutch grows with big-game experience (#27: about +1 per two seasons of real playoff and late-and-close
// snaps, at most +3 a career, never past 20).
void clutch_season_end(World& w);

// The league year: coaches' personality drifts with age and, for young coaches, toward the coach above them, scaled
// by coachability, capped a season (#27 section 4).
void coach_personality_season(World& w);

} // namespace fmgmt
