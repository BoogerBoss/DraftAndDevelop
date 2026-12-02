#pragma once

// #13 staff loop (group 8 M2; docs/design/proposals/13-staff-loop.md; data/staff/career.json): the person lookup (M0),
// group sliders, and (later steps) reputation, the market, morale, the yearly life and the carousel.

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

// M0: anyone by id, player or staff (a former player who coaches keeps his player id).
struct PersonRef {
    Player* player = nullptr;
    Staff* staff = nullptr;
    explicit operator bool() const { return player || staff; }
};
PersonRef find_person(World& w, const std::string& id);
Staff* find_staff(World& w, const std::string& id);
const Staff* find_staff(const World& w, const std::string& id);

// ---- group sliders (00 section 7)
// The slider group a player's position group falls under (FB -> RB, CB and S -> DB; "" for specialists).
std::string slider_group(const std::string& playerGroup);
// His slider for a player's group (10 when he has none or the group has no slider).
double group_slider(const Staff* s, const std::string& playerGroup);
// What the slider leaves of his teaching for that group: (10 + slider) / (10 + neutral), at most 1.
double group_teaching_factor(const World& w, const Staff* s, const std::string& playerGroup);

// ---- reputation and the market (section 4)
std::string reputation_word(const World& w, double rep);          // Tarnished .. Elite
double perceived_fit(const World& w, const Staff& s, const std::string& role); // the middle of his word band for the role
double market_rating(const World& w, const Staff& s, const std::string& role);  // 0.5 perceived fit + 0.5 reputation
// His market value for a role, dollars a year: the role curve x money lean x age x the role's demand.
long long market_value(const World& w, const Staff& s, const std::string& role);
std::pair<int, int> contract_years(const World& w, const std::string& role);
bool business_role(const World& w, const std::string& role);
// A club's modelled football staff pay this league year, $M (business staff are the Business staff area's).
double staff_payroll_m(const World& w, const std::string& team);

// ---- the yearly life and the carousel (sections 5-7; staff_life.cpp)
bool regular_season_over(const World& w);                         // after the last regular-season game, before the next season's first
bool team_season_over(const World& w, const std::string& team);   // ... and his club is out (or the playoffs are done)
double fit_in(const World& w, const Staff& s, const std::string& role);
bool ready_for(const World& w, const Staff& s, const std::string& role); // section 5's readiness (or he's held the job)
bool is_promotion(const World& w, const std::string& fromRole, const std::string& toRole);
// Hires him into `role` at `team` (his seat elsewhere is refilled the same day; the seat's holder joins the pool).
// If his club is still playing he agrees now and joins when its season is over. "" = done or agreed.
std::string hire_staff(World& w, const std::string& team, const std::string& staffId, const std::string& role, long long salary, int years);
// His seat opens: he stays in it until a replacement joins, then goes to the pool, paid what's left (offsets on).
std::string fire_staff(World& w, const std::string& team, const std::string& staffId, const std::string& why);
// Fills an open seat now from whoever can join today (the pool; other clubs' staff after the regular season), else a
// generated pool top-up. Returns the new man's id.
std::string fill_seat_now(World& w, const std::string& team, const std::string& role, const std::string& why, bool vacated = false); // vacated: his seat is already empty
void staff_black_monday(World& w);    // firings, expiring deals, inflow, the pool floor, demand
void staff_carousel_daily(World& w);  // offers until every seat is filled; agreed men join when their club is done
void staff_season_end(World& w);      // reputation moves toward his record; expired deals end
void staff_new_league_year(World& w); // age, growth and decline, retirement, pool exits, the owed money
// M0 / section 7: a retiring player the odds pick goes into coaching: the same id and person layer, in the pool.
bool retired_player_to_coach(World& w, const Player& p);
void staff_add_qc_coaches(World& w); // league start: a QC coach a side on every club (section 7's first rung)
void staff_seed_pool(World& w);       // league start: men out of work (career.json startPool)
void staff_pool_jobs_ended(World& w); // ... whose last job ended last season (after their histories are seeded)
double staff_owed_m(const World& w, const std::string& team); // what a club still pays men it let go, $M this season

// ---- staff morale (section 1; S1, S2, S11; staff_morale.cpp)
bool is_coach_role(const World& w, const std::string& role);
// A dated reason from career.json morale.events (passedOver, promoted, blocked, extension, raiseGiven, raiseRefused,
// playCallingGiven, playCallingTaken, clinic, pride); control, respect and career ones also land on his tie with you.
void staff_morale_event(World& w, Staff& s, const std::string& kind, const std::string& cause, double scale = 1.0);
std::vector<std::pair<std::string, double>> staff_morale_why(const World& w, const Staff& s); // Why?: every reason now
double staff_morale_score(const World& w, const Staff& s);
std::string staff_morale_word(const World& w, const Staff& s); // Happy .. Checked out
double staff_morale_mult(const World& w, const Staff& s);      // the chain's morale step (x0.88 .. x1.03)
double staff_morale_reading(const World& w, const std::string& team); // 0-100, head coach x3, coordinators x2 (S4)
void staff_morale_week(World& w, const std::string& team);     // after a game: the result lands on his staff

// ---- requests, coach promises, clinics (sections 2-3; S5-S7; staff_requests.cpp)
void staff_raise_trigger(World& w, Staff& s, const std::string& trigger); // odds he asks for a raise now
// Answer a request: raise pay | negotiate | promise | talk | decline (promise: play_calling | first_in_line |
// hiring_control | facility); release release | keep | talk.
std::string answer_staff_request(World& w, int id, const std::string& answer, const std::string& promise = "");
std::string make_coach_promise(World& w, const std::string& team, const std::string& staffId, const std::string& kind);
void staff_requests_daily(World& w);                       // your deadlines pass to your staff
void staff_requests_window(World& w, const std::string& window); // black_monday | after_draft
void staff_promises_season(World& w);                      // judged in the season they were due
void staff_promise_passed_over(World& w, const std::string& team, const std::string& role, const std::string& hiredId);
// A clinic, from the day after the draft until camp (kinds in career.json clinics; target: a group for a position clinic).
std::string book_clinic(World& w, const std::string& team, const std::string& staffId, const std::string& kind, const std::string& target = "");
void ai_book_clinics(World& w);
void staff_clinic_growth(World& w, Staff& s); // at the league year: last year's clinics

// ---- player <-> coach ties (S3; scheme fit from S3b; staff_ties.cpp)
void staff_ties_season_end(World& w);                                   // played for him, developed him, fairness, scheme fit
void staff_coach_fired(World& w, const std::string& team, const Staff& coach); // a coach he liked is fired: his tie with you
double staff_tie_interest(const World& w, const std::string& playerId, const std::string& team); // re-signing interest x

// Seeds whatever a staff member doesn't have yet: sliders, reputation, a league-start history (#68), and for anyone
// on a club a salary and a contract. Idempotent.
void staff_career_seed(World& w);

} // namespace fmgmt
