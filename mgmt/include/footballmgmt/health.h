#pragma once

// Health, seasonal fog bands, coach traits and facilities (Topic 4 C-D, #11, T1, P3, P5, P6; MG26).
//
// Injuries remain a placeholder generator (sim-integration-notes 3.4): the sim will supply contact events;
// inflict_injury() is the hook it calls with a body part and a severity. Everything else here (recovery
// ranges behind the fog, re-injury, treatment, the Wednesday report, playing hurt, wear, rotation, travel
// fatigue, seasonal bands, coach traits, facilities) is the management layer's own.

#include <string>
#include <utility>

#include "footballmgmt/world.h"

namespace fmgmt {

// --- injuries
// Hurts a player: body part (weighted when empty), games out from the placeholder distribution scaled by
// proneness and wear, severity, the team's fogged recovery range; permanent loss for severe injuries.
void inflict_injury(World& w, const std::string& team, const std::string& playerId, const std::string& source, Rng& r, const std::string& bodyPart = "");
// Weekly: treatment, ranges narrowing, re-injury windows, playing-hurt decisions, the Wednesday report.
void health_week(World& w, const std::string& team, int week);
// After a game: wear from snaps (x his group, rotation, toughness and prevention), aggravation for those who
// played hurt.
void health_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares);
// #32: a player's injury-chance weight from his state: (1 + 0.8 F) x (1 + 0.6 W) x (1 + 0.5 R).
double injury_weight(const World& w, const PlayerFile& f);
// #32: the team's prevention (head athletic trainer and S&C coach): injuries and wear from hits x (1.1 - 0.2 x prevention / 20).
double prevention_mult(const World& w, const std::string& team);
// #32: how much wear each hit adds for him (1.2 - 0.4 x toughness / 99).
double toughness_mult(const World& w, const Player& p);
// #32: the recovery staff (physios' and S&C coach's Conditioning, 60 / 40; 1-20) and the medical centre's multiplier.
double recovery_staff(const World& w, const std::string& team);
double medical_centre_mult(const World& w, const std::string& team);
// Every day outside camp and the season: fatigue recovers, wear clears and rust builds a week at a time (#32).
void health_daily(World& w);
// The placeholder result's travel penalty for the away team (strength points).
double travel_penalty(const World& w, const std::string& home, const std::string& away);
// Rotation adjustment to the backup's share for a group this week (keep fresh / grind).
double rotation_backup_share(const World& w, const std::string& team, const std::string& group);

// --- seasonal fog bands: what the team sees of its own player's overall (centre, half-width)
std::pair<double, double> season_band(const World& w, const std::string& team, const Player& p);

// --- coach traits
void assign_coach_traits(World& w); // once, at the franchise start (deterministic per staff member)
// Sum (additive fields) or product (multiplier fields) of a trait field over a team's coaches; for
// devCoaching the trait's group / maxAge filters apply to the player.
double trait_add(const World& w, const std::string& team, const std::string& field, const Player* p = nullptr);
double trait_mult(const World& w, const std::string& team, const std::string& field);
// Development's coaching input for a player (side coordinator, traits, training facilities).
double coaching_input(const World& w, const std::string& team, const Player& p);

// --- facilities
void init_facilities(World& w);
void facilities_new_league_year(World& w); // decline / upkeep, the AI's upgrade from the placeholder budget
void facilities_daily(World& w);           // builds finishing
double facility_effect(const World& w, const std::string& team, const std::string& type);
std::string buy_facility_level(World& w, const std::string& team, const std::string& type, int level); // "" = ordered

} // namespace fmgmt
