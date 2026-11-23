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

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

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
    // The quarterback's passing (the sim keeps passing per team; only the QB throws).
    int passAtt = 0, completions = 0, passYards = 0, interceptions = 0, sacks = 0;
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
    std::uint64_t seed = 0, hash = 0;
};

// A player's season totals from the sim's box scores.
struct SimSeasonStats {
    int games = 0, snaps = 0, carries = 0, catches = 0;
    int passAtt = 0, completions = 0, passYards = 0, interceptions = 0, sacks = 0;
    int missedTackles = 0, forcedFumbles = 0, picks = 0, targetsAllowed = 0;
};

// Plays one game. The bridge's core, used by SimEngine and the tests.
SimBoxScore play_sim_game(const World& w, const GameRequest& g, bool fast);

class SimEngine {
public:
    bool fast = true; // fast mode (sim-integration-notes 3.8) for every game nobody watches - all of them here
    int threads = 0;  // 0 = every core

    // Sets World::gameEngine to this engine (the engine must outlive the World's use of it).
    void install(World& w);
    static void uninstall(World& w);

    // Plays the requests (in parallel), keeps their box scores and returns the scores in request order.
    std::vector<ScoreLine> play(World& w, const std::vector<GameRequest>& games);

    std::map<std::string, SimBoxScore> boxes;                       // game id -> box score (every game played)
    std::map<std::string, std::map<int, SimSeasonStats>> seasonStats; // player -> season -> totals
    double seconds = 0;                                              // wall time spent in games (reporting only)
    int gamesPlayed = 0;
    const SimBoxScore* box(const std::string& gameId) const;
};

} // namespace fmgmt
