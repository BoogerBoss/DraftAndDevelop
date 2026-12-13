#pragma once

// Practice reports (#28): reading your own players is a coach's duty ("Practice reports, offence / defence",
// load 2 each, shareable up to 3; any coach, never scouts; default the side's coordinator; uncovered: the
// coach running that side's practice at 75 %). One reader per side writes every report on it, from his
// Scouting ratings by area after workload stretch. Own-player bands narrow weekly by one formula; the shown
// practice grade carries the reader's error (growth uses the true grade); the Friday stop gets a weekly note
// per player who practised, and full evaluations come at the end of camp, the bye and season end.
//
// Every coaching duty's load counts (duties.h, 04 A4); staff mood (#13) isn't built (no mood step).

#include <array>
#include <string>
#include <vector>

#include "footballmgmt/duties.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// --- the duty
// The duty is reports_offence / reports_defence in the coaching duty table (duties.h: capacity, load, stretch).
// The coaches who can hold it (coach roles, not scouts).
bool can_hold_report_duty(const World& w, const Staff& s);
// Sets a side's holders ("offence" | "defence"; up to 3 coaches of that team; empty = uncovered). "" = done.
std::string set_report_duty(World& w, const std::string& team, const std::string& side, const std::vector<std::string>& staffIds);
// The whole duty layout (duties_init + duties_ai_layout).
void reports_init_duties(World& w);
void reports_ai_layout(World& w, const std::string& team);

// The reader for a player's side: effective Scouting skills (each holder's ratings x (0.6 + 0.4 x
// effectiveness), averaged across holders; uncovered: the practice runner x uncoveredShare); special teams:
// the special teams coordinator. `who` = the reader's staff id (the first holder), `covering` when uncovered.
struct ReportReader {
    ScoutSkills skills;
    std::string who;
    bool covering = false, evaluator = false;
    double judging() const { return (skills.athleticism + skills.technique + skills.mental) / 3.0; }
};
ReportReader report_reader(const World& w, const std::string& team, const std::string& group);

// --- bands (#28 section 2: one own-player band formula, owned here; #25 uses it)
// #25 section 2: opening half-width by accrued seasons (rookie 10, year 2 6, year 3 6, year 4+ 4); new to the team:
// the wider of that and the band your scouts had on him, + 2; after a full season with you, 1 narrower (once).
double band_open_width(const World& w, const std::string& team, const Player& p);
// The narrowest his band can get this league year (rookie 3, year 2 2, year 3 1, year 4+ exact).
double band_floor(const World& w, const Player& p);
// A rating's half-width as his team reads it (the overall band, or wider where a serious injury reopened it).
double rating_half_width(const World& w, const std::string& team, const Player& p, int rating);
// One week's narrowing of his band (and any injury-reopened ratings, from his return), never under the floor.
void band_narrow(World& w, const std::string& team, Player& p, double exposure);
// #25 section 2: a serious injury reopens the ratings it can lower to injuryReopen (fog.json seasonalBands).
void band_injury_reopen(World& w, const std::string& team, const Player& p, const std::vector<int>& ratings);
// This week's narrowing for him: base x accuracy (0.6 + 0.8 x A / 20) x film (0.9 + 0.2 x film / 20, x the
// film facility) x Evaluator x exposure.
double band_narrowing(const World& w, const std::string& team, const Player& p, double exposure);
// The centre error sd while open: 0.5 + 2.5 x (1 - A / 20); the shown grade's sd: 1 + 7 x (1 - A / 20).
double centre_error_sd(double judging);
double grade_error_sd(double judging);
int grade_meter(const World& w, double sd); // 1-4 blocks

// --- the week
// Counts a practice day toward this week's exposure (Full 1, Limited 0.5, x joint).
void report_practice_day(World& w, const std::string& playerId, bool full, bool limited, bool joint);
// The Friday stop (and each camp week): shown grades, weekly notes, band narrowing; `kind` "week" | "camp".
void reports_week(World& w, const std::string& team, int week, const std::string& kind);
// A full evaluation (camp | bye | season_end | request); refreshes the Profile content.
PracticeEvaluation full_evaluation(World& w, const std::string& team, const std::string& playerId, const std::string& kind);
void evaluations_for_team(World& w, const std::string& team, const std::string& kind);
// The new league year: bands reopen, notes and evaluations clear.
void reports_new_league_year(World& w);
// Season summary for the soak: band widths by reader strength, grade error by reader, overloaded holders.
Json reports_season_summary(const World& w);

} // namespace fmgmt
