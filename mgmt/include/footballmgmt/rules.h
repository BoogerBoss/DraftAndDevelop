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
    int yards = 5;
    bool autoFirstDown = false;
    bool lossOfDown = false;
};

struct PlayerSafetyRules {
    int roughingThePasserStrictness = 60;
    bool helmetContactRule = true;
    bool targetingEjections = false;
};

struct ReplayRules {
    int coachChallengesPerGame = 2;
    bool extraChallengeOnTwoSuccesses = true;
    bool boothReviewLastTwoMinutes = true;
    bool boothReviewScoringPlays = true;
    bool boothReviewTurnovers = true;
};

struct RosterRules {
    int rosterSize = 53;
    int gameDayActives = 48;
    int practiceSquadSize = 16;
    int practiceSquadVeterans = 6;
    int injuredReserveMinGames = 4;
    int injuredReserveReturns = 8;
    bool emergencyThirdQuarterback = false;
};

struct LeagueAndCapRules {
    bool capEnabled = true;
    CapModel capModel = CapModel::Full;
    bool offseasonOverCapWindow = true;
    std::string capComplianceDate = "free_agency";
    long long capAmount = 300000000;
    double capGrowthPercent = 6.0;
    double capFloorPercent = 89.0;
    bool capRollover = true;
    bool rookieScale = true;
    bool franchiseTag = true;
    bool transitionTag = true;
    int maxContractYears = 7;
    int rookieExtensionAfterYears = 3;
    int contractCooldownWeeks = 26;
    int tradeDeadlineWeek = 8;
    bool waivers = true;
    int preseasonGames = 4;
    int seasonGames = 16;
    int playoffTeams = 12;
    int playoffByes = 2;
};

struct SliderPair {
    int user = 50;
    int cpu = 50;
};

struct Sliders {
    bool injuries = true;
    double injuryFrequency = 1.0;
    bool fatigue = true;
    double fatigueRate = 1.0;
    bool weather = true;
    double developmentRandomness = 1.0;
    std::map<std::string, SliderPair> gameplay; // sorted by key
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
    LeagueAndCapRules leagueAndCap;
    Sliders sliders;

    Json raw; // the fully resolved data (preset + extends + overrides), for reports and exports

    const PenaltyRule* penalty(const std::string& key) const;
};

// Loads data/rules/<presetId>.json (following "extends"), applies `overrides` (same shape, may be null)
// and validates. Throws DataError listing every problem.
Rules load_rules(const DataDir& dir, const std::string& presetId, const Json& overrides = Json());

// Parses and validates an already-resolved rules JSON.
Rules parse_rules(const Json& j, const std::string& context);

// Ids of every preset in data/rules/ (file stems), sorted.
std::vector<std::string> rule_presets(const DataDir& dir);

// Every setting that differs between two rule sets, as "group.setting: a -> b" lines (for reports).
std::vector<std::string> rules_diff(const Rules& a, const Rules& b);

const char* to_string(OvertimeFormat f);

} // namespace fmgmt
