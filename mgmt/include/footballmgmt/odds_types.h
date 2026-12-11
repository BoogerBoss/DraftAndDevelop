#pragma once

// #126 Betting odds (proposals/126-betting-odds.md): the book's state, kept on the World. Plain types only (world.h
// includes this); the logic is odds.h / odds.cpp.

#include <map>
#include <string>
#include <vector>

namespace fmgmt {

// One move of a game's line, with its one-line why ("Moved from BOS -3 to -4.5: BOS QB J. Smith listed Questionable").
struct LineMove {
    int day = 0;
    std::string kind;                 // open | injury | news | weather | public
    double spreadFrom = 0, spreadTo = 0, totalFrom = 0, totalTo = 0;
    std::string why;
    bool qb = false;                  // a starting quarterback's status moved it
};

// One game's line. The spread is the HOME side's number (-3.5 = home favoured by 3.5; +3.5 = home the underdog).
struct GameLine {
    std::string gameId;
    int season = 0, week = 0;
    std::string home, away;
    bool neutral = false;
    int openDay = -1;
    double openSpread = 0, openTotal = 0;
    double spread = 0, total = 0;     // now; the closing line once closed
    double shade = 0;                 // public money's shade inside `spread` (home's number)
    int mlHome = 0, mlAway = 0;       // American moneylines
    double homeChance = 0.5;          // the line's own win chance for home (no margin)
    double expHome = 0, expAway = 0;  // the book's expected points behind the line (unrounded; the rating learns from them)
    double publicHome = 0.5;          // share of bets on home
    std::string weather;              // the forecast's word ("" = indoors or calm)
    double weatherTotal = 0;          // its move on the total
    std::map<std::string, double> miss; // player id -> chance the book prices he sits (the last read)
    std::vector<LineMove> moves;
    bool closed = false;
    int closeDay = -1;
    // after the game (graded the Monday after)
    bool graded = false;
    int homeScore = 0, awayScore = 0;
    std::string ats;                  // home | away | push: who covered
    std::string ou;                   // over | under | push
};

// A team's record against the spread and over / under for a season.
struct AtsRecord {
    int covers = 0, fails = 0, pushes = 0;
    int overs = 0, unders = 0, ouPushes = 0;
};

// One team's futures row.
struct FutureRow {
    std::string team;
    double winTotal = 0;                   // the preseason win total (graded at season's end)
    int overMl = -110, underMl = -110;
    double projWins = 0, projWinsOpen = 0; // the book's projection now / at the opener
    double titleChanceOpen = 0, titleChance = 0, divChanceOpen = 0, divChance = 0;
    int titleOddsOpen = 0, titleOdds = 0, divOddsOpen = 0, divOdds = 0;
    // graded
    int wins = 0;
    std::string winTotalResult;            // over | under | push
    bool wonTitle = false, wonDivision = false;
};

// An expert's preseason pick (#55's voices) beside the market's number. #55 isn't built: the list stays empty.
struct ExpertPick {
    std::string expert, kind, team; // kind: title | division:<id> | over:<team> | under:<team>
    bool right = false;
};

struct FuturesBoard {
    int season = 0, openDay = -1, updatedDay = -1;
    std::vector<FutureRow> rows;           // league order
    std::vector<ExpertPick> experts;       // #55 (empty until the reporters exist)
    bool graded = false;
    std::string champion;
    std::map<std::string, std::string> divisionWinners; // division id -> team
    // the grade: win totals' mean miss, overs / unders, the champion's preseason odds
    double winTotalMiss = 0;
    int overs = 0, unders = 0, pushes = 0;
};

struct OddsState {
    std::map<std::string, GameLine> lines;   // "season/gameId" -> its line (every season kept: the closing line stays on the result)
    std::map<int, FuturesBoard> futures;     // season -> board
    std::map<std::string, double> off, def;  // the book's points rating, points a game against the league mean
    int ratingSeason = 0;                    // the season the rating was last carried into
    std::map<std::string, double> soak;      // #126 soak rows: running totals (franchise_soak.cpp reads them)
};

} // namespace fmgmt
