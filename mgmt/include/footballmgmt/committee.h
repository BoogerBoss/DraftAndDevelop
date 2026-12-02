#pragma once

// Group 10 M4: #18 changes between seasons (docs/design/proposals/18-between-seasons.md, Rob's answers 2026-11-27).
// - The competition committee: proposals drafted from league triggers and published at the combine (the catalogue,
//   data/league/committee.json: only rules the engine or the schedule reads); the commissioner picks the top 3 and
//   takes a stance (#83); the owners vote at the annual meeting (3/4 to pass); passed changes take effect the season
//   after the vote. Overriding a result switches the save to Commissioner mode.
// - Schedule changes: one more game (only during TV talks, at most 20), a second bye at 18+ games, a 14-team playoff
//   field, international games at neutral sites abroad (volunteers, then rotation; travel rules hold).
// - Trends: scheme families' share and success (the champion counts double) tilt head coaches' scheme picks and the
//   coach market; an offensive family past 35 % pulls defences toward its counters; hot coaching profiles get hired
//   and paid more; a champion's coaches are asked for first.
// - AI value follows a passed change by position: analytics GMs at the announcement, old-school GMs a season later;
//   after its first season the league's measured scoring change rescales it.
// - The State of the League report once a year (after the awards); the almanac's eras in the export.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct Schedule;
struct Staff;

// The new league year, around the schedule: before it a second bye when the season has 18+ games; after it the
// season's international games and the placeholder engine's league scoring (rules in force, an era drift).
void committee_before_schedule(World& w, int season);
void committee_after_schedule(World& w, int season);
// The new league year's reads: scheme trends, coaching fashion, AI value by position.
void committee_new_league_year(World& w, int season);
// The combine: the committee publishes its proposals for the next annual meeting.
void committee_publish(World& w);
// The annual meeting: the owners vote on this league year's ballot.
void committee_annual_meeting(World& w);
// After the awards: the State of the League report.
void committee_report(World& w);

// The open ballot (published, not yet voted), and your vote on one item ("" or why not).
std::vector<const CommitteeProposal*> committee_ballot(const World& w);
std::string committee_cast(World& w, const std::string& proposalId, bool yes);
// Reverses a vote of this league year (forces a failed change in, or keeps a passed one out). The save switches
// to Commissioner mode for good. "" or why not.
std::string committee_override(World& w, const std::string& proposalId);
// Your club refuses its international game this season (once in 4 seasons, with a reason). "" or why not.
std::string international_refuse(World& w, const std::string& team, const std::string& reason);

// AI value of a position at a club after passed changes (1 = none). Key: the market's position key (QB, OT, IOL, P ...).
double committee_role_factor(const World& w, const std::string& team, const std::string& posKey);
// A scheme family's pick weight from the trends (hot schemes and counters; 1 = none).
double scheme_trend_mult(const World& w, const std::string& family);
// A coach candidate's trend term in a club's read (hot schemes, hot profiles, a champion's staff), and his ask's
// multiplier (hot profiles ask for more).
double coach_trend_term(const World& w, const Staff& s, const std::string& role);
double coach_fashion_pay(const World& w, const Staff& s, const std::string& role);
// A coach's profile for the carousel's fashion: offence | defence | other, young | experienced ("offence/young").
std::string coach_profile(const World& w, const Staff& s);

// League scoring: points a team-game over the last `seasons` completed seasons (0 when none), and regular-season ties.
double league_points_per_game(const World& w, int seasons);
double league_ties_per_season(const World& w, int seasons);

// The export: the ballot and past votes, changes and their measured effects, Commissioner mode, the trends, the
// State of the League reports, the almanac's eras (games, playoff field, overtime and the other voted rules by season).
Json committee_view(const World& w);

} // namespace fmgmt
