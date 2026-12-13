#pragma once

#include <cstdio>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/data.h"

namespace fmgmt {

// Contract and cap data types (Topic 3 D, B1-B8; MG18). Kept apart so world.h can hold them;
// contracts.h has the operations. Money is whole US dollars.
using Money = long long;

// Money for text lines: "$11.40M" from a million up, "$850K" below.
inline std::string money_text(Money m)
{
    const char* sign = m < 0 ? "-" : "";
    const Money a = m < 0 ? -m : m;
    char buf[32];
    if (a >= 1000000) std::snprintf(buf, sizeof buf, "%s$%.2fM", sign, static_cast<double>(a) / 1e6);
    else std::snprintf(buf, sizeof buf, "%s$%lldK", sign, a / 1000);
    return buf;
}

enum class Guarantee { None, Injury, Full }; // Full = skill + injury + cap
const char* to_string(Guarantee g);

struct ContractYear {
    int season = 0;
    Money base = 0;          // paragraph-5 salary
    Money rosterBonus = 0;   // counts in this year (paid on the first day of the league year)
    Money workoutBonus = 0;  // counts in this year (treated as likely)
    Money proration = 0;     // signing / option / restructure bonus charged to this year
    Money ltbe = 0, nltbe = 0;     // incentives: likely / not likely to be earned
    double incentiveSnapShare = 0; // the playing-time incentive's threshold (0 = none)
    Money guaranteed = 0;    // part of the base guaranteed
    Guarantee guarantee = Guarantee::None;
    int vestDay = -1;        // injury guarantee becomes full on this day
    bool isVoid = false;     // dummy year: voids at its league-year start, its proration accelerates
    bool option = false;     // team option year not (yet) exercised
    bool atMinimum = false;  // a rookie year lifted to that season's minimum when signed (exempt from the 25 % raise cap)
    double payShare = 1.0;   // #45 A9: the share of the base he's paid this year (a mid-season signing: the weeks left)
};

// #45 A4 an incentive or a negotiated escalator: earned in `season` when the player's season clears `threshold` on
// `type` (snaps: snap share 0-1 · starts: games started · production: season production · pro_bowl / all_league:
// selected · playoffs: his team made them · wins: team wins). An incentive pays `amount` (likely ones count on the cap
// now, the rest when earned, trued up at the next league year); an escalator raises the next season's base by `amount`
// when earned (counts when earned, as the rookie escalator).
struct Incentive {
    std::string type;
    double threshold = 0;
    Money amount = 0;
    int season = 0;
    bool escalator = false, likely = false, settled = false, earned = false;
};

struct ContractBonus {
    std::string kind; // signing | option | restructure | extension
    Money amount = 0;
    int firstSeason = 0, years = 1;
};

struct Contract {
    std::string id, playerId, teamId, kind; // kind: rookie, udfa, veteran, extension, minimum, franchise, transition, rfa_tender, erfa_tender, futures, practice_squad
    int signedDay = 0, signedSeason = 0;
    std::vector<ContractYear> years;
    std::vector<ContractBonus> bonuses;
    bool vetBenefit = false;
    int draftRound = 0, draftPick = 0;
    bool fifthYearOption = false, optionDecided = false;
    int ppeLevel = 0;
    std::string tenderKind; // for tenders: first_round, second_round, original_round, right_of_first_refusal, erfa
    int tagCount = 0;       // how many times this player has been tagged by this team (for repeat tags)
    Money accelerated = 0;  // bonus money already charged (past seasons, trades, void years): bonuses = proration left + this
    // #40 A2 the real renegotiation rule: a veteran's first renegotiation any time; after that a raise only 12 months
    // after the last one (the day of the last raise, -1 none; how many times this deal was renegotiated)
    int lastRaiseDay = -1, renegotiations = 0;
    // #45 A4-A6: incentives and escalators; a team option (its season, the option bonus when exercised) and a player
    // option (his season: he may void it); offsets on a guaranteed deal (a release's guarantee is reduced by what his next
    // team pays); the role term written into the deal (star | starter | rotation | backup | bottom; "" none), voided by a
    // trade or a claim
    std::vector<Incentive> incentives;
    int teamOptionSeason = 0, playerOptionSeason = 0;
    Money optionBonus = 0;
    bool offsets = false;
    std::string role;
    bool noTrade = false; // #40 A10: a no-trade clause (blocks a trade unless he waives it)

    ContractYear* year(int season);
    const ContractYear* year(int season) const;
    int first_season() const { return years.empty() ? 0 : years.front().season; }
    int last_real_season() const;  // last non-void year
    Money total_value() const;     // base + bonuses + roster / workout bonuses + likely incentives over the real years
    Money apy() const;
    Money bonus_total() const;
};

struct DeadMoney {
    int season = 0, day = 0;
    std::string playerId, reason;
    Money amount = 0;
};

// Per team, per season cap and cash books.
struct TeamCap {
    std::map<int, Money> rollover;     // carried into the season from the one before
    std::map<int, Money> adjustments;  // incentive settlements (+ charge, - credit), other one-offs
    std::map<int, Money> psPaid;       // practice-squad pay that counts this season
    std::map<int, Money> cash;         // cash spent per season (cap floor)
    std::vector<DeadMoney> dead;
    std::map<int, int> june1Used;      // post-June-1 designations used per season
    struct Pending { std::string playerId; Money nextSeason = 0; int season = 0; };
    std::vector<Pending> june1Pending; // designated before June 1: the next-season part moves on June 2
    std::map<int, int> tagsUsed;       // franchise / transition tags per season
    Money dead_in(int season) const;
};

// Behavioural reputation (R4) and promises (#26), per team.
struct Reputation {
    std::map<int, std::map<std::string, double>> bySeason; // season -> pattern -> count
    std::vector<std::string> tags;                         // public reputation tags now
    int credibility = 60;                                  // 0-100: how much his word is worth
};
struct Promise {
    std::string team, playerId, kind; // #7 the commitment: start | role | snap_share | start_next_season | start_when | extension_talks | extension | no_trade | keep_teammate
    int madeDay = 0, dueSeason = 0;
    bool resolved = false, kept = false;
    // #7 (promises.h): the commitment's detail, the condition, progress and the outcome
    std::string param;                 // role: the slot; start_when / keep_teammate: the other player
    double share = 0;                  // snap_share
    std::string measure;               // "" | grade | conduct
    double target = 0;
    int windowGames = 0;
    int condGames = 0, hurtGames = 0;  // condition progress: graded games in the window, games missed hurt (extend it)
    double condSum = 0;
    std::string status = "open";       // open | met | kept | broken | broken_met | missed | void
    int metDay = -1, deliverBy = -1;   // met: the delivery deadline
    bool active = false;               // a start-like commitment being judged (unconditional, or met)
    int baseActive = 0, baseStarted = 0; // the season line when judging began (games active, started)
    double baseSnaps = 0;
    double partial = 0;                // a partial break's share of the full cost (R9)
};

struct ContractFigures {
    int baseSeason = 2027;
    std::vector<Money> minimumSalary;
    Money minimumStep = 45000;
    int vetBenefitMinCredited = 4, vetBenefitCountsAs = 2;
    Money vetBenefitMaxBonus = 187500;
    Money psWeeklyRestricted = 14000, psWeeklyVeteran = 22000;
    int maxProration = 5, rookieMaxProration = 4, rookieYearsDrafted = 4, rookieYearsUndrafted = 3;
    double rookieRaiseCap = 0.25;
    std::vector<std::pair<int, double>> rookieScale, rookieBonusShare;
    int rookieScaleTeams = 32; // the league size the rookie scale is written for
    Money udfaBonusMin = 5000, udfaBonusMax = 25000;
    int optionDeadlineDays = 53;
    int optionBaseRankFrom = 3, optionBaseRankTo = 25, optionPtRankFrom = 3, optionPtRankTo = 20;
    double optionPtTwoOfThree = 0.75, optionPtAverage = 0.75, optionPtEachYear = 0.5;
    std::map<std::string, double> tagSeedShare;
    double transitionToFranchise = 0.86, tagLastSalaryFactor = 1.2, tagSecond = 1.2, tagThird = 1.44;
    std::map<std::string, double> rfaTenders;
    double rfaLastSalaryFactor = 1.1, unsignedUfaTenderFactor = 1.1;
    int offerSheetMatchDays = 5;
    double ppeL1Round2 = 0.6, ppeL1Later = 0.35, ppeL2Cumulative = 0.55, ppeL2TwoOfThree = 0.6;
    Money ppeL2Extra = 250000;
    int guaranteeVestDays = 5;
    Money fineCampVet = 60000, fineCampRookie = 45000;
    std::vector<Money> fineMinicamp;
    int postJune1Designations = 2;
    bool minimumGrowsWithCap = false; // MG24P
};

struct MarketData {
    std::map<std::string, double> topShare;
    double floorOverall = 60, topOverall = 94, curve = 2.3;
    int ageFrom = 30, rbAgeFrom = 27;
    double agePerYear = 0.09, ageFloor = 0.35, production = 0.15;
    std::vector<std::pair<int, int>> yearsByAge, faYearsByAge;
    std::map<std::string, std::pair<int, double>> ageByGroup; // MG24P
    double frontLoadRoomShare = 0.06, frontLoadUseShare = 0.8;
    double bonusStar = 0.42, bonusStarter = 0.30, bonusDepth = 0.08;
    int starOverall = 85, starterOverall = 74;
    int fullGuarStar = 2, fullGuarStarter = 1, fullGuarDepth = 0, injGuarStar = 1, injGuarStarter = 1, injGuarDepth = 0;
    double raisePerYear = 0.06;
    double startCapUseMin = 0.86, startCapUseMax = 0.97;
};

ContractFigures load_contract_figures(const DataDir& dir);
MarketData load_market_data(const DataDir& dir);

} // namespace fmgmt
