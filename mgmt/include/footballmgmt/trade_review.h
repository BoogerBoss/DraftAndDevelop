#pragma once

// #62 trade logic review (docs/design/proposals/62-trade-logic.md, Part C2): the neutral referee and the weakness
// tests. Analysis only: nothing here changes what a team decides.
//
// Every trade is valued three ways for each side:
//   own      its own view (what it decided on: fog, its GM's philosophy, its direction);
//   fogless  its own weights and philosophy, true ratings (World::fogOff);
//   truth    true ratings, a neutral GM, Retool weights.
// So any gap splits into fog (own - fogless), opinion (fogless - truth) and what's left, the logic (truth against even).
// All three as log(get / give): 0 is even, +0.05 about 5 % ahead.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/trades.h"
#include "footballmgmt/world.h"

namespace fmgmt {

struct SideViews {
    double own = 0, fogless = 0, truth = 0; // log(get / give) in each view
    bool valid = false;                      // both sides of the ledger above a floor (a pure dump has nothing given)
};
SideViews referee(World& w, const std::string& team, const TradeProposal& t);

// One side of an executed trade, with what it received (for grouping).
struct TradeReviewRow {
    int day = 0, season = 0;
    std::string kind, team, other, direction, otherDirection;
    bool proposer = false, sameDivision = false, deadline = false;
    SideViews v;
    double otherTruth = 0; // the partner's true gain (log): the edge is (truth - otherTruth) / 2
    // what this side received / gave
    int playersIn = 0, playersOut = 0, picksIn = 0, picksOut = 0;
    int bestInAge = 0, bestInOverall = 0, bestInYearsLeft = 0; // the most valuable player in (0 = none)
    std::string bestInGroup;
    int bestPickInRound = 0;                                    // the earliest round coming in (0 = none)
    bool pickInFuture = false;
};

// Records both sides of every executed two-team trade while set (execute_trade calls it before moving anything).
void review_record(World& w, const TradeProposal& t);

// Groups and flags: each group's mean fog, opinion, true gain and edge. Trades are positive-sum (a player is worth more
// where he's needed), so both sides usually gain in the true view; the logic lean is the edge, a side's true gain
// against its partner's. Flag: the edge averages past +/- flag (log units, 0.05 ~ 5 %) over at least minN rows, more
// than two standard errors from zero.
struct ReviewGroup {
    std::string key;
    int n = 0;
    double fog = 0, opinion = 0, logic = 0, logicSe = 0, ownMean = 0;
    double edge = 0, edgeSe = 0; // the side's true gain against its partner's (half the difference): the logic lean
    bool flagged = false;
};
std::vector<ReviewGroup> review_groups(const std::vector<TradeReviewRow>& rows, double flag = 0.05, int minN = 30);
std::string review_table(const std::vector<ReviewGroup>& g); // Markdown

// Part A: one trade end to end, a line per step (who's looking, needs, the ask, the partner, each asset in both views,
// the cap, acceptance, the referee's split). review_trace keeps the first trace under each label while
// World::tradeTraces is set.
std::string trace_trade(World& w, const TradeProposal& t, const std::string& label);
void review_trace(World& w, const TradeProposal& t, const std::string& label);

// Clean room (Part C2.2): fog off, every GM neutral, every team on Retool, from now on.
void clean_room(World& w);

// Acceptance curves (Part C2.3): for each group of players, offer picks worth `share` x his true value (true view of
// the answering team) for him, and record how often the answering team accepts in its own view. Returns
// group -> share -> acceptance.
std::map<std::string, std::map<double, double>> acceptance_curves(World& w, const std::vector<double>& shares);

// Round trips (Part C2.4): buy a player at his team's own asking price (plus the acceptance margin) and sell him at
// once to another team at its own value (less the margin), over every rostered player and `partners` other teams
// each. Group -> {pairs, mean log profit, share that profit}. Fog should make it random and slightly negative.
struct RoundTrip {
    int n = 0;
    double meanLog = 0, profitShare = 0;
};
std::map<std::string, RoundTrip> round_trips(World& w, int partners = 3);

} // namespace fmgmt
