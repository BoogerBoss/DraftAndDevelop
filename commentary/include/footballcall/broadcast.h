#pragma once

// A whole AI-vs-AI game called by the booth (tools and tests): plays it snap by snap (setup_for_next, the pass
// play stepped to its end so its events exist, apply), and hands each play record to the booth in order with the
// situation after it.

#include <functional>
#include <memory>
#include <string>

#include "footballcall/booth.h"

#ifndef FCALL_DATA_DIR
#define FCALL_DATA_DIR "data/commentary" // (CMake sets the repo's; the game passes its own path)
#endif

namespace fcall {

struct Broadcast {
    std::unique_ptr<fsim::Game> game;
    std::unique_ptr<Booth> booth;
};

// live_presnap: call the booth's set-up before each snap, as the 3D game does (Booth::presnap); before_presnap is called
// just before it (a test acting as the 3D ticker, booth plan 7). watch: called with the
// game once made and after every change to it (a box-score tracker; leaguesim's booth season).
Broadcast broadcast_game(const fsim::GameSetup& setup, const RuleSet& rules, const BoothInfo& info, bool live_presnap = false,
                         const std::function<void(const fsim::Game&)>& watch = {},
                         const std::function<void(Booth&)>& before_presnap = {});

// A broadcast as the golden set stores it (tools/commentary/golden): a header, then one tab-separated row per line -
// play index, quarter, clock, event, speaker, slot, rule, variant, text. Output only: it reads the booth's lines.
std::string golden_transcript(const Booth& booth, const BoothInfo& info);

// Loads the line files (data/commentary) with the booth's events declared and checks them.
RuleSet load_rules(const std::string& dir = FCALL_DATA_DIR);

} // namespace fcall
