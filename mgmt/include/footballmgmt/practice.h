#pragma once

// Practice, rust and training (Topic 4 B, P1-P2, T2-T4; MG25).
//
// Each game week a team practises six days (day type, intensity, focus); the plan builds fatigue, grows
// players (the season's practice quality feeds development), wears rust off, installs the game plan and
// risks practice injuries. Rust is a ratings-only dip (technical / mental) from not playing or practising
// in pads, or returning from injury. Individual training and position retraining take their quality from
// the position coach and coordinator. The offseason programme (three phases) and training camp come before
// the season. Sim hooks: effective ratings with rust (rusted_rating), fatigue per player.

#include <array>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The AI's plan for this week (typical / no pads / recovery), within the rules' full-pads limits.
std::vector<PracticeDay> plan_practice_week(const World& w, const std::string& team, int week);
// Checks a plan against the practice rules ("" = legal).
std::string check_practice_plan(const World& w, const std::string& team, const std::vector<PracticeDay>& days, int week);
// Runs a week of practice for a team (called on game day, before the games).
void practice_week(World& w, const std::string& team, int week);
// After a game: snaps wear rust off and add fatigue; idle healthy players gather rust.
void rust_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares);
// Placeholder-result effects: install quality (strength points) and the starters' rust (points lost).
double install_edge(const World& w, const std::string& team);
double rust_penalty(const World& w, const std::string& team);
// A rating with rust applied (technical and mental ratings dip with the rust level).
double rusted_rating(const World& w, const Player& p, int ratingIndex);
// The season's practice quality for development (0.6-1.4) and the contact-skill growth from full pads.
double practice_quality(const World& w, const std::string& playerId);
// Individual training: the quality a player gets (0-1) from his position coach and coordinator.
double individual_quality(const World& w, const std::string& team, const Player& p);
void ai_individual_training(World& w);      // at camp: who trains individually (focus or retraining)
void offseason_programme_end(World& w);     // when phase 3 ends: adherence x quality -> rating gains
void training_camp_end(World& w);           // at the cut-down: camp growth and injuries; rust off
void practice_new_league_year(World& w);    // season counters reset
void apply_contact_growth(World& w, Player& p); // at development: full-pads units grow contact skills

} // namespace fmgmt
