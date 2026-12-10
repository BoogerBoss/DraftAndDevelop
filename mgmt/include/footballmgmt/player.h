#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// The player model (design Topic 2). All definitions come from data/players/. The sim reads TRUE
// ratings only; what a team believes lives in the fog layer (fog.h), never here.

enum class Area { Physical = 0, Technical = 1, Mental = 2 };
const char* to_string(Area a);

// Growth columns (progression.md section 1): size / strength / power and speed / movement have hard potentials;
// technical and mental soft; outside = leadership and hustle (section 9).
enum Column { ColSize = 0, ColSpeed = 1, ColTechnical = 2, ColMental = 3, ColOutside = 4 };
constexpr int kColumns = 4; // the four growth columns (outside is not one)
const char* column_name(int c);
inline bool hard_column(int c) { return c == ColSize || c == ColSpeed; }

struct RatingDef {
    std::string key, label, group, groupLabel;
    Area area = Area::Technical;
    int column = ColTechnical;
};
struct DerivedDef {
    std::string key, label, group;
    std::vector<int> from; // rating indexes
};
struct NamedDef {
    std::string key, label;
};
struct TendencyDef {
    std::string key, label, low, high;
    bool coachOnly = false; // #95: a coach's tendency; a player carries it asleep (hidden, read by nothing)
};
struct TraitDef {
    std::string key, label, drives;
};

struct ArchetypeDef {
    std::string name;
    std::vector<std::pair<int, double>> ratingWeights;   // rating index -> weight
    std::vector<std::pair<int, double>> tendencyWeights; // tendency index -> weight
};

struct GroupDef {
    std::string id, label;
    std::vector<std::string> roles, extraRoles;
    int defaultPeak = 27, defaultRegression = 31;
    double draftValueShift = 0; // positional value on draft boards
    std::map<std::string, double> roleDraftShift; // per role, on top of the group shift (MG22B)
    double role_shift(const std::string& role) const { auto it = roleDraftShift.find(role); return it == roleDraftShift.end() ? 0.0 : it->second; }
    std::array<std::array<int, 2>, 3> areaAges{}; // [area][peak, end] as in the data
    std::array<std::array<int, 2>, kColumns> colAges{}; // [column][peak start, peak end]: the position's base ages
    std::array<int, 2> cliff{33, 34};             // range of the age steep decline starts (MG22A)
    double declineMultiplier = 1.0;               // after peak end (RBs steep, specialists gentle)
    struct RoleAges { std::array<std::array<int, 2>, kColumns> colAges{}; std::array<int, 2> cliff{33, 34}; };
    std::map<std::string, RoleAges> roleAges;     // per-role overrides (K, P, LS)
    double heightMean = 73, heightSd = 1.5, weightMean = 220, weightSd = 12, armMean = 32.5, armSd = 1, handMean = 9.6, handSd = 0.4;
    std::map<int, double> physical; // rating index -> starter mean
    std::vector<ArchetypeDef> archetypes;
};

struct RoleDef {
    std::string id, group;
    std::vector<std::pair<int, double>> weights; // rating index -> weight
    double weightSum = 0;
};

struct PersonalityArchetypeDef {
    std::string name;
    double weight = 1;
    std::map<int, double> profile; // trait index -> target
};

struct PreferenceDef {
    std::string key, label, low, high;
    std::map<int, std::string> dirLabels; // direction -> label, for two-way preferences
    std::vector<int> directions;
    int trait = -1; // driving trait index, -1 = none
    bool onlyInternational = false;
};

struct PreferenceGeneration {
    int bigMin = 2, bigMax = 4;
    double bigMean = 16, bigSd = 2.2, lowMean = 5, lowSd = 2.5, traitPull = 0.25;
};

struct PreferenceDrift {
    std::string key;
    double perYear = 0;
    int fromAge = 28;
};

struct RatingLink {
    int rating = -1;
    int source = -1;          // rating index, or -1 with sourceBody set
    std::string sourceBody;   // "arm" = arm length
    double pivot = 60, factor = 0;
    std::set<std::string> groups;
};

// #184 (person-bible Part 12, data/players/person-rolls.json): a body measure's curve and a physical rating's roll.
struct BodyCurve {
    double mean = 0, sd = 1, lo = 0, hi = 0;
};
struct BodyDef {
    BodyCurve height, weight, arm, hand;
};
struct RollDef {
    double typical = 60, elite = 70, ceiling = 76, spread = 5, lo = 0, hi = 99;
};
struct PhysRoll {
    double per10lb = 0, perInch = 0;
    std::map<std::string, RollDef> by; // body group -> roll
};

// Everything in data/players/ that defines what a player is.
struct PlayerDefs {
    std::vector<RatingDef> ratings;
    std::vector<DerivedDef> derived;
    std::vector<NamedDef> hidden;
    std::vector<TendencyDef> tendencies;
    std::vector<TraitDef> traits;
    std::vector<bool> proficiencyScaled; // per rating index
    std::map<std::string, GroupDef> groups;
    std::vector<std::string> groupOrder; // QB, RB, ... as in the data
    std::map<std::string, RoleDef> roles;
    int sameGroupFloor = 30;
    std::map<std::pair<std::string, std::string>, int> floors; // both orders stored
    std::vector<PersonalityArchetypeDef> personalityArchetypes;
    double personalityRollSd = 2.6, freeTraitMean = 10.5, freeTraitSd = 3.4, personalityLabelThreshold = 0.8;
    std::vector<PreferenceDef> preferences;      // players (Topic 5 S1)
    std::vector<PreferenceDef> coachPreferences; // coaches and other staff
    PreferenceGeneration prefGen;
    std::vector<PreferenceDrift> prefDrift;
    // #184 person rolls: body groups (the position groups, OL split into tackles and guard/centers; "Staff"), the
    // physical rolls by rating index, the non-physical body links, throwing hand, drills (raw).
    std::map<std::string, BodyDef> bodies;
    std::map<std::string, std::string> roleBody; // role -> body group (OL roles)
    std::map<int, PhysRoll> physRolls;
    std::map<int, double> perHandInch, perArmInch;
    double leftHanded = 0.1;
    Json drills;
    // His body group: the role he was made at's (OL), otherwise his group.
    std::string body_group(const std::string& group, const std::string& role) const;
    const BodyDef& body(const std::string& bodyGroup) const;
    const RollDef* roll(int rating, const std::string& bodyGroup) const; // null: no roll table for it

    int rating(const std::string& key) const; // index, throws if unknown
    int hidden_index(const std::string& key) const;
    int tendency(const std::string& key) const;
    int trait(const std::string& key) const;
    const GroupDef& group(const std::string& id) const;
    const RoleDef& role(const std::string& id) const;
    // Roles a player of this group is graded at (own roles + extra roles).
    std::vector<std::string> graded_roles(const std::string& group) const;
    // Proficiency floor between two roles (100 for the same role).
    int floor(const std::string& a, const std::string& b) const;

private:
    friend PlayerDefs load_player_defs(const DataDir& dir);
    std::map<std::string, int> ratingIdx_, hiddenIdx_, tendencyIdx_, traitIdx_;
};

PlayerDefs load_player_defs(const DataDir& dir);

struct Body {
    int heightIn = 72, weightLb = 220;
    double armIn = 32, handIn = 9.5;
    int settledLb = 0; // #2 section 3: where his weight will settle (0 = same as now); moves with the size column
    std::string group;  // #184 2: his body group (made at; "" = his position group's)
    bool leftHanded = false; // #184 94: throws left (set at creation, never changes)
};

struct AreaAges {
    int peak = 26, end = 30;
};

// #2 section 5: his own development curve, the position's base ages bent by four dials (hidden).
struct Dials {
    double timing = 1.0;     // growth timing 0 (front-loaded) .. 2 (back-loaded)
    double peakStart = 0;    // years added to the position's peak start
    double peakLength = 0;   // years added to the position's peak length
    double decline = 1.0;    // x the position's decline rate after the peak
};

// #2 section 6: background facts (they nudge rolls; they are not types).
struct Background {
    int draftAge = 0;            // age at his draft (0 = not generated as a prospect)
    std::string school;          // Powerhouse | Solid | Mid | Small | International
    std::string collegeScheme;   // #74 stand-in (#68): pro | air_raid | spread | gap | zone
    bool convert = false, twoSport = false, newToGame = false, junior = false, collegeInjury = false;
    std::string convertFrom;     // a possible convert: the group his body was rolled for
};

// #3: knowledge of one scheme family, 1-20.
struct SchemeProf {
    double value = 1, peak = 1;
    int years = 0, lastSeason = 0;
};

struct Preference {
    std::string key;
    int direction = 1;
    int importance = 10; // 1-20, shown (rounded from raw)
    double raw = 10;     // drifts slowly with age
};

// Reserve = on one of the team's reserve lists (IR, PUP, ...); Waivers = waived and claimable (world.h).
enum class Status { Roster, PracticeSquad, DraftProspect, FreeAgent, Retired, Reserve, Waivers };
const char* to_string(Status s);

struct Player {
    // identity
    std::string id, first, last;
    int age = 22;
    std::string hometown, country, college;
    bool international = false;
    std::string teamId; // empty = none
    Status status = Status::FreeAgent;
    std::string group, position; // group and primary role
    Body body;
    // ratings (true values; stored with decimals so weekly development can be fractional)
    std::vector<double> ratings;  // per PlayerDefs::ratings
    std::vector<double> pot;      // per rating: its hidden potential (progression.md section 2)
    std::vector<double> mark;     // per rating: the pre-injury mark while points are owed (#33 section 3; -1 = none)
    std::vector<int> hidden;      // per PlayerDefs::hidden, 1-20 hidden traits (#27)
    std::vector<int> tendencies;  // per PlayerDefs::tendencies, 0-99
    std::map<std::string, int> proficiency; // role -> 1-100
    std::map<std::string, double> profCarry; // role -> fractional weekly proficiency change not yet a whole point
    std::map<std::string, SchemeProf> schemes; // #3: scheme family -> knowledge 1-20
    std::vector<int> personality; // per PlayerDefs::traits, 1-20
    std::vector<Preference> preferences;
    // development rolls (#2, hidden): talent and room, the dials, his per-column ages, natural growth's share
    double talent = 0, room = 11, natShare = 0.8;
    Dials dials;
    std::array<AreaAges, kColumns> colAges{}; // [column] peak start and peak end
    int cliffAge = 0;           // steep decline from this age (hidden; 0 = none set)
    Background bg;
    double readability = 0.5;   // #2 section 9: projection difficulty 0 (easy) .. 1 (hardest)
    std::string readReason;     // a hard read's visible reason ("" = none)
    std::string personalityRecipe; // the archetype used to generate him (the shown label is derived)
    // career
    int yearsPro = 0, yearsWithTeam = 0, draftYear = 0;
    int classYear = 0;        // draft prospects: the draft they enter (0 = the state's current class)
    int prevOverall = -1;     // last season's headline overall (-1 = none), for the trend
    int snapsLastSeason = 0;
    bool smallSchool = false;
    // derived (call refresh())
    std::map<std::string, int> roleOverall;
    std::string bestRole, archetype, personalityArchetype;
    int overall = 0;
    int overallPotential = 0;   // derived from the rating potentials of his best role, weighted like his overall

    std::string name() const { return first + " " + last; }
    int rating_i(int idx) const;  // rounded, clamped 0-99
    int potential(const PlayerDefs&) const { return overallPotential; }
    int trait_h(const PlayerDefs& d, const char* key) const { return hidden[static_cast<std::size_t>(d.hidden_index(key))]; }
};

// Role overall: weighted average of the role's ratings, technical ones scaled by proficiency (P4).
double role_overall(const PlayerDefs& d, const Player& p, const std::string& role);
// The same weighting over the rating potentials (progression.md section 2: overall potential is derived).
double role_potential(const PlayerDefs& d, const Player& p, const std::string& role);
// Composite ratings (juke, pass block, run block).
int derived_rating(const PlayerDefs& d, const Player& p, const DerivedDef& def);
// Mean rating of an area over the ratings a role uses (development / reports).
double area_score(const PlayerDefs& d, const Player& p, Area a);
// Closest archetype of his group; closest personality archetype (or "Steady").
std::string derive_archetype(const PlayerDefs& d, const Player& p);
std::string derive_archetype_from(const PlayerDefs& d, const std::string& group, const std::vector<double>& ratings, const std::vector<int>& tendencies);
std::string derive_personality(const PlayerDefs& d, const std::vector<int>& traits);
// Recomputes role grades, best role, overall, archetype and personality label.
void refresh(const PlayerDefs& d, Player& p);

// Rolls a full preference list (every preference in `defs`): most low, a few big ones. `personality`
// may be empty (no trait pull). Players born abroad care about "onlyInternational" ones.
std::vector<Preference> roll_preferences(const std::vector<PreferenceDef>& defs, const PreferenceGeneration& g,
                                         const std::vector<int>& personality, bool international, Rng& rng);
// One year of preference drift with age (veterans: winning up; young players care most about money and role).
void drift_preferences(const PlayerDefs& d, std::vector<Preference>& prefs, int age);
// Label of a preference with its direction, e.g. "Climate: warm".
std::string preference_label(const std::vector<PreferenceDef>& defs, const Preference& p);

// Draft value of a prospect from (believed) overall and potential: 0.6 x overall + 0.4 x potential,
// plus the position group's draft-value shift.
double draft_value(const PlayerDefs& d, const std::string& group, double overall, double potential); // group shift only
// MG22B: the role a prospect is valued at = his best role after role shifts (max over the group's roles of
// 0.6 x (role grade - best grade) + role shift); `shift` = group + role shift of that role, `adj` = what is
// added to the group-only value. Role grades come from p.ratings (so a scout's picture picks its own role).
struct DraftRole { std::string role; double roleShift = 0, shift = 0, adj = 0; };
DraftRole draft_role(const PlayerDefs& d, const Player& p);
double draft_value(const PlayerDefs& d, const Player& p, double overall, double potential); // role-aware

// Hash of the TRUE model of a set of players (used to prove the fog never changes it).
std::uint64_t truth_hash(const std::vector<Player>& players);

} // namespace fmgmt
