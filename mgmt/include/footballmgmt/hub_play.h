#pragma once

// The data hub's game-day reads (#14 Part C, C6; docs/handoffs/analytics-hub-brief.md): one sim game's win
// probability before every play (the public model, B2), the plays that swung it most, and each 4th-down call set
// beside the model's numbers as your director of analytics would have put them. Play layer (footballmgmt_play):
// it reads the sim's play records.

#include <string>
#include <vector>

#include "footballmgmt/analytics.h"
#include "footballmgmt/sim_bridge.h"

namespace fmgmt {

struct WpSwing {
    int play = 0;               // the record's index
    int quarter = 0, clock = 0; // before the snap (clock: tenths left in the quarter)
    std::string team;           // the offence
    double before = 0, after = 0; // the home side's win probability around the play
    std::string text;           // "3rd & 7 at their 35: pass complete, 18 yards, touchdown"
};

struct WpDecision {
    int play = 0, quarter = 0, clock = 0;
    std::string team;           // the side with the call
    int down = 4, distance = 0, yardline = 0; // yardline from the offence's own goal line
    std::string chose;          // go | punt | field goal
    Advice model;               // the options' exact numbers and the model's pick (decision_options)
    std::string line;           // the director's line: "Director: Go for it: 61 % to convert, WP 48 % -> 52 %"
    double wpLost = 0;          // the best option's win probability minus the call's (0 when they agree)
};

struct GameWp {
    std::vector<double> home;   // the home side's win probability before each record, then the final (1, 0 or 0.5)
    std::vector<int> quarter;   // each point's quarter (5 = overtime), for the graph's marks
    std::vector<WpSwing> swings; // the biggest swings first
    std::vector<WpDecision> decisions; // every 4th down, in order
    bool fitted = false;        // the models are fitted (else the placeholders)
};

// The game's win probability and its swings (`top` of them) and decisions. Empty without play records (older seasons
// keep only the box score).
GameWp hub_game_wp(const World& w, const SimBoxScore& b, std::size_t top = 8);

} // namespace fmgmt
