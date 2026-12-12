#pragma once

// #16 your career (group 8 M3; docs/design/proposals/16-your-career.md, Refresh R1-R14, Rob's answers 2026-11-25).
// Data: data/owner/career.json, data/owner/interviews.json.
//
// The seat: one head of football per club. You hold it on your club (President of Football Operations, the GM your
// number two); the AI GM holds it elsewhere. The owner fires the seat holder (owner.cpp fire_gm), only after a
// warning in this spell at Low or Very low; his review runs the day after the club's last game. A fired seat holder
// joins the pool; an interim runs the club; the search opens when its season is over (interviews, a shortlist, an
// offer with a deadline). Everyone is ranked by the same formula, you included; the guarantee keeps your save alive.
// Every seat holder has a resume (one row per seat) and a reputation on the one ladder; owners remember; Executive
// of the Year; front-office trees; assistants' ambitions (R9) with Rob's keep-him rule.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- the seat
std::string seat_holder(const World& w, const std::string& team);   // "you" | the GM's staff id | "" (none)
bool you_employed(const World& w);
double person_reputation(const World& w, const std::string& id);    // you or a staff record (1-20)
long long seat_ask(const World& w, double reputation);               // a seat holder's price: the GM curve at his reputation
int seat_deal_start(const World& w);                                 // a deal signed today starts this season or the next
bool seat_search_open(const World& w, const std::string& team);
const SeatSearch* seat_search_of(const World& w, const std::string& team);

void seat_init(World& w);  // franchise start (after owner_init): league-start GMs' pasts and terms; you on w.userTeam
// Starts your career in the seat at `team` (newly hired: tenure 0, Unproven, a salary at your price).
void start_your_career(World& w, const std::string& team, const std::string& name = "You", const std::string& background = "");

// ---- #99 the "just hired" start (docs/design/proposals/99-just-hired-and-legacy.md; data: career.json `justHired`)
// You start out of work (Unproven, no team; the league's owners decide). Call it at league start; the save opens on
// this league year's Black Monday (the session runs the AI season to it). On Black Monday at least 3 seats are open
// (the shakiest seats pushed over the line); in the first cycle you get at least 2 interviews (weaker seats first)
// and an offer from the least attractive opening (held for you; it doesn't vanish when you get others). Declining
// your last offer asks first: sit out a season (sit_out) or take the guaranteed offer (accept_offer).
void start_just_hired(World& w, const std::string& name = "You", const std::string& background = "");
int just_hired_black_monday(const World& w);    // the day the save opens on (-1 before the schedule exists)
bool just_hired_cycle(const World& w);          // the start's first hiring cycle, you still out of work
std::string just_hired_question(const World& w); // "" or the question asked when you declined your last offer

// ---- the owner's side (called by owner.cpp)
// The club's review just judged the season: the resume's season line, the seat's contract (extension, a year,
// not renewed), an AI GM's retirement. `visionResult`: +1 met, -1 missed, 0 open.
void seat_review(World& w, const std::string& team, int visionResult);
// ... and, when he wasn't fired: his contract (High+: 2-3 more years; at expiry Neutral one, Low or worse not
// renewed) and an AI GM's retirement
void seat_contract_review(World& w, const std::string& team);
// The owner fired the seat holder: you (out of work) or the AI GM (to the pool when the new man joins); an interim;
// the search opens when the club's season is over.
void seat_fired(World& w, const std::string& team, const std::string& reason);
// "Culture" (#15's area; standing until #15 is built): a Why? line and its size on standing.
void owner_culture(World& w, const std::string& team, double size, const std::string& text);
// "Your say on big moves" (an interview condition): the owner's yes ("") or no (why) on a big move of yours.
std::string owner_big_move(World& w, const std::string& team, const std::string& what);

// ---- the calendar
void seat_reviews_due(World& w);  // daily, before Black Monday's staff step: each club's review the day after its last game
void seat_daily(World& w);        // daily: searches, interviews, offers, approaches, deadlines, the guarantee, R9's offers
void seat_season_end(World& w);   // reputation from the season, Executive of the Year, titles remembered
void seat_new_league_year(World& w); // your earnings and time out of work

// ---- the job market (you)
std::vector<std::string> job_openings(const World& w);              // teams with an open search
std::string express_interest(World& w, const std::string& team);     // out of work: free; employed: you ask your owner first
std::string answer_interview(World& w, int id, const std::map<std::string, std::string>& answers); // question -> reply
std::string accept_offer(World& w, int id, long long salary = 0);    // 0 = your price; at most 10 % under it
std::string decline_offer(World& w, int id);
std::string answer_approach(World& w, int id, const std::string& answer); // listen | decline | decline_publicly
std::string sit_out(World& w, bool out);                             // sit this cycle out (or look again)
std::string retire_you(World& w);
// The interview's questions with their replies (what the owner asks you).
std::vector<std::string> interview_questions(const World& w, const std::string& team, int count);

// ---- the resume and the trees (section 5; R6-R8)
Json resume_json(const World& w, const std::string& person);
std::string mentor_of(const World& w, const std::string& id);
std::vector<std::string> tree_of(const World& w, const std::string& id); // executives he mentored who became GMs
// Breaking an inherited promise in the new regime's first season costs half (section 7).
double inherited_promise_scale(const World& w, const std::string& team, int madeDay);

// ---- assistants' ambitions (R9)
bool open_to_interviews(const World& w, const Staff& s);
bool hot_candidate(const World& w, const Staff& s);
// Another club offers your coach a job: with a Good tie he comes to you first (a KeepHim to-do; returns true then).
bool keep_him_first(World& w, Staff& c, const std::string& team, const std::string& role, long long salary, int years);
// counter (raise $, extra years, a promise: play_calling | first_in_line | hiring_control) | let_go
std::string answer_keep_him(World& w, int id, const std::string& answer, long long raise = 0, int years = 0, const std::string& promise = "");
bool keep_him_open(const World& w, const std::string& team, const std::string& role); // an offer waiting on you
void staff_interviewed(World& w, const std::string& team, const std::string& role, const std::vector<std::string>& ids);
void staff_hired_after_interviews(World& w, const std::string& team, const std::string& role, const std::string& hiredId);
std::string refuse_interviews(World& w, const std::string& staffId, bool refuse); // sideways moves only (a promotion can't be refused)
bool interviews_refused(const World& w, const std::string& staffId);

// ---- hooks from the staff loop
// A man joined a GM seat (staff_life join_now): a new head of football (a term, the owner's fresh start, trees), or
// an interim (`interim`), or your number two.
void seat_gm_joined(World& w, const std::string& team, const std::string& newId, const std::string& outId, const std::string& fromRole, bool interim);
void seat_hire_pick(World& w, const std::string& team);       // staff-hire picks earned (the resume's Hires line)
void seat_hc_hired(World& w, const std::string& team, const std::string& hcId);
void seat_count(World& w, const std::string& key, double n = 1);
void seat_rep_event(World& w, const std::string& team, const std::string& pattern, double amount); // personal tags

} // namespace fmgmt
