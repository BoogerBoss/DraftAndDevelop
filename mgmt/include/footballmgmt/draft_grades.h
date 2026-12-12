#pragma once

// #76 draft grades and hindsight (proposals/76-draft-grades.md; data/draft/grades.json). Two grades for every pick and
// every team's class: draft night (what people think: the team's staff, your staff, the media, the fans, each from their
// own board) and hindsight (what he became: #72's measured value over his first 3 seasons against the slot curve, a
// grade that locks, and a career grade that keeps moving). The redraft, the scouts' hindsight report, the media's and
// the GMs' records. Letters are #72's bands. Every number is a placeholder to tune.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- draft night
// One grader's grade of a pick: staff / you from `viewTeam`'s board, media and fans from the consensus.
NightGrade grade_pick_for(const World& w, const DraftRecord& r, const std::string& grader, const std::string& viewTeam);
// Called as each pick is made (draft.cpp): the pick's card gets its grades (#38's draft room).
void grade_pick_night(World& w, const DraftRecord& r);
// Your staff's grade of taking this prospect with the pick on the clock, before you confirm (Q6). Empty letter if your
// team isn't on the clock.
NightGrade preview_pick_grade(const World& w, const std::string& team, const std::string& playerId);
// The end of the draft night (franchise.cpp, after the last round): class grades, the scouts' reads recorded, the
// fans' confidence nudge, the analyst's class grades as news.
void draft_grades_close(World& w, int year);
// The undrafted who signed (graded against "undrafted", credited to the team that signed them), at rookie minicamp.
void draft_grades_daily(World& w);
// Season end (after #72's grades): each pick's season value, the 3-year lock and the career grade, class grades, the
// redraft, the scouts' reads settled, the GMs' bets push.
void draft_grades_season_end(World& w);

// ---- what a slot is expected to produce: 3 seasons' value in shares of the cap (the starting curve, learned once
// enough drafts have locked). number 0 = undrafted.
double slot_expected(const World& w, int number);
// The hindsight letter of a value against an expectation (#72's bands, centred on C).
std::string hindsight_letter(const World& w, double value, double expected);

// ---- where you see it
const PickGrade* pick_grade_of(const World& w, const std::string& playerId);
std::vector<const PickGrade*> draft_history(const World& w, int year);                 // the draft history page, by pick
std::vector<const ClassGrade*> team_classes(const World& w, const std::string& team);  // your draft classes
std::vector<const PickGrade*> best_picks(const World& w, const std::string& team, bool worst, int n, bool outsideRound1 = false);
// The player page line: "Drafted 2028, round 3, pick 71: hindsight A" ("" if not drafted or undrafted-graded).
std::string draft_line(const World& w, const std::string& playerId);
// The redraft three seasons on: player ids by 3-year value (empty until the class locks).
std::vector<std::string> redraft(const World& w, int year);

// The GM page Deals tab, Drafts section (#72): his classes and picks, average class grade, hit rate by round.
struct GmDraftRecord {
    std::string gm;
    int classes = 0, locked = 0;
    double meanClassStep = 0;          // locked 3-year class grades (0 = A+ .. 10 = F)
    std::map<int, std::pair<int, int>> hitsByRound; // round -> (picks graded B- or better, locked picks)
};
GmDraftRecord gm_draft_record(const World& w, const std::string& gmId);

// Who was right (point 6)
struct ScoutHindsight {
    std::string scoutId;
    int reads = 0, settled = 0, hits = 0;
    std::map<std::string, std::pair<int, int>> byGroup; // group -> (hits, settled)
    std::vector<std::string> biases;  // exposed so far: "overrates small-school prospects"
    std::string bestCall, worstCall;  // player ids: the steal he pushed, the bust he loved
};
ScoutHindsight scout_hindsight(const World& w, const std::string& scoutId);
// The media's track record: the analyst's pick grades against hindsight (mean steps apart), and his mocks (#109).
struct MediaRecord { int graded = 0; double meanStepsApart = 0; double nightHindCorr = 0; };
MediaRecord media_track_record(const World& w);
// Your board against the consensus: where you disagreed by `spots`+, who was closer to what he became.
struct BoardVsPublic { int disagreements = 0, youCloser = 0, publicCloser = 0; };
BoardVsPublic board_vs_consensus(const World& w, const std::string& team, int spots = 20);

} // namespace fmgmt
