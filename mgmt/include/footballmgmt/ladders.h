#pragma once

// #24 One wording standard: the word ladders (data/display/ladders.json) and one lookup. Words are a display layer:
// management stores numbers, the sim never sees words. AI teams never read words.

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

// The word for a value on a ladder ("quality", "knowledge", "attitude", "amount", "likelihood", "risk", "coachLoad"),
// on the named scale ("1-20", "0-100", "0-1", "load/capacity"; "" = the ladder's first scale). "" for an unknown ladder.
std::string label_for(const World& w, const std::string& ladder, double value, const std::string& scale = "");
// The step index (0 = lowest) for sorting a word column (#24 section 4 rule 2); -1 for an unknown ladder.
int step_for(const World& w, const std::string& ladder, double value, const std::string& scale = "");
// A two-ended word (ladder F): "Very impatient" ... "Balanced" ... "Very patient" from its end words.
std::string bipolar_label(const World& w, double value1to20, const std::string& low, const std::string& high, bool behaviour = false);
// Overall potential as a letter range for anyone not on your team (#36 section 1): "B to A-", one letter at the floor.
std::string letter_range(const FogSettings& fs, int lo, int hi);
// A display name (#24 Q3, Q4): "stadiumAtmosphere" -> "Home-field advantage", "fans" -> "Fans".
std::string display_name(const World& w, const std::string& key);

} // namespace fmgmt
