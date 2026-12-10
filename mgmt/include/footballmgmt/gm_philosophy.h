#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// #44 GM philosophy (proposals/44-gm-philosophy.md; data ai/philosophies.json). The seven scales and the positional
// sliders already drive behaviour (#9 section 9); this file seeds them from the man, reads the labels and themes,
// moves money by the sliders, holds the scheme leans and drifts it all a little each season.

// A1-A2, A4: a GM's philosophy from who he is: his personality and age, a stand-in background (#68), his mentor's
// philosophy (mentor = nullptr for none) and his owner, plus noise. Labels and the theme are read at the end.
Philosophy seed_philosophy(const World& w, const Staff& gm, const std::string& team, const Philosophy* mentor, const std::string& mentorId, Rng& r);
// A new GM (a hire): his mentor, when he has one, is a GM already in the league.
Philosophy roll_philosophy(const World& w, const Staff& gm, const std::string& team, Rng& r);
// A5 / A2: the labels (the strongest one or two, the theme among them) and the theme word, read from the numbers.
void label_philosophy(const World& w, Philosophy& ph);

// A2 money: what this team's GM pays for a position group, as a multiplier on his price limit and offers
// (1 +/- 0.04 a slider point, 0.92-1.08).
double gm_price_factor(const World& w, const std::string& team, const std::string& group);

// A4: the family on a side (offence | defence) the GM prefers, "" when no lean is strong enough.
std::string scheme_preference(const World& w, const Philosophy& ph, const std::string& side);
// How strongly the team values scheme fit: x(1 + fitPerLean x his strongest lean on either side).
double gm_fit_weight(const World& w, const std::string& team);
// Weight of a scheme family for this GM's team when a head coach (or the first staff) picks schemes.
double scheme_pick_weight(const World& w, const std::string& team, const std::string& family, double baseWeight);
// A4: a new head coach brings schemes, picked toward the GM's leans (replaces the one-time roll for this team).
void pick_schemes_for_head_coach(World& w, const std::string& team);

// A3 draft method: the GM's need bonus at his horizon, and the character and small-school costs on his board.
double draft_need_bonus(const World& w, const std::string& team, const Player& p);
double draft_character_cost(const World& w, const std::string& team, const Player& p);
double draft_small_school_cost(const World& w, const std::string& team, const Player& p);

// A7: each GM's drift once a season (after the playoffs); labels re-read.
void gm_philosophy_season_end(World& w);
// #72 hook: a GM's bets (his deals' hindsight against his own signing view) as a push on aggressive / fa_spender,
// -1..+1; 0 when he has no graded deals yet.
double gm_bets_push(const World& w, const std::string& gmId);

// Words for the export: a scale as the #24 two-ended word ("Very Aggressive", "Balanced", "Cautious").
std::string scale_word(const World& w, const std::string& scale, int value);

// The fog (Rob 2026-12-06): may `viewer` (a team id; "" = the public) see this GM's labels and theme? His own club
// always; anyone once his record shows them (publicRead.revealDeals deals on his record). His scales never leave his club.
bool philosophy_seen(const World& w, const std::string& gmId, const std::string& viewer);

} // namespace fmgmt
