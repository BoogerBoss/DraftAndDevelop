#pragma once

// Scheme, playbook and game-plan types (Topic 4 A, MG24). Kept free of World so World can hold them.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/data.h"

namespace fmgmt {

struct Play {
    std::string name, idea, kind, package;     // idea = the concept (e.g. "crossers") // kind: run | pass | coverage | pressure | run_fit
    std::vector<std::string> situations;      // any | third_short | third_medium | third_long | red_zone | goal_line | two_minute
};

struct Scheme {
    std::string id, label, side; // side: offence | defence | coverage
    double weight = 1.0;
    std::map<std::string, double> packages;            // package id -> share of the side's snaps
    std::map<std::string, std::string> roleOverrides;  // "package/slot" -> role
    std::map<std::string, double> tendencies;          // passRate, playAction, deepShare | blitzRate
    double manRate = 0;                                // coverage styles
    std::vector<Play> playbook;
};

// #3: a defensive family (proficiency is held per family): a front base and a coverage base.
struct DefFamily {
    std::string id, label, front, coverage;
    double weight = 1.0;
};

struct SchemeData {
    std::vector<Scheme> offence, defence, coverage;
    std::vector<DefFamily> families;                   // #3
    std::map<std::string, double> similarity;          // "a/b" (both orders) -> 0-1
    Json knowledge;                                    // #3 section 4 growth, fade, words, practice grade
    double similar(const std::string& a, const std::string& b) const;
    const DefFamily* family(const std::string& id) const;
    double fitWeight = 0.6, unusedGroupPenalty = 6, fullShare = 0.25;
    Json gamePlan;
    const Scheme* find(const std::string& id) const;
};
SchemeData load_scheme_data(const DataDir& dir);

// One week's plan for one team (Topic 4 #3). The coordinators suggest it; AI teams use the suggestion.
struct GamePlan {
    int season = 0, week = 0;
    std::string opponent;
    double passRate = 0.55, playAction = 0.2, blitzRate = 0.25, manRate = 0.3;
    double tilt = 0;          // pass-rate change toward the opponent's weaker unit
    double target = 0;        // how much weaker that unit is (rating points; + = their run defence is the weak one)
    double readOfUs = 0;      // how well this opponent reads our tendencies (0-1)
    double edge = 0;          // the placeholder result's strength adjustment from the plans
    double callerFactor = 1.0;   // #3: the play-callers' scheme knowledge on the plan
    double knowledgeEdge = 0;    // #3: the learning period (team scheme knowledge) in placeholder results
    std::vector<std::string> featured;              // featured players (ids)
    std::map<std::string, std::string> rotation;    // group -> keep_fresh | normal | grind
};

} // namespace fmgmt
