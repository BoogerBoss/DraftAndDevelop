#pragma once

// Jersey numbers (#110: the referee says "number seventy-four"). The league's rules give each position its ranges
// (rules roster.jerseyRanges: a quarterback 0-19, an offensive lineman 50-79, ...); a team's numbers are dealt from
// them, not stored: the longest-serving man picks first, each takes his own favourite number (from a hash of his id)
// or the next free one in his ranges, so nobody on a team shares a number and a man keeps his from week to week
// (the longest-serving pick first, so a newcomer rarely moves anyone).

#include <map>
#include <string>

namespace fmgmt {

class World;

// Every man on the team (roster, practice squad, reserve lists) and his number.
std::map<std::string, int> jersey_numbers(const World& w, const std::string& teamId);

} // namespace fmgmt
