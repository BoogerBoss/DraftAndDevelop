#pragma once

// #38 the draft board (proposals/38-draft-board.md; data/draft/consensus.json). The public (consensus) board is a crowd
// that learns: each prospect rolls an August gap and a draft-day gap from the band table (talent multipliers, blind
// spots tilting the direction) and moves between them on the public calendar (college months, the all-star game, the
// combine, pro days), with a monthly wobble and real shocks. The board shows the top 200; everyone below is Unranked.
// The truth never moves; the read does. Also the director's board additions (tiers, versus consensus, scout split,
// needs overlay, don't-draft flags) and the draft room's reach-or-steal tags.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- the public board
// Every prospect of the class (`year`, 0 = the upcoming draft) by public rank on `day` (-1 = today), with values on
// the class's draft-value scale (the true value of the true rank each public rank holds). draft.h's
// consensus_board() is this for today.
std::vector<BoardEntry> consensus_on(const World& w, int year, int day);
// How far along the path from the August gap to the draft-day gap the class of `year` is on `day` (0 .. 1).
double consensus_progress(const World& w, int year, int day);
// One prospect's rolled gaps (ranks; + = the public has him lower): August and draft day.
std::pair<int, int> consensus_gaps(const World& w, const Player& p, int trueRank);
// His blind-spot points (board points the public over- or under-reads him by): measurables (from the combine),
// school. `afterCombine` false leaves the measurables out.
double blind_spot_points(const World& w, const Player& p, bool afterCombine);
// #38 7: a team's director's board falls for the public's blind spots in proportion to its scouting: each prospect's
// blind-spot points x scoutShare x (20 - the director's judging) / 10 (0..1), then re-ranked.
void apply_blind_spots(const World& w, const std::string& team, std::vector<BoardEntry>& board);
// The days of the class's public events: the all-star game, the combine, pro days, the draft.
struct PublicCalendar { int august = 0, allStar = 0, combine = 0, proDays = 0, draft = 0; };
PublicCalendar public_calendar(const World& w, int year);

// The shown board: ranks 1-200, then everyone else Unranked (rank 0), alphabetical; `group` filters ("" = all).
struct PublicRow {
    int rank = 0;                // 0 = Unranked
    std::string playerId, name, group;
    int move = 0;                // places since the last refresh (+ = up); 0 for Unranked
    std::string tag;             // "new" (climbed into the top 200) | "dropped off" | ""
};
std::vector<PublicRow> public_board_view(const World& w, const std::string& group = "");

// Risers and fallers since the refresh before the latest (the biggest moves, on and off the top 200), each with its
// reason ("4.38 at the combine", "medical flag: knee").
struct Mover { std::string playerId, name; int from = 0, to = 0; std::string reason; }; // 0 = Unranked
std::vector<Mover> risers_fallers(const World& w, bool risers);

// Daily (franchise hook): the shocks at the combine, the monthly and event refreshes (risers, fallers and the
// analyst's news), the draft-day gap check for the soak.
void consensus_daily(World& w);

// ---- the director's board (#38 5)
struct DirectorRow {
    int rank = 0;                // the director's rank
    std::string playerId;
    double value = 0;
    int tier = 0;                // 1-7 his round grade, 8 priority free agent, 9 don't draft
    int consensus = 0;           // public rank (0 = Unranked)
    int versus = 0;              // public rank - his rank (+ = we like him more); 0 when Unranked
    bool pinned = false, dontDraft = false, split = false; // split: the scouts disagree a lot
    double need = 0;             // the needs overlay: his group's need (the same audit and settled positions as the AI)
};
std::vector<DirectorRow> director_rows(const World& w, const std::string& team);
int tier_of_value(const World& w, double value);
// The user's marks ("" = done, else why not).
std::string set_board_tier(World& w, const std::string& team, const std::string& playerId, int tier);
std::string pin_prospect(World& w, const std::string& team, const std::string& playerId, bool pin);
std::string set_dont_draft(World& w, const std::string& team, const std::string& playerId, bool flag);
// Each of the team's scouts' read of a prospect (staff id, board value, round): the scout split's one click.
struct ScoutView { std::string scoutId, name; double value = 0; int round = 0; };
std::vector<ScoutView> scout_split(const World& w, const std::string& team, const std::string& playerId);

// ---- the draft room (#38 6)
// Reach or steal of a pick against a board rank: "reach", "steal" or "" (about right); "Unranked" off the shown board.
std::string reach_or_steal(const World& w, int pickNumber, int boardRank);
// The pick's tags: against the consensus, and against your board ("you had him 18th").
struct PickTags { std::string consensus, yours; };
PickTags pick_tags(const World& w, const DraftRecord& r, const std::string& yourTeam);

} // namespace fmgmt
