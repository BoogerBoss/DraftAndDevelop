#pragma once

// Schemes, playbooks and the weekly game plan (Topic 4 A #1-#4, P7; MG24).
//
// Sim hooks (docs/handoffs/sim-integration-notes.md): the sim reads a team's GamePlan for substitutions
// (rotation per group) and asks recommend_play() for play calls / suggestions; until then the
// placeholder result reads game_plan_edge().

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Gives every team an offence (from its offensive coordinator), a defence and a coverage style (from its
// defensive coordinator) and builds its packages. Deterministic per seed and coordinator.
void assign_schemes(World& w);
// Sets one team's schemes (validated) and rebuilds its packages and role snap shares.
std::string set_team_schemes(World& w, const std::string& team, const std::string& offence, const std::string& defence, const std::string& coverage);
// The team's depth packages (its schemes applied), or the league defaults.
const std::vector<DepthPackage>& team_packages(const World& w, const std::string& team);
// His best grade at a role the team's schemes use (or his overall less the unused-group penalty).
double scheme_fit(const World& w, const std::string& team, const Player& p);

// The coordinators' suggested plan against `opponent` this week.
GamePlan suggest_game_plan(const World& w, const std::string& team, const std::string& opponent, int week);
// How predictable a team's recent plans are (0 = unreadable, 1 = an open book) over the read window.
double predictability(const World& w, const std::string& team);
// How well `reader` reads `team` this week: predictability x the reader's defensive coordinator's prep.
double tendency_read(const World& w, const std::string& reader, const std::string& team);
// Strength adjustment in the placeholder result from both plans (matchup edge, being read).
double game_plan_edge(const GamePlan& mine, const GamePlan& theirs, const World& w);
// Plans for this week's games, recorded on each team (called on game day before the results).
void make_game_plans(World& w, int week);

// In-game recommendation hook: a play from the team's playbook for a situation, weighted by the plan
// (pass rate, play action, blitz rate). `side`: offence | defence.
struct PlaySituation {
    int down = 1, distance = 10, yardLine = 25, quarter = 1, scoreDiff = 0, secondsLeft = 900;
};
std::string situation_tag(const PlaySituation& s);
const Play* recommend_play(const World& w, const std::string& team, const std::string& side, const PlaySituation& s, Rng& rng);

// #3 scheme knowledge. A team's scheme on a side (offence: its offence; defence: its defensive family).
std::string team_scheme(const World& w, const std::string& team, bool offence);
// Effective proficiency in a scheme: the higher of his own number and similarity x his number in a related scheme.
double effective_scheme(const World& w, const std::map<std::string, SchemeProf>& known, const std::string& scheme);
// Unfamiliar 1-4 · Learning 5-8 · Competent 9-12 · Proficient 13-16 · Expert 17-20.
std::string scheme_word(const World& w, double P);
// The practice grade's scheme understanding term (#3 section 5): Expert +5 ... Unfamiliar -15.
double scheme_grade_term(const World& w, const std::string& team, const Player& p);
// #184 68: scheme discipline points while he learns his team's scheme on his side: -6 at proficiency 1 to 0 at 15+
// (data: learningDiscipline; a placeholder until the Bible entry).
double scheme_learning_discipline(const World& w, const std::string& team, const Player& p);
// The mental-rating offset a proficiency gives on the field (#3 section 3; for the sim adapter and the placeholder).
double scheme_mental_offset(double P);
// Team proficiency per side (display and AI): 0.8 x snap-weighted players + 0.2 x the side's coaches.
double team_scheme_proficiency(const World& w, const std::string& team, bool offence);
// The play-caller's factor on play-calling and the game plan: 0.7 + 0.3 x P / 17 (17 x1.0 ... 20 x1.05).
double caller_factor(const World& w, const std::string& team, bool offence);
// Starting knowledge: prospects a college scheme (4-9) and 1-3 elsewhere; veterans and coaches a short career history.
void init_scheme_knowledge(World& w);
// Growth over `seasons` on the rule's calendar (players: the season, OTAs, camp; coaches: 0.5 a week), x `mult`
// (learning x teaching), to `cap`: the targets of #3 section 4 and the start-of-league histories.
double scheme_growth_seasons(const World& w, bool coach, double P, double seasons, double mult, double cap);
// One week of scheme knowledge for every player and coach (the weekly development step runs it).
void scheme_knowledge_week(World& w);

} // namespace fmgmt
