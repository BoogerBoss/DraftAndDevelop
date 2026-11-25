#pragma once

#include <map>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include "footballmgmt/data.h"

namespace fmgmt {

// Draft and AI-philosophy data types (Topic 3 C, B7, B9, R10; MG19). draft.h has the operations.

// A condition on a traded pick (R10): checked at season end; may move the pick a round up or down.
struct PickCondition {
    std::string kind;     // snap_share | games_started | playoffs | re_signed | pro_bowl
    std::string playerId; // the player the condition is about (or the team, for playoffs)
    double threshold = 0;
    int roundShift = -1;  // applied when met: -1 = one round earlier (better), +1 = later
    int season = 0;       // the season it is judged on
    bool resolved = false, met = false;
    std::string text;
};

struct DraftPick {
    std::string id;
    int year = 0, round = 0;
    std::string original, owner;
    int number = 0;        // overall pick number once the order is set
    bool comp = false;     // compensatory / staff-hire pick
    std::string compReason;
    double compValue = 0;  // orders comp picks inside a round
    std::optional<PickCondition> condition;
    std::string usedOn;    // player id once used
};

struct DraftRecord {
    int year = 0, number = 0, round = 0;
    std::string team, original, playerId, note;
    int consensusRank = 0, boardRank = 0, trueRank = 0;
};

struct PickTrade {
    int day = 0, year = 0;
    std::string from, to;        // `to` moved up
    std::vector<std::string> gave, got; // pick ids
    double valueGiven = 0, valueGot = 0;
    std::string note;
};

// A compensatory free agent: an unrestricted free agent whose contract expired and who signed with a new
// team before the comp deadline.
struct CfaRecord {
    int season = 0;
    std::string playerId, fromTeam, toTeam;
    long long apy = 0;
};

// Free agency (MG21).
struct FaOffer {
    std::string team, playerId;
    int years = 1;
    long long apy = 0;
    int day = 0;
    bool verbal = false, sheet = false;
    std::string shape = "even"; // #45 A1
    int voidYears = 0;
    long long escalator = 0;    // #45 A4
    std::string role;           // #45 A6
};
struct OfferSheet {
    std::string playerId, newTeam, oldTeam;
    int years = 1;
    long long apy = 0;
    int day = 0;
    std::string tenderKind;
    bool decided = false, matched = false;
};
struct FaSigning {
    int day = 0;
    std::string playerId, team;
    long long apy = 0;
    int years = 1;
    std::string how;                      // verbal agreement | free agency
    std::vector<std::string> considering; // the other teams that had offers in (public: names only)
    int overall = 0, age = 0;             // MG24M: at signing (price report)
    std::string pos;                      // group (K / P / LS for specialists) at signing
};

// A completed trade (MG22) with each side's valuation (pick-chart points, as that team saw it).
struct TradeRecord {
    int day = 0;
    std::string from, to;
    std::vector<std::string> fromPlayers, toPlayers, fromPicks, toPicks;
    double fromGive = 0, fromGet = 0, toGive = 0, toGet = 0;
    std::string kind = "player";                                 // MG24M: player | deadline | cap_dump | picks
    std::vector<std::tuple<std::string, double, double>> pickValues; // pick id, value as `from` saw it, as `to` saw it
    std::string fromDirection, toDirection;                       // #80: each side's direction on the day
};

// #61: a three-team trade (trade3.h): each asset goes from one of the three to another
struct ThreeTeamDeal {
    struct Leg {
        std::string asset; // player or pick id
        bool pick = false;
        std::string from, to;
    };
    std::vector<std::string> teams; // the three teams
    std::vector<Leg> legs;
    std::string why;                // salary | asset | yours (built on Make a trade)
    int day = 0;                    // when it was made (records)
    std::vector<double> get, give;  // each team's own view when it was made (records; teams order)
};

struct Philosophy {
    std::map<std::string, int> scale;              // win_now, analytics, ruthless, aggressive, trades_picks, fa_spender (1-20)
    std::map<std::string, double> positionalValue; // group -> draft-value shift on top of the league's (board points)
    std::vector<std::string> labels;
    // #44: where it came from and what else he leans to
    std::string background;                    // stand-in career path (#68): scouting | coaching | cap | analytics
    std::string coachingSide;                  // for a coaching background: offence | defence
    std::string mentor;                        // the GM (staff id) whose front office he came from, or ""
    std::map<std::string, double> schemeLean;  // scheme family -> -3..+3 (A4)
    std::string theme;                         // read from the sliders (A2), or ""
    std::vector<std::string> driftLog;         // "2028: win_now +1 (results)" (A7)
    int get(const std::string& k) const { auto it = scale.find(k); return it == scale.end() ? 10 : it->second; }
    double lean(const std::string& f) const { auto it = schemeLean.find(f); return it == schemeLean.end() ? 0.0 : it->second; }
    double pos(const std::string& g) const { auto it = positionalValue.find(g); return it == positionalValue.end() ? 0.0 : it->second; }
};

struct DraftData {
    int rounds = 7, classesAhead = 2;
    double juniorShare = 0.28;
    std::string declareAnchor = "nextLeagueYear";
    int declareOffset = -55;
    double declareTop = 0.95, declareBottom = 0.35;
    int declareTopRank = 32, declareBottomRank = 250;
    std::vector<int> clockMinutes;
    std::vector<std::pair<int, double>> pickValue;
    double futureDiscount = 0.85;
    double tuMinGap = 3.0, tuPremium = 0.06, tuOwnerGain = 0.03;
    int tuMaxPicks = 3, tuMaxTrades = 26, tuLookAhead = 12;
    double tuCallScale = 1.0; // #62: the odds of each trade-up call and trade-down (the count comes from odds, not the cap)
    double needPerStarter = 2.5, scarcityPoints = 3.0;
    std::map<std::string, int> depthGoal;
    double compMinApyShare = 0.006, compSnapBonus = 0.1, compProBowlBonus = 0.1;
    std::vector<std::pair<double, int>> compRounds;
    int compMaxPerTeam = 4, compPerYear = 32, compFirstRound = 3, compLastRound = 7;
    bool compTopUp = true;
    int staffHireRound = 3, staffHireDrafts = 2;
    // philosophies
    Json philosophy;
    Json tradeDown, classTiers, futurePicks; // MG24M
    double tuPremiumMin = 0.05, tuPremiumMax = 0.25, tuQbPremiumMax = 0.4;
};
DraftData load_draft_data(const DataDir& dir);

} // namespace fmgmt
