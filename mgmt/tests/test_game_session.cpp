// The game session (ui-prototype milestone 3): stops, the next-stop line, to-dos and commands.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {

SessionOptions opts(std::uint64_t seed, bool sim = true)
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    o.simGames = sim;
    return o;
}

// Continue until a stop of this kind, taking the staff's 48 at each game-day check-in and handing a chart with holes
// to the head coach (other to-dos are left alone). Bounded: a hold that never clears fails the test
// instead of looping (an unbounded loop here once ate the machine's memory, 2026-12-08).
void reach(GameSession& s, StopKind kind, int maxStops = 400)
{
    for (int i = 0; i < maxStops && s.stop().kind != kind; ++i) {
        const Stop st = s.advance();
        if (st.kind == StopKind::DepthChart) s.delegate_depth(true);
        for (const auto& t : s.todos())
            if (t.open && t.kind == "actives") s.todo_accept(t.id);
    }
    REQUIRE_MESSAGE(s.stop().kind == kind, "never reached " << std::string(to_string(kind)) << "; held at " << s.stop().label);
}

} // namespace

TEST_CASE("game session: a league year stops at every default and hard stop, and nowhere else [slow]")
{
    GameSession s(opts(7201));
    const World& w = s.w();
    const int season = w.year.season;
    std::set<StopKind> kinds;
    std::set<int> hardDays;
    for (int d = w.today + 1; d < w.year.nextStart; ++d)
        if (s.stop_on(d, false).hard) hardDays.insert(d);
    int stops = 0;
    std::set<int> visited;
    while (s.w().year.season == season && stops < 200) {
        const Stop predicted = s.next_stop();
        const Stop got = s.advance();
        ++stops;
        CHECK(got.day == s.w().today);
        CHECK(got.kind != StopKind::None);
        // Continue never runs past a hard stop
        visited.insert(got.day);
        if (s.w().year.season == season)
            for (int d : hardDays)
                if (d <= got.day) CHECK_MESSAGE(visited.count(d), "skipped the hard stop on " << date_label(d));
        // the next-stop box said where it would pause (no decision appeared on the way)
        if (got.kind != StopKind::Saturday && s.open_decisions() == 0) CHECK(predicted.day == got.day);
        kinds.insert(got.kind);
        // keep decisions from piling up: take the staff's word
        for (const auto& t : s.todos())
            if (t.open) s.todo_accept(t.id);
        kinds.insert(s.stop().kind); // after the check-in's 48: game day
    }
    for (StopKind k : {StopKind::CheckIn})
        CHECK_MESSAGE(kinds.count(k), "never stopped at " << std::string(to_string(k)));
    for (StopKind k : {StopKind::FreeAgency, StopKind::Draft, StopKind::Cutdown, StopKind::GameDay, StopKind::MondayRecap, StopKind::TradeDeadline, StopKind::Playoffs})
        CHECK_MESSAGE(kinds.count(k), "never stopped at " << std::string(to_string(k)));
    // a regular season is 3 stops a week or so, not one a day
    CHECK(stops < 3 * static_cast<int>(w.year.weekGames.size()) + 15);
    CHECK(s.w().history.size() >= 1);
}

TEST_CASE("game session: the sim plays the games; the placeholder stays available [slow]")
{
    GameSession sim(opts(7202, true));
    GameSession ph(opts(7202, false));
    for (GameSession* s : {&sim, &ph})
        reach(*s, StopKind::MondayRecap);
    CHECK(sim.engine().gamesPlayed > 0);
    CHECK(ph.engine().gamesPlayed == 0);
    REQUIRE(sim.last_game());
    CHECK(sim.engine().box(sim.last_game()->gameId) != nullptr);
    CHECK(!ph.w().season.results.empty());
}

TEST_CASE("game session: commands - depth chart, sign and release")
{
    GameSession s(opts(7203, false));
    reach(s, StopKind::Cutdown); // the cut-down fills the market
    s.advance();
    World& w = s.w();
    const std::string me = s.team();
    build_depth_chart(w, me);
    // the depth chart: make the backup quarterback the starter
    const auto qbs = w.teams.at(me).depth.chart.at("base_off").at("QB");
    REQUIRE(qbs.size() >= 2);
    CHECK(s.move_depth("base_off", "QB", 1, 0) == "");
    CHECK(w.teams.at(me).depth.chart.at("base_off").at("QB").front() == qbs[1]);
    // release the worst player, then sign a free agent
    Player* worst = nullptr;
    for (Player* p : w.on_team(me, Status::Roster))
        if (!worst || p->overall < worst->overall) worst = p;
    REQUIRE(worst);
    const std::string cut = worst->id;
    CHECK(s.release(cut) == "");
    CHECK(w.player(cut)->teamId != me);
    std::string fa;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && (fa.empty() || p.overall < w.player(fa)->overall)) fa = p.id; // the cheapest: he fits under the cap
    REQUIRE(!fa.empty());
    const std::string err = s.sign_free_agent(fa);
    CHECK_MESSAGE(err == "", err);
    if (err.empty()) CHECK(w.player(fa)->teamId == me);
}

TEST_CASE("game session: a trade offer to you waits on the to-do list until you answer")
{
    GameSession s(opts(7204, false));
    World& w = s.w();
    const std::string me = s.team(), them = w.L.teams[1].id;
    auto best = [&](const std::string& team, const char* group) {
        Player* out = nullptr;
        for (Player* p : w.on_team(team, Status::Roster))
            if (p->group == group && (!out || p->overall > out->overall)) out = p;
        return out;
    };
    Player* mine = best(me, "WR");
    Player* theirs = best(them, "WR");
    REQUIRE(mine);
    REQUIRE(theirs);
    TradeProposal t;
    t.from = them;
    t.to = me;
    t.fromPlayers = {theirs->id};
    t.toPlayers = {mine->id};
    CHECK(execute_trade(w, t) == "held for the user"); // the AI's offer goes through the session's gate
    CHECK(mine->teamId == me);
    REQUIRE(s.offers().size() == 1);
    CHECK(s.open_decisions() == 1);
    const TodoItem& item = s.todos().back();
    CHECK(item.kind == "trade_offer");
    CHECK(item.decision);
    const std::string r = s.accept_offer(s.offers().back().id);
    CHECK_MESSAGE(r == "", r);
    if (r.empty()) {
        CHECK(w.player(mine->id)->teamId == them);
        CHECK(w.player(theirs->id)->teamId == me);
    }
    CHECK(s.open_decisions() == 0);
    // a second offer, delegated: the staff answer it at the end of the day
    TradeProposal t2;
    for (Player* a : w.on_team(them, Status::Roster)) {
        for (Player* b : w.on_team(me, Status::Roster))
            if (a->group == b->group && a->group != "QB" && check_trade(w, TradeProposal{them, me, {a->id}, {b->id}, {}, {}, {}, "player"}).empty()) {
                t2 = TradeProposal{them, me, {a->id}, {b->id}, {}, {}, {}, "player"};
                break;
            }
        if (!t2.from.empty()) break;
    }
    REQUIRE(!t2.from.empty());
    CHECK(execute_trade(w, t2) == "held for the user");
    CHECK(s.todo_delegate(s.todos().back().id) == "");
    CHECK(s.delegated().count("trade_offer"));
    s.advance(); // the day ends: the staff answer it
    CHECK(!s.offers().back().open);
}

TEST_CASE("game session: the next-stop line names the stop and the days to it")
{
    GameSession s(opts(7205, false));
    const Stop n = s.next_stop();
    REQUIRE(n.kind != StopKind::None);
    const std::string line = s.next_stop_line();
    CHECK(line.find("Next stop: ") == 0);
    CHECK(line.find(std::to_string(n.day - s.w().today) + " day") != std::string::npos);
    CHECK(!s.next_stop_detail().empty());
}
