#pragma once

// The sim bridge (ui-prototype milestone 2; docs/handoffs/ui-prototype.md): management's league games played by
// the real sim engine. It builds each game's fsim::GameSetup from the teams' people (true ratings through rust and
// morale, hidden traits, tendencies), depth charts, coaching (sim_coaching.h), game plans, fatigue and wear; plays
// it (fast mode by default, a week's games on parallel threads); and hands back the score, a box score with the
// players' lines and the style lines. Injuries stay management's (health.cpp's rolls).
//
// It lives in its own library (footballmgmt_play) so the management library stays free of the sim, and the sim free
// of management. Install it on a World with SimEngine::install (World::gameEngine); uninstall to go back to the
// placeholder results.

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "footballmgmt/sim_tracker.h"
#include "footballmgmt/world.h"
#include "footballsim/game.h"

namespace fmgmt {

// Who played which sim person: person index (fsim::Person) -> player id ("" = nobody, the sim's default ratings).
using SimLineup = std::array<std::string, fsim::kPeople>;

// Fills a sim team from management: the depth chart's players in the sim's slots (game-day actives only), their
// ratings mapped onto the sim's fields, the coaching record, the game plan's dials, fatigue and wear.
fsim::Team build_sim_team(const World& w, const std::string& team, SimLineup& lineup);

// One player's line in one game (what the sim reports per person today).
struct SimPlayerLine {
    std::string playerId, slot; // slot: the sim person he played ("QB", "receiver 1", ...)
    int snaps = 0, carries = 0, catches = 0;
    fsim::StyleLine style;
    // The quarterback's passing (from his stat line; sacks = sacks taken).
    int passAtt = 0, completions = 0, passYards = 0, interceptions = 0, sacks = 0;
    fsim::StatLine line; // the sim's per-player stats: passing, rushing, receiving, defence, kicking, punting, returns
};

struct SimBoxScore {
    std::string gameId, home, away;
    int season = 0, week = 0; // week 0 = playoffs
    bool playoff = false, fast = true, tieBroken = false;
    std::array<int, 2> score{};                  // [home, away]
    std::array<std::array<int, 5>, 2> quarters{}; // points by quarter, [4] = overtime
    std::array<fsim::TeamStats, 2> stats{};
    std::array<std::vector<SimPlayerLine>, 2> players;
    std::vector<std::string> keyPlays; // scoring plays and turnovers, in order ("Q2 7:14 ...")
    std::vector<GameInjuryReport> injuries; // #93: the game's injuries, on the plays they happened
    std::uint64_t seed = 0, hash = 0;
    // #14 the play records (Game::plays(); kept for the current and last season) and who played whom
    std::vector<fsim::PlayRecord> plays;
    std::array<std::array<std::string, fsim::kPeople>, 2> lineups{};
    std::array<std::array<std::string, 2>, 2> specialists{}; // [side][0 the kicker, 1 the punter]
};

// A player's season totals from the sim's box scores.
struct SimSeasonStats {
    std::string team; // the team he last played for that season
    int games = 0, snaps = 0, carries = 0, catches = 0;
    int passAtt = 0, completions = 0, passYards = 0, interceptions = 0, sacks = 0;
    int missedTackles = 0, forcedFumbles = 0, picks = 0, targetsAllowed = 0;
    fsim::StatLine line; // the sim's per-player stats, summed
};

// a += b, field by field (the longest field goal, punt: the longer of the two).
void add_stat_line(fsim::StatLine& a, const fsim::StatLine& b);

// M2: the plan pass rate that calls neither way (the schemes' default; GamePlan::passRate)
constexpr double kPlanNeutralPassRate = 0.55;

// Plays one game. The bridge's core, used by SimEngine and the tests.
SimBoxScore play_sim_game(const World& w, const GameRequest& g, bool fast);

// A game built for someone to play outside the engine (the 3D match): the request, the sim's setup and who plays
// which person on each side. Built at the moment the engine would build it (after the day's practice, depth-chart
// triggers and game plans), so the game you play is the game the league would have simmed.
struct SimMatch {
    GameRequest request;
    fsim::GameSetup setup;
    std::array<SimLineup, 2> lineups; // 0 home, 1 away
    std::array<std::array<std::string, 2>, 2> specialists; // [side][0 the kicker, 1 the punter] (not sim people)
};
SimMatch prepare_sim_match(const World& w, const GameRequest& g, bool fast);

// Group 10 M1: the season's rules for the engine. Starts from the engine's defaults and sets every key the engine reads
// (league_timeline.h engine_rules: the same list). With the shipped presets it equals the engine's defaults.
fsim::Rules sim_rules(const Rules& r);

// The box score of a finished match (the score, a tie the request can't keep settled, players' lines).
SimBoxScore finish_sim_match(const SimMatch& m, const fsim::Game& game, const SimGameTracker& tracker);

// The day's finished games as they finish (#110 group 4, scores from elsewhere): the pool's games end while you are still
// playing yours, and the booth reads them at the quarter breaks. Thread-safe.
struct Scoreboard {
    struct Final {
        std::string gameId, home, away;
        int homeScore = 0, awayScore = 0;
        std::array<std::array<int, 5>, 2> quarters{}; // points by quarter, [home, away]; [4] = overtime
    };
    // Sorted by game id, not in the order the pool finished them: the booth picks the first of equally ranked games,
    // so finishing order made the same day's broadcast differ run to run (booth recon, Phase 0.3). Only the reading
    // order changes; the games and their scores are the same either way.
    std::vector<Final> finals() const
    {
        std::vector<Final> out;
        {
            std::lock_guard<std::mutex> lock(m);
            out = list;
        }
        std::stable_sort(out.begin(), out.end(), [](const Final& a, const Final& b) { return a.gameId < b.gameId; });
        return out;
    }
    void add(Final f)
    {
        std::lock_guard<std::mutex> lock(m);
        list.push_back(std::move(f));
    }

private:
    mutable std::mutex m;
    std::vector<Final> list;
};

class SimEngine {
public:
    bool fast = true; // fast mode (sim-integration-notes 3.8) for every game nobody watches - all of them here
    int threads = 0;  // 0 = every core

    // Sets World::gameEngine to this engine (the engine must outlive the World's use of it).
    void install(World& w);
    static void uninstall(World& w);

    // The game you play yourself (the 3D match). When both are set, play() hands each request `mine` says yes to over
    // to `human` (on the calling thread, full mode, while the other games run on the pool) and keeps the box score
    // it returns as that game's. human must return a finished game's box (finish_sim_match).
    std::function<bool(const GameRequest&)> mine;
    std::function<SimBoxScore(const SimMatch&)> human;
    // The games of the current play() call as they finish (a new board each call; read it from `human`).
    std::shared_ptr<Scoreboard> board;

    // Plays the requests (in parallel), keeps their box scores and returns the scores in request order.
    std::vector<ScoreLine> play(World& w, const std::vector<GameRequest>& games);

    std::map<std::string, SimBoxScore> boxes;                       // game id -> box score (every game played)
    std::map<std::string, std::map<int, SimSeasonStats>> seasonStats; // player -> season -> totals
    double seconds = 0;                                              // wall time spent in games (reporting only)
    int gamesPlayed = 0;
    const SimBoxScore* box(const std::string& gameId) const;
};

} // namespace fmgmt
