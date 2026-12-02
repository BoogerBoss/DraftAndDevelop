#pragma once

// Coaching duties (04 A4, 00 section 7; #28; sim-integration-notes 3.7). Every coach holds duties; each duty adds its
// load (its load / holders, rounded up) against his capacity (about 10, +/-2 from Organisation). Effectiveness =
// capacity / load (at most 1), and every duty he holds uses his ratings x (0.6 + 0.4 x effectiveness); a shared duty
// (up to 3 coaches) uses the average of their effective ratings. Calling plays and the head coach base take one coach.
// The game-day effects are gathered into one record per team, shaped like the sim's CoachingContext (game.h), which
// the adapter (outside sim/) copies across with staff ratings x 5. Settings: data/staff/staff.json `duties`.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {


const std::vector<DutyDef>& duty_defs(const World& w);
const DutyDef* duty_def(const World& w, const std::string& id);
bool is_coach(const World& w, const Staff& s);

// The coaches who hold a duty on a team (set holders still on the staff, or the default role's coach when the duty
// was never set).
std::vector<const Staff*> duty_holders(const World& w, const std::string& team, const std::string& duty);
// Sets a duty's holders (validated: coaches of this team, one for unshareable duties, up to maxHolders). "" = done.
std::string set_duty(World& w, const std::string& team, const std::string& duty, const std::vector<std::string>& staffIds);
// The user's own pick (Answers 4: e.g. who calls the plays on each side, any coach on staff): set_duty, and the AI
// layout leaves that duty alone from then on. clear_user_duty hands it back to the staff's layout.
std::string user_set_duty(World& w, const std::string& team, const std::string& duty, const std::vector<std::string>& staffIds);
void clear_user_duty(World& w, const std::string& team, const std::string& duty);
// The duties a coach holds.
std::vector<std::string> duties_of(const World& w, const Staff& s);

double coach_capacity(const World& w, const Staff& s);
double coach_load(const World& w, const Staff& s);
double coach_effectiveness(const World& w, const Staff& s);
std::string load_word(const World& w, const Staff& s); // Light | Full | Stretched | Overloaded
// One staff rating as this coach uses it in his duties: rating x (stretch[0] + stretch[1] x effectiveness).
double effective_rating(const World& w, const Staff& s, const std::string& key);

// A duty's effective rating (1-20): its ratings averaged per holder, after stretch, averaged across holders.
// Uncovered: the cover duty's rating x its share, or -1 when nobody covers it. `covered` tells which.
double duty_rating(const World& w, const std::string& team, const std::string& duty, bool* covered = nullptr);

// Defaults where nothing is set (required duties to their default roles), then the AI layout: the head coach takes a
// side's play calling when he out-calls the coordinator by hcCallsMargin; optional duties go, in aiOrder, to the
// eligible coach with the most room; a practice-reports side held by a stretched coach moves to one with room.
void duties_init(World& w);
void duties_ai_layout(World& w, const std::string& team);

// The game-day coaching record (sim-integration-notes 3.7; the sim's CoachingContext + the callers' and head coach's
// own ratings). Ratings on management's 1-20 scale; effectiveness 0-1.
struct CoachingRecord {
    struct Caller {
        std::string staffId;
        double playCalling = 10, consistency = 10, concentration = 10, clutch = 10, resilience = 10;
    };
    bool hcCallsOffence = false, hcCallsDefence = false;
    double effectHc = 1, effectOc = 1, effectDc = 1; // capacity / load, at most 1
    double schemeOff = 17, schemeDef = 17;           // the play-callers' scheme knowledge (1-20)
    double planOff = 10, planDef = 10;               // game plan: (Offence | Defence + Game preparation) / 2, effective
    double situationalOff = -1, situationalDef = -1; // the situational duty holders' Offence / Defence; -1 nobody
    double influenceHc = 10, influenceOff = 10, influenceDef = 10;
    Caller offCaller, defCaller;                     // whoever calls each side (head coach or coordinator), unstretched
    double hcGameManagement = 10, hcPlayCalling = 10;
    // #95 coach tendencies (1-20): the head coach's aggression (to the sim now) and the rest for Part S (the sim
    // accepts them when its fields exist): his patience, the offence's caller's run or pass and tempo, the defence's
    // caller's run or pass, trick plays (the offence's caller and the head coach, averaged)
    double hcAggression = 10, hcPatience = 10, offRunPass = 10, offTempo = 10, defRunPass = 10, trickPlays = 10;
    double specialTeams = 10;                        // the special-teams duty's effective rating (queue 1; 10 nobody)
    Caller hc;
};
CoachingRecord coaching_record(const World& w, const std::string& team);
Json coaching_record_json(const CoachingRecord& r);
// The staff chart for the export: every duty with its holders and effective rating, every coach's load.
Json staff_chart_json(const World& w, const std::string& team);

} // namespace fmgmt
