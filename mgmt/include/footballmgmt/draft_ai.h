#pragma once

// #109 AI draft logic and mock drafts (proposals/109-ai-draft-logic.md; data/draft/ai.json). The AI's pick score is
// rebuilt from today's parts: board value (its own fogged board) + the GM's lean + need as a tiebreak (capped about a
// tier) + scarcity - a settled position - a position already picked here this draft - character and small-school costs
// + a tier cliff (its need's tier runs out before its next pick: reach, or trade up) + a small age tiebreak. Needs are
// refreshed after every pick. Mock drafts run the same score on public information. The draft report measures the
// result against the research. Every number is a placeholder; the new terms have no sizes in the proposal (#156).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The parts of a team's score for a prospect at its pick, and the reason its biggest part gives.
struct ScoreParts {
    double board = 0, lean = 0, need = 0, scarcity = 0, settled = 0, picked = 0, character = 0, smallSchool = 0, cliff = 0, age = 0;
    double total = 0;
    std::string reason; // "best on their board", "fills their need at corner", "QB of the future behind a 34-year-old starter", ...
};
ScoreParts pick_score(const World& w, const std::string& team, const BoardEntry& b);

// The slot a prospect fills for settled positions and picks already made: the one-starter positions (QB, C, TE, K, P,
// LS) by name, everyone else his group.
std::string slot_key(const Player& p);
bool one_starter_slot(const World& w, const std::string& slot);
// The settled-position minus for a prospect at the team's pick in `round` (0 after the last settled round).
double settled_minus(const World& w, const std::string& team, const Player& p, int round);
// The starter the settled minus reads at a one-starter slot (his age; 0 = none starter-quality).
int settled_starter_age(const World& w, const std::string& team, const std::string& slot);
// The minus for a slot the team has already picked this draft (grows with that pick's round).
double picked_here_minus(const World& w, const std::string& team, const Player& p);
// The needs overlay (#38 5): his group's need (capped as the AI's) less the settled minus at the team's next pick.
double need_overlay(const World& w, const std::string& team, const Player& p);

// The draft's hooks (draft.cpp / franchise.cpp): the opening (each team's needs and settled slots before the draft),
// after each pick (the team's needs recomputed), the close (the report, the mocks graded).
void draft_ai_opening(World& w, int year);
void draft_ai_after_pick(World& w, const std::string& team);
void draft_ai_close(World& w, int year);

// ---- the draft report (point 1): positions by round band per 32 picks, need hit rate, QBs onto settled starters,
// doubling up, specialists by round, trades by round, picks matching the consensus, the odd picks, the undrafted.
Json draft_report(const World& w, int year);

// ---- mock drafts (point 8): the same score on the consensus board and needs from rosters, no trades
MockDraft run_mock(const World& w, const std::string& outletId, const std::string& label);
void mocks_daily(World& w); // monthly from October and after the combine and pro days
struct MockRange { int lo = 0, hi = 0, n = 0; }; // n = outlets that have him in round 1
MockRange mock_range(const World& w, const std::string& playerId);
// Each outlet's track record: its graded mocks (players right, exact matches), mean over its drafts.
struct OutletRecord { std::string outlet, name; int mocks = 0; double right = 0, exact = 0; };
std::vector<OutletRecord> mock_track_records(const World& w);

// ---- the post-draft page per team (point 9)
struct PostDraftPage {
    std::string team;
    int year = 0;
    std::vector<DraftRecord> picks;
    std::vector<std::string> needsBefore, needsFilled, needsLeft; // groups
    std::vector<PickTrade> trades;
};
PostDraftPage post_draft_page(const World& w, const std::string& team, int year);

} // namespace fmgmt
