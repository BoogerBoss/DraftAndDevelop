#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/player.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// Player generator (design Topic 2 #11, #14, prospect types, N1-N5). Settings and lists live in
// data/players/generator.json and data/players/names/.

struct Hometown {
    std::string place, country, pool; // pool: names.json international pool ("" = US names)
    double weight = 1;
    bool europe = false, international = false;
};

struct College {
    std::string name, conference, prestige; // Powerhouse | Solid | Mid | Small
};

struct TendencyLink {
    int tendency = 0, rating = 0;
    double pivot = 70, factor = 0.5;
    std::set<std::string> groups;
};

// Class-strength swings: the levels a position group (or the whole class) can roll.
struct StrengthLevel {
    std::string id;
    double chance = 0, countMult = 1, shift = 0, potShift = 0;
};
struct ClassStrength {
    std::string classLevel = "normal";
    double classShift = 0;
    std::map<std::string, std::string> groupLevel; // group -> level id (hidden truth)
};

struct GeneratorData {
    // names
    std::vector<std::string> first, last;
    std::map<std::string, std::pair<std::vector<std::string>, std::vector<std::string>>> pools; // international
    std::set<std::string> blocklist;                              // full names of notable real players
    std::map<std::string, std::set<std::string>> surnamePosition; // famous surname -> position groups to avoid
    // places and schools
    std::vector<Hometown> usTowns, intlTowns;
    double europeGrowthPerDecade = 0.25;
    int europeGrowthFrom = 2020;
    std::map<std::string, std::vector<College>> colleges; // by prestige
    std::map<std::string, int> prestigeStartPct;
    std::string internationalPathway = "International pathway";
    std::map<std::string, double> collegeTop, collegeLow; // prestige weights for talent 75 / 45
    double internationalPathwayChance = 0.6;
    // rosters
    std::map<std::string, int> rosterShape, starters;
    std::vector<std::string> specialistRoles;
    std::map<std::string, std::vector<std::string>> depthRoles;
    double starterMean = 75, starterSd = 5.5, backupMean = 66, backupSd = 5, depthMean = 60, depthSd = 4.5;
    double teamQualitySd = 2.6, practiceSquadMean = 56, practiceSquadSd = 4;
    int practiceSquadSize = 16;
    double starterAge[3] = {22, 35, 26}, backupAge[3] = {21, 33, 24}, psAge[3] = {21, 26, 23};
    std::vector<std::pair<int, double>> rosterAgeShares; // MG24T: age -> share of a pre-draft roster
    double starterAgeShift = 1.0, depthAgeShift = -1.0;
    int preAgeFrom = 0;            // 0 = off
    double preAgeSnapShare = 0.7;
    std::map<std::string, double> groupAgeShift;
    // ratings
    double physicalPerTalent = 0.55, physicalSd = 4, relevantSd = 4.5, irrelevantMean = 34, irrelevantSd = 9;
    double mentalBase = 48, mentalPerTalent = 0.55, mentalSd = 6, hiddenMean = 50, hiddenSd = 16, tendencySd = 17;
    std::vector<TendencyLink> tendencyLinks;
    std::vector<RatingLink> ratingLinks;
    double veteranGapPerYear = 2.2, veteranGapSd = 2.0;
    // draft class + guardrails
    double classSizePerTeam = 8.75, classTop = 74, classBottom = 42, classCurve = 2.0, classNoise = 2.5;
    int classMaxOverall = 79, classMaxPotential = 97, classMinPotential = 40;
    bool strengthEnabled = false;
    double strengthTopShare = 0.25;
    std::vector<StrengthLevel> strengthLevels, classLevels;
    double rookieGapBase = 6;
    double baseInternationalChance = 0.016;
    std::map<std::string, double> classGroupShares;
    double minProfileShare = 0.10, maxTypeShare = 0.16, top32Min = 64, top32Max = 73;
    int highPotentialAt = 85, highPotentialMin = 6, highPotentialMax = 40;
    double intlShareMin = 0.02, intlShareMax = 0.07;
};

GeneratorData load_generator_data(const DataDir& dir, const PlayerDefs& defs);

struct PlayerSpec {
    std::string group, role;   // role empty = the group's first depth role
    double targetOverall = 65; // overall in the primary role at full proficiency
    int age = 22;
    Status status = Status::FreeAgent;
    std::string teamId;
    std::string prospectType;  // empty = drawn by weight
    bool forceInternational = false;
    int season = 2027;
};

struct GuardrailCheck {
    std::string check;
    double value = 0, min = 0, max = 0;
    bool pass = true;
};

class PlayerGenerator {
public:
    PlayerGenerator(const PlayerDefs& defs, const GeneratorData& data) : D_(defs), G_(data) {}

    Player make(const PlayerSpec& spec, Rng& rng);
    // A full roster (53 by the roster shape) plus the practice squad.
    std::vector<Player> roster(const std::string& teamId, double teamQuality, int season, Rng& rng);
    // A draft class for a league of `teams` teams, built from a spread of prospect types; retries until
    // the guardrails pass (checks returned in `checks`).
    // `strength` (optional) receives the class's hidden strength rolls; with classStrength off every
    // group is "normal".
    std::vector<Player> draft_class(int teams, int season, Rng& rng, std::vector<GuardrailCheck>* checks = nullptr, ClassStrength* strength = nullptr);

    int next_id = 1;
    const PlayerDefs& defs() const { return D_; }
    const GeneratorData& data() const { return G_; }

private:
    std::string pick_type(Rng& rng) const;
    void identity(Player& p, const PlayerSpec& spec, const ProspectTypeDef& t, Rng& rng);
    const PlayerDefs& D_;
    const GeneratorData& G_;
};

std::vector<GuardrailCheck> check_class(const GeneratorData& g, const std::vector<Player>& cls, int teams);

// Allocates `n` items over weighted buckets with whole numbers (largest remainder), in key order.
std::map<std::string, int> allocate(const std::map<std::string, double>& weights, int n);

} // namespace fmgmt
