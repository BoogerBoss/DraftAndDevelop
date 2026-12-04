#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/player.h"
#include "footballmgmt/progression.h"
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

// A class's measured strength (#2 section 8): labels from where the class and each position group landed against the
// reference (barren / weak / normal / deep / elite), never set first; plus the rolls behind it (for tests and the soak).
struct ClassStrength {
    std::string classLevel = "normal";
    double classShift = 0;                          // the class-level roll (talent points)
    double classZ = 0;                              // the measured class level (z against the reference)
    std::map<std::string, std::string> groupLevel;  // group -> measured label (hidden truth)
    std::map<std::string, double> groupShift, groupZ, groupCount; // the roll, the measure, the volume
    double classMean = 0;                           // realised talent (with the levels): the whole class
    std::map<std::string, double> groupMean;        // ... and each group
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
    std::map<std::string, double> groupAgeShift;
    double agingStarter = 0.85, agingBackup = 0.35, agingDepth = 0.1;
    double tendencySd = 17;
    std::vector<TendencyLink> tendencyLinks; // pre-#74 (ratings -> tendencies); no longer read
    Json tendencySeed;                       // #74: players/tendencies.json
    double baseInternationalChance = 0.016;
    std::map<std::string, double> classGroupShares;   // progression.json classes.groupShares
    double intlShareMin = 0.02, intlShareMax = 0.07;
    ProgSettings prog;                                // data/players/progression.json (#2, progression.md)
};
GeneratorData load_generator_data(const DataDir& dir, const PlayerDefs& defs);

struct PlayerSpec {
    std::string group, role;   // role empty = the group's first depth role
    double targetOverall = 65; // veterans: his overall in the primary role after aging (calibrated to it)
    int age = 22;
    Status status = Status::FreeAgent;
    std::string teamId;
    bool forceInternational = false;
    int season = 2027;
    // #2 prospects: the class rolls his talent and level (prospectLevel + class + position-in-class levels)
    bool rolled = false;       // true = use level / talent as rolled (a prospect); false = calibrate to targetOverall
    double level = 57, talent = 0;
    double internationalChance = -1; // -1 = the generator's base chance
    double share = 0.5;        // veterans: snap share while aged forward
};

struct GuardrailCheck {
    std::string check;
    double value = 0, min = 0, max = 0;
    bool pass = true;
};

class PlayerGenerator {
public:
    PlayerGenerator(const PlayerDefs& defs, const GeneratorData& data) : D_(defs), G_(data) {}

    // One generator for every player (#2 principle 7): body, talent and room, every rating and its potential, the
    // dials, the person layer. A veteran (spec.rolled false) is rolled at his draft age, aged forward and calibrated.
    Player make(const PlayerSpec& spec, Rng& rng);
    // A full roster (53 by the roster shape) plus the practice squad.
    std::vector<Player> roster(const std::string& teamId, double teamQuality, int season, Rng& rng);
    // A draft class (#2 section 1's order): position volume from the slow trends (`trend`, updated; may be null),
    // class and position-in-class levels, then every prospect from the stacked rolls; the class is measured after
    // (`strength`) and checked only for broken data (`checks`).
    std::vector<Player> draft_class(int teams, int season, Rng& rng, std::vector<GuardrailCheck>* checks = nullptr, ClassStrength* strength = nullptr,
                                    std::map<std::string, double>* trend = nullptr);

    int next_id = 1;
    // Names already given, so new ones stay apart (Rob 2026-12-04): no two teammates' surnames sound alike, and a new
    // surname prefers the opening the league has used least. make() notes every player it makes; note() adds players
    // made elsewhere (the league's players before a franchise's next class).
    void note(const Player& p);
    void note(const std::vector<Player>& players);
    static constexpr int kNameChoices = 6; // valid surnames drawn per player; the least-used opening wins
    const PlayerDefs& defs() const { return D_; }
    const GeneratorData& data() const { return G_; }

private:
    void identity(Player& p, const PlayerSpec& spec, double level, Rng& rng);
    const PlayerDefs& D_;
    const GeneratorData& G_;
    std::map<std::string, std::vector<std::string>> teamNames_; // team -> its players' surnames
    std::map<std::string, int> openingUse_;                     // surname opening -> players with it
};

// Surnames that sound alike on air (Rob 2026-12-04: Crawford, Crawburn and Crawworth in one game blur together): the
// same opening syllable (Craw-ford / Craw-burn), the same last four letters (Gran-wood / Ash-wood), or the same first
// letter and last three (Greylow / Gladlow). Case is ignored.
std::string name_opening(const std::string& last); // "Crawford" -> "craw", "Caldbrook" -> "cal", "Stockdale" -> "stoc"
bool sound_alike(const std::string& a, const std::string& b);

// Broken-data guardrails (#2 section 10): no group empty, body limits, overall potential <= the cap, ratings 0-99,
// international share.
std::vector<GuardrailCheck> check_class(const PlayerDefs& d, const GeneratorData& g, const std::vector<Player>& cls, int teams);
// A college year (#2 section 6): each column grows by a rolled share of its room (following his growth timing);
// ~5 % lose 1-3 in a column. `backward` undoes one (a class generated at draft-day truth is back-dated).
void college_year(const PlayerDefs& d, const ProgSettings& s, Player& p, Rng& rng, bool backward = false);

// Allocates `n` items over weighted buckets with whole numbers (largest remainder), in key order.
std::map<std::string, int> allocate(const std::map<std::string, double>& weights, int n);
} // namespace fmgmt
