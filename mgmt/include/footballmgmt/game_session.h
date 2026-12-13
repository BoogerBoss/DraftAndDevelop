#pragma once

// The game session (ui-prototype milestone 3; docs/design/09-ui-flow.md Segments 1-2): one franchise where one team
// is yours and every other team stays AI. Continue advances day by day to the next stop and pauses there:
//   default stops - the Monday recap (after every game week), game day (your games), Saturday when a decision waits;
//   hard stops   - free agency opening, the draft, the cut-down, the trade deadline, the playoffs (Continue always
//                  stops at them; fast_forward is the only way past).
// The UI reads the World and sends commands (depth chart, sign / release, trades, to-do actions). Everything the
// session doesn't hand you stays with your staff: the management AI makes the call for your team as for any other,
// and the session logs what they did (staff_log). Headless and tested (mgmt/tests/test_game_session.cpp); the
// prototype window (tools/proto) and later the Unreal UI sit on top of it.

#include <atomic>
#include <functional>
#include <map>
#include <optional>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/agency.h"
#include "footballmgmt/analytics.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/consensus.h"
#include "footballmgmt/draft_ai.h"
#include "footballmgmt/draft_grades.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/scout_review.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/follow.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/news_filters.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/odds.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/tx_history.h"

namespace fmgmt {

// PreseasonPlan: the offseason programme's first day (Rob 2026-12-07); DepthChart: the first preseason game, held while
// your chart has a hole (fill it or hand the chart to the head coach)
// CheckIn (Rob 2026-12-08): your regular-season game day's morning: the doctor's report is in, set your 48 (held until set
// or handed to the head coach)
enum class StopKind { None, Start, MondayRecap, Saturday, GameDay, FreeAgency, Draft, Cutdown, TradeDeadline, Playoffs, SeasonOver, Expiring, PreseasonPlan, DepthChart, CheckIn, Career, JobMarket, SeasonReview, StaffMove };
const char* to_string(StopKind k);

struct Stop {
    StopKind kind = StopKind::None;
    int day = 0;
    bool hard = false;       // a major event: Continue always stops here
    std::string label;       // "Sun Sep 12: game day vs Chicago"
};

// A to-do item (Topic 8 I1): a Decision waits for you; an FYI only informs. Accept = take the staff's
// recommendation; Delegate = let the staff handle this item and every later one of its kind.
struct TodoItem {
    int id = 0;
    std::string kind;            // trade_offer | injury | roster | league (cap day, TV deal, the commissioner, votes, the report) | cap_floor | league_ruling |
                                 // committee_ballot | committee_result | discipline (#107: a case on your team) |
                                 // offseason_plans | offseason_plan_report (#128) |
                                 // camp_theme | camp_theme_report (#127) | trade_request (M8: one of yours asks for a trade, FYI)
    std::string text, recommendation;
    std::string playerId;
    bool decision = false;
    int offerId = -1;            // a trade offer's id (kind trade_offer)
    int caseId = -1;             // #107: a discipline case's id (kind discipline)
    int created = 0, expires = -1; // days; at `expires` the staff decide
    bool open = true;
    std::string outcome;         // what happened to it
    std::string key;             // roster cover: the move it holds (ir:<player>:<injury day> | sign:<group>)
    std::vector<std::string> options; // roster cover (cover_sign): the choices, the staff's pick first
    // The staff pop-up (kind "staff_move"; Rob 2026-12-12): the area it asks about (delegate_roster's areas and the
    // rest), and whether "leave it to me" holds Continue until it's fixed (the game can't go on without it).
    // `options` holds what the staff would do, one move a line.
    std::string area;
    bool wall = false;
    std::vector<std::string> fixes; // an ask's moves as data (run_staff_op): what its one-time fix makes
};

// The staff pop-up's one-time fix for an ask whose move the engine won't make again on its own ("kind|arg|arg", as
// staff_ask's `fix`): the move for `team`, made now ("" or why not). Data, so a save and its replay keep it.
std::string run_staff_op(World& w, const std::string& team, const std::string& op);

struct TradeOffer {
    int id = 0;
    TradeProposal proposal;      // from the AI team (proposal.from) to you (proposal.to)
    int day = 0;
    bool open = true;
    bool staffAccept = false;    // the staff's recommendation
    std::string staffWhy, status;
};

struct StaffNote {
    int day = 0;
    std::string text;
};

// What a save says about itself (GameSession::peek), for a load list.
struct SaveInfo {
    bool ok = false;            // a readable save
    std::string date, team, config;
    std::string teamId, summary; // "CLE"; where the season stood ("Regular · 4-4, 1st in the Capital"; "" in older saves)
    int day = 0, commands = 0;
};

// The live draft: who is on the clock on a draft day (the Draft stops: day 1 round 1, day 2 rounds 2-3, day 3 the rest).
struct DraftClock {
    bool live = false;          // today is a draft day and picks are left in today's rounds
    int round = 0, number = 0;  // the pick on the clock (overall number)
    std::string owner, pickId;
    bool yours = false;
    int left = 0, yoursLeft = 0; // picks left today, yours among them
    int firstRound = 0, lastRound = 0;
};

// Your game plan (Topic 4 / #74): each part you set overrides your staff's for every regular-season game until you
// hand it back; unset parts stay the staff's. Applied once the week's plans and dials are made, before any game.
struct PlanChoice {
    std::optional<double> passRate, playAction, blitzRate, manRate; // 0-1
    std::optional<int> qb, defence, carriers, returners;            // the unit dials, -3 (safe) .. +3 (bold)
    std::map<std::string, std::string> rotation;                    // group -> keep_fresh | normal | grind (absent: staff)
    std::optional<std::vector<std::string>> featured;               // featured players (ids, up to 2)
    bool empty() const
    {
        return !passRate && !playAction && !blitzRate && !manRate && !qb && !defence && !carriers && !returners && rotation.empty() && !featured;
    }
};

// Your last game's plan: what the staff drew up and what was used (yours over theirs).
struct PlanRecord {
    int season = 0, week = 0;
    std::string opponent;
    GamePlan staff, used;
    TeamFile::PlanDials staffDials, usedDials;
};

struct SessionOptions {
    std::string config = "default-32"; // league configuration (data/league/configs)
    std::uint64_t seed = 2027;
    std::string team;                  // your team's id ("" = the first team)
    bool simGames = true;              // the sim plays every game (false: management's placeholder results)
    bool fast = true;                  // fast mode for the sim's games
    int threads = 0;                   // 0 = every core
    int offerDays = 2;                 // days a trade offer waits for you before the staff decide
    Json build = Json();               // #23: Build your own team (LeagueGenOptions::build); its slot becomes your team
    // M7 new-league setup (09-ui-flow 7b; settings.h), locked when the save starts: the rules preset ("" = the
    // configuration's), the league preset ("" = the configuration's format | classic | modern), the difficulty level
    std::string rules, leaguePreset, difficulty = "standard";
    std::string name;                  // you, as President of Football Operations ("" = unnamed)
    // M7 the Game tab (this save, any time): first-season guidance, and the hints already seen (each shows once)
    bool hints = true;
    std::set<std::string> hintsSeen;
};

class GameSession {
public:
    explicit GameSession(const SessionOptions& opt, const DataDir& dir = DataDir());
    ~GameSession();
    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;

    Franchise& franchise() { return *fr_; }
    World& w() { return fr_->w(); }
    const World& w() const { return fr_->w(); }
    const std::string& team() const { return team_; }
    SimEngine& engine() { return engine_; }
    const SimEngine& engine() const { return engine_; }
    const SessionOptions& options() const { return opt_; }
    // M7 the Game tab's settings (this save, any time; kept in the save's header, not journalled: they change nothing
    // in the league). The hint due at this stop: the first time you reach a major stop, while hints are on ("" = none).
    void set_hints(bool on) { opt_.hints = on; }
    void hint_seen(const std::string& id) { opt_.hintsSeen.insert(id); }
    std::string open_hint() const;
    static Json options_json(const SessionOptions& o);   // the header's "options"
    static SessionOptions options_from(const Json& o);    // and back (older saves: the defaults)

    // --- the flow
    const Stop& stop() const { return stop_; }          // where you are now (today is the stop's day, not yet played)
    Stop next_stop() const;                             // where Continue will pause
    std::string next_stop_line() const;                 // "Next stop: Sun Sep 12, game day vs Chicago · 6 days"
    std::vector<std::string> next_stop_detail() const;  // what will be simmed on the way
    Stop advance();                                     // Continue: sims to the next stop
    // Sims straight to `day`. staffDecide (tests, soaks and tools): the staff decide everything on the way, every pop-up
    // their fix. Not (the game's Go to game day / Sim / Watch; Rob 2026-12-12): it stops at the game-day holds and at
    // every staff pop-up, and leaves the to-dos yours.
    Stop fast_forward(int day, bool staffDecide = true);
    // The stop a day would be (lookahead: a Saturday counts only if a decision is open now). None if no stop.
    Stop stop_on(int day, bool lookahead) const;
    Stop depth_gate(int day) const; // any game day of yours while your chart has holes (Rob 2026-12-07, every game day 2026-12-08)
    Stop actives_gate(int day) const; // your regular-season game day until your 48 are set (Rob 2026-12-08)
    bool your_game_today() const;    // a regular-season game of yours today
    void prepare_game_day();
    void follow_seat();                                  // after a day or a job move: fired or hired, the session follows
    bool cover_gate(const CoverMove& m);                 // world.coverGate: true = held for you (a to-do)
    std::string cover_apply(TodoItem& t, const std::string& choice, const std::string& who);
    std::string discipline_apply(TodoItem& t, const std::string& choice, Money fine, int quarters, int games, const std::string& reason, const std::string& who);
    bool after_check_in();         // your game day: the morning (the doctor's report) and the check-in's to-do
    std::vector<std::string> last_sim;                  // summary of what the last Continue simulated
    // Stop (any thread): the running Continue / fast-forward returns at the end of the current day.
    std::atomic<bool> stop_request{false};
    // Your team, while the league is new (the Start stop): "" or why not.
    std::string choose_team(const std::string& teamId);

    // --- #99 the "just hired" start and your job market (#16; seat.h), each journalled
    // At the Start stop instead of choose_team: you start out of work; the AI plays the season to Black Monday and
    // the save opens there (a JobMarket stop): openings, your interviews, offers. Until you're hired your staff (the
    // session's team) is just the league's AI.
    std::string start_just_hired(const std::string& name = "You");
    bool out_of_work() const { return w().you.active && !w().you.retired && w().you.team.empty(); }
    // (job_interest / job_accept / job_decline / job_sit_out / retire: "your seat" below; retire's send-off finals
    // your legacy page, #100)
    std::string job_answer_interview(int interviewId, const std::map<std::string, std::string>& answers) { return job_interview(interviewId, answers); }
    // --- #119 / #100 pages
    OJson hall_of_fame() const;                                // the almanac: every class, every vote's public ballots
    OJson legacy(const std::string& id = "you") const;         // a legacy page (you, or any executive)
    // #124 the season in review (season_review.h): a season's page (0 = the latest) read for a team ("" = yours; the
    // team picker), null before the first; the seasons with one (the almanac's season pages). The day after the awards
    // the session stops there (StopKind::SeasonReview) and a to-do (kind season_review) points to it.
    OJson season_review(int season = 0, const std::string& team = "") const;
    std::vector<int> season_reviews() const;

    // --- what happened
    const std::vector<TodoItem>& todos() const { return todos_; }
    int open_decisions() const;
    int open_todos() const;
    const std::vector<TradeOffer>& offers() const { return offers_; }
    const std::vector<StaffNote>& staff_log() const { return staffLog_; }
    // Your latest game (regular season), nullptr before the first.
    const GameResult* last_game() const;
    // Your next scheduled regular-season game (week, opponent, home); week 0 = none left.
    // released (#132 Q6): the schedule is out (mid-May); before it a UI shows the opponent but not the week or date.
    // slot: thursday | holiday | saturday | sunday_early | sunday_late | sunday_night | monday.
    // #126: its id and the book's line as previews show it ("" with lines off or not open yet)
    struct NextGame { int week = 0, day = 0; std::string opponent; bool home = false; bool released = true; std::string slot; std::string gameId, line, lineOpen; };
    NextGame next_game() const;
    // The standings as of today (the World keeps them only at season end).
    Standings standings_now() const;
    // --- #126 betting odds (the book's read on every game; nothing reads them back; empty / null with the league
    // setting off). A game's line (the closing line stays on the result), a week's slate, the futures beside the
    // experts' preseason picks, a team's record against the spread and over / under.
    bool lines_on() const { return odds_on(w()); }
    const GameLine* line(const std::string& gameId, int season = 0) const { return game_line(w(), gameId, season); }
    std::vector<const GameLine*> slate(int week) const { return fmgmt::slate(w(), week); }
    const FuturesBoard* futures(int season = 0) const { return fmgmt::futures(w(), season); }
    AtsRecord ats(const std::string& team, int season = 0) const { return ats_record(w(), team, season); }

    // --- commands (each returns "" when done, else why not)
    std::string set_depth(const std::string& package, const std::string& slot, const std::string& playerId);
    std::string clear_depth(const std::string& package, const std::string& slot);
    std::string move_depth(const std::string& package, const std::string& slot, int from, int to); // reorder within a slot's list
    // Your chart (Rob 2026-12-07; depth.h): kept as you set it from the day you take the team; a player who leaves
    // leaves a blank spot (a hole). set_depth / clear_depth / move_depth act on it directly; these place anyone at any
    // place, blank a place, or hand the chart to the head coach (he keeps it and follows every move) or take it back.
    // Holes in your starting spots hold Continue at the first preseason game (StopKind::DepthChart).
    std::string set_depth_at(const std::string& package, const std::string& slot, int rank, const std::string& playerId);
    std::string blank_depth(const std::string& package, const std::string& slot, int rank);
    std::string delegate_depth(bool toHeadCoach);
    // The staff pop-up's one-time fix for the chart's holes (Rob 2026-12-12): the head coach covers them for today's
    // game only (as every game day does from your order); the chart stays yours, holes and all. Journalled.
    std::string depth_cover_once();
    std::vector<std::pair<std::string, std::string>> depth_holes() const;
    // Your game-day 48 (Rob 2026-12-08): on a regular-season game day the morning runs first (every team's practice
    // week, the doctor's report, the staff's elevations) and Continue holds at the check-in (StopKind::CheckIn) until
    // you set your 48 (up to 2 practice-squad players included, elevated as you set them; 47 without 8 offensive
    // linemen; no one ruled Out) or take the staff's (confirm_actives, or accept the "actives" to-do). Handed to the
    // head coach, his 48 every week and no hold. The readiness roll comes after: a Questionable man you dress may sit.
    std::vector<std::string> actives_proposal() const;
    std::string set_actives(const std::vector<std::string>& ids);
    std::string confirm_actives();
    std::string delegate_actives(bool toHeadCoach);
    bool actives_due() const;

    // --- roster cover (Rob 2026-12-09; docs/design/roster-injury-methodology.md section 9). Your staff's IR calls and
    // lasting-hole fills wait for you as decisions: "cover_ir" (IR now, or keep him on the 53) and "cover_sign" (a
    // promotion or a signing; the item's options, the staff's pick first; the least valuable healthy player makes room).
    // Accept = the staff's call; no answer by your next game day = the staff's call (the Saturday stop shows it first); delegate = the staff make them all from now
    // on (as for an AI club). Game-day elevations are your 48 at the check-in.
    std::string cover_answer(int todoId, const std::string& choice); // cover_ir: "ir" | "keep"; cover_sign: an option's id | "none"
    std::string delegate_cover(bool toStaff);
    bool cover_delegated() const { return delegated_.count("roster_cover") > 0; }
    // Free-agent bidding (Rob 2026-12-12): your staff bid for your club only while free agency is delegated to them;
    // otherwise every offer from your club is one you made. A player you bid on or withdrew from stays yours either way.
    std::string delegate_free_agency(bool toStaff);
    // M3 (Rob 2026-12-12, "every roster move yours"): your staff leave each area to you unless you hand it to them.
    // Areas (World::rosterHold): contracts (tags, extensions, front-loads, dead-weight cuts, options), tags (the public
    // player tags), waivers, practice_squad, udfa.
    std::string delegate_roster(const std::string& area, bool toStaff);
    // --- the staff pop-up (Rob 2026-12-12; Calendar and Weekly Flow Bible, Rules: the staff pop-up). Before your staff
    // do anything for your club in an area you haven't delegated, a pop-up (an open "staff_move" to-do) says what they
    // would do. Answers: "fix" (they do it this once, now), "delegate" (the area is theirs from now on, this one
    // first) or "mine" (leave it to me: nothing is done; a wall holds Continue until it's fixed). Continue past an
    // unanswered pop-up that isn't a wall leaves it to you. Journalled.
    std::string staff_answer(int todoId, const std::string& choice);
    std::vector<const TodoItem*> staff_popups() const; // the open pop-ups, oldest first
    static std::string staff_area_label(const std::string& area); // "the cut-down to 53", for the delegate button
    bool roster_delegated(const std::string& area) const { return delegated_.count("roster_" + area) > 0; }
    std::string claim_waiver(const std::string& playerId, bool claim = true); // a claim, decided by the waiver order
    std::string ps_sign(const std::string& playerId);              // a free agent to your practice squad
    std::string reserve(const std::string& playerId, const std::string& list, bool designate); // ir | pup | nfi (designate: to return)
    // --- M4 (roadmap 2026-12-12): run the team week to week, each journalled
    // Practice: your standing week (a preset; "" hands every week back to the staff), one week's own preset ("" clears
    // it), the rep plan ("" = the preset's), the camp programme (development | balanced | safe).
    std::string set_practice(const std::string& preset);
    std::string set_practice_week(int week, const std::string& preset);
    std::string set_rep_plan(const std::string& repPlan);
    std::string set_camp_programme(const std::string& programme);
    // Staff: hire into an open seat of yours (or an added seat) at his asking price and the role's shortest deal; fire;
    // a coaching duty's holders (empty = back to the staff's layout). Your open seats stay open until you hire, unless
    // you hand hiring to your staff (delegate_roster("hiring")) or camp opens with a seat still open (the staff fill it).
    std::string hire(const std::string& staffId, const std::string& role);
    std::string fire(const std::string& staffId);
    std::string set_duty(const std::string& duty, const std::vector<std::string>& staffIds);
    std::vector<std::string> open_seats() const;                     // your seats whose holder is leaving (one entry a seat)
    std::vector<const Staff*> hire_candidates(const std::string& role) const;
    // --- M5 (roadmap 2026-12-12): the room and the owner, each journalled
    // A one-on-one (approach as talks.h: the open talk he's waiting on, else one you start): land | nothing | backfire
    // (*reply: his answer); a team meeting (tone rally | demand | calm | explain | praise): "N took it well, M badly";
    // a promise (promises.h; "" or why not); a mentor for a young player ("" or why not; mentorId "" ends it); the
    // owner's OK for a deal over his comfort line (yes | no; a yes lets that player's deal through).
    std::string talk_to(const std::string& playerId, const std::string& approach, std::string* reply = nullptr);
    std::string meeting(const std::string& tone, const std::string& why);
    std::string promise(const std::string& playerId, const PromiseSpec& spec);
    std::string mentor(const std::string& menteeId, const std::string& mentorId);
    std::string name_captains(const std::vector<std::string>& ids); // the staff pop-up: yours (the head coach names none)
    std::string owner_ok(const std::string& playerId, double guaranteedM, int years); // the pool (and other clubs' staff after the regular season, for a promotion)
    std::string ps_promote(const std::string& playerId);           // practice squad -> your 53
    std::string ps_protect(const std::string& playerId, int weeks); // weeks 0 = take the protection off
    std::string udfa_bid(const std::string& playerId, Money bonus); // your bid in the undrafted scramble (0 withdraws)
    std::string udfa_sign(const std::string& playerId);            // after the scramble: an undrafted free agent of this class
    std::string fifth_year_option(const std::string& playerId, bool exercise);
    std::string team_option(const std::string& playerId, bool exercise);
    std::string set_player_tag(const std::string& playerId, const std::string& tag); // the public tags ("" removes)
    // "What would make this work?": the other GM's counter to your proposal (false: nothing he'd take)
    bool counter_proposal(TradeProposal& proposal) const;
    // Three-team trades: your deal (the other two answer now; "" when made), and third-team ideas for a blocked deal
    std::string propose_three(ThreeTeamDeal d);
    std::vector<ThreeTeamDeal> third_team_ideas(TradeProposal proposal) const;
    std::string three_team_answer(int offerId, bool accept);
    // M3 scouting: a job for your scouts (the scout picked, or Auto-assign when job.scoutId is empty), the director's
    // Auto-assign of the standing plan on or off, and your shortlists
    std::string scout_job(ScoutJob job);
    std::string scout_auto(bool on);
    std::string shortlist_new(const std::string& name);
    std::string shortlist_edit(const std::string& action, int listId, const std::string& playerId); // add | remove | pin | unpin
    std::string shortlist_managed(int listId, const std::string& who);                              // me | staff
    bool fa_delegated() const { return delegated_.count("free_agency") > 0; }

    // --- team discipline (#107; discipline.h). The code: the head coach drafts it at the new league year; until it's
    // announced at camp you can edit any cell, refill a row's repeat columns from the ladder, set the social media line
    // (#56's one line: set_social_line, open | careful | locked) or hand it back to him. Then it's fixed for the season. Each infraction on your team is
    // a "discipline" decision card: stick to the code (accept; the default when nobody answers by your next game day),
    // take the head coach's call, or adjust the fine and benching with a reason (discipline.json "reasons"). The mode:
    // ask (cards) | head_coach (he decides them) | apply_code (the code without asking). All journalled.
    const TeamCode& discipline_code() { return team_code(w(), team_); }
    std::string discipline_code_word() { return code_strictness_word(w(), team_code(w(), team_)); }
    std::string discipline_code_read() { return code_room_read(w(), team_, team_code(w(), team_)); }
    std::string code_set(const std::string& kind, int offence, Money fine, int quarters, int games);
    std::string code_fill(const std::string& kind);
    std::string code_head_coach();
    // choice: code | head_coach | adjust (then fine, quarters, games and a reason id)
    std::string discipline_answer(int todoId, const std::string& choice, Money fine = 0, int quarters = 0, int games = 0, const std::string& reason = "");
    std::string delegate_discipline(const std::string& mode);
    std::string discipline_mode() const;
    std::string discipline_history(const std::string& playerId) const { return discipline_history_line(w(), playerId, team_); }
    std::string discipline_gate(const DisciplineCase& c); // World::disciplineGate

    // --- your seat (#16; Rob 2026-12-09). Fired, you're out of work: team() stays your last club for its views, but
    // nothing of its holds for you (no game-day holds, trades, plans or calls) and its head coach takes the chart and
    // the 48. Hired (job_accept), the session follows you to the new club. All journalled.
    bool in_seat() const { return !team_.empty() && w().userTeam == team_; }
    const You& you() const { return w().you; }
    std::vector<std::string> job_openings() const { return fmgmt::job_openings(w()); }
    std::vector<YouInterview> job_interviews() const;  // the owners' questions waiting for your answers
    std::vector<SeatOffer> job_offers() const;          // offers open to you (take up to 10 % under your price)
    std::vector<YouApproach> job_approaches() const;    // clubs asking your owner to talk to you, unanswered
    std::string job_interest(const std::string& team);  // out of work: free; employed: you ask your owner first
    std::string job_interview(int id, const std::map<std::string, std::string>& answers); // question -> reply
    std::string job_accept(int id, long long salary = 0); // 0 = your price
    std::string job_decline(int id);
    std::string job_approach(int id, const std::string& answer); // listen | decline | decline_publicly
    std::string job_sit_out(bool out);
    std::string retire();

    // --- reworks and restructures (#40 A2; Rob 2026-12-09): this season's terms, up to the last regular-season game.
    // A pay cut is a rework; it needs his yes (he won't go below what he expects to keep) and asking stings either way.
    std::vector<DealKind> deals(const std::string& playerId) const; // extension | rework | restructure, each allowed or why not
    std::string rework(const std::string& playerId, Money raise, Money addGuarantee, Money payCut);
    std::string restructure_deal(const std::string& playerId, Money amount, int voidYears = 0);
    std::string sign_free_agent(const std::string& playerId);
    // #23 (group 10 M6): the Brand view - a new identity ({"name","primary","secondary","logo","concept"}) or a former
    // one restored (its index in brand_view's "identities"), unveiled on draft day; cancel before then
    std::string rebrand(const Json& identity);
    std::string throwback(int eraIndex);
    std::string cancel_rebrand();
    // Groups 9-10's decisions, journalled so a save replays them (the engine functions they call: budget.h, owner.h,
    // sponsors.h, facilities.h, committee.h). Each acts for your team.
    std::string budget_move(const std::string& from, const std::string& to, double amountM); // #49 B3: Club -> Budget's Move
    // #49 B3: ask the owner for amountM over an area's ceiling, repaying nextShare (0-1) of it next year: "yes" | "no" |
    // "counter" (then budget_accept_counter takes his bigger share)
    std::string budget_ask_owner(const std::string& area, double amountM, double nextShare);
    std::string budget_accept_counter();
    std::string owner_talk(const std::string& topic);            // #15: yes | no | yes_if:<goal> | "" (none left)
    std::string owner_swap(int goalIndex, int offerIndex);        // #15 the camp check-in: "" accepted | "refused" | why not
    std::string sponsor_take(int index, const std::string& area = ""); // #49 B7: offer 0-2, -1 turns all three down
    std::string facility_upgrade(const std::string& part);        // #78: start a project ("" = started)
    std::string facility_renovate(const std::string& part);
    std::string ballot_vote(const std::string& proposalId, bool yes); // #18: your vote on the open ballot
    std::string ballot_override(const std::string& proposalId);   // #18: reverse a vote (the save becomes Commissioner mode)
    std::string refuse_international(const std::string& reason);  // #18: refuse this season's game abroad
    // #105 season tickets (season_tickets.h; the view: season_tickets_view): take the prices over from your business
    // staff (or hand them back), and set a seat tier's price index (standard | club | loge | luxury; the standard
    // tier is the season price, set outside the regular season)
    std::string season_tickets_take_over(bool you);
    std::string season_ticket_price(const std::string& tier, double index);
    // M8 the business controls (Business pages; journalled): your team's direction (#80, direction.h set_direction:
    // win_now | contending | retool | rebuild | blow_it_up), the priority your business staff run the levers to
    // (fill_seats | balanced | profit), and a lever set yourself (business.h business_set_lever: concessions | merch |
    // game_ticket; `you` = false hands it back to the staff). "" or why not.
    std::string set_direction(const std::string& id);
    std::string set_business_priority(const std::string& priority, bool you = true);
    std::string set_business_lever(const std::string& lever, double value, bool you = true);
    // #104 Commissioner mode: move any club (yours included) to a free city now (stadium.h relocation_cities); the save
    // becomes Commissioner mode
    std::string commissioner_relocate(const std::string& team, const std::string& cityId);
    std::string release(const std::string& playerId);
    // Individual training (#133; practice.h): the Training tab for one of your players (his option, what it trains,
    // the shift, extra work, this season's points and the part from training, his coaches' suggestion and reason, the
    // drivers, the options offered, a position change's stages); set his option ("" = none, "staff" = his coaches'
    // suggestion from now on; `role` for a position change); apply one to a position group ("" = the team).
    Json training(const std::string& playerId) const;
    std::string set_training(const std::string& playerId, const std::string& option, const std::string& role = "");
    std::string apply_training(const std::string& group, const std::string& option); // "" or why not (none took it)
    // Offseason plans (#128; offseason_plan.h), from the plan step at the season's end (after your futures to-do) to
    // the end of OTAs: the view (every player's plan, his coaches' suggestion and reason, the options and weight goals
    // open to him, phase 1's read, the result at camp); one player's plan ("" none, "staff" his coaches' suggestion,
    // "weight" with a goal of +-3 / 6 / 9 lb); one plan for a position group ("" = the team; "staff" hands them all to
    // the staff); the phase-1 word (a #6 talk on his plan: land | nothing | backfire, "" = no running plan).
    Json offseason_plans() const;
    std::string set_offseason_plan(const std::string& playerId, const std::string& option, int goalLb = 0);
    std::string apply_offseason_plan(const std::string& group, const std::string& option, int goalLb = 0); // "" or why not (none took it)
    std::string offseason_plan_talk(const std::string& playerId, const std::string& approach);
    // Camp theme (#127; camp_theme.h): the camp screen / team page view (the theme, the head coach's suggestion and
    // reason, the themes, the boosted ratings with their "Camp theme" marker, the battles, the end-of-camp line); your
    // pick for the coming camp ("" / "staff" = his suggestion; from a week before camp until it opens); a position
    // battle named (2-3 players at package/slot) or dropped (from a week before camp to the cut-down).
    Json camp_theme() const;
    std::string set_camp_theme(const std::string& themeId);
    std::string name_battle(const std::string& package, const std::string& slot, const std::vector<std::string>& players);
    std::string drop_battle(const std::string& package, const std::string& slot);
    std::string accept_offer(int offerId);
    std::string reject_offer(int offerId);
    // Proposes a trade from your team (proposal.from is set to yours); the other GM answers now.
    TradeValuation propose_trade(TradeProposal proposal, std::string& result);
    std::string todo_accept(int itemId);   // the staff's recommendation (an FYI: dismiss)
    std::string todo_delegate(int itemId); // the staff handle this item and every later one of its kind
    // The Preseason plan (Rob 2026-12-07; preseason.h): open from the new league year to the end of the offseason
    // programme's first day (its stop). Book with whoever you want; the head coach books what you leave open.
    std::string preseason_book_game(int week, const std::string& opponent, bool home);
    std::string preseason_cancel_game(int week);
    std::string preseason_book_joint(const std::string& partner, bool host);
    std::string preseason_cancel_joint(const std::string& partner);
    std::string preseason_no_joint();
    std::string preseason_delegate();
    const std::set<std::string>& delegated() const { return delegated_; }

    // --- save and load (the prototype's saves). Management can't write a World out yet, so a save is the league's
    // options plus every command since (the session's journal), and loading replays them: one seed and the same
    // commands make the same league. Games played outside the engine (the 3D match) go in as their box scores. A save
    // checks itself on load (the day, the transaction count and a fingerprint of every player must come out the same)
    // and says so if the code has changed under it. Loading takes as long as simming the same days did.
    std::string save(const std::string& path) const; // "" or why not
    // The loaded session, or null with `error` set. `day`, if given, follows the replay (the day it has reached);
    // `cancel`, if given and set (any thread), stops the replay at the end of its day: null, "load cancelled".
    static std::unique_ptr<GameSession> load(const std::string& path, std::string& error, const DataDir& dir = DataDir(),
                                             std::atomic<int>* day = nullptr, const std::atomic<bool>* cancel = nullptr);
    static SaveInfo peek(const std::string& path);

    // --- expiring contracts (#40 A2; the Expiring contracts stop, the day before the negotiating window)
    std::vector<ExpiringChoice> expiring() const { return expiring_contracts(w(), team_); } // with the staff's word
    std::string decide_expiring_contract(const std::string& playerId, const std::string& choice); // re-sign | tag | tender | let walk
    int expiring_use_staff();                           // every undecided one takes the staff's word; how many

    // --- negotiation (Topic 3 #24-29, #45): extensions and re-signings with your own players
    Ask ask(const std::string& playerId, const std::vector<std::string>& promises = {}) const; // what he asks you for
    NegotiationResult check_offer(const std::string& playerId, const Offer& o) const;         // would he sign? (nothing happens)
    NegotiationResult offer_extension(const std::string& playerId, const Offer& o);            // he signs if he accepts (journalled)
    // #65 A5 packages: an agent with two clients in your talks may offer them as one (a discount for doing both, or a
    // tough agent's "take him too"); shown in negotiation, answered like any offer (journalled). No answer by its day =
    // declined. The agents list: agency sizes and their trend (agency.h for the Agent page's histories).
    std::vector<BundleOffer> bundle_offers() const;     // open packages to your team
    OJson bundles() const { return bundles_view(w(), team_); } // every package to your team this year and last
    std::string bundle_answer(int bundleId, bool accept);
    OJson agencies() const { return agencies_view(w()); }

    // --- free-agent bidding (#40 A5, AV4): your offer against the AI's in free agency's active period. He signs at
    // the end of a day with the best offer within his ask's reach (offer_pull); rivals raise when they see a contest.
    // A player you bid on is yours to handle: your staff no longer bid or raise for him this league year.
    bool fa_bidding_open() const;                       // free agency's active period (day 0 to activeDays)
    int fa_bidding_day() const;                         // its day (0 = opening day), -1 outside it
    std::string fa_offer(const std::string& playerId, const Offer& o); // make or replace your offer (journalled)
    std::string fa_withdraw(const std::string& playerId);              // pull it (journalled); your staff stay off him (others still bid)
    std::string fa_visit(const std::string& playerId);                 // invite him for a visit (journalled)
    const FaOffer* fa_my_offer(const std::string& playerId) const;     // your live offer to him, or null
    bool fa_held(const std::string& playerId) const;                   // you took his bid over this league year
    const std::vector<std::string>& fa_outcomes() const { return faOutcomes_; } // how your bids ended, oldest first

    // --- the live draft (each journalled)
    DraftClock draft_clock() const;
    std::string draft_next();                          // the pick on the clock is made (by its team; yours by your staff)
    std::string draft_to_mine();                       // picks are made until yours is on the clock (or today's end)
    std::string draft_pick(const std::string& playerId); // your pick (you must be on the clock)
    // Your director's board for this draft, players still there, best first.
    std::vector<BoardEntry> draft_board() const;
    // #38 the draft page: the public top 200 (then Unranked), risers and fallers, your director's rows (tiers, versus
    // the consensus, the scout split, the needs overlay) and your marks on them (each journalled)
    std::vector<PublicRow> public_board(const std::string& group = "") const { return public_board_view(w(), group); }
    std::vector<Mover> board_movers(bool risers) const { return risers_fallers(w(), risers); }
    std::vector<DirectorRow> director_board() const { return director_rows(w(), team_); }
    std::vector<ScoutView> scout_reads(const std::string& playerId) const { return scout_split(w(), team_, playerId); }
    std::string board_tier(const std::string& playerId, int tier);           // 1-7 rounds, 8 priority FA, 9 don't draft, 0 clears
    std::string board_pin(const std::string& playerId, bool pin);
    std::string board_dont_draft(const std::string& playerId, bool flag);
    // #38 6 / #76: each pick's tags (against the consensus and your board) and its grades; your staff's grade of a pick
    // before you confirm it
    PickTags pick_tags_of(const DraftRecord& r) const { return pick_tags(w(), r, team_); }
    const PickGrade* pick_grades(const std::string& playerId) const { return pick_grade_of(w(), playerId); }
    NightGrade pick_preview(const std::string& playerId) const { return preview_pick_grade(w(), team_, playerId); }
    // #109 the analysts' latest mocks (one an outlet) and a team's post-draft page
    std::vector<MockDraft> latest_mocks() const;
    PostDraftPage post_draft(const std::string& team, int year) const { return post_draft_page(w(), team, year); }
    // #111 your scouting review: the table, your answer for one scout (keep | let_go | extend | to_pro | to_college),
    // or your director's advice for all (each journalled)
    std::vector<ScoutRow> scout_review() const { return scout_review_table(w(), team_); }
    std::string scout_review_answer(const std::string& scoutId, const std::string& action);
    std::string scout_review_accept();

    // --- #56 / #121 / #122 the public voices (each journalled). The feeds are read through posts.h and fan_voice.h
    // (posts_feed, player_posts, fan_lines, latest_radio, community_events).
    std::string set_social_line(const std::string& line);           // Q6 code of conduct: open | careful | locked (before the season)
    std::string set_community_programme(const std::string& choice); // #122 the club programme: run | skip | staff

    // --- #101 follow anyone (follow.h; each journalled): the bell on a person (player, coach, scout, executive, business
    // staff) or a team. Alerts (public news only) arrive as FYI to-dos ("follow", linked to his page) after each day.
    std::string follow(const std::string& id);
    std::string unfollow(const std::string& id);
    std::string follow_remind(const std::string& id, int days); // "remind me about him in X days"
    std::string follow_shortlists(bool on);                     // everyone on your shortlists
    const std::vector<FollowEntry>& follows() const { return w().follow.entries; }
    const std::vector<FollowAlert>& follow_alerts() const { return w().follow.alerts; }
    bool following(const std::string& id) const { return is_following(w(), id); }
    // --- #102 compare two staff of the same kind, as your club sees them ({"error"} for different kinds)
    OJson compare(const std::string& a, const std::string& b) const { return compare_staff(w(), a, b, team_); }
    // --- #86 the Transaction log with its filters (a team page's Transactions tab: f.team = the club), the summary for
    // two clubs, and the trade screen's line ("3 trades with this GM, you won 1, he won 2")
    std::vector<TxRow> transactions(TxFilter f) const { f.viewer = team_; return transaction_rows(w(), f); }
    TradeSummary trades_summary(const std::string& a, const std::string& b) const { return trade_summary(w(), a, b); }
    std::string trade_history_line(const std::string& them) const { return trade_screen_line(w(), team_, them); }
    // --- #118 the news through your filters (remembered: journalled), the headline spots, search
    std::vector<NewsRow> news(std::size_t max = 400) const { return news_feed(w(), w().newsPrefs, max); }
    std::vector<NewsRow> headlines(int sinceDay, std::size_t max) const { return headline_news(w(), w().newsPrefs, sinceDay, max); }
    const NewsPrefs& news_prefs() const { return w().newsPrefs; }
    std::string set_news_filters(const NewsPrefs& p);           // the filters (the muting stays as set)
    std::string reset_news();                                    // Reset: show everything (the muting stays)
    std::string mute_headlines(const std::vector<std::string>& groups); // "Keep out of my headlines"
    std::vector<SearchHit> search(const std::string& q) const { return news_search(w(), q, team_); }

    // --- the game plan
    const PlanChoice& plan_choice() const { return plan_; }
    std::string set_plan(const PlanChoice& c);           // "" or why not (values out of range)
    const std::vector<PlanRecord>& plan_records() const { return planRecords_; } // your games' plans, oldest first
    // --- #14 B8 game-day advice: your director of analytics at a decision in your live game (kind: fourth | two |
    // timeout); not available without a director, with the setting off, or when it isn't a decision point. The
    // setting is yours and changes nothing in the league, so it isn't journaled.
    Advice advice(const AnSituation& s, const std::string& kind) const { return game_day_advice(w(), team_, s, kind); }
    bool advice_on() const { return w().analytics.adviceOn; }
    void set_advice_on(bool on) { w().analytics.adviceOn = on; }
    // A game played outside the engine: its box score goes in the journal, so a load replays it as played; with what
    // the booth told that game for the season (booth plan 4a: World::boothSaid's keys, applied again on the replay).
    void record_played(const SimBoxScore& box, const std::vector<std::string>& boothSaid = {});
    std::size_t journal_size() const { return journal_.size(); }
    std::uint64_t fingerprint() const;  // every player's team, status and ratings, the day and the log length

private:
    friend struct SessionSnapshot; // M1 saves (save.cpp)
    struct LoadTag {};
    GameSession(const SessionOptions& opt, const DataDir& dir, LoadTag); // a load fills it (save.cpp)
    void wire();                         // the engine and the World's hooks into this session
    void journal(Json entry);
    Stop run_days(int endDay);           // advance()'s loop; endDay >= 0: a replay, stop exactly there
    void after_day();                    // to-dos, expiring offers, the staff log
    void new_year_if_due();
    bool gate(World& w, const TradeProposal& t);
    bool gate3(World& w, const ThreeTeamDeal& d);
    void add_todo(TodoItem item);
    std::string resolve_offer(TradeOffer& o, bool accept, const std::string& who);
    void note(const std::string& text);
    // the staff pop-up (staff_moves.cpp)
    struct StaffDeadline {
        std::string area, title;
        bool wall = false;
        std::function<void(World&)> run;           // the staff's move for your club (on a copy: the preview; for real: the fix)
        std::function<bool(const World&)> still;   // a wall: still needed (Continue holds while true)
        bool viaEngine = false;                    // the fix lets today's engine run make the moves (run is the preview only)
    };
    std::vector<StaffDeadline> deadlines_on(int day) const; // the staff moves due on `day` for your club
    std::vector<std::string> staff_preview(const std::string& area, const std::function<void(World&)>& run);
    Stop staff_stop(int day) const;      // stop_on's part: a pop-up due that day, or a wall still held
    Stop staff_check(bool continuing);   // raise today's pop-ups; Continue past the open ones (walls hold)
    void staff_ask(const std::string& area, const std::string& line, const std::string& fix); // World::staffAsk: a held move the engine would make
    std::string staff_fix(TodoItem& t, const std::string& who);
    Stop fast_forward_staff(int day);
    std::map<std::string, int> oneTime_; // area -> the day its one-time staff fix covers (the engine's held moves go through)
    bool previewing_ = false;            // a pop-up's preview runs on a copy (the session's hooks do nothing)
    mutable std::vector<std::string> proposal_; // actives_proposal's cache (a copy's elevations): the day and log it read
    mutable int proposalDay_ = -1;
    mutable std::size_t proposalLog_ = 0;

    SessionOptions opt_;
    DataDir dir_;
    std::unique_ptr<Franchise> fr_;
    SimEngine engine_;
    std::string team_;
    Stop stop_;
    std::vector<TodoItem> todos_;
    std::vector<TradeOffer> offers_;
    std::vector<StaffNote> staffLog_;
    // M3: the world log's ranges your commands wrote (not the staff log); the open one runs until the staff next act
    std::vector<std::pair<std::size_t, std::size_t>> userLog_;
    bool userOpen_ = false;
    void staff_runs();
    bool yours(std::size_t logIndex);
    std::set<std::string> delegated_;
    std::set<std::string> coverKept_;
    std::string seatTeam_;               // the club whose seat you held when last checked ("" out of work)
    bool keepDepth_ = true, keepActives_ = true; // your chart and 48 preferences, carried to a new club    // IR calls you answered "keep" (by key): not asked again for that injury
    std::set<std::string> hurt_;         // your players already reported hurt
    std::size_t logCursor_ = 0;          // transactions already read for the staff log
    std::size_t timelineCursor_ = 0;     // #17: league timeline events already turned into FYIs
    std::size_t followCursor_ = 0;       // #101: follow alerts already turned into FYIs
    int holesSeen_ = 0;                  // your chart's holes at the last check (a to-do when they grow)
    int floorSeason_ = -1;               // #17: the league year whose cash-floor check has run
    int nextTodo_ = 1, nextOffer_ = 1;
    bool userTrade_ = false;             // a trade you made or accepted is executing (the gate lets it through)
    Json journal_ = Json::array();       // every command since the league began (save and load)
    bool replaying_ = false;             // load is replaying the journal (nothing is journalled twice)
    int replayEnd_ = -1;                 // load: the day the command being replayed ended on
    const std::atomic<bool>* cancel_ = nullptr; // load: set, the replay stops (the game closing)
    bool cancelled() const { return cancel_ && cancel_->load(); }
    std::map<std::string, SimBoxScore> played_; // load: games played outside the engine, by game id
    std::map<std::string, std::vector<std::string>> playedSaid_; // load: the booth's season memory from those games
    PlanChoice plan_;                    // your game plan (unset parts: the staff's)
    std::vector<PlanRecord> planRecords_;
    struct FaBid { int season = 0; bool done = false; };
    std::map<std::string, FaBid> faBids_; // players you took over in free agency
    std::vector<std::string> faOutcomes_;
    void fa_check_bids();
    void apply_plan(int week);           // World::planHook
    bool draft_rounds_today(int& first, int& last) const;
    std::string run_draft(const std::function<bool(const DraftPick&)>& stop);
};

// M1 saves: the saved World fields where two Worlds differ (tests: a loaded game against the one it was saved from)
std::vector<std::string> snapshot_diff(World& a, World& b);
// Each World field's bytes in a save, largest first (what a save is made of)
std::vector<std::pair<std::string, std::size_t>> snapshot_sizes(World& w);
// The save schema this build writes and reads (a hash of every saved struct's fields)
const char* save_schema();

// M6: a hash of a session's World (save.cpp): the speed pass's check that a change leaves the same seed making the
// same league.
std::uint64_t world_digest(GameSession& s);

} // namespace fmgmt
