#pragma once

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

// A team's chart: package -> slot -> players, best first (starter + backups).
struct TeamDepth {
    std::map<std::string, std::map<std::string, std::vector<std::string>>> chart;
    std::map<std::string, std::string> overrides; // "package/slot" -> player id (the user's choice; staff keep it while legal)
    int builtDay = -1;
};


} // namespace fmgmt
