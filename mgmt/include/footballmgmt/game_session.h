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
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/franchise.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/trades.h"

namespace fmgmt {

enum class StopKind { None, Start, MondayRecap, Saturday, GameDay, FreeAgency, Draft, Cutdown, TradeDeadline, Playoffs, SeasonOver };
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

private:
    void after_day();                    // to-dos, expiring offers, the staff log
    void new_year_if_due();
    bool gate(World& w, const TradeProposal& t);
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
};

} // namespace fmgmt
