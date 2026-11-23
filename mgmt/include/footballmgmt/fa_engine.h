#pragma once

// #40 A5 the free-agency days, the engine pieces (09 5f): opening day in hours, verbal agreements that fall through by
// the rival gap, his personality and his agent's style (and that you can break, at a reputation cost), the "teams he's
// considering" list fogged by your scouts and his agent's openness, simple visits that he can decline, signing reasons
// with coaching quality and the depth chart's opportunity weighted by the type of player, the comp-pick projection
// (for you, fogged, and for AI teams, which weigh it), and the pre-window interest word (00 §13, #60 dropped).
// Settings: contracts/free_agency.json `engine`.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// --- verbal agreements
// The chance a verbal agreement in the negotiating window falls through at the opening: the base, more with a big rival
// gap (the best rival's pull over his verbal team's), less for a loyal or professional player, by his agent's style.
double verbal_fall_through_chance(const World& w, const FaOffer& verbal);
// You break a verbal agreement (a reputation cost; his agent remembers).
std::string break_verbal(World& w, const std::string& team, const std::string& playerId);

// --- "teams he's considering"
struct Considering { std::string team; std::string word; }; // word: leading | in the mix | outside chance
// What `viewer` knows of the teams with offers in for him (his agent's openness and your scouts' knowledge of him set
// how many you see; your own team is always shown).
std::vector<Considering> teams_considering(const World& w, const std::string& viewer, const std::string& playerId);

// --- visits (simple version)
// Invite him for a visit: a few a day per team; he can decline (close to a deal elsewhere, a poor fit, a bad agent
// relationship; stars decline more). An accepted visit raises his interest in the team and tells it what matters to him.
std::string invite_visit(World& w, const std::string& team, const std::string& playerId);
bool visited(const World& w, const std::string& team, const std::string& playerId);

// --- signing reasons
// The pull of a team beyond money and his preferences (#40 A8): the depth chart's opportunity (his projected role
// there) and coaching quality (his position coaches' and head coach's teaching), weighted by the type of player
// (undrafted and young: opportunity and development first; veterans: contention and role), plus a visit's boost.
double signing_reasons_factor(const World& w, const std::string& team, const Player& p);

// --- compensatory picks
// The comp round a lost free agent would bring (0 = none) from his deal and last season (the built formula).
int comp_round_for(const World& w, const std::string& playerId, long long apy, int season);
struct CompProjection { std::string playerId; int round = 0; bool cancelled = false; };
// The team's projected comp picks for next draft from this league year's losses and gains so far (after
// cancellation); `fogged`: shown rounded to a word by your staff ("Likely a 4th-round comp pick").
std::vector<CompProjection> projected_comp_picks(const World& w, const std::string& team);
// Signing `playerId` (a compensatory free agent) at `apy` would cancel a projected pick of this round (0 = none).
int comp_pick_cost(const World& w, const std::string& team, const std::string& playerId, long long apy);
// The value (points) of a comp pick by round, for the AI's prices.
double comp_pick_points(const World& w, int round);

// --- #45 A8 fit marks: beside each preference that matters to him, how your team fits it on five levels
// (++ great, + good, · neutral, - poor, -- bad), fogged by how well your staff know what matters to him, plus an
// overall fit word (Great fit / Good fit / Neutral / Poor fit / Bad fit).
struct FitMark { std::string key, mark, word; int importance = 0; };
std::vector<FitMark> fit_marks(const World& w, const std::string& team, const std::string& playerId);
std::string overall_fit(const World& w, const std::string& team, const std::string& playerId);

// --- the pre-window interest word (#60's replacement)
// Before the negotiating window: how interested a player heading for free agency is in `team`, from your staff and
// agents you get on with (fogged), as a word: "Open to you" | "Interested" | "Unsure" | "Unlikely".
std::string interest_word(const World& w, const std::string& team, const std::string& playerId);

} // namespace fmgmt
