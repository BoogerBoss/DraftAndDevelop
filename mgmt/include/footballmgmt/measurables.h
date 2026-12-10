#pragma once

// #184 (person-bible Part 12): a person's measurables - the body as measured and the drills - and their display.
// The combine, pro days and private workouts report each with a small wobble (the same reading for every team, set by
// the player); your own players are measured exactly. Drills come from the ratings on Part 12's scales.

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

struct Measurables {
    bool exact = false;              // your own player: exact; otherwise the workout readings
    double heightIn = 0, weightLb = 0, armIn = 0, handIn = 0;
    bool leftHanded = false;
    double forty = 0, split = 0, shuttle = 0, cone = 0; // seconds
    int bench = 0;                   // reps at 225 lb
    double vertical = 0, broad = 0;  // inches
    double mph = 0;                  // the radar gun
};

// What `viewer` (a team id; "" = nobody's own) sees of his measurables.
Measurables measurables(const World& w, const Player& p, const std::string& viewer);
// A drill's exact value from a rating (key: forty, split, shuttle, cone, vertical, radar), on Part 12's scale.
double drill_from_rating(const PlayerDefs& d, const std::string& drill, double rating);

// Display: 6'3" (75 in); 32 1/2 in; "Throws: R".
std::string height_text(double inches);
std::string eighths_text(double inches);
std::string throws_text(bool leftHanded);

// The measurables as display JSON (height, weight, arm, hand, throws; the drills for players).
OJson measurables_json(const World& w, const Player& p, const std::string& viewer);
OJson body_json(const Body& b); // staff and anyone measured exactly: height, weight, arm, hand, throws

} // namespace fmgmt
