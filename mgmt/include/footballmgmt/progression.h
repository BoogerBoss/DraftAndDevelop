#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/player.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// Player progression (docs/design/progression.md) and the stacked-roll rolls of #2 (proposals/02-draft-classes.md):
// per-rating potentials, talent and room, development dials, per-column ages, and the weekly step that grows and
// declines every rating. Pure: no World. Settings: data/players/progression.json.

struct Tails { double wideShare = 0.06, wideMult = 2.5, extremeShare = 0.005, extremeMult = 4.0; };

struct ProgSettings {
    // generation
    Tails tails;
    double talentSd = 7, prospectLevel = 57;
    double roomMedian = 11, roomLogSdLow = 0.79, roomLogSdHigh = 0.45, roomPerYearUnder22 = 2, roomMin = 0, roomMax = 40;
    double physicalLevelBonus = 8, squeezeFrom = 85, squeezeFactor = 0.5;
    double ratingSd = 8, standoutShare = 0.05, standoutMult = 2.0;
    double physicalPerTalent = 0.55, irrelevantMean = 34, irrelevantSd = 9, mentalBase = 46, mentalPerTalent = 0.55;
    std::array<double, kColumns> columnRoom{0.6, 0.25, 1.2, 1.3};
    double potentialNoise = 1.5;
    int overallPotentialCap = 92;
    std::vector<std::pair<int, double>> bodyMaturity;
    double timingSd = 0.4, timingPerRoom = 0.025, timingPerYearYoung = 0.12, peakStartSd = 1.0, peakLengthSd = 1.5, declineLogSd = 0.17;
    double physicalLength = 0.5;
    int minPeak = 21;
    double naturalShareMean = 0.6, naturalShareSd = 0.06;
    double lbPerInch = 6, armPerInch = 0.45, limitSd = 2.5, settledSd = 6, mismatchZ = 2.2, fitsZ = 1.0;
    std::map<int, double> per10lb, perInch, perArmInch; // rating index -> effect
    std::map<std::string, std::vector<std::string>> neighbours;
    double hiddenMean = 10.5, hiddenSd = 3.4;
    // weekly
    std::array<double, kColumns> practiceSeason{}, gameSeason{}, preEndDecline{}, postEndDecline{}, cliffExtra{}, offseasonWeek{};
    double unusedShare = 0.3, roomK = 4, levelTaper = 12;
    double softLimit = 3, softRate = 0.35, softCostExponent = 2;
    double naturalEnvLo = 0.8, naturalEnvHi = 1.0, naturalEnvGradeLo = 40, naturalEnvGradeHi = 60;
    double postEndExponent = 1.25, cliffGrowth = 0.15, activitySlows = 0.35, benchSpeeds = 0.25, outOfLeague = 2.5;
    double learningLo = 0.8, learningHi = 1.2, sAndCLo = 0.85, sAndCHi = 1.15;
    std::array<double, 3> stability{0.95, 1.0, 1.05};
    double summerShare = 0.4, owedRecovery = 0.45;
    Json classes, labels;
};
ProgSettings load_prog_settings(const DataDir& dir, const PlayerDefs& d);

// A normal roll with the settings' tails (sd x 2.5 at 6 %, x 4 at 0.5 %).
double tail_gauss(Rng& r, double sd, const Tails& t);
// #184: a body on a body group's curves (staff: "Staff"); weightZ = his weight against the curve's average in spreads.
Body roll_body_on(const PlayerDefs& d, const ProgSettings& s, const std::string& bodyGroup, Rng& rng, double* weightZ = nullptr);
// #184 74 (person-bible Part 12): leadership, a personality trait - centre 10 (or his archetype's), spread 3, the
// shared tails, small pulls from his other traits per point from 10.5; clamped 1-20. Players and staff alike.
void roll_leadership(const PlayerDefs& d, const PersonalityArchetypeDef& pa, const Tails& tails, std::vector<int>& traits, Rng& rng);
// Body-maturity multiplier for an age (interpolated in the table; past its end the last value).
double body_maturity(const ProgSettings& s, double age);

// The rolls shared by every generated player (#2 sections 3-7): body, talent and room, every rating with its
// potential, the dials and his per-column ages, the hidden traits. `level` = his overall level before talent
// (prospects: the class's level; veterans: the slot's target), `talent` already rolled. Returns the body z-score of
// weight against his group (for the convert check).
struct RollSpec {
    std::string group, role;
    int age = 22;
    double level = 57, talent = 0;
    double roomBonus = 0;       // background facts (new to the game, a convert)
    double techniqueShift = 0;  // new to the game: lower technique
    double timingShift = 0;
};
double roll_body(const PlayerDefs& d, const ProgSettings& s, Player& p, Rng& rng);
void roll_development(const PlayerDefs& d, const ProgSettings& s, Player& p, const RollSpec& spec, Rng& rng);
// His per-column ages and cliff from the position's base ages and his dials.
void set_column_ages(const PlayerDefs& d, const ProgSettings& s, Player& p, Rng* rng = nullptr);
// Scales the rating potentials so the derived overall potential is at most `cap` (only the room above current shrinks).
void cap_overall_potential(const PlayerDefs& d, Player& p, int cap);

// ---------------------------------------------------------------- the weekly step

// What shaped one week (or a span of `weeks`). Practice and game training are per rating, as a share of a reference
// season (a reference season of practice sums to 1 on every rating it trains).
struct WeekInputs {
    std::vector<double> practice;  // per rating, share of a reference practice season (empty = none)
    std::vector<double> game;      // per rating, share of a full-time starter's season, weighted by the role he filled
    double practiceGrade = -1;     // 0-100 (true grade), -1 = none (factor 1)
    double gameGrade = -1;
    std::array<double, kColumns> colMult{1, 1, 1, 1}; // staff, facilities, stability, wear (5e), not learning
    double envGrade = -1;          // the practice grade for natural growth's environment factor (-1 = average)
    bool injured = false;          // out: no practice or game growth (natural continues)
    bool outOfLeague = false;      // unsigned in the season
    double activity = 1.0;         // 0-1 practice + playing (slows post-end decline; sitting speeds it up)
    double declineMult = 1.0;      // #133 Maintenance (30+): post-peak and cliff decline x this
    double recoveryMult = 1.0;     // #133 Rehab: owed points (lost to injury) come back x this
};
// Where the week's change came from, in overall points of his role (#30 shows them by sign only).
struct WeekResult {
    double natural = 0, practice = 0, game = 0, soft = 0, decline = 0, cliff = 0, recovered = 0;
    // #133: per rating, the points practice gave this call (filled only when sized to the ratings before the call)
    std::vector<double> ratingPractice;
};
void develop_weeks(const PlayerDefs& d, const ProgSettings& s, Player& p, const WeekInputs& in, double weeks, WeekResult* out = nullptr);
// The practice / game grade factor (5f): 85+ x1.3, 70 x1.15, 60 x1.0, 50 x0.7, 40 x0.45, 30- x0.25.
double grade_factor(double grade);
// Natural growth's share of the remaining room this year for a column (his growth timing over his growth years).
double natural_fraction(const Player& p, int column);

// Ages a generated player from his entry age to `toAge` with standard inputs (snap share `share`, a reference season
// of practice), in 13-week chunks (league start and the set history: "aged forward").
void age_forward(const PlayerDefs& d, const ProgSettings& s, Player& p, int toAge, double share);
// One season of the weekly model with standard inputs (a reference season of practice, snap share `share`, or
// unsigned all year): the standalone development soak and age_forward use it. Does not age him.
void develop_season_standard(const PlayerDefs& d, const ProgSettings& s, Player& p, double share, bool outOfLeague);


// Development label (section 10): Room to grow · Nearing his ceiling · In his prime · Starting to decline ·
// Declining · Recovering from injury. `gap` = potential - overall as the reader sees them; the 3-argument form reads
// the truth (the league's view, tests). Screens use knowledge.h read_development_label (the staff's read, M8).
std::string development_label(const PlayerDefs& d, const ProgSettings& s, const Player& p, int gap);
std::string development_label(const PlayerDefs& d, const ProgSettings& s, const Player& p);

// Hindsight words after his fourth pro season (#2 section 9): his rolls as words ("late bloomer, long prime").
std::string hindsight_words(const PlayerDefs& d, const Player& p);

// ---------------------------------------------------------------- saves / hand-built players

// Migration (Stage 1): a player made before the rebuild (one potential number, hidden traits 1-99) gets per-rating
// potentials, room and dials read from what he has now. `legacyPotential` = the old overall potential (-1 = none),
// `hidden99` = his hidden traits are on the old 1-99 scale (they become old / 5, rounded).
void migrate_player(const PlayerDefs& d, const ProgSettings& s, Player& p, int legacyPotential, bool hidden99);

} // namespace fmgmt
