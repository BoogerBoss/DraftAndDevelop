#pragma once

// Watches a sim game being played (the engine's own loop, or a front end's snaps in the 3D match) for the box score's
// quarter-by-quarter points and key plays. Only the sim's headers: an engine (Unreal) can include it without any
// management header. Defined in sim_bridge.cpp (the footballmgmt_play library).

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include "footballsim/game.h"

namespace fmgmt {

// Call observe() after every change to the game (setup_for_next, apply, play_next): points scored since the last
// call count in the quarter the game was in then.
class SimGameTracker {
public:
    explicit SimGameTracker(const fsim::Game& game);
    void observe(const fsim::Game& game);
    const std::array<std::array<int, 5>, 2>& quarters() const { return quarters_; } // [side][q], [4] = overtime
    const std::vector<std::string>& key_plays() const { return keyPlays_; }

private:
    fsim::GameState last_;
    std::size_t logSeen_ = 0;
    std::array<std::array<int, 5>, 2> quarters_{};
    std::vector<std::string> keyPlays_;
};

// Plays a game to the end AI against AI from wherever it stands, the tracker watching (a front end that gives up
// partway: "sim the rest"). A snap set up and not yet played (game.pending()) is played first from `pending`, the
// setup the front end got for it (setup_for_next / call_offense); without it that snap is set up again.
void sim_rest_of_game(fsim::Game& game, SimGameTracker& tracker, const fsim::PassSetup* pending = nullptr);

} // namespace fmgmt
