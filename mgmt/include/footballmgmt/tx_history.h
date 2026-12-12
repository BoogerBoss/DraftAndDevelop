#pragma once

// #86 trade history between teams (docs/design/proposals/86-trade-history.md, approved 2026-12-01; data
// league/transactions.json). No new list: the existing Transaction log (World::log, one shared table, each row with its
// kind and other team) gains filters, and each team page's Transactions tab is that log opened on the club.
//   - Filters: by type (trades, signings, re-signings and extensions, tags, releases, waiver claims, practice-squad
//     moves, IR, draft picks, staff hires and firings), by the other team (trades, claims, players signed from or lost
//     to a club), by GM (the head of football in the seat that day), by season, and picks only. Kinds in no type are a
//     club's own business: only your own club's log shows them ("other").
//   - Trade rows: one row a deal (its players and picks fold in): what each side gave, the GMs who made it, #72's
//     signing grades and the hindsight grade per side with the winner picked out (running until the deal is over).
//   - Two clubs: a summary line (trades made, who came out ahead by hindsight, the record against the other club's
//     current GM: "4 trades with Dale Ruiz: he's won 3"), and the same history in one line on the trade screen.
//   - Point 3: a settled trade feeds the GMs' tie (#5/#63), by odds: clearly lopsided (about two letter grades apart),
//     the losing GM is likelier to drop a step with the winner's and asks a little more in their next talks ("not
//     again", fading over about three seasons); an even trade that worked for both nudges both ties up. AI GMs read
//     their history with each other the same way. Your own feelings are yours: nothing stops you trading with anyone.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct TxFilter {
    std::string team;        // the club ("" = league-wide)
    std::string type;        // a type id (transactions.json), "other" (your club's kinds in no type), "" = every type
    std::string other;       // the other team ("" = any)
    std::string gm;          // "you" or a staff id: rows his club made while he held its seat ("" = anyone)
    int season = -1;         // a league year (-1 = all)
    bool picksOnly = false;
    std::string viewer;      // your team (its own kinds in no type show on its log)
    std::size_t max = 400;   // newest first, at most this many rows
};

struct TradeSide {
    std::string team, gm;                 // gm: the head of football in the seat that day ("you" or a staff id)
    std::vector<std::string> players, picks; // what this side gave
    std::vector<std::string> signing;     // #72's signing grades: staff, media, fans
    std::string hindsight;                // the whole-deal grade ("" until a season is graded)
    bool settled = false;                 // the deal is over (the grade is final)
};

struct TxRow {
    int day = 0, season = 0;
    std::string team, other, kind, type, playerId, line;
    bool trade = false;                   // a deal row (sides filled)
    std::vector<TradeSide> sides;         // [0] the team that proposed it, [1] its partner
    std::string winner;                   // by hindsight: a team id, "even", or "" (not graded yet)
};

struct TxType { std::string id, label; };
std::vector<TxType> tx_types(const World& w);
std::string tx_type_of(const World& w, const std::string& kind); // "" = in no type (private)
int season_of_day(const World& w, int day);
// The head of football in a club's seat on a day ("you" or a staff id; "" unknown).
std::string seat_holder_on(const World& w, const std::string& team, int day);
std::string holder_name(const World& w, const std::string& holder); // "Dale Ruiz", your name for "you"

// The log, filtered, newest first.
std::vector<TxRow> transaction_rows(const World& w, const TxFilter& f);
// Every trade between two clubs as deal rows (newest first).
std::vector<TxRow> trades_between(const World& w, const std::string& a, const std::string& b);

// The summary when the log is filtered to trades between two clubs.
struct TradeSummary {
    int trades = 0, aAhead = 0, bAhead = 0, even = 0, open = 0; // open: not graded yet
    std::string bGm;                  // b's current head of football
    int withGm = 0, gmWon = 0, gmLost = 0; // trades a made with him (whoever sat in a's chair)
    std::string line;                 // "6 trades: Harbor ahead in 3, Ridgeport in 2, 1 even. 4 trades with Dale Ruiz: he's won 3"
};
TradeSummary trade_summary(const World& w, const std::string& a, const std::string& b);
// The trade screen's line under their name: "3 trades with this GM, you won 1, he won 2" ("" with none).
std::string trade_screen_line(const World& w, const std::string& mine, const std::string& them);

// Point 3, at season end after #72's grades: each newly settled trade judged once (ties, the burned GM's ask).
void trade_history_season_end(World& w);
// The "not again" ask: added to the answering club's acceptance margin against `other` (0 with no burn).
double trade_history_margin(const World& w, const std::string& answering, const std::string& other);

} // namespace fmgmt
