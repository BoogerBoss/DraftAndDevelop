#pragma once

// #121 the fans' voice and #122 community work (group 13; docs/design/proposals/121-fans-voice-and-community.md; data
// story/fans.json). Nothing new is measured.
//
// #121: when a fan type's mood (MG32 satisfaction) moves notably, a short line in that type's voice appears, naming what
// moved it (a favourite traded, a big signing, a streak, prices, a new facility; else the results). No extra effect:
// the mood already moved. A Monday talk-radio recap after each game for your market: 3-5 calls, the loudest fan types
// first. The lines are public; the moods behind them stay the business staff's numbers.
// #122: players' own community work (a youth camp, a hospital visit, a charity drive) while Content or Happy, more from
// high loyalty or media (#6's Community favourite is one of them); a club programme in the offseason programme's slot
// (#49) that lifts Family and Core fans, pleases high-loyalty / high-media players who take part and, over seasons,
// earns the identity "Community club" (05 S8); goodwill: fans' confidence falls a little less for a community player's
// own bad news for a season or two (it never hides anything).
//
// The franchise's hooks (voices_*) run #56's posts and these together. State: World::social.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- the franchise's hooks
void voices_daily(World& w);                           // #56 posts from the day's transactions
void voices_week(World& w, const std::string& team);   // after fans_week: posts, fan lines, talk radio (your team), community work
void voices_programme(World& w);                       // the offseason programme's end: each team's community programme
void voices_season_end(World& w);                      // the champions' and playoff exits' posts

// ---- #121
void fans_voice_week(World& w, const std::string& team);
// Monday talk radio for a team's market after its latest game (built from the fan moods; your team's is kept).
RadioShow talk_radio(const World& w, const std::string& team);
std::vector<const FanLine*> fan_lines(const World& w, const std::string& team, std::size_t max = 50); // newest first ("" = league)
const RadioShow* latest_radio(const World& w, const std::string& team);

// ---- #122
void community_week(World& w, const std::string& team);
// One community event by a player (kind "" = one of the kinds, seeded): the news, his post, his goodwill.
void community_event(World& w, const std::string& team, const std::string& playerId, const std::string& kind = "");
// The club programme: run | skip | staff (the business staff choose; the default). "" or why not.
std::string set_community_programme(World& w, const std::string& team, const std::string& choice);
std::string community_programme_choice(const World& w, const std::string& team);
bool staff_would_run_programme(const World& w, const std::string& team); // the AI business staff's call
std::vector<const CommunityEvent*> community_events(const World& w, const std::string& team, int season); // "" team = league
// Goodwill: the share by which fans' confidence falls less for his own bad news (0 = none).
double goodwill(const World& w, const std::string& playerId);
// The season's fit for the "Community club" identity (culture.cpp's identity_season_end), 0-1.
double community_identity_fit(const World& w, const std::string& team);

} // namespace fmgmt
