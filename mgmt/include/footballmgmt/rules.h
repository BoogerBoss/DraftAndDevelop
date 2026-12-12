#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/data.h"

namespace fmgmt {

// The league's rules (design Topic 1 #20). One Rules object per league, loaded from a preset in
// data/rules/ plus optional overrides. The sim must read every rule from here, never a constant
// (see docs/handoffs/sim-integration-notes.md). Rules change the game being played; sliders only tune
// difficulty and realism and are kept apart (Rules::sliders).

enum class OvertimeFormat { SuddenDeath, ModifiedFirstPossession, BothPossess, Alternating };
enum class KickoffStyle { Classic, Modern };
enum class CapModel { Full, Simple };

struct TimingRules {
    int quarterMinutes = 15;
    int acceleratedClockSeconds = 0;
    int playClockSeconds = 40;
    int playClockAfterStoppageSeconds = 25;
    bool twoMinuteWarning = true;
    int timeoutsPerHalf = 3;
    bool clockStopsOnFirstDown = false;
    int firstDownStopLastMinutesOfHalf = 0;
    bool tenSecondRunoff = true;
};

struct OvertimeRules {
    OvertimeFormat regularSeasonFormat = OvertimeFormat::ModifiedFirstPossession;
    OvertimeFormat playoffFormat = OvertimeFormat::ModifiedFirstPossession;
    int lengthMinutes = 10;
    int playoffLengthMinutes = 15;
    bool tiesAllowedRegularSeason = true;
    int alternatingStartYardLine = 25;
    int alternatingTwoPointFromPeriod = 3;
    int alternatingTwoPointPlaysOnlyFromPeriod = 5;
};

struct KickingRules {
    int kickoffYardLine = 35;
    int kickoffTouchbackYardLine = 25;
    KickoffStyle kickoffStyle = KickoffStyle::Classic;
    bool kickoffFairCatchIsTouchback = true;
    bool onsideKick = true;
    bool onsideOnlyWhenTrailingInFourthQuarter = false;
    bool alternativeFourthDownPlay = false;
    int alternativeFourthDownYards = 15;
    int patSnapYardLine = 15;
    std::string missedFieldGoalSpot = "spot_of_kick";
};

struct ScoringRules {
    int touchdown = 6, fieldGoal = 3, safety = 2, pointAfter = 1, twoPoint = 2;
    int twoPointYardLine = 2;
    bool defensiveReturnOfTry = true;
    int defensiveReturnPoints = 2;
};

struct DownsAndFieldRules {
    int downs = 4;
    int yardsToGain = 10;
    int puntTouchbackYardLine = 20;
    int turnoverTouchbackYardLine = 20;
    std::string spotOfFoul = "pro";
    double hashMarkWidthFeet = 18.5;
    int fieldLengthYards = 100;
    int endZoneYards = 10;
    double fieldWidthYards = 53.3;
};

struct CatchAndPassingRules {
    int feetInBounds = 2;
    bool downByContactRequired = true;
    int intentionalGroundingStrictness = 50;
    bool passInterferenceSpotFoul = true;
    int passInterferenceMaxYards = 0;
    int illegalContactYards = 5;
};

struct PenaltyRule {
    std::string key;
    bool enabled = true;
    double frequency = 1.0;
    int yards = 5;          // 0 with spot "spot" = spot foul
    std::string side = "either";   // offence | defence | either | kicking | receiving
    std::string phase = "live";    // pre_snap | live | dead_ball | any
    std::string spot = "previous"; // previous | spot | three_and_one | succeeding | end_of_kick
    bool autoFirstDown = false;    // when the defence commits it
    bool lossOfDown = false;       // when the offence commits it
    bool personalFoul = false;
    std::string ejection = "never"; // never | flagrant | always
};

struct PlayerSafetyRules {
    int roughingThePasserStrictness = 60;
    bool helmetContactRule = true;
    bool targetingEjections = false;
};

struct ReplayRules {
    int coachChallengesPerGame = 2;
    int extraChallengeAfterSuccesses = 2; // successes that earn one more challenge (0 = never)
    int maxChallenges = 3;
    bool lostChallengeCostsTimeout = true;
    bool challengeNeedsTimeout = true;
    bool boothReviewLastTwoMinutes = true;
    bool boothReviewScoringPlays = true;
    bool boothReviewTurnovers = true;
};

struct RosterRules {
    int rosterSize = 53;
    int gameDayActives = 48;
    int gameDayActivesWithoutEightOffensiveLinemen = 47;
    bool emergencyThirdQuarterback = false;
    int offseasonRosterSize = 90;
    int internationalOffseasonExemption = 1;
    int practiceSquadSize = 16;
    int practiceSquadVeterans = 6;
    int practiceSquadMaxAccruedSeasons = 2;
    int practiceSquadInternationalSlot = 1;
    int practiceSquadProtected = 4;
    std::string practiceSquadProtectionScope = "season"; // season | week
    int elevationsPerGame = 2;
    int elevationsPerPlayerPerSeason = 3;
    int poachedPlayerActiveWeeks = 3;
    int poachNextOpponentBlockDays = 6;
    int injuredReserveMinGames = 4;
    int injuredReserveReturns = 8;
    int injuredReservePlayoffReturns = 2;
    int injuredReserveReturnsPerPlayer = 2;
    int injuredReservePracticeWindowDays = 21;
    bool injuredReserveBeforeCutEndsSeason = true;
    int cutdownReturnDesignations = 2;
    int pupMinGames = 4;
    int nfiMinGames = 4;
    int accruedSeasonGames = 6;
    int creditedSeasonGames = 3;
    int vestedVeteranSeasons = 4;
    int captainsMax = 6;
    std::map<std::string, std::vector<std::pair<int, int>>> jerseyRanges; // position -> allowed ranges
};

struct WaiverRules {
    int draftOrderThroughWeek = 3;
    int claimPeriodHours = 24;
    bool vestedVeteransExemptUntilDeadline = true;
    bool terminationPayForVestedWeekOneRoster = true;
    bool waivedInjuredRevertsToIr = true;
};

enum class OffseasonCapRule { Top51, Window };

struct LeagueAndCapRules {
    bool capEnabled = true;
    CapModel capModel = CapModel::Full;
    OffseasonCapRule offseasonCapRule = OffseasonCapRule::Top51;
    int top51Count = 51;
    bool offseasonOverCapWindow = false;
    std::string capComplianceDate = "free_agency";
    long long capAmount = 325000000;
    double capGrowthPercent = 6.0;            // the Fixed model's growth
    std::string capGrowthModel = "revenue";   // #17: revenue | fixed
    double capFloorPercent = 90.0;
    std::vector<int> capFloorBlockYears;
    int capFloorBlockLength = 4; // blocks after the last listed start (the comment in classic-pro said so; the code stopped)
    bool capRollover = true;
    bool rookieScale = true;
    bool franchiseTag = true;
    bool transitionTag = true;
    int maxContractYears = 0; // 0 = no maximum
    int rookieExtensionAfterYears = 3;
    int contractCooldownWeeks = 26;
    int tradeDeadlineWeek = 8;
    int tradeFutureDrafts = 3;
    bool noTradesFromDeadlineToNewLeagueYear = true;
    bool waivers = true;
    int preseasonGames = 4;
    int seasonGames = 16;
    int playoffTeams = 12;
    int playoffByes = 2;
    int internationalGames = 0; // #18: regular-season games a year at neutral sites abroad
    bool playoffReseed = true;
    bool divisionWinnersGuaranteedTopSeeds = true;
};

// League sliders (Topic 8 X2): realism settings, not rules. 1.0 = realistic.
struct Sliders {
    bool injuries = true;
    double injuryRate = 1.0;
    double penaltyRate = 1.0;
    bool fatigue = true;
    double fatigueRate = 1.0;
    double rustStrength = 1.0;
    double officialErrorRate = 1.0; // can only be lowered (max 1.0)
    bool weather = true;
    bool bettingLines = true; // #126 Q8: the book's lines, futures and every mention (on by default; off hides them)
};

struct PracticeRules { // MG25 (Topic 4 T3); #22 section 8
    int seasonFullPads = 14, earlyWeeks = 11, earlyWeeksFullPads = 11, fullPadsPerWeek = 1, fullPadsPerDay = 1, doubleFullPadsWeeks = 1;
    int fieldMinutesPerDay = 180, extraWorkMinutes = 30, campPaddedPerDay = 1, campAcclimationDays = 5, byeDaysOff = 4, offseasonProgramWeeks = 9;
    bool voluntaryContact = false;
    int jointPartnersMax = 2, jointDaysPerPartner = 2, jointHostMax = 1; // #19
    std::string jointMaxTravelTier = "national";
};

struct Rules {
    std::string id, name, description;
    TimingRules timing;
    OvertimeRules overtime;
    KickingRules kicking;
    ScoringRules scoring;
    DownsAndFieldRules downsAndField;
    CatchAndPassingRules catchAndPassing;
    std::vector<PenaltyRule> penalties; // sorted by key
    PlayerSafetyRules playerSafety;
    ReplayRules replay;
    RosterRules roster;
    PracticeRules practice;
    WaiverRules waivers;
    LeagueAndCapRules leagueAndCap;
    Sliders sliders;

    Json raw; // the fully resolved data (preset + extends + overrides), for reports and exports

    const PenaltyRule* penalty(const std::string& key) const;
    // A sim-only settings group (validated against data/rules/schema/settings.json), e.g. "clock".
    const Json& group(const std::string& groupName) const { return raw.at(groupName); }
};

// Loads data/rules/<presetId>.json (following "extends"), applies `overrides` (same shape, may be null)
// and validates. Throws DataError listing every problem.
Rules load_rules(const DataDir& dir, const std::string& presetId, const Json& overrides = Json());

// Parses and validates an already-resolved rules JSON.
Rules parse_rules(const Json& j, const std::string& context, const Json& schema = Json());

// Ids of every preset in data/rules/ (file stems), sorted.
std::vector<std::string> rule_presets(const DataDir& dir);

// Every setting that differs between two rule sets, as "group.setting: a -> b" lines (for reports).
std::vector<std::string> rules_diff(const Rules& a, const Rules& b);

const char* to_string(OvertimeFormat f);

// Every penalty and enforcement problem in a rules set (auto first down default + exceptions, the
// loss-of-down list); empty = consistent. load_rules already throws on these; exposed for tests.
std::vector<std::string> check_penalty_model(const Rules& r);

} // namespace fmgmt
