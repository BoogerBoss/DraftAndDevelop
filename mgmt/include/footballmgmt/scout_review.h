#pragma once

// #111 scouting staff review (proposals/111-scouting-staff-review.md; data/staff/scout_review.json). Your own scouts side
// by side: hit rates against the league's scouts (a percentile), accuracy by position group, the biases #76's hindsight
// has exposed, big calls, pay and contract. College reads come from #76's hindsight report; pro scouts' reads on pros
// you looked at (trades, claims) are measured against what those players did next (#72's measured value). At season
// end your director advises on each scout (keep, let go, extend, move between college and pro); you decide. The record
// moves pay and the market. AI teams run the same review. The scouting staff cap stays as today (#159 open).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct ScoutRow {
    std::string scoutId, name, role;
    int reads = 0, settled = 0, hits = 0;       // college and pro together
    int collegeSettled = 0, proSettled = 0;
    double hitRate = 0;                          // hits / settled
    int percentile = -1;                         // against the league's scouts (-1: too early)
    int collegePct = -1, proPct = -1;
    bool tooEarly = true;                        // fewer than minReads settled reads
    std::map<std::string, std::pair<int, int>> byGroup; // group -> (hits, settled)
    std::vector<std::string> biases;             // #76's exposed lines
    std::string bestCall, worstCall;             // player ids
    long long pay = 0;
    int contractEnd = 0, age = 0;
    std::string advice, why;                     // the director's (if any)
};
// The review table for a team's scouts (college and pro scouts, and the director of player personnel).
std::vector<ScoutRow> scout_review_table(const World& w, const std::string& team);

// A pro scout's read when his team looks at a pro (called by record_acquisition: a trade or a claim).
void record_pro_read(World& w, const std::string& team, const Player& p);

// The record moves pay: a factor on a scout's market value (1 for everyone else; staff_career's market_value reads it).
double scout_pay_factor(const World& w, const Staff& s);
// The market (Q1): a scout on the market shows his reputation word and the draft record of the clubs he worked for.
std::string scout_market_line(const World& w, const std::string& scoutId);

// Season end (after #76's hindsight): the review for every club; yours opens as a to-do (ScoutReview, open) with your
// director's advice; AI clubs act on theirs by their GM's analytics lean. Reputation follows the record.
void scout_review_season_end(World& w);
// Your answer for one scout: keep | let_go | extend | to_pro | to_college. "" or why not.
std::string answer_scout_review(World& w, const std::string& team, const std::string& scoutId, const std::string& action);
// Take the director's advice for every scout on your open review (delegation hands it to him).
std::string accept_scout_review(World& w, const std::string& team);
const ScoutReview* open_scout_review(const World& w, const std::string& team);

} // namespace fmgmt
