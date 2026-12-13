#pragma once

// Scouting jobs (#36 section 3b; FS5-FS8): you make a job (a player, a list, a team's roster, a search built from
// filters, a region, a part of the draft, hidden gems), the page presents the scouts who fit and you pick one or press
// Auto-assign; each scout has a queue and covers about 2 + Organisation / 4 players a week; each week's results roll
// into one report. Gains follow the job's focus (Full workup 60 / 25 / 15, Tape, Background, Records) and the
// player's access (small school, international, short career, injured), and every gain can unlock notes on its track
// (#36 section 2). The draft-process sources (all-star week, the combine's medicals and 45 interviews, pro days, 30
// visits), games against a player, free-agent talks and joint practices add their lumps. AI teams make the same jobs
// with the same limits. Settings: fog.json `tracks`.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The staff who scout (college scouts and the director for prospects, pro scouts for pros): only the scouts the
// team's scouting cap funds (#49 B1: 6 college + 2 pro for every team, placeholder; fog.json tracks.scoutBudget).
std::vector<const Staff*> team_scouts(const World& w, const std::string& team, bool prospects);
// How many college scouts (or pro scouts) are funded: the same cap for every team today (the team isn't read; a short
// Staff area stops new scout hires instead, staff_life).
int scouts_funded(const World& w, const std::string& team, bool college);
bool scout_funded(const World& w, const Staff& s);

// Answers 3: the director's standing plan (the team's own, or the default), and editing it (returns "" or why not).
ScoutPlan scout_plan_default(const World& w);
const ScoutPlan& scout_plan(World& w, const std::string& team);
std::string set_scout_plan(World& w, const std::string& team, const ScoutPlan& plan);
int scout_capacity(const World& w, const Staff& s);   // players a week: playersBase + perOrganisation x Organisation
double scout_gain(const World& w, const Staff& s);    // % a covered player gains in a week (before focus and access)
double access_factor(const World& w, const Player& p); // #36 section 3: scout weeks only, never under the floor

// Who fits a job: scouts of the right kind, expertise in the job's groups, Projection for prospects, their queue.
struct ScoutOption {
    std::string staffId, name, role;
    double fit = 0;        // higher is better
    int queued = 0, capacity = 0;
    int etaWeeks = 0;      // weeks until this job would be done
};
std::vector<ScoutOption> scout_options(const World& w, const std::string& team, const ScoutJob& job);

// Makes a job (validated), assigns it (job.scoutId, or Auto-assign when empty) and queues its work. Returns its id,
// or 0 with `error` set.
int create_scout_job(World& w, const std::string& team, ScoutJob job, std::string* error = nullptr);
// Hands one player of a job to a specific scout.
std::string reassign_player(World& w, const std::string& team, int jobId, const std::string& playerId, const std::string& scoutId);

// One week of scouting for every team (the development day): queues worked, gains, unlock rolls, the weekly report,
// overload; AI teams keep their scouts busy first.
void scouting_week(World& w);
// The director's standing plan for one team this week: the AI's jobs, and a user's Auto-assign standing orders.
void ai_scouting(World& w, const std::string& team);
// Rolls the notes a team can now find on a player (#36 section 2): a weekly chance per note past its %, one wrong-note
// roll per note, everything findable found at 100 %.
void roll_notes(World& w, const std::string& team, const Player& p, const ScoutSkills& skills);

// Draft-process and season sources (#36 section 3)
void scouting_combine(World& w);                     // medicals for every invitee; each team's 45 interviews
void scouting_pro_days(World& w);                    // +5 football on the top of each team's board
void scouting_visits(World& w);                      // each team's 30 visits
// one club's (the staff pop-up's one-time fix: a held club's are asked, not spent)
void scouting_combine_team(World& w, const std::string& team);
void scouting_visits_team(World& w, const std::string& team);
void scouting_all_star(World& w);                    // the week's boost for the attendees
void scouting_after_game(World& w, const std::string& home, const std::string& away); // games against him
void scouting_fa_talk(World& w, const std::string& team, const std::string& playerId); // free-agent talks
// A new class: interview / visit counts reset; finished jobs on drafted players close.
void scouting_new_class(World& w);

// Staff-recommended searches (#36 section 3b item 6): weak groups, ending contracts, injury holes.
struct SearchSuggestion {
    std::string reason;
    Json filters;
};
std::vector<SearchSuggestion> recommended_searches(const World& w, const std::string& team);

// The next unlock on a track for a %, e.g. {50, "Personality archetype; ..."}; {-1, ""} at the top.
std::pair<int, std::string> next_unlock(const World& w, int track, double pct);

// The export: a team's jobs, queues, this week's report, recommended searches, team knowledge and track %s.
Json scouting_json(const World& w, const std::string& team);

} // namespace fmgmt
