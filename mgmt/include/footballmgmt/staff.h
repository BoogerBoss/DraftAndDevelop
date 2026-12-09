#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/fog.h"
#include "footballmgmt/generator.h"
#include "footballmgmt/person.h"

namespace fmgmt {

// Staff (design Topic 2, P9, P9b, 2c): 24 shared ratings 1-20, a role -> ratings map, personality,
// potential and ages like players. Settings: data/staff/staff.json.

struct StaffRatingDef {
    std::string key, label, group, groupLabel;
};

struct StaffRole {
    std::string id;
    std::vector<std::vector<int>> primary, secondary; // each entry = alternatives ("a|b" -> best of)
    std::vector<std::string> primaryKeys, secondaryKeys; // as written in the data (for the export)
    std::map<int, double> weights;                       // optional per-rating weights inside a list
};

// One coaching duty (04 A4; data staff.json `duties.list`; duties.h).
struct DutyDef {
    std::string id, label, side, group, only, defaultRole;
    double load = 2;
    bool shareable = true;
    std::vector<std::string> ratings; // "offence|defence" = the duty's side (offence or defence knowledge)
    std::string coverDuty;            // uncovered: this duty's holders cover it ...
    double coverShare = 0;            // ... at this share (0 = nobody covers it)
};

struct StaffDefs {
    std::vector<StaffRatingDef> ratings;
    std::map<std::string, StaffRole> roles;
    std::vector<std::string> roleOrder;
    std::vector<std::string> teamStaff;
    double primaryMean = 12.5, secondaryMean = 10.5, otherMean = 7, sd = 3, teamQualitySd = 1.2;
    std::map<std::string, std::array<double, 3>> ages;
    double peakMean = 50, peakSd = 4, endMean = 62, endSd = 4, potentialRoom = 0.35;
    int expertiseMin = 1, expertiseMax = 2, biasMin = 1, biasMax = 2;
    std::vector<std::pair<double, std::string>> scoutGrades;
    struct Assignment { int weeks = 30, perMin = 1, perMax = 4; std::string pool; };
    std::map<std::string, Assignment> assignments;
    std::vector<std::string> offenceGroups, defenceGroups, stGroups;
    Json personalityDrift; // #27 section 4: coaches' yearly drift (with age, toward the coach above)
    Json duties;           // 04 A4 coaching duties (duties.h)
    std::vector<DutyDef> dutyList; // parsed from duties.list

    int rating(const std::string& key) const;
    const StaffRole& role(const std::string& id) const;

private:
    friend StaffDefs load_staff_defs(const DataDir& dir);
    std::map<std::string, int> idx_;
};
StaffDefs load_staff_defs(const DataDir& dir);

struct Staff {
    std::string id, first, last, teamId, role;
    int age = 45;
    std::vector<int> ratings;      // 24, 1-20
    std::vector<int> personality;  // 9 player traits, 1-20 (design: coaches have the same traits)
    std::vector<Preference> preferences;
    int potential = 10;            // ceiling of his fit for his role, 1-20
    AreaAges ages;                 // peak and peak end of his career
    std::vector<std::string> expertise; // scouts: position groups
    std::vector<std::string> biases;    // scouts / director: hidden
    std::vector<std::string> traits;    // MG26: coach special traits (data/staff/traits.json)
    std::vector<int> tendencies;        // #95: every tendency on the one list (PlayerDefs::tendencies), 1-20; empty until seeded
    std::string side;              // offence | defence for head coaches (their side of the ball)
    Body body;                     // #184 3, 10, 16, 19, 94: the staff curve (body.group "Staff"); a former player keeps his
    std::map<std::string, double> roleFit; // every role -> 1-20 (1 decimal)
    std::string scoutGrade;        // Poor ... Elite, from the 5 scouting ratings
    // #27: coaches' mind traits (hidden, 1-20; the player list's names): learning, adaptability, consistency,
    // concentration, clutch. Generated for every staff member; read for coaches (play-calling, game management,
    // scheme learning).
    std::map<std::string, int> mind;
    std::map<std::string, SchemeProf> schemes; // #3: scheme family -> knowledge 1-20 (players and coaches share it)
    int mind_of(const char* k) const { auto it = mind.find(k); return it == mind.end() ? 10 : it->second; }
    std::vector<double> personalityCarry; // #27: fractional personality drift not yet a whole point
    // ---- #13 staff loop (group 8 M2; data/staff/career.json)
    std::map<std::string, double> groups; // the 9 group sliders (QB RB WR TE OL DL Edge LB DB), 1-20 (00 section 7); empty until seeded
    std::vector<double> exact;            // his ratings' decimal truth (growth); `ratings` are these rounded; empty until seeded
    double reputation = -1;               // 1-20, #16's ladder in words; -1 until seeded
    long long salary = 0;                 // dollars a year (off the cap: the Football staff budget)
    int contractEnd = 0;                  // the last season of his deal (0 = none: out of contract)
    std::vector<CareerJob> career;        // #68: past and present jobs (the playing years of a former player too)
    std::vector<MoodReason> morale;       // S1: staff morale, dated reasons
    struct Clinic { int season = 0; std::string kind, target; };
    std::vector<Clinic> clinics;          // section 3
    int teamSince = 0;                    // the season he joined this club (continuous; staff-hire picks)
    int unhiredSeasons = 0;               // seasons in the pool without a job (pool exits)
    int seasonsPlayed = 0;                // a former player: his playing seasons (0 = never played in the league)
    std::vector<std::string> playedGroups; // a former player: the groups he played
    // the carousel: his seat opens when a replacement joins (he stays in it until then, so no seat is ever empty)
    bool leaving = false, retiring = false, fired = false;
    std::string pendingTeam, pendingRole; // agreed to join this club once his own club's season is over
    long long pendingSalary = 0;
    int pendingYears = 0;
    int lastRequestDay = -1;              // S7: his odds of asking again recover after a request
    // S5: promises to a coach (#7's model): play_calling | first_in_line | hiring_control | facility
    struct CoachPromise { std::string kind, param, state; int made = 0, dueSeason = 0, level = 0; bool broken = false; };
    std::vector<CoachPromise> promises;
    // #16 (M3): R8 his front-office mentor ("you" or a staff id; "" none); the seat's interim (acting head of football
    // while his club searches); R9 interviews elsewhere this cycle, passed over (in a row), a hot candidate's season
    std::string mentor;
    bool interimSeat = false;
    int passedOverRuns = 0, passedOverSeason = -1, hotSeason = -1;
    std::string name() const { return first + " " + last; }
};

double role_fit(const StaffDefs& sd, const Staff& s, const std::string& role);
void refresh_staff(const StaffDefs& sd, Staff& s);
// What this person is good at judging (for reports): scouts' own ratings; coaches' practice reports.
ScoutSkills scout_skills(const StaffDefs& sd, const Staff& s);

// A team's staff for the stage 4-5 roles (teamStaff in the data).
std::vector<Staff> generate_team_staff(const StaffDefs& sd, const PlayerDefs& pd, const GeneratorData& gd, const FogSettings& fs,
                                       const std::string& teamId, int& nextId, Rng& rng);
Staff generate_staff(const StaffDefs& sd, const PlayerDefs& pd, const GeneratorData& gd, const FogSettings& fs, const std::string& role,
                     double quality, const std::string& teamId, int& nextId, Rng& rng);

} // namespace fmgmt
