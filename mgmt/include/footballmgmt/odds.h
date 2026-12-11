#pragma once

// #126 Betting odds (proposals/126-betting-odds.md, approved 2026-12-02; rulebook "Betting odds (#126)"; data
// odds/odds.json). One fictional sportsbook sets a line on every regular-season game from public information only: its
// own points rating (from results), the public roster view, the published injury report, home field, rest, travel, a
// weather forecast and public money. Never true ratings, so it can be wrong for the same reasons the media are.
//   - the opener on the Monday before the game (week 1: six days before), moves through the week (Wednesday to Friday
//     the injury report and late news, Saturday the forecast and public money), the closing line at kick-off, graded
//     the Monday after (against the spread, over / under) and kept on the result;
//   - futures: preseason win totals, title and division odds, moved each Monday, graded at season's end;
//   - live moneyline from a win probability (the game / booth side calls live_moneyline);
//   - the league setting rules.sliders.bettingLines (on by default): off, there are no lines, futures or mentions.
// Nothing reads the odds back: they change no rating, morale, sim or AI decision (Q7).

#include <string>
#include <utility>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

bool odds_on(const World& w);            // the league setting
const std::string& book_name(const World& w);

// --- the day loop (franchise.cpp)
// Every day: grades finished games (the Monday after), opens the next week's lines on its Monday, opens / moves /
// grades the futures.
void odds_daily(World& w);
// Game day, after the injury report and before kick-off: the week's moves and the closing line.
void odds_kickoff(World& w, int week);

// --- prices
// American moneylines (home, away) for a home win chance, the margin split evenly over both sides, rounded to 5.
std::pair<int, int> moneyline_from_chance(double homeChance, double vig);
double chance_from_moneyline(int ml);            // the implied chance (margin included)
int futures_odds(double chance, double hold);    // an American price for a futures chance (+450)
double spread_win_chance(const World& w, double homeSpread); // home's chance from a spread (the line's margin sd)
// Live in-game odds from the public win probability (#14; the booth's stand-in until it's built).
struct LiveOdds {
    bool on = false;
    int home = 0, away = 0;
    std::string text; // "ML -240 / +195"
};
LiveOdds live_moneyline(const World& w, double homeWinProb);
LiveOdds live_moneyline(double homeWinProb, double vig); // the same without a World (the 3D game's thread)
double odds_vig(const World& w);

// --- reading
const GameLine* game_line(const World& w, const std::string& gameId, int season = 0); // season 0 = this season; null when off / none
std::vector<const GameLine*> slate(const World& w, int week);                          // this season's week, schedule order
// "Skyline -3.5 · O/U 44.5 · ML -175 / +150" (the favourite and his number, his moneyline first; "pick'em" when even), "" when off
std::string line_text(const World& w, const GameLine& l);
std::string line_open_text(const World& w, const GameLine& l);   // "opened BOS -2.5" ("" when it hasn't moved)
std::string line_result_text(const World& w, const GameLine& l); // "Closed BOS -3.5 · BOS covered · over" ("" before the grade)
std::string favourite(const GameLine& l);                        // the favourite's team id ("" a pick'em)
AtsRecord ats_record(const World& w, const std::string& team, int season = 0);
const FuturesBoard* futures(const World& w, int season = 0);
// The closing line's win chance for `team` in a finished game (#124's biggest upsets), -1 when none.
double closing_win_chance(const World& w, const std::string& gameId, const std::string& team, int season = 0);
// The API fields for schedule cards, previews and the slate; the futures page.
OJson line_json(const World& w, const GameLine& l);
OJson futures_json(const World& w, int season = 0);

// --- exposed for tests
std::pair<double, double> book_rating(const World& w, const std::string& team); // (offence, defence)
double formatted_half(double x);                                                 // rounds to the nearest half point

} // namespace fmgmt
