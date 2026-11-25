#pragma once

// The storyteller and news (Topic 5 D-E, #14-#16, #20-#21, L7, L7b, L7c, S6; MG30).
//
// Events are built from real league state (boiling points, contract years, streaks, blowouts, trade
// requests, holdouts, star extensions), each with a traceable cause; the pacing slider spaces out a team's
// major events; a core cast of marquee people gets more of the story. Press conferences happen only at big
// moments. The news feed, weekly recaps and decision cards come out of the same state.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

double boiling_point(const World& w, const Player& p);   // hidden pressure (L7b)
void story_cast_refresh(World& w);                       // the 8-12 marquee people
void story_week(World& w, int week);                     // after a week's games: events, cards, press conferences, the recap
void story_playoffs(World& w);                           // press conferences for playoff games (after the bracket)
void news_scan(World& w);                                // daily: notable transactions make the feed
// Fires a story event (a major one respects the pacing; false when the pacing held it back).
bool story_fire(World& w, const std::string& team, const std::string& kind, const std::string& cause, const std::vector<std::string>& people);
void press_conference(World& w, const std::string& team, const std::string& moment, const std::string& playerId, const std::string& opponent);

} // namespace fmgmt
