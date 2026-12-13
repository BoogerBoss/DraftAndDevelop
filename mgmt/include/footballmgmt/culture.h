#pragma once

// Discipline, meetings, approval, earned team identity and rivalries (Topic 5 C-D, S5-S8, L6, L8; MG29).

#include <string>
#include <utility>

#include "footballmgmt/world.h"

namespace fmgmt {

// --- discipline: the team's code of conduct (weekly) and the league's (incidents -> rulings -> appeals)
void conduct_week(World& w, const std::string& team);
void league_discipline_week(World& w, const std::string& team);
void league_discipline_daily(World& w);  // rulings due
void flagrant_fouls(World& w, const std::string& team); // post-game fines, doubling for repeats

// --- meetings
void camp_opening_meetings(World& w);                     // the head coach's tone for the season
void post_game_meeting(World& w, const std::string& team); // praise after a win, call out effort after a loss
// The staff pop-up's one-time fixes for a held club (Rob 2026-12-12): the camp-opening meeting in this tone; the
// post-game meeting after this game ("" or why not)
void hold_camp_meeting(World& w, const std::string& team, const std::string& tone);
std::string hold_post_game_meeting(World& w, const std::string& team, const std::string& gameId);
void exit_interviews(World& w);                           // season end: captains and unhappy players
double tone_mult(const World& w, const std::string& team, bool win); // how wins / losses land this season

// --- approval (5 groups, 0-100 inside; labels and trends outside)
void approval_week(World& w, const std::string& team);
// #41: a media reason (an event that fades; results and the PR director are standing reasons refreshed weekly).
void media_reason(World& w, const std::string& team, double size, const std::string& cause, int fadeWeeks = 8, const std::string& kind = "event");
// #41: the readings behind the Players and Staff groups (-100..100 ties, weighted) and each group's Why? lines.
double staff_tie_reading(const World& w, const std::string& team);
std::vector<std::pair<std::string, double>> approval_why(const World& w, const std::string& team, const std::string& group);
std::string approval_label(const World& w, double value);
std::string approval_trend(const World& w, const std::string& team, const std::string& group); // up | down | steady

// --- team identity (earned, at each season's end)
void identity_season_end(World& w);
std::pair<std::string, std::string> team_identity(const World& w, const std::string& team); // label, strength ("" = none)
double identity_fa_pull(const World& w, const std::string& team, const Player& p);

// --- rivalries (team vs team)
double rivalry(const World& w, const std::string& a, const std::string& b);
void rivalry_init(World& w);
void rivalry_after_game(World& w, const GameResult& g, bool playoff);
void rivalry_scan(World& w);      // daily: trades and free-agent departures between teams
void rivalry_new_league_year(World& w);

} // namespace fmgmt
