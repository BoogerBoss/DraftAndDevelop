#pragma once

// #114 AI roster cuts check and #115 AI sense audit (areas 1-8; 9-10 are sim work): the soak's records, kept per
// season in World::avStats[season]["cuts"] and ["sense"], the two reports (league.exe writes franchise/cuts.md and
// franchise/sense.md) and their soak rows (groups "cuts" and "sense": `league --rows cuts,sense`). Measuring only:
// nothing here changes a decision. Each odd move is listed with the reason the deciding code logged (Transaction::why)
// or, where no move was logged (a roster's shape), what the code decided on.

#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/person.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// the hooks (franchise.cpp / franchise_soak.cpp); each only reads the league and writes its season's record
void cuts_after_cutdown(World& w);                                 // cut-down day, after the AI cut-down and cap compliance
void cuts_after_waivers(World& w);                                 // waivers_ps day, after the claims and the practice squads
void sense_game_day(World& w, const std::set<std::string>& playing); // each regular-season game day, the charts set
void sense_week1(World& w);                                        // the week-1 season snapshot (charts built)
void sense_season_end(World& w);                                   // season end (before the AV9 season end)

// the reports: {"seasons", "rows": [{group, check, target, value, verdict}], "spread": {...}, "odd": [{season, team, what, why}]}
Json cuts_report(const World& w);
Json sense_report(const World& w);
// the soak rows of both (franchise_sanity appends them)
void append_cuts_sense_rows(const World& w, std::vector<SoakCheck>& out);

// ---- pure helpers (unit tests)
// A team's 53 at the cut-down: odd shapes (#114 odd moves): 1 QB, 4+ QBs, two healthy kickers, a missing specialist,
// a group at exactly its minimum (FB and ST left out: one fullback and one of each specialist are normal).
struct ShapeCount {
    std::map<std::string, int> groups; // group -> players on the 53
    int k = 0, kHealthy = 0, p = 0, ls = 0;
};
std::vector<std::string> shape_odd_moves(const ShapeCount& s, const std::map<std::string, int>& minimums);
// Worst-to-first: divisions whose last-place team last season won it this season (division ranks by team).
int worst_to_first(const std::map<std::string, std::string>& divisionOf, const std::map<std::string, int>& prevRank,
                   const std::map<std::string, int>& nowRank);
// A new head coach's background from his career (his jobs, the new one last): "head coach" (held one before),
// "offensive coordinator", "defensive coordinator" (his job before this one) or "other".
std::string hire_background(const std::vector<CareerJob>& career);
// Spread of per-team values: {n, min, p10, median, p90, max}.
Json team_spread(std::vector<double> v);

} // namespace fmgmt
