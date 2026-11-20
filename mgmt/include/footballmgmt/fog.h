#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "footballmgmt/player.h"

namespace fmgmt {

// The fog of war (design Topic 2 F1-F12, HANDOFF decision 24): a separate knowledge layer per team.
// Everything here is computed FROM the truth (taken by const reference) and never written back; the
// sim always reads true ratings. Settings: data/fog/fog.json.

struct FogSettings {
    std::vector<std::pair<std::string, int>> letterScale; // grade, min (ascending)
    double noiseBase = 13, noiseFloor = 1.5, skillHigh = 1.45, skillSpan = 0.9, expertiseBonus = 3;
    double bandBase = 11, bandFloor = 1.5, overallBandBase = 9, overallBandFloor = 2, revealPerPct = 1.35;
    double confBase = 0.12, confPerPct = 0.62, confPerSkill = 0.22, confNoise = 0.06;
    std::vector<int> verdictThresholds{25, 50, 75};
    std::vector<double> roundCutoffs;
    std::vector<std::string> dayOfRound;
    std::vector<std::pair<int, std::string>> roleVerdicts; // min, label (descending)
    double potentialBandBase = 60, potentialBandFloor = 4, potentialNoiseBase = 10;
    double potentialNoiseFloor = 6, potentialBandOffset = 0.333; // #25 3b
    std::vector<std::pair<int, int>> potentialMinWidth;    // up to age, minimum width
    double combinePct = 10, everyoneDirectorPct = 3, perYearPro = 4, proMax = 36;
    double ownVeteranPct = 100, ownNewPct = 70, ownExactAtPct = 95;
    double weeklyBase = 4, weeklyPerOrganisation = 0.35;
    double biasMagnitude = 2.0, potentialLean = 3.0; // #2 section 9: a leaning shifts a prospect +/- 2 overall, +/- 3 potential
    std::vector<std::string> biasTypes;
    // #2 section 9: projection difficulty (0 easy .. 1 hardest): potential band width x hardWidth (easy .. hard),
    // narrowing slower (the % counts x (1 - hardNarrowing x difficulty)), rating misjudgements x (1 + hardLineError x it)
    std::array<double, 2> hardWidth{0.75, 1.25};
    double hardNarrowing = 0.35, hardLineError = 0.5;
    int linesAtPct = 25;                                  // scout lines from this % scouted
    double publicBoardNoise = 4.5, falseNoteChance = 0.03;
    struct HiddenNote { int hidden; double above = -1, below = -1; std::string text, source; };
    struct TraitNote { int trait; double above = -1, below = -1; std::string text; };
    std::vector<HiddenNote> hiddenNotes;
    std::vector<TraitNote> traitNotes;
    int tendencyNoteThreshold = 20, personalityGuessAtPct = 50;
    struct TrendWord { double min; std::string label, youngLabel; int youngAge = 0; };
    std::vector<TrendWord> trend;

    std::string letter(double value) const;
    int letter_index(const std::string& grade) const; // -1 if unknown
    int potential_min_width(int age, int accruedSeasons = 0) const;
    int potentialWidthPerAccrued = 3;
};
FogSettings load_fog_settings(const DataDir& dir, const PlayerDefs& defs);

// What a scout (or a coach writing practice reports) is good at judging, 1-20 (design: scouts' own
// ratings). Filled from a staff member's ratings (staff.h).
struct ScoutSkills {
    std::string staffId;
    double athleticism = 10, technique = 10, mental = 10, potential = 10, character = 10, organisation = 10;
    std::vector<std::string> expertise; // position groups
    std::vector<std::string> biases;    // from FogSettings::biasTypes
    std::string favouredGroup;          // for "favours a position"
};

struct LetterGrade {
    std::string grade;
    double confidence = 0; // the scout's own, 0-1
};

struct ScoutNote {
    std::string text, source, staffId;
    bool correct = true; // review only — never exported to a knowledge file
};

// One team's view of one player.
struct PlayerKnowledge {
    std::string playerId;
    int pctScouted = 0;
    std::string source; // scouting | practice
    std::string scoutId;
    std::optional<std::string> verdict;
    std::vector<std::pair<int, std::string>> verdictHistory; // at % -> verdict
    std::string archetypeGuess, personalityGuess;            // empty = unknown
    std::map<std::string, std::string> areaGrades;           // athleticism / technical / mental -> letter
    std::optional<std::pair<int, int>> overallBand;
    std::pair<int, int> potentialBand{1, 99};
    bool full = false;                                       // per-rating detail below is filled
    std::map<int, LetterGrade> letters;                      // prospects: rating index -> letter ("?" = missing)
    std::map<int, std::pair<int, int>> bands;                // pros: rating index -> band ("???" = missing)
    std::vector<ScoutNote> notes;
    std::string trend;                                       // pros
    double draftValue = 0;                                   // the scout's draft value (for the director's board)
    std::vector<std::string> scoutLines;                     // prospects (#2 section 9): "what the scout says"
    std::string readReason;                                  // a hard read's visible reason, once the scout has seen it
};

struct AssessContext {
    std::string teamId;
    const ScoutSkills* scout = nullptr; // who wrote the report
    int pct = 0;                        // % scouted
    bool practice = false;              // own player: practice report (design F12)
    bool full = true;                   // fill per-rating letters / bands and notes
    std::uint64_t seed = 0;             // league seed (keyed noise)
    int season = 2027;
};

// The core of the fog: a team's view of a player at a given % scouted, by a given scout. Pure: the
// same inputs always give the same view, and the truth is only read.
PlayerKnowledge assess(const FogSettings& fs, const PlayerDefs& d, const Player& truth, const AssessContext& ctx);

// How a scout's bias shifts his overall grades for this player (rating points; 0 = no bias).
double bias_shift(const FogSettings& fs, const PlayerDefs& d, const Player& truth, const ScoutSkills& scout);

struct BoardEntry {
    int rank = 0;
    std::string playerId;
    double value = 0;
};
// Public consensus board (everyone sees it): true draft value + public noise + prospect-type hype.
std::vector<BoardEntry> public_board(const FogSettings& fs, const PlayerDefs& d, const std::vector<const Player*>& prospects, std::uint64_t seed);
// A team's director's board, from its own knowledge (unscouted prospects fall back to the public value).
std::vector<BoardEntry> director_board(const std::vector<const Player*>& prospects, const std::map<std::string, const PlayerKnowledge*>& known,
                                       const std::vector<BoardEntry>& publicBoard);

} // namespace fmgmt
