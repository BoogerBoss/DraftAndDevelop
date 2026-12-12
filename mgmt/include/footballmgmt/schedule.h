#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/league.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// Regular-season schedule (design Topic 1 #3, #4, #13a; Q3; #132 the schedule review).
// - Pro rotation formula when the alignment fits it (data/league/schedule.json "formula"; 16-20 games): division
//   opponents twice, one own-conference division (3-year cycle), one other-conference division (4-year
//   cycle), the same-place finishers of the two remaining own-conference divisions, and from 17 games a same-place
//   game against the other conference's division it plays in full two years on (home and away 9 / 8, alternating
//   by conference each year); games 18-20 add more same-place games and keep the cycles.
// - Otherwise a balanced generator: division opponents twice, the rest spread as evenly as possible.
// Then a seeded constraint solver places games in weeks: one game per team per week, the right number
// of byes inside the bye window, at most N byes a week, division games in the first two and last two weeks,
// and European road blocks (#132 Q7: trips of 2 to Europe, swings of 2-3 to North America). Last, every game gets
// a slot (#132 Q2: Thursday, Sunday early / late / night, Monday, late Saturdays, holiday games).

struct Game {
    std::string id;     // G001...
    int week = 0;       // 1-based
    std::string home, away;
    bool neutral = false;
    int travelKm = 0;   // the away team's one-way trip from home (the leg flown may be shorter: trip_leg)
    std::string travelTier;
    bool transatlantic = false;
    std::string kind;   // division | conference_rotation | interconference_rotation | same_place | interconference_same_place | extra | balanced
    std::string site, siteName, siteRegion; // #18: an international game's neutral city (the home team hosts it)
    double siteLat = 0, siteLon = 0;        // #132: the neutral city's place (travel legs)
    int siteUtc = 0;
    // #132 Q2: thursday | holiday | saturday | sunday_early | sunday_late | sunday_night | monday
    std::string slot = "sunday_early";
    bool flexed = false;                    // #132 Q4: moved into Sunday night late in the season
};

struct Schedule {
    int season = 0;
    int weeks = 0;
    std::string method; // "rotation" or "balanced"
    std::vector<Game> games;                            // sorted by week, then home team's league order
    std::map<std::string, std::vector<int>> byes;       // team -> bye weeks (sorted)
    int solverAttempts = 0;
    long long solverIterations = 0;
    long long ruleShortfall = 0; // #132: the solver's cost on the road-block / division-week rules it could not meet (0 = all met)

    std::vector<const Game*> games_of(const std::string& team) const; // sorted by week
};

// lastFinish: team -> 1-based finish in its division last season (used by the same-place games and the primetime
// draw). Empty means "no last season": a seeded random order is used.
Schedule make_schedule(const League& league, int season, const std::map<std::string, int>& lastFinish, Rng& rng);

// Independent check of every schedule rule. Returns the problems found (empty = all good). Road-block problems say
// "road block"; slot problems say "Thursday" or "primetime".
std::vector<std::string> check_schedule(const League& league, const Schedule& s);

// True when the alignment and season length fit the rotation formula in the data.
bool rotation_formula_applies(const League& league);

// ---------------------------------------------------------------- #132 travel: trips and legs
// A game's venue is on the far side of the Atlantic for a team (an away game or a neutral site across).
bool far_side(const League& L, const Game& g, const std::string& team);
// The team travels to the game: away, or a neutral site (both teams travel).
bool on_road(const Game& g, const std::string& team);
struct Trip {
    int firstWeek = 0, lastWeek = 0;
    int games = 0, clubGames = 0; // clubGames: at a club's own stadium (not a neutral site)
};
// The team's trips across the Atlantic: runs of far-side games in consecutive weeks (a bye ends a trip).
std::vector<Trip> team_trips(const League& L, const Schedule& s, const std::string& team);
// The road-block rule for one team (empty = met): trips of `northAmericaTrip` club games to Europe, swings of
// `europeSwingMin`-`europeSwingMax` to North America, none longer than `maxTripGames`.
std::vector<std::string> check_road_blocks(const League& L, const Schedule& s, const std::string& team);
// "Where he flew from": the leg a team flies to a game. On a trip abroad, a game after another on the same side flies
// from the last city (fromAbroad, a short hop); otherwise from home.
struct TripLeg {
    bool travels = false;    // the team flies to this game
    bool fromAbroad = false; // a hop inside a trip (no transatlantic flight)
    bool crosses = false;    // this flight crosses the Atlantic (the flight out)
    double km = 0;
    int fromUtc = 0, toUtc = 0;
    double toLat = 0, toLon = 0;
};
TripLeg trip_leg(const League& L, const Schedule& s, const Game& g, const std::string& team);

// ---------------------------------------------------------------- #132 slots and rest
bool is_primetime(const std::string& slot);              // thursday, holiday, sunday_night, monday
bool is_thursday(const std::string& slot);               // thursday, holiday
int slot_day_offset(const League& L, const std::string& slot); // days from the week's Sunday
// Days of rest before this game (since the team's last game), -1 for its first game.
int rest_days(const League& L, const Schedule& s, const Game& g, const std::string& team);
// The short-week flag: a Thursday game straight after a game the week before.
bool short_week(const League& L, const Schedule& s, const Game& g, const std::string& team);
// Gives every game a slot (make_schedule calls it; the committee's international games move to Sunday early).
void assign_slots(const League& L, Schedule& s, const std::map<std::string, int>& lastFinish, Rng& rng);
// #132 Q4: late-season flex. Moves the week's best Sunday afternoon game (by the teams' win shares now) into Sunday
// night when it beats the current one by the data's margin. Returns the game moved in ("" = none).
std::string flex_week(const League& L, Schedule& s, int week, const std::map<std::string, double>& winShare);

// ---------------------------------------------------------------- #132 Q5 the fairness report
struct FairnessRow {
    std::string team;
    double sos = 0.5;       // strength of schedule: opponents' mean win share last season
    int restDiff = 0;       // days of rest vs the opponent, summed over the season
    int shortWeeks = 0;     // games on 5 or fewer days' rest
    int primetime = 0, thursday = 0;
    int miles = 0;          // every flight, out and home
    int trips = 0;          // trips across the Atlantic
    int toughFrom = 0, toughTo = 0; // the toughest stretch (weeks) by last season's records
    double toughSos = 0;
    std::vector<std::string> flags;
};
struct ScheduleFairness {
    std::vector<FairnessRow> rows; // league order
    double sosMean = 0, sosSd = 0, milesMean = 0, milesSd = 0;
    int restDiffMin = 0, restDiffMax = 0, shortWeeksMax = 0, primetimeMin = 0, primetimeMax = 0, thursdayMax = 0;
    int flagged = 0;
};
// lastWinShare: team -> last season's win share (empty: 0.5 for everyone).
ScheduleFairness schedule_fairness(const League& L, const Schedule& s, const std::map<std::string, double>& lastWinShare);
Json fairness_json(const ScheduleFairness& f);

} // namespace fmgmt
