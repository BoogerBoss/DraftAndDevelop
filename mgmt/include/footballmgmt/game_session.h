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

#include "footballmgmt/analytics.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/trades.h"

namespace fmgmt {

enum class StopKind { None, Start, MondayRecap, Saturday, GameDay, FreeAgency, Draft, Cutdown, TradeDeadline, Playoffs, SeasonOver, Expiring, JobMarket };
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
    std::string kind;            // trade_offer | injury | roster
    std::string text, recommendation;
    std::string playerId;
    bool decision = false;
    int offerId = -1;            // a trade offer's id (kind trade_offer)
    int created = 0, expires = -1; // days; at `expires` the staff decide
    bool open = true;
    std::string outcome;         // what happened to it
};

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

    // --- the flow
    const Stop& stop() const { return stop_; }          // where you are now (today is the stop's day, not yet played)
    Stop next_stop() const;                             // where Continue will pause
    std::string next_stop_line() const;                 // "Next stop: Sun Sep 12, game day vs Chicago · 6 days"
    std::vector<std::string> next_stop_detail() const;  // what will be simmed on the way
    Stop advance();                                     // Continue: sims to the next stop
    Stop fast_forward(int day);                         // sims straight to `day` (or the first stop on / after it); staff decide everything
    // The stop a day would be (lookahead: a Saturday counts only if a decision is open now). None if no stop.
    Stop stop_on(int day, bool lookahead) const;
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
    std::string job_interest(const std::string& team);
    std::string job_answer_interview(int interviewId, const std::map<std::string, std::string>& answers);
    std::string job_accept(int offerId, long long salary = 0); // hired: the session's team becomes your new club
    std::string job_decline(int offerId);                      // your last offer: the game asks first (just_hired_question)
    std::string job_sit_out(bool out);
    std::string retire();                                      // #100: the send-off; your legacy page becomes final
    // --- #119 / #100 pages
    OJson hall_of_fame() const;                                // the almanac: every class, every vote's public ballots
    OJson legacy(const std::string& id = "you") const;         // a legacy page (you, or any executive)

    // --- what happened
    const std::vector<TodoItem>& todos() const { return todos_; }
    int open_decisions() const;
    int open_todos() const;
    const std::vector<TradeOffer>& offers() const { return offers_; }
    const std::vector<StaffNote>& staff_log() const { return staffLog_; }
    // Your latest game (regular season), nullptr before the first.
    const GameResult* last_game() const;
    // Your next scheduled regular-season game (week, opponent, home); week 0 = none left.
    struct NextGame { int week = 0, day = 0; std::string opponent; bool home = false; };
    NextGame next_game() const;
    // The standings as of today (the World keeps them only at season end).
    Standings standings_now() const;

    // --- commands (each returns "" when done, else why not)
    std::string set_depth(const std::string& package, const std::string& slot, const std::string& playerId);
    std::string clear_depth(const std::string& package, const std::string& slot);
    std::string move_depth(const std::string& package, const std::string& slot, int from, int to); // reorder within a slot's list
    std::string sign_free_agent(const std::string& playerId);
    std::string release(const std::string& playerId);
    std::string accept_offer(int offerId);
    std::string reject_offer(int offerId);
    // Proposes a trade from your team (proposal.from is set to yours); the other GM answers now.
    TradeValuation propose_trade(TradeProposal proposal, std::string& result);
    std::string todo_accept(int itemId);   // the staff's recommendation (an FYI: dismiss)
    std::string todo_delegate(int itemId); // the staff handle this item and every later one of its kind
    const std::set<std::string>& delegated() const { return delegated_; }

    // --- save and load (the prototype's saves). Management can't write a World out yet, so a save is the league's
    // options plus every command since (the session's journal), and loading replays them: one seed and the same
    // commands make the same league. Games played outside the engine (the 3D match) go in as their box scores. A save
    // checks itself on load (the day, the transaction count and a fingerprint of every player must come out the same)
    // and says so if the code has changed under it. Loading takes as long as simming the same days did.
    std::string save(const std::string& path) const; // "" or why not
    // The loaded session, or null with `error` set. `day`, if given, follows the replay (the day it has reached).
    static std::unique_ptr<GameSession> load(const std::string& path, std::string& error, const DataDir& dir = DataDir(),
                                             std::atomic<int>* day = nullptr);
    static SaveInfo peek(const std::string& path);

    // --- expiring contracts (#40 A2; the Expiring contracts stop, the day before the negotiating window)
    std::vector<ExpiringChoice> expiring() const { return expiring_contracts(w(), team_); } // with the staff's word
    std::string decide_expiring_contract(const std::string& playerId, const std::string& choice); // re-sign | tag | tender | let walk
    int expiring_use_staff();                           // every undecided one takes the staff's word; how many

    // --- negotiation (Topic 3 #24-29, #45): extensions and re-signings with your own players
    Ask ask(const std::string& playerId, const std::vector<std::string>& promises = {}) const; // what he asks you for
    NegotiationResult check_offer(const std::string& playerId, const Offer& o) const;         // would he sign? (nothing happens)
    NegotiationResult offer_extension(const std::string& playerId, const Offer& o);            // he signs if he accepts (journalled)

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
    // A game played outside the engine: its box score goes in the journal, so a load replays it as played.
    void record_played(const SimBoxScore& box);
    std::size_t journal_size() const { return journal_.size(); }
    std::uint64_t fingerprint() const;  // every player's team, status and ratings, the day and the log length

private:
    void journal(Json entry);
    Stop run_days(int endDay);           // advance()'s loop; endDay >= 0: a replay, stop exactly there
    void after_day();                    // to-dos, expiring offers, the staff log
    void new_year_if_due();
    bool gate(World& w, const TradeProposal& t);
    bool gate3(World& w, const ThreeTeamDeal& d);
    void add_todo(TodoItem item);
    std::string resolve_offer(TradeOffer& o, bool accept, const std::string& who);
    void note(const std::string& text);

    SessionOptions opt_;
    DataDir dir_;
    std::unique_ptr<Franchise> fr_;
    SimEngine engine_;
    std::string team_;
    Stop stop_;
    std::vector<TodoItem> todos_;
    std::vector<TradeOffer> offers_;
    std::vector<StaffNote> staffLog_;
    std::set<std::string> delegated_;
    std::set<std::string> hurt_;         // your players already reported hurt
    std::size_t logCursor_ = 0;          // transactions already read for the staff log
    int nextTodo_ = 1, nextOffer_ = 1;
    bool userTrade_ = false;             // a trade you made or accepted is executing (the gate lets it through)
    Json journal_ = Json::array();       // every command since the league began (save and load)
    bool replaying_ = false;             // load is replaying the journal (nothing is journalled twice)
    int replayEnd_ = -1;                 // load: the day the command being replayed ended on
    std::map<std::string, SimBoxScore> played_; // load: games played outside the engine, by game id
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

} // namespace fmgmt
