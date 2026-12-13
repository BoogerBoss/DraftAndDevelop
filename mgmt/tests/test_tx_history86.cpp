// #86 trade history between teams (proposals/86-trade-history.md, approved 2026-12-01): the Transaction log's type and
// other-team filters, private kinds on your own club's log only, one row a deal with both sides, the two-club summary
// and the trade screen's line, and point 3 (a settled lopsided trade burns the loser's GM, by odds).
#include <doctest/doctest.h>

#include "footballmgmt/contract_grades.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/tx_history.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 8686}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id, C = w.L.teams[2].id;
    const Player* player_on(const std::string& team, int skip = 0) const
    {
        for (const auto& p : w.st.players)
            if (p.teamId == team && p.status == Status::Roster && skip-- <= 0) return &p;
        return nullptr;
    }
    // a one-for-one trade A <-> B, made as the engine makes it (TradeRecord, #72's grades for both sides)
    void trade()
    {
        TradeProposal t;
        t.from = A;
        t.to = B;
        t.fromPlayers = {player_on(A, 5)->id};
        t.toPlayers = {player_on(B, 5)->id};
        REQUIRE(execute_trade_leg(w, t).empty());
    }
};

} // namespace

TEST_CASE("#86 types: every type listed; public kinds sit in one; private ones in none")
{
    Lab L;
    const auto types = tx_types(L.w);
    CHECK(types.size() >= 9);
    CHECK(tx_type_of(L.w, "trade") == "trades");
    CHECK(tx_type_of(L.w, "sign") == "signings");
    CHECK(tx_type_of(L.w, "extension") == "resignings");
    CHECK(tx_type_of(L.w, "claim") == "waivers");
    CHECK(tx_type_of(L.w, "reserve_injured_reserve") == "ir");
    CHECK(tx_type_of(L.w, "staff_fired") == "staff");
    CHECK(tx_type_of(L.w, "staff_raise_request").empty());
    CHECK(tx_type_of(L.w, "promise").empty());
}

TEST_CASE("#86 filters: the club, the type, the other team; private kinds on your own log only")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    REQUIRE(p);
    L.w.log_tx(L.B, "claim", p->id, "", L.C);
    L.w.log_tx(L.B, "promise", p->id, "a starting role"); // B's own business
    TxFilter f;
    f.team = L.B;
    f.type = "waivers";
    auto rows = transaction_rows(L.w, f);
    REQUIRE_FALSE(rows.empty());
    CHECK(rows[0].kind == "claim");
    f.other = L.C;
    CHECK_FALSE(transaction_rows(L.w, f).empty());
    f.other = L.A;
    CHECK(transaction_rows(L.w, f).empty());
    // the private line: not on B's tab as A sees it, but on B's own log
    TxFilter g;
    g.team = L.B;
    g.viewer = L.A;
    for (const auto& r : transaction_rows(L.w, g)) CHECK(r.kind != "promise");
    g.viewer = L.B;
    bool seen = false;
    for (const auto& r : transaction_rows(L.w, g)) seen = seen || r.kind == "promise";
    CHECK(seen);
    g.type = "other";
    for (const auto& r : transaction_rows(L.w, g)) CHECK(tx_type_of(L.w, r.kind).empty());
    // the season filter
    TxFilter s;
    s.season = L.w.year.season;
    for (const auto& r : transaction_rows(L.w, s)) CHECK(r.season == L.w.year.season);
    s.season = L.w.year.season + 5;
    CHECK(transaction_rows(L.w, s).empty());
}

TEST_CASE("#86 a trade is one row with both sides; the summary and the trade screen's line")
{
    Lab L;
    L.trade();
    TxFilter f;
    f.team = L.A;
    f.type = "trades";
    f.other = L.B;
    auto rows = transaction_rows(L.w, f);
    REQUIRE(rows.size() == 1); // the players' own lines fold in
    const TxRow& r = rows[0];
    CHECK(r.trade);
    REQUIRE(r.sides.size() == 2);
    CHECK(r.sides[0].team == L.A);
    CHECK(r.sides[1].team == L.B);
    CHECK(r.sides[0].players.size() == 1);
    CHECK(r.sides[1].players.size() == 1);
    CHECK(r.sides[0].signing.size() == 3); // staff, media, fans
    CHECK(r.winner.empty());               // nothing graded yet
    // B's tab shows it too
    f.team = L.B;
    f.other = L.A;
    CHECK(transaction_rows(L.w, f).size() == 1);
    TradeSummary s = trade_summary(L.w, L.A, L.B);
    CHECK(s.trades == 1);
    CHECK(s.open == 1);
    CHECK(s.line.find("1 trade") == 0);
    CHECK(trade_summary(L.w, L.A, L.C).trades == 0);
    // settle it lopsided: A won
    for (auto& d : L.w.deals)
        if (d.kind == "trade" && d.day == L.w.today) {
            d.locked = true;
            d.final_ = d.team == L.A ? "A" : "D";
        }
    rows = transaction_rows(L.w, f);
    REQUIRE(rows.size() == 1);
    CHECK(rows[0].winner == L.A);
    s = trade_summary(L.w, L.A, L.B);
    CHECK(s.aAhead == 1);
    CHECK(s.bAhead == 0);
    // picks only: a player-for-player deal has none
    TxFilter p = f;
    p.picksOnly = true;
    CHECK(transaction_rows(L.w, p).empty());
    // point 3: judged once; the burn (by odds) raises B's ask of A, and only of A
    trade_history_season_end(L.w);
    CHECK(L.w.tradeHistory.settled == 1);
    CHECK(L.w.tradeHistory.lopsided == 1);
    trade_history_season_end(L.w);
    CHECK(L.w.tradeHistory.settled == 1);
    if (!L.w.tradeHistory.burns.empty()) {
        CHECK(trade_history_margin(L.w, L.B, L.A) > 0);
        CHECK(trade_history_margin(L.w, L.A, L.B) == 0);
        CHECK(trade_history_margin(L.w, L.B, L.C) == 0);
    }
}

TEST_CASE("#72/#86 a traded pick counts in the trade's hindsight as the player it was used on (fix 2026-12-12)")
{
    Lab L;
    // A trades a player to B for B's pick
    std::vector<DraftPick*> bp = picks_of(L.w, L.B);
    REQUIRE(!bp.empty());
    const std::string pickId = bp.front()->id;
    TradeProposal t;
    t.from = L.A;
    t.to = L.B;
    t.fromPlayers = {L.player_on(L.A, 5)->id};
    t.toPicks = {pickId};
    REQUIRE(execute_trade_leg(L.w, t).empty());
    const DealRecord* a = nullptr;
    for (const auto& d : L.w.deals)
        if (d.kind == "trade" && d.team == L.A) a = &d;
    REQUIRE(a);
    CHECK(a->picksIn == std::vector<std::string>{pickId});
    CHECK(a->picksOut.empty());
    // the pick is used on a player who then plays a full season for the club that drafted him
    Player* rookie = nullptr;
    for (auto& p : L.w.st.players)
        if (p.teamId == L.A && p.status == Status::Roster && p.id != t.fromPlayers.front()) { rookie = &p; break; }
    REQUIRE(rookie);
    for (auto& pk : L.w.picks)
        if (pk.id == pickId) pk.usedOn = rookie->id;
    const int s = L.w.year.season;
    const int games = std::max(1, static_cast<int>(L.w.year.weekGames.size()));
    SeasonLine& line = L.w.file(rookie->id).line(s, L.A);
    line.gamesActive = line.gamesOnPay = games;
    line.snaps = games;
    grades_season_end(L.w);
    for (const auto& d : L.w.deals)
        if (d.kind == "trade" && d.team == L.A) a = &d;
    CHECK(a->valueSum > 0); // before the fix the pick counted nothing: A's side read as all cost
}
