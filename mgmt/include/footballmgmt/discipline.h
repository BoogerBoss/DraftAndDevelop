#pragma once

// #107 Team discipline: the code of conduct's fines and benchings (docs/design/proposals/107-team-discipline.md;
// data locker/discipline.json; rulebook section 68).
//
// - The code: one row per infraction (1st, 2nd, 3rd+ offence this season: a fine and a benching). The head coach writes
//   it at the new league year by his coaching style; you can take it, edit any cell, refill a row's repeat columns from
//   the ladder, set the social media line (#56's one line: posts.h set_social_line), or hand it back to him. It's announced at camp and fixed for the season.
// - An infraction (weekly after games: #83's base rate and professionalism curve, shifted by the code's strictness;
//   at camp the conditioning test; #5's escalated practice fights and walk-outs) opens a case: the code's line for his
//   offence number. On your team a decision card waits (stick to the code, or adjust the fine and benching with a
//   reason), unless you've handed the cards to the head coach or told him to apply the code without asking.
// - A decision moves the player (mood, his tie with you), the room (buy-in; "standards" for professional players when
//   you go easy) and, against your earlier cases, can read as a double standard (favouritism or scapegoating).
// - Whole-game benchings are served through the game-day depth chart (active, but off the chart). Quarter benchings
//   are recorded only: serving them needs the sim hook (#107 point 6, not built).
// - Fog: your own players' cases are exact; another team's show only through benchings (public) and news.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

const Json& discipline_data(const World& w);
std::vector<std::string> infraction_ids(const World& w);
std::string infraction_label(const World& w, const std::string& kind);
std::string code_cell_text(const CodeCell& c);   // "$50,000 and 1 game" | "$5,000" | "no fine"

// ---- the code
TeamCode usual_code(const World& w);                                  // the league's usual code (the proposal's table)
TeamCode staff_code(const World& w, const std::string& team);         // the head coach's, by his coaching style
const TeamCode& team_code(World& w, const std::string& team);         // this season's (written on first use)
// The code's weight x the team's social media line (#56's one line, posts.h social_line; no team: Careful).
double code_level(const World& w, const TeamCode& c, const std::string& team = "");                // 1.0 = the usual code
std::string code_strictness_word(const World& w, const TeamCode& c, const std::string& team = ""); // Lenient | Standard | Strict | Iron-fisted
// The staff's read of how the room will take it: "your captains will like it; 3 players will chafe".
std::string code_room_read(const World& w, const std::string& team, const TeamCode& c);
// Edits (only before the code is announced at camp; "" = done, else why not). offence 1-3.
std::string code_set_cell(World& w, const std::string& team, const std::string& kind, int offence, const CodeCell& cell);
std::string code_fill_ladder(World& w, const std::string& team, const std::string& kind); // 2nd and 3rd+ from the 1st
std::string code_to_head_coach(World& w, const std::string& team);                         // his code again
CodeCell code_line(const World& w, const TeamCode& c, const std::string& kind, int offence);

// ---- the year
void discipline_new_league_year(World& w); // counts reset, benchings dropped, cases older than last season pruned, codes drafted
void discipline_camp(World& w);            // codes announced, every player's standing reason, the conditioning test
void discipline_season_end(World& w);      // soak: the season's buy-in change for code-followers and double-standard patterns

// ---- infractions and cases
// Weekly after a team's game: who breaks the code (culture.cpp conduct_week calls it).
void discipline_week(World& w, const std::string& team);
// An infraction by `playerId` (on `team`): opens a case and has it decided (or held for you). Returns the case id.
int discipline_infraction(World& w, const std::string& team, const std::string& playerId, const std::string& kind, const std::string& detail = "",
                          int days = 0);
DisciplineCase* find_case(World& w, int id);
const DisciplineCase* find_case(const World& w, int id);
// The head coach's call on a case (what he advises, or does when it's his).
CodeCell head_coach_call(const World& w, const DisciplineCase& c, std::string* reason = nullptr);
// Decide an open case: by = you | head_coach | code. Checks the cell (0..max fine, games 0..max) and the reason id.
std::string decide_case(World& w, int caseId, const CodeCell& decided, const std::string& reason, const std::string& by);
bool reason_fits(const World& w, const DisciplineCase& c, const std::string& reason);
std::string case_card_text(const World& w, const DisciplineCase& c); // "Marcus Webb missed practice (2nd this season). The code says $50,000 and 1 game."

// ---- game day
bool discipline_benched(const World& w, const std::string& playerId); // sitting today's regular-season game (whole games)
void discipline_after_game(World& w, const std::string& team);        // a game served

// ---- views
// His history (follows him): "Fined 4 times in 3 seasons; benched 1 game". `viewer` = the team looking: another team's
// player shows only his benchings (fog).
std::string discipline_history_line(const World& w, const std::string& playerId, const std::string& viewer);
std::vector<const DisciplineCase*> team_cases(const World& w, const std::string& team, int season);

} // namespace fmgmt
