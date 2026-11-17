#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/league.h"

namespace fmgmt {

// Standings, pro-style tiebreakers (as data: data/league/tiebreakers.json) and the playoff bracket
// (design Topic 1 #5, #6).

struct GameResult {
    std::string gameId;
    int week = 0;
    std::string home, away;
    int homeScore = 0, awayScore = 0;
    int homeTd = 0, awayTd = 0; // touchdowns (net-touchdowns tiebreaker)
};

struct Tiebreakers {
    std::map<std::string, std::string> labels; // step id -> plain-English name
    std::vector<std::string> division, wildcard;
    int commonMinDivision = 1, commonMinWildcard = 4;
    bool restartWhenReduced = true;
    std::string label(const std::string& step) const;
};
Tiebreakers load_tiebreakers(const DataDir& dir);

struct TeamRecord {
    std::string teamId;
    int w = 0, l = 0, t = 0, pf = 0, pa = 0;
    int divW = 0, divL = 0, divT = 0;
    int confW = 0, confL = 0, confT = 0;
    int divRank = 0;        // 1 = division winner
    std::string divRankReason; // how a tie for this place was broken (empty = no tie)
    std::string divRankStep;   // the tiebreaker step id that decided it (empty = no tie)
    int seed = 0;           // 0 = not in the playoffs
    std::string seedReason; // plain English, names the tiebreaker step that decided it
    std::string seedStep;   // the tiebreaker step id that decided the seed (empty = no tie)
    double pct() const { return (w + l + t) ? (w + 0.5 * t) / (w + l + t) : 0.0; }
    std::string record() const;
    std::string div_record() const;
};

struct Standings {
    std::vector<TeamRecord> teams; // league order
    std::map<std::string, std::vector<std::string>> seeds; // conference id -> team ids in seed order
    const TeamRecord& of(const std::string& teamId) const;
    TeamRecord& of(const std::string& teamId);
    // Division order (1st..last) for every team, for next season's same-place games.
    std::map<std::string, int> division_finish() const;
};

// Builds records, division ranks and playoff seeds from regular-season results.
// coinSeed makes coin tosses deterministic for a season.
Standings compute_standings(const League& league, const std::vector<GameResult>& results, const Tiebreakers& tb, std::uint64_t coinSeed);

struct PlayoffGame {
    std::string round;
    std::string conference; // empty for the championship game
    std::string home, away;
    int homeScore = 0, awayScore = 0;
    bool neutral = false;
    std::string winner, site;
};

struct PlayoffRound {
    std::string name;
    std::string conference; // empty for the championship game
    std::vector<PlayoffGame> games;
};

struct Bracket {
    std::vector<PlayoffRound> rounds; // conference rounds (East, West per round), then the championship
    std::string champion;
};

// Plays the bracket: per conference the seeds below the byes meet (highest vs lowest), then the field is
// reseeded each round (best remaining seed hosts the worst); conference champions meet at a neutral site.
// `play` returns {homeScore, awayScore} and must not return a tie.
using PlayFn = std::function<std::pair<int, int>(const std::string& home, const std::string& away, bool neutral)>;
Bracket run_playoffs(const League& league, const Standings& standings, int season, const PlayFn& play);

} // namespace fmgmt
