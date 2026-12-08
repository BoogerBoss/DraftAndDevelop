#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/data.h"

namespace fmgmt {

// Data types for depth charts and tags (depth.h has the operations). Kept apart so world.h can hold them.
struct DepthSlot {
    std::string id, role;
};
struct DepthPackage {
    std::string id, label, side; // side: offence | defence | special
    double share = 0;
    std::vector<DepthSlot> slots;
};
struct TagDef {
    std::string id, label, promise;
    double ask = 1.0, offerRate = 1.0;
    int mood = 0, breakCost = 0, maxPerTeam = 1;
};
struct DepthData {
    int depth = 3;
    std::map<std::string, std::vector<std::string>> fallbackGroups; // role -> groups that fill in when none can
    std::vector<DepthPackage> packages;
    std::map<std::string, double> rotation;
    double staffMaxNoise = 5.0;
    std::map<std::string, std::string> staffRole; // side -> coordinator role
    std::vector<TagDef> tags;
    int maxTaggedPerTeam = 10;
    Json tagAi;
    const DepthPackage& package(const std::string& id) const;
    const TagDef* tag(const std::string& id) const;
};
DepthData load_depth_data(const DataDir& dir);

// #12 a placement you made on the chart: Locked (staff never change it) or Set (delegated staff may overwrite it), at
// any rank of a package's slot, for a length.
struct DepthPin {
    std::string package, slot, player;
    int rank = 0;                     // 0 = the starter
    bool locked = false;              // Locked | Set
    std::string length = "indefinite"; // indefinite | game | date | until_return
    int untilDay = -1;                // date: the last day; game: the day it was made (it ends after the next game)
    std::string untilPlayer;          // until_return: it ends when this player is available again
    bool across = false;              // pinned to this role in every package where it appears
};
// #12 a saved chart: a named snapshot of the pins (and snap limits) in a scope, with an optional trigger.
struct SavedChart {
    std::string name, scope = "team"; // team | offence | defence | special
    std::vector<DepthPin> pins;
    std::map<std::string, std::string> snapLimits;
    std::string trigger;              // "" | player_out | game_type | clinched | up_by_21 (an in-game switch: for the sim)
    std::string triggerPlayer, triggerGameType; // player_out's player; game_type: preseason | regular | playoffs
};

// A team's chart: package -> slot -> players, best first (starter + backups).
struct TeamDepth {
    std::map<std::string, std::map<std::string, std::vector<std::string>>> chart;
    std::map<std::string, std::string> overrides; // pre-#12 ("package/slot" -> player): migrated to rank-0 Set pins
    std::vector<DepthPin> pins;                   // #12
    std::map<std::string, std::string> incumbent; // #12 "package/slot" -> the Auto starter (hysteresis)
    std::map<std::string, std::string> snapLimits; // #12 5b: player -> full | 75 | half | situational
    std::vector<SavedChart> saved;                // #12 up to 12
    std::string activeChart;                      // the saved chart a trigger applied ("" none)
    std::vector<DepthPin> pinsBeforeTrigger;      // restored when the trigger ends
    std::vector<std::string> notes;               // FYI lines ("pin removed: traded"), newest last (kept 40)
    std::map<std::string, int> outSince, aiLimitGames; // AI snap limits after a long injury (first day out; games left at 75 %)
    int builtDay = -1;
    // Rob 2026-12-07: your chart (not delegated) is kept as you set it: a player who leaves leaves a blank spot ("")
    // until you fill it; the head coach covers holes and the injured on a game day for that game only
    bool owned = false;
    std::uint64_t builtKey = 0; // the roster (and its health) the chart was last built for (head coaches' charts follow every move)
};


} // namespace fmgmt
