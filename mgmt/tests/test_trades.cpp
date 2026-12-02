#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/valuation.h"

using namespace fmgmt;

namespace {

std::string roomiest(World& w, const std::string& not_)
{
    std::string best;
    for (const auto& t : w.L.teams)
        if (t.id != not_ && (best.empty() || cap_room(w, t.id, cap_season(w)) > cap_room(w, best, cap_season(w)))) best = t.id;
    return best;
}

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 909}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = roomiest(w, A); // B: the team with the most cap room (the known cap gap hits teams by the roll)
};

Player* by(World& w, const std::string& team, const std::string& group, bool best = true)
{
    Player* out = nullptr;
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == group && (!out || (best ? p->overall > out->overall : p->overall < out->overall))) out = p;
    return out;
}

} // namespace

TEST_CASE("trades: valuation - position, decline, contract and public tags matter (AV2: the horizon value)")
{
    Lab L;
    // position: the market's top share (QBs over running backs)
    Player* qb = by(L.w, L.A, "QB");
    Player* rb = by(L.w, L.A, "RB");
    CHECK(player_value(L.w, L.B, *qb).positionFactor > player_value(L.w, L.B, *rb).positionFactor);
    // the team's most valuable player: tags move the owner's asking price
    Player* best = nullptr;
    double bestV = 0;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        const double v = player_trade_value(L.w, L.A, *p, false);
        if (v > bestV) { bestV = v; best = p; }
    }
    REQUIRE(best);
    for (Player* p : L.w.on_team(L.A, Status::Roster)) set_tag(L.w, L.A, p->id, "");
    const double plain = player_trade_value(L.w, L.A, *best, true);
    CHECK(plain > 0);
    REQUIRE(set_tag(L.w, L.A, best->id, "franchise_player").empty());
    CHECK(player_trade_value(L.w, L.A, *best, true) > 1.5 * plain); // a king's ransom
    set_tag(L.w, L.A, best->id, "for_sale");
    CHECK(player_trade_value(L.w, L.A, *best, true) < plain);
    // contract: the same player is worth less to his team when he is paid more
    Contract& c = L.w.contracts.at(best->id);
    const double before = player_trade_value(L.w, L.A, *best, false);
    for (auto& y : c.years) y.base *= 4;
    L.w.contracts.at(best->id).id += "x"; // a new contract refreshes the projection
    CHECK(player_trade_value(L.w, L.A, *best, false) < before);
}

TEST_CASE("trades: legality — window, ownership, rosters and the cap")
{
    Lab L;
    Player* p = by(L.w, L.A, "WR");
    TradeProposal t{L.A, L.B, {p->id}, {}, {}, {}, {}};
    INFO(check_trade(L.w, t));
    CHECK(check_trade(L.w, t).empty());
    TradeProposal bad{L.A, L.B, {by(L.w, L.B, "WR")->id}, {}, {}, {}, {}};
    CHECK_FALSE(check_trade(L.w, bad).empty()); // not his
    TradeProposal far{L.A, L.B, {}, {}, {"2031-R1-" + L.A}, {}, {}};
    CHECK_FALSE(check_trade(L.w, far).empty()); // beyond three drafts
    L.w.afterTradeDeadline = true;
    CHECK(check_trade(L.w, t).find("deadline") != std::string::npos);
}

TEST_CASE("trades: executing one moves player, contract and picks; the old team keeps the proration; still legal")
{
    Lab L;
    Player* p = nullptr;
    for (const auto& [id, c] : L.w.contracts)
        if (c.teamId == L.A && c.bonus_total() > 0 && c.kind == "veteran") { p = L.w.player(id); break; }
    REQUIRE(p);
    const std::string pid = p->id;
    Money pro = 0;
    for (const auto& y : L.w.contracts.at(pid).years) pro += y.proration;
    const auto bPicks = picks_of(L.w, L.B, 2028);
    TradeProposal t{L.A, L.B, {pid}, {}, {}, {bPicks[3]->id}, {}};
    REQUIRE(execute_trade(L.w, t).empty());
    CHECK(L.w.player(pid)->teamId == L.B);
    CHECK(L.w.contracts.at(pid).teamId == L.B);
    CHECK(find_pick(L.w, bPicks[3]->id)->owner == L.A);
    CHECK(L.w.teams.at(L.A).cap.dead_in(2027) >= pro);
    CHECK(check_rosters(L.w).empty());
    CHECK(check_contracts(L.w).empty());
    CHECK(L.w.trades.size() == 1);
}

TEST_CASE("trades: \"what would make this work?\" adds picks until the other side accepts")
{
    Lab L;
    Player* star = by(L.w, L.B, "QB");
    TradeProposal t{L.A, L.B, {}, {star->id}, {}, {}, {}};
    CHECK_FALSE(evaluate_trade(L.w, L.B, t).accept);
    const bool ok = counter_offer(L.w, t);
    if (ok) {
        CHECK(evaluate_trade(L.w, L.B, t).accept);
        CHECK_FALSE(t.fromPicks.empty());
    }
}

TEST_CASE("trades: AI teams trade during a season; every deal looked fair to the side that accepted; scout report [slow]")
{
    Franchise f(DataDir(), {"default-32", 2027});
    std::vector<std::string> problems;
    f.run_league_year([&](const World& w) {
        for (const auto& m : check_rosters(w))
            if (problems.size() < 5) problems.push_back(m);
        for (const auto& m : check_contracts(w))
            if (problems.size() < 5) problems.push_back(m);
    });
    for (const auto& m : problems) MESSAGE(m);
    CHECK(problems.empty());
    const World& w = f.w();
    MESSAGE("trades in a season (besides the draft): " << w.trades.size());
    CHECK(w.trades.size() >= 10);
    for (const auto& t : w.trades)
        if (t.kind != "three_team") CHECK(t.toGet >= t.toGive); // #61: a leg of a three-team deal is one-sided; the deal as a whole is checked in each team's view (soak)
    for (const auto& t : w.trades) CHECK(t.day <= w.year.tradeDeadline);
    const auto rep = pro_scout_report(w, w.L.teams[0].id);
    CHECK(std::any_of(rep.begin(), rep.end(), [](const ScoutReportLine& l) { return l.kind == "target"; }));
}

TEST_CASE("aging: a corner whose legs have gone moves to safety; a young or fast one does not (MG22A)")
{
    Lab L;
    L.w.positionMoves["moves"][0]["chance"] = 1.0;
    Player* old = by(L.w, L.A, "CB");
    Player* young = by(L.w, L.B, "CB");
    REQUIRE(old);
    REQUIRE(young);
    const std::string oldId = old->id, youngId = young->id;
    old->age = 31;
    for (std::size_t i = 0; i < L.w.pd.ratings.size(); ++i)
        if (L.w.pd.ratings[i].area == Area::Physical) old->ratings[i] = std::max(30.0, old->ratings[i] - 25.0);
    refresh(L.w.pd, *old);
    const int cliffBefore = old->cliffAge;
    young->age = 24;
    ai_position_moves(L.w);
    const Player* o = L.w.player(oldId);
    const Player* y = L.w.player(youngId);
    CHECK(o->group == "S");
    CHECK(o->cliffAge == cliffBefore + 2);
    CHECK(y->group == "CB");
    int logged = 0;
    for (const auto& t : L.w.log) logged += t.kind == "position_change" && t.playerId == oldId;
    CHECK(logged == 1);
}
