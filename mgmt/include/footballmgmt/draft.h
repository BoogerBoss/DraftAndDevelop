#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The draft (Topic 3 C; R3, R6-R10, R14, B7, B9; MG19): picks for three drafts out, generated classes
// two years ahead with juniors who declare or return, the public (consensus) board and every team's
// director's board under its own fog, AI drafting by board value + need + GM philosophy, draft-day pick
// trades, conditional picks, compensatory and staff-hire picks, then undrafted free agency.

// --- picks
void ensure_picks(World& w);                                     // every team owns its own picks for the tradable drafts
std::vector<DraftPick*> draft_order(World& w, int year);         // the year's picks in order (numbers assigned)
double pick_value(const World& w, int overallNumber);            // chart value
double pick_value(const World& w, const DraftPick& p);           // a pick now (future picks at mid-round, discounted)
// MG24M: future picks discounted by context (draft-day pick trades or player trades) and the team's win-now scale
double pick_value(const World& w, const DraftPick& p, bool draftDay, const std::string& team);
double future_pick_factor(const World& w, int yearsOut, bool draftDay, const std::string& team);
DraftPick* find_pick(World& w, const std::string& id);
std::vector<DraftPick*> picks_of(World& w, const std::string& team, int year = 0); // 0 = every year
// Moves picks between teams (trades); checks ownership and the tradable window.
std::string trade_picks(World& w, const std::string& from, const std::string& to, const std::vector<std::string>& pickIds);
// Attach a condition to a pick (made in a trade, MG22).
std::string set_pick_condition(World& w, const std::string& pickId, const PickCondition& c);
void resolve_pick_conditions(World& w);                          // at season end

// --- classes and boards
void generate_classes(World& w);              // keeps two classes ahead (current + next)
void junior_declarations(World& w);           // at the declaration deadline
std::vector<const Player*> current_class(const World& w);
std::vector<BoardEntry> consensus_board(const World& w);
std::vector<BoardEntry> team_board(const World& w, const std::string& team); // the director's board (fog)
// What media and scouts say about the class by position group, read from the public board (can be
// wrong): elite / deep / normal / weak / barren. The truth is World::classStrength.
std::map<std::string, std::string> pundit_view(const World& w, int year);

// Scarcity (class-strength swings): a position thin in the top 64 of the team's board lifts its prospects (board points).
double draft_scarcity_bonus(const World& w, const std::string& team, const Player& p);

// --- the draft itself
void run_draft_rounds(World& w, int firstRound, int lastRound); // AI teams pick (and trade) for these rounds
// The user's pick: `team` must be on the clock (tests and a future UI use this).
std::string make_pick(World& w, const std::string& team, const std::string& playerId);

// --- compensatory and staff-hire picks
void award_comp_picks(World& w);             // at the new league year, for last year's free agency
void record_cfa_signing(World& w, const std::string& playerId, const std::string& newTeam); // called by signings
std::string award_staff_hire_picks(World& w, const std::string& team, const std::string& reason);

// --- philosophies
void generate_philosophies(World& w);
// AV6 (#9 section 9): the philosophy belongs to the GM. The team's current GM (staff id; "" if none).
std::string gm_of(const World& w, const std::string& team);
// Saves from before AV6: each team's philosophy becomes its GM's (GMs who have one keep it).
void migrate_gm_philosophies(World& w);
// The team's philosophy follows its GM (after a hire or a move).
void sync_team_philosophy(World& w, const std::string& team);
std::string philosophy_summary(const Philosophy& p);

} // namespace fmgmt
