#pragma once

// M6 the League History screen's reads (docs/design/09-ui-flow.md: the League row's "History, records and almanac",
// 6c the team page's History tab; #119 the Hall of Fame; #124 the season in review). Nothing new is simulated: every
// line is read from what the league recorded (results and brackets, the sim's stat counts, honours, the hall, the
// draft, the seats and coaching jobs). History is public: no ratings, fogged or true.
//   - The record book: single game, season and career, for players (the sim's box-score counts) and teams (results).
//     A season's counts stay in the analytics store for good, but its game logs are kept two seasons, so each
//     finished season's best single games are folded into World::gameMarks the day of its review.
//   - Season by season: champion, the final, the best record, the honours, Executive of the Year, the hall's class.
//   - A club's history: its seasons, titles and playoff runs, head coaches and GMs, its draft picks, its members.

#include <string>
#include <vector>

#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// The stats the record book keeps (a box-score count each).
struct AlmanacStat {
    const char* name;  // "Passing yards"
    int count;         // PC index
};
const std::vector<AlmanacStat>& almanac_stats();

// Folds a finished season's best single games (every player's game log) into World::gameMarks (the top few per
// stat). Once per season; the season-in-review day calls it (franchise.cpp), and the record book reads the seasons
// not yet folded from the logs themselves.
void almanac_fold_season(World& w, int season);

// One line of the record book: a player's (holder = player id) or a club's (holder = team id).
struct AlmanacMark {
    std::string stat, holder, team, opp;  // team: his club then (players); opp: a single game's opponent
    int season = 0, week = 0;             // week: a single game's (0 = the playoffs); career: the last season
    int seasons = 0;                      // career: seasons with a count
    double value = 0;
    bool player = true;
};
// Players: scope "game" | "season" | "career"; the top `n` for stat `stat` (an almanac_stats index), or with stat
// -1 the record holder of every stat. `team` ("" = league): only lines for that club (career: his counts there).
std::vector<AlmanacMark> almanac_player_marks(const World& w, const std::string& scope, int stat, const std::string& team, int n);
// Clubs: single game (most points, widest margin, most combined), season (most wins, most points, fewest allowed,
// best point difference), all time (titles, playoff trips, wins). `team` "" = the league's records.
std::vector<AlmanacMark> almanac_team_marks(const World& w, const std::string& scope, const std::string& team);

// A finished season as the almanac lists it.
struct AlmanacSeason {
    int season = 0;
    std::string champion, runnerUp, finalScore;  // "31-24"
    std::string bestTeam, bestRecord;            // the best regular-season record
    std::string execOfYear;                      // a person id ("" none)
    std::vector<std::string> allLeague;          // player ids, the first team
    int proBowls = 0, hallClass = 0;             // Pro Bowl picks; members of the class elected in the season's vote
    bool review = false;                         // a season in review is kept
};
std::vector<AlmanacSeason> almanac_seasons(const World& w); // newest first

// A club's season: its record, finish and how far it went.
struct AlmanacTeamSeason {
    int season = 0;
    std::string record, finish, playoffs;        // "11-6", "1st in the North", "Lost the Divisional round" | "Champions"
    std::string headCoach, gm;                   // person ids ("" unknown)
    int wins = 0, losses = 0, ties = 0;
    bool champion = false, playoff = false, divisionTitle = false;
};
std::vector<AlmanacTeamSeason> almanac_team_seasons(const World& w, const std::string& team); // newest first

// A job held at a club (head coach or GM): person id, seasons, the record under him.
struct AlmanacTenure {
    std::string person, role;
    int from = 0, to = 0;                        // to 0 = still in the job
    int wins = 0, losses = 0, ties = 0, titles = 0;
};
std::vector<AlmanacTenure> almanac_tenures(const World& w, const std::string& team, const std::string& role);

// A club's draft picks with how each career went (public: seasons, starts, honours).
struct AlmanacPick {
    int year = 0, round = 0, number = 0;
    std::string playerId, position;
    int seasons = 0, starts = 0, proBowls = 0, allLeague = 0;
    bool stillHere = false;                      // on the club's roster now
};
std::vector<AlmanacPick> almanac_draft(const World& w, const std::string& team, int minRound = 0); // newest first

// A person's name, whoever he is (a player, a staff member, retired or not; "you").
std::string almanac_name(const World& w, const std::string& id);

// M6 soak: does the history read like a real league (champions spread, record values, Hall of Fame careers)?
std::vector<SoakCheck> history_sanity(const World& w);

} // namespace fmgmt
