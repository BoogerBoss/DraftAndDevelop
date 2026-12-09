#pragma once

// #87 The room's measures (group 7 G2; docs/design/proposals/87-room-measures.md; data locker/room.json).
//
// Three measures, each moving its own ratings:
// - Morale (mood.h, as built) moves a player's key technical ratings and loafing.
// - Chemistry (A) moves anticipation, play recognition, pre-snap and each group's teamwork ratings. It is one count
//   per pair of players on a side: practice time together (from when both joined) plus starts together, kept when
//   players move (former teammates who reunite keep half), read through a steep growth curve.
// - Buy-in (B) moves scheme discipline, hustle, toughness and freelancing. It reads #5's ties: each player's tie
//   with the head coach and with you (the decision-maker), weighted by voice.
// Voices (C): standing points x leadership make the tiers (Team leaders, Locker room voices, Core players, Low sway).
// The Room (D): the team's one word from morale and buy-in; the extremes need weeks of build-up and are sticky.
// Everything reads as words in the exports; numbers stay inside.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- A chemistry
struct ChemGroup {
    std::string id, label, side; // line, backfield, qb_receivers, receivers, front, linebackers, secondary, kicking, coverage
    double share = 0;            // 0..1 of full chemistry (weighted pairs)
    double before = -1;          // four weeks ago (-1: none)
    bool fresh = false;          // mostly just arrived ("New")
    std::vector<std::string> reasons;
};
double pair_share(const World& w, const std::string& team, const std::string& a, const std::string& b); // 0..1
std::vector<ChemGroup> chemistry_groups(const World& w, const std::string& team);
double side_chemistry(const World& w, const std::string& team, const std::string& side); // offence | defence | special
std::string chemistry_word(const World& w, double share, bool fresh = false);
// A4 (sim hook): the rating change for anticipation, play recognition, pre-snap and his group's teamwork ratings.
double chemistry_rating_delta(const World& w, const std::string& team, const Player& p);
// The placeholder result's strength from the sides' chemistry (budget: about -2 to +1 points a side).
double chemistry_points(const World& w, const std::string& team);
void chemistry_after_game(World& w, const std::string& team); // starts together (both starting in one unit)
void chemistry_week(World& w, const std::string& team);       // who's on the team since when; group history
void chemistry_seed(World& w);                                 // league creation: years together x start share
void chemistry_new_league_year(World& w);                      // retired players' pairs dropped

// ---- B buy-in
double player_buy_in_score(const World& w, const Player& p);   // -100..100: his ties with the head coach and you
// The team's buy-in, voice-weighted (-100..100), with its two lines.
double team_buy_in(const World& w, const std::string& team, double* coachLine = nullptr, double* youLine = nullptr);
double buy_in_rating_delta(const World& w, const Player& p);   // scheme discipline points, -8..+2 (#184 52, 66)
double buy_in_motor_mult(const World& w, const Player& p);     // his motor on the day, x0.80..x1.10 (#184 81)
double buy_in_points(const World& w, const std::string& team); // budget: about -3 to +1 points
double coaching_buy_in_factor(const World& w, const Player& p); // P41's coaching pull (1.0 = Neutral)
// A team-wide event (a story card's answer, a speak-out): a fading reason on every player's tie with you, sized in the
// old 0-100 buy-in points (x2 on the tie scale).
void buy_in_event(World& w, const std::string& team, double points, const std::string& cause);
// Sim hook, odds a play in percent (0 changes nothing): loafing from morale. (#184 67: buy-in's freelancing odds cut.)
double loaf_odds(const World& w, const Player& p);

// ---- C voices
double standing_points(const World& w, const std::string& team, const Player& p);
double voice_weight(const World& w, const std::string& team, const std::string& playerId); // 4 / 2 / 1.5 / 1
std::string tier_label(const std::string& tierId); // leader -> Team leaders, ...

// ---- D the Room
void room_week(World& w, const std::string& team); // after a game: buy-in reasons, standing, the Room
double room_points(const World& w, const std::string& team); // the extremes' extra (Toxic, Electric)
double team_morale(const World& w, const std::string& team); // voice-weighted morale, 0..100
double room_reason_scale(const World& w, const std::string& team, double size); // inside Toxic bad x2, Electric setbacks x0.5

// Everything above that changes a game's placeholder result (chemistry + buy-in + the Room's extremes), in strength.
double room_strength(const World& w, const std::string& team);

} // namespace fmgmt
