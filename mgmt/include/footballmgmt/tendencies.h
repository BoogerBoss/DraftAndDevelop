#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// #74 tendencies, the management side (proposals/74-qb-styles.md; data players/tendencies.json). Tendencies are
// 1-20 in the person model; the sim reads 0-100 (fsim::tendency_100, in sim_team.h).

// A3: seeded as odds from personality, body (speed, height, weight against his group) and his college scheme,
// never from his skill ratings or best role: 10 + lean (capped) + a bell-curve roll. Keyed by his id (its own
// stream). Also rolls his college scheme when he has none.
void seed_tendencies(const PlayerDefs& d, const Json& T, Player& p);
// His lean for one tendency (10 + capped lean), from what he is now.
double tendency_lean(const PlayerDefs& d, const Json& T, const Player& p, int idx);
// A3 soak: at least one relevant tendency clearly against his lean.
bool against_type(const PlayerDefs& d, const Json& T, const Player& p);
// A6: the style label read from tendencies only (just the name).
std::string style_label(const PlayerDefs& d, const Json& T, const std::string& group, const std::vector<int>& tendencies);
std::string style_of(const World& w, const Player& p);

// A4: every off-season, each tendency moves by the sum of the six pushes (+ a small roll), at most one step.
void tendencies_season_end(World& w);

// A5: a team's game-plan dials (-3..+3 per unit) for its next game; AI coordinators set them from the matchup.
void ai_game_plan_dials(World& w, const std::string& team, const std::string& opponent, double strengthGap);
// His effective tendency for this game (1-20): his own moved toward the unit's dial by his coachability and the
// game-plan coach's game preparation; a proud, uncoachable player sometimes ignores the game plan (his own).
int effective_tendency(const World& w, const std::string& team, const Player& p, const std::string& key);
// A proud (ego 15+), uncoachable (7 or less) player ignores the game plan this game (odds). Not "freelancing": that
// word is #87's buy-in effect (ignoring the play call).
bool ignores_game_plan(const World& w, const Player& p);
// A4 coaching pull: the blended Influence share (head coach 40 %, his side's coordinator 40 %, his position coach
// 20 %; a vacant role's share goes to the others in proportion), 0.4 at 1 to 1.0 at 20.
double coaching_influence_share(const World& w, const std::string& team, const std::string& group);
// #87 hook: his buy-in, multiplying the coaching pull. 1.0 until #87 is built.
double player_buy_in(const World& w, const Player& p);

// ------------------------------------------------------------------ #95 coach tendencies
// (proposals/95-coaching-style.md; data players/tendencies.json "coaches"). One list for everyone: a coach carries
// every tendency, the players' Aggression and Patience among them; his job reads six.

// T2: seeds every coach (and GM) with no tendencies yet: 10 + lean from personality, scheme and side + a roll. Keyed
// by his id (its own stream). Called once the league's staff exist, and again for new staff.
void seed_coach_tendencies(World& w);
// A coach's value (1-20; 10 for nobody). A general manager's Aggression is his philosophy's aggressive scale (#44:
// the same tendency, read where it lives).
int coach_tendency(const World& w, const Staff* s, const std::string& key);
// The word on #24's ladder for a coach's value, and the ends his job shows (More info; the list's ends otherwise).
std::string coach_tendency_word(const World& w, const std::string& key, int value);
std::pair<std::string, std::string> coach_tendency_ends(const World& w, const std::string& key, const std::string& role);
// T5: a value's effect on a straight line, 0 at 10 (neither end), effects[name][0] at 1 and [1] at 20 (a
// multiplier's ends are its values: 1 at 10).
double coach_effect(const World& w, const std::string& name, double value);
double coach_effect_mult(const World& w, const std::string& name, double value);
// The team's coach in a role (the first holder; nullptr = vacant), and whoever calls one side's plays.
const Staff* team_coach(const World& w, const std::string& team, const std::string& role);
const Staff* play_caller(const World& w, const std::string& team, bool offence);
// T3: coaches' six read tendencies drift every off-season (in tendencies_season_end).
void coach_tendencies_season_end(World& w);

// A7: how his style fits his team's schemes, as the team reads his tendencies: about -1.5..+1.5 role-overall points.
double style_fit_points(const World& w, const std::string& team, const Player& p);
// The team's read of a tendency (own players exact; others toward 10 by how little the scouts know).
double believed_tendency(const World& w, const std::string& team, const Player& p, int idx);

} // namespace fmgmt
