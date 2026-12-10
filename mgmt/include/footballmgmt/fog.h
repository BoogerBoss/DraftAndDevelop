#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/player.h"

namespace fmgmt {

// The fog of war (design Topic 2 F1-F12, HANDOFF decision 24): a separate knowledge layer per team.
// Everything here is computed FROM the truth (taken by const reference) and never written back; the
// sim always reads true ratings. Settings: data/fog/fog.json.

struct FogSettings {
    Json tendencyData; // #74: players/tendencies.json (style labels for the scouts' style read)
    std::vector<std::pair<std::string, int>> letterScale; // grade, min (ascending)
    double noiseBase = 13, noiseFloor = 1.5, skillHigh = 1.45, skillSpan = 0.9, expertiseBonus = 3;
    double confBase = 0.12, confPerPct = 0.62, confPerSkill = 0.22, confNoise = 0.06;
    std::vector<int> verdictThresholds{25, 50, 75};
    std::vector<double> roundCutoffs;
    std::vector<std::string> dayOfRound;
    std::vector<std::pair<int, std::string>> roleVerdicts; // min, label (descending)
    double potentialNoiseBase = 10, potentialNoiseFloor = 6, potentialBandOffset = 0.333; // #25 3b
    // #25 seasonal bands (fog.json `seasonalBands`)
    struct Bands {
        std::array<double, 4> open{10, 6, 6, 4}, floor{3, 2, 1, 0}; // by accrued seasons 0, 1, 2, 3+
        double exactAt = 0.5, newTeam = 2, seasonWithYou = 1, offseasonExposure = 0.5, injuryReopen = 3;
        std::vector<std::string> injuryTiers;
        double othersBase = 11, othersFloor = 2;
        std::array<double, 2> potStart{18, 30}, potStep{4, 6};
        double potOlderPerYear = 2, potFloor = 6, potOwnFloor = 4, potMargin = 16, potInjuryWiden = 6;
        int potOwnYear = 4;
        std::vector<std::string> potInjuryTiers;
        std::array<double, 3> meterCurrent{7, 4, 0.5}, meterPotential{25, 15, 7}, meterLetter{0.35, 0.6, 0.85};
    } bands;
    // #36 three tracks (fog.json `tracks`; knowledge.h reads the rest)
    Json tracks;
    std::vector<std::pair<double, double>> letterShares; // from % -> share of ratings with a letter / band
    std::vector<int> verdictAt{25, 50, 75};
    double medicalCap = 90;
    int archetypeAt = 40, tendencyStrongAt = 40, tendencyMildAt = 75, personalityAt = 50, notesStrongAt = 50, notesSubtleAt = 75;
    int traitStrongAt = 25, traitMostAt = 75, traitSubtleAt = 90, medicalNotesAt = 50, healingAt = 75;
    double biasMagnitude = 2.0, potentialLean = 3.0; // #2 section 9: a leaning shifts a prospect +/- 2 overall, +/- 3 potential
    std::vector<std::string> biasTypes;
    // #2 section 9: projection difficulty (0 easy .. 1 hardest): potential band width x hardWidth (easy .. hard),
    // narrowing slower (the % counts x (1 - hardNarrowing x difficulty)), rating misjudgements x (1 + hardLineError x it)
    std::array<double, 2> hardWidth{0.75, 1.25};
    double hardNarrowing = 0.35, hardLineError = 0.5;
    int linesAtPct = 25;                                  // scout lines from this % scouted
    double publicBoardNoise = 4.5, falseNoteChance = 0.03;
    struct HiddenNote { int hidden; double above = -1, below = -1; std::string text, source; };
    // above and below both set: a band (above <= v <= below); "tape": read on the football track (#184 82: motor)
    struct TraitNote { int trait; double above = -1, below = -1; std::string text; bool tape = false; };
    std::vector<HiddenNote> hiddenNotes;
    // #184 rating scout lines (data/fog/scout-lines.json)
    struct RatingLine { int rating = -1; bool roll = true; std::array<std::string, 5> bands; };
    std::vector<RatingLine> ratingLines;
    double lineSolid = 3, linePlus = 6;
    int lineMax = 6;
    double handsAt = 0.75;
    std::string bigHands = "Big hands", smallHands = "Small hands";
    std::vector<TraitNote> traitNotes;
    int tendencyNoteThreshold = 20;

    std::string letter(double value) const;
    int letter_index(const std::string& grade) const; // -1 if unknown
    double letter_share(double pct) const;            // share of ratings with a letter / band at this football %
    // The note list in one order (hidden notes, then trait notes): bit i of a team's found / wrong masks.
    int note_count() const { return static_cast<int>(hiddenNotes.size() + traitNotes.size()); }
};
FogSettings load_fog_settings(const DataDir& dir, const PlayerDefs& defs);

// #25 bands and the meter (pure).
enum Track { TrFootball = 0, TrCharacter = 1, TrMedical = 2 };
double s_curve(double p);                                              // 3p^2 - 2p^3 on 0..1
double others_half_width(const FogSettings& fs, double footballPct);   // other teams' players: base x (1 - %) + floor
// His overall potential band's year width (projection difficulty start, the yearly step, the floor; own veterans 4).
double potential_year_width(const FogSettings& fs, const Player& p, bool own);
// The full width: year width + margin x (1 - S(%)) (+ injuryWiden while an injury that can cost potential is unhealed).
// 0 % = 0 (no band, "?").
double potential_width(const FogSettings& fs, const Player& p, double footballPct, bool own, bool injured);
int meter_current(const FogSettings& fs, double halfWidth);  // 1-4 (4 = exact)
int meter_potential(const FogSettings& fs, double width);    // 1-4 (4 = the floor)
int meter_letter(const FogSettings& fs, double confidence);  // 1-4

// #36 section 2: note i of the list (hidden notes, then trait notes) for this player: its track, the % it can appear
// from (strong cases before subtle ones; learning and adaptability on character 75; medical notes 50, healing 75),
// and whether the truth is past its threshold (a hit) or it would be a wrong note.
struct NoteSpec {
    int track = 0, from = 0;
    bool hit = false;
    std::string text, source;
};
NoteSpec note_spec(const FogSettings& fs, const PlayerDefs& d, const Player& truth, int i);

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

// #36: what one team has on one player, stored (World::know). A track's % is the higher of the public floor and this
// team's own work (own players: their own work only, from the day they joined).
struct Known {
    std::array<double, 3> pct{0, 0, 0};  // football, character, medical: this team's own work
    bool physical = false;                // your physical or a visit's exam: medical can reach 100
    std::uint64_t found = 0, wrong = 0;   // notes found (bit i = FogSettings note i) and which of them are wrong
    std::uint64_t rolledWrong = 0;        // notes whose one wrong-note roll has been made
    std::string scout;                    // who wrote the latest look
    int weeks = 0;                        // scout-weeks spent on him
    double arrivalBand = -1;              // the current-rating half-width your scouts had when he joined you
    int jointSeason = -1;                 // joint practices against him this season (Rob 2026-12-07): game-equivalents seen
    double jointSeen = 0;
};

// One team's view of one player.
struct PlayerKnowledge {
    std::string playerId;
    int pctScouted = 0;                       // the football %
    int pctCharacter = 0, pctMedical = 0;     // #36: the other two tracks
    std::string source; // scouting | practice
    std::string scoutId;
    std::optional<std::string> verdict;
    std::vector<std::pair<int, std::string>> verdictHistory; // at % -> verdict
    std::string archetypeGuess, personalityGuess;            // empty = unknown
    std::string styleGuess;                                  // #74: the style the scouts read from the tape ("" = unknown)
    std::map<std::string, std::string> areaGrades;           // athleticism / technical / mental -> letter
    std::optional<std::pair<int, int>> overallBand;
    std::pair<int, int> potentialBand{1, 99};
    bool potentialKnown = false;                             // 0 % = "?" (no band)
    double overallHalfWidth = -1;                            // the current-rating half-width behind the bands
    int overallMeter = 0, potentialMeter = 0;                // the 4-block meter (0 = "?")
    bool exact = false;                                      // own player: his current ratings are exact this week
    bool full = false;                                       // per-rating detail below is filled
    std::map<int, LetterGrade> letters;                      // everyone not on your team (#36): rating index -> letter ("?" = missing)
    std::map<int, std::pair<int, int>> bands;                // your own players (#25): rating index -> band ("???" = missing)
    std::string potentialLetters;                            // not on your team: overall potential as a letter range ("B to A-")
    std::vector<ScoutNote> notes;
    double draftValue = 0;                                   // the scout's draft value (for the director's board)
    std::vector<std::string> scoutLines;                     // prospects (#2 section 9): "what the scout says"
    std::string readReason;                                  // a hard read's visible reason, once the scout has seen it
};

// #184: a group's league reference for a rating (rostered players): its mean and its top-2.5 % line.
struct RatingRefs {
    std::map<std::pair<std::string, int>, std::pair<double, double>> bySlot; // (group, rating) -> (mean, elite)
};
RatingRefs rating_refs(const PlayerDefs& d, const std::vector<Player>& players);

struct AssessContext {
    std::string teamId;
    const ScoutSkills* scout = nullptr; // who wrote the report
    int pct = 0;                        // football % scouted
    bool practice = false;              // own player: practice report (design F12)
    bool full = true;                   // fill per-rating letters / bands and notes
    std::uint64_t seed = 0;             // league seed (keyed noise)
    int season = 2027;
    int pctCharacter = -1, pctMedical = -1; // #36 tracks (-1 = the football %)
    double ownHalfWidth = -1;           // own player: his current-rating half-width this week (#25 section 2; -1 = not own)
    std::map<int, double> ownRatingWidth; // own player: ratings a serious injury reopened (wider than ownHalfWidth)
    bool potentialInjury = false;       // an injury that can cost potential is unhealed (+6 on the potential band)
    const Known* known = nullptr;       // the stored notes found (else notes are rolled on the spot from the %s)
    const RatingRefs* refs = nullptr;   // #184: the league references for the "league" scout lines (none: those lines skipped)
    // another team's player at the new-year reset (Rob 2026-12-07; health.h others_new_year_open): how open it still is
    // (0..1), x othersLean toward last year's overall (othersLast; -1 = none), the band x (1 + othersWiden x open)
    double othersOpen = 0, othersLean = 0, othersWiden = 0, othersLast = -1;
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
