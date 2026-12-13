#pragma once

#include <string>
#include <vector>

#include "footballmgmt/contract_types.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// #72 contract grades and hindsight (proposals/72-contract-grades.md; data contracts/grades.json). Every contract and
// trade is graded at signing by the team's staff, the media and the fans (each from its own view and lean), then each
// season by what he actually produced against what he cost, with a whole-deal grade that locks when the deal ends.

// The letter for a log value-to-cost ratio (A+ .. F) and back to a step (A+ = 0 .. F = 10).
std::string grade_letter(const World& w, double logRatio);
int grade_step(const World& w, const std::string& letter);

// A grade at signing for one grader (staff | media | fans), for a contract as it stands now, with a reason line and
// (staff) the surplus a season in dollars.
DealGrade grade_contract(const World& w, const std::string& team, const Contract& c, const std::string& grader);
// Your staff's grade of an offer before you send it (A2; Part B "see a bad deal coming").
DealGrade grade_offer(const World& w, const std::string& team, const std::string& playerId, int years, Money apy);

// Records a new deal (signing, extension, rework, restructure, tag / tender, rookie deal) with its three signing grades.
void record_deal(World& w, const std::string& team, const std::string& playerId, const std::string& kind);
// Records a trade, graded for each side.
void record_trade_grades(World& w, const std::string& from, const std::string& to, const std::vector<std::string>& fromPlayers,
                         const std::vector<std::string>& toPlayers, double fromValueIn, double fromValueOut,
                         const std::vector<std::string>& fromPicks = {}, const std::vector<std::string>& toPicks = {});

// Season end: each open deal's season grade and running whole-deal grade; deals that ended lock; GM bets pushes,
// "deal turned" news, the underpaid mood. Runs before the GMs' drift.
void grades_season_end(World& w);

// #76 / #111 reuse the measured value: what his season was worth on the open market (level x availability x role), for
// whichever team he played for (0 without a season line); `missed` gets the games he missed on pay. And what a read of
// his overall prices a season at (the market at that level x the expected play), as at signing.
double season_market_value(const World& w, const Player& p, int season, int* missed = nullptr);
double read_season_value(const World& w, const Player& p, int season, double overall);

// Lists: the best and worst by the whole deal (or this season's), league-wide or one team's; and a GM's record.
std::vector<const DealRecord*> best_deals(const World& w, const std::string& team, bool worst, bool thisSeason, int n);
struct GmRecord {
    std::string gm;
    int deals = 0, finals = 0;
    double meanFinal = 0;     // mean final step (0 = A+)
    double bigHitRate = 0;    // big deals (top-10 at the position at signing) whose final grade is B- or better
};
GmRecord gm_record(const World& w, const std::string& gmId);

} // namespace fmgmt
