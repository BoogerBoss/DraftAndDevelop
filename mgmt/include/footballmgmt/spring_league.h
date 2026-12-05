#pragma once

// Group 10 M5: #84 the spring league (docs/design/proposals/84-other-leagues.md). Settings: data/league/spring.json.
// - One fictional league of 8 teams in US cities without an FLA team, March to June, inside the FLA offseason.
//   Results only: scores, standings and stat lines from each player's ratings and role (no 11v11 sim).
// - Who goes: unsigned free agents (undrafted rookies, players cut from FLA rosters) once they have waited for an FLA
//   deal, by age, ask and where they'd start. Nobody allocates players there.
// - Its players stay free agents: an FLA team can sign one at any time through normal free agency (#40, #81). The
//   unsigned stay in the pool after the final with this spring's tape.
// - A spring game counts toward growth like an FLA backup's (the source of late bloomers); its tape raises every
//   team's football % on him (#25); a pro scout can be put on the league (scout job "spring").
// - The Other leagues page (standings, leaders, top FLA prospects), spring stats on player pages, news.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct SpringTeam {
    std::string id, city, name, region, market;
};
// The league's 8 teams: the first candidates whose city no FLA team uses.
std::vector<SpringTeam> spring_teams(const World& w);
// "City Name" of a spring team (the id if unknown).
std::string spring_team_name(const World& w, const std::string& id);

// The spring's dates this league year: rosters form, each week's games (regular weeks, then the playoffs).
int spring_open_day(const World& w);
std::vector<int> spring_game_days(const World& w);

// The day loop: rosters form on the open day, a signing pass the day before each game week, the week's games, the
// close after the final; AI teams' pro scouts in the scouting week. Also keeps the free agents' unsigned days.
void spring_daily(World& w);
// Every alumnus's soak marks at the new league year (returns, starters within 3 seasons, late bloomers).
void spring_new_league_year(World& w);

// How long he waits for an FLA deal before he'd go (days unsigned), and whether he'd go now.
int spring_wait_days(const World& w, const Player& p);
bool spring_would_go(const World& w, const Player& p);
// The spring team he's on ("" if none).
std::string spring_team_of(const World& w, const std::string& playerId);
// His spring line this league year (null if none).
const SpringStatLine* spring_line(const World& w, const std::string& playerId, int season);
// Games he played this spring (the league year), for the tape floor (knowledge.cpp) and his growth.
int spring_games_this_year(const World& w, const Player& p);

// The results model alone (pure, for tests): one team-game's offence and defence ratings from its starters' overall
// by group (QB, RB, WR, TE, OL, DL, Edge, LB, CB, S).
double spring_offence(const World& w, const std::map<std::string, std::vector<int>>& starters);
double spring_defence(const World& w, const std::map<std::string, std::vector<int>>& starters);

// The Other leagues page: the league, its teams, standings, results, leaders, the top FLA prospects (by `team`'s
// read; "" = the league's view), the champions; players' spring lines.
Json spring_view(const World& w, const std::string& team = "");

} // namespace fmgmt
