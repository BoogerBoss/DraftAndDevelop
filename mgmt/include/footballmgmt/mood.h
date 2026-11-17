#pragma once

// Mood and morale (Topic 5 A, L1-L5, S1-S3; MG27).
//
// A player's mood is a list of dated reasons with true sizes that fade; reactions are shaped by his
// personality and preferences and softened or sharpened by his coaches' Influence. The user sees the
// sign of each reason and the coaches' estimate of its size. Five morale levels change his key ratings on
// the field (sim hooks: morale_rating_delta, loaf_chance, freelance_chance) and feed negotiation, holdouts,
// trade requests (MG28) and development.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Adds a reason (size from the data, x preference importance, personality and coaches; `scale` x on top).
// Standing kinds replace the live one of that kind.
void add_mood_reason(World& w, const std::string& playerId, const std::string& kind, const std::string& cause, double scale = 1.0);
double mood_score(const World& w, const std::string& playerId);           // the truth
double reason_now(const World& w, const MoodReason& r);                    // a reason's size today (faded)
const Json& morale_level(const World& w, const std::string& playerId);    // the levels entry he's at
// On-field hooks (L2): key-rating change, loafing and freelancing chances per play.
double morale_rating_delta(const World& w, const Player& p);
double loaf_chance(const World& w, const Player& p);
double freelance_chance(const World& w, const Player& p);
// The coaches' estimate of a reason's size (sign kept; a guarded player hides small bad news: 0).
double coach_estimate(const World& w, const std::string& team, const Player& p, const MoodReason& r);
// The placeholder result's strength change from the starters' morale.
double morale_strength(const World& w, const std::string& team);

void mood_scan_log(World& w);                       // daily: reasons from new transactions
void mood_week(World& w, const std::string& team);  // after a game: playing time, results, pay; old reasons pruned
void mood_refresh_fit(World& w, const std::string& playerId); // the standing "fit" reason (his preferences vs this team)
void mood_new_league_year(World& w);                // fit for everyone

} // namespace fmgmt
