#pragma once

// A whole AI-vs-AI game called by the booth (tools and tests): plays it snap by snap (setup_for_next, the pass
// play stepped to its end so its events exist, apply), and hands each play record to the booth in order with the
// situation after it.

#include <memory>

#include "footballcall/booth.h"

#ifndef FCALL_DATA_DIR
#define FCALL_DATA_DIR "data/commentary" // (CMake sets the repo's; the game passes its own path)
#endif

namespace fcall {

struct Broadcast {
    std::unique_ptr<fsim::Game> game;
    std::unique_ptr<Booth> booth;
};

Broadcast broadcast_game(const fsim::GameSetup& setup, const RuleSet& rules, const BoothInfo& info);

// Loads the line files (data/commentary) with the booth's events declared and checks them.
RuleSet load_rules(const std::string& dir = FCALL_DATA_DIR);

} // namespace fcall
