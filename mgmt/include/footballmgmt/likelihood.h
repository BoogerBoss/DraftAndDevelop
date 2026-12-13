#pragma once

// Likelihood words (Answers 5, Rob 2026-11-20; #24 ladder E, F45): what a team's staff think will happen, shown first on
// the player page, the contract screen and the draft board as a ladder word (Very unlikely -> Very likely) plus the
// 4-block meter (how well the team knows him). Three readings:
//   - risk of leaving (your players): will he walk when his deal ends? On the contract screen it follows the offer.
//   - chance of reaching the market (other teams' players): will his team let him reach free agency?
//   - will he declare (college underclassmen, before the declare date).
// They are estimates from what the team can see (its read of him, his contract, his team), never the hidden truth;
// the soak checks how well the words come true. Settings: contracts/negotiation.json `likelihood`.

#include <map>
#include <string>

#include "footballmgmt/negotiation.h"
#include "footballmgmt/world.h"

namespace fmgmt {

struct Likelihood {
    double chance = 0;  // 0-1
    std::string word;   // ladder E
    int meter = 0;      // 1-4: how well the team knows him (0 = not shown)
    std::string why;    // the main reason, in words
};

// Your player: the chance he leaves when his deal ends. With an offer: the chance he turns it down and leaves (the
// contract screen); without: at his market value, faded by the years left on his deal (the player page).
Likelihood leave_risk(const World& w, const std::string& team, const Player& p, const Offer* offer = nullptr);
// leave_risk's chance alone, no offer (M6 speed: the projection reads only the number, for every player every day)
double leave_chance(const World& w, const std::string& team, const Player& p);
// Another team's player: the chance he reaches free agency (his deal ends and his team doesn't keep him).
Likelihood market_chance(const World& w, const std::string& viewer, const Player& p);
// An underclassman: the chance he declares for the draft. `rank` is his place on the public board; personality counts
// as far as the viewer knows his character (known = 0-1; the truth is 1).
double declare_chance(const World& w, const Player& p, int rank, double known = 1.0);
Likelihood will_declare(const World& w, const std::string& viewer, const Player& p, int rank);
// The public board the declarations read (player -> rank), for the underclassmen of the class after this season.
std::map<std::string, int> declare_ranks(const World& w);

// The soak: predictions at week 9 (others' expiring players, a neutral viewer; the underclassmen), and what happened
// (at the new league year: who reached the market; at the declare deadline: who declared).
void record_likelihood_predictions(World& w);
void record_market_outcomes(World& w);
void record_declare_outcomes(World& w);

// The export: one team's likelihood words (its players' risk of leaving with an offer curve, other teams' players
// reaching the market, the underclassmen on its board).
Json likelihood_json(const World& w, const std::string& team);

} // namespace fmgmt
