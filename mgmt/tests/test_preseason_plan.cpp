// The Preseason plan and one continuous depth chart (Rob 2026-12-07).
// The plan: a stop on the offseason programme's first day; you book joint practices and preseason games with whoever
// you want, then the head coaches book the rest. The chart: every club's from league creation; head coaches' charts
// follow every move; yours keeps your order and a player who leaves leaves a hole, until you fill it or hand the chart
// over; holes hold Continue at the first preseason game.
#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {
int games_of(const World& w, const std::string& team)
{
    int n = 0;
    for (const auto& g : w.preseason) n += g.home == team || g.away == team;
    return n;
}
const PreseasonGame* game_in(const World& w, const std::string& team, int week)
{
    for (const auto& g : w.preseason)
        if (g.week == week && (g.home == team || g.away == team)) return &g;
    return nullptr;
}
} // namespace

TEST_CASE("Preseason plan: you book whoever you want, the head coaches book the rest, then it closes")
{
    Franchise f(DataDir(), {"default-32", 2031});
    World& w = f.w();
    const int day = preseason_plan_day(w);
    f.run_until(day); // the plan's stop: the day hasn't run yet
    REQUIRE(preseason_plan_open(w));
    const std::string me = w.L.teams[0].id;
    // a coach who won't work with yours still practises with you when you book it
    std::string partner;
    for (const auto& t : w.L.teams)
        if (t.id != me && head_coach_relation(w, me, t.id) == "hostile") { partner = t.id; break; }
    if (partner.empty()) partner = w.L.teams[9].id;
    CHECK(preseason_book_joint(w, me, partner, true) == "");
    CHECK_FALSE(w.teams.at(me).jointDelegated);
    // two games of your choosing: a division rival at home in week 1, someone far away on the road in week 3
    std::string rival;
    for (const auto& t : w.L.teams)
        if (t.id != me && t.id != partner && w.L.same_division(me, t.id)) { rival = t.id; break; }
    REQUIRE(!rival.empty());
    const std::string far = w.L.teams[31].id;
    CHECK(preseason_book_game(w, me, 1, rival, true) == "");
    CHECK(preseason_book_game(w, me, 3, far, false) == "");
    CHECK(preseason_book_game(w, me, 1, w.L.teams[5].id, true) != ""); // you already play in week 1
    CHECK(preseason_book_game(w, me, 2, rival, true) != "");             // no rematch
    CHECK(preseason_book_game(w, w.L.teams[5].id, 3, far, true) != ""); // they're booked that week
    // the day runs: the head coaches book everything else
    f.run_until(day + 1);
    CHECK_FALSE(preseason_plan_open(w));
    CHECK(preseason_book_game(w, me, 2, w.L.teams[6].id, true) != "");
    const int count = static_cast<int>(w.year.preseasonGames.size());
    for (const auto& t : w.L.teams) CHECK(games_of(w, t.id) == count);
    const PreseasonGame* g1 = game_in(w, me, 1);
    const PreseasonGame* g3 = game_in(w, me, 3);
    REQUIRE(g1);
    REQUIRE(g3);
    CHECK((g1->home == me && g1->away == rival && g1->picked));
    CHECK((g3->home == far && g3->away == me && g3->picked));
    // you booked your joint practice, so the head coach added none
    REQUIRE(w.teams.at(me).joint.size() == 1);
    CHECK(w.teams.at(me).joint.front().partner == partner);
    // the joint practices and games survive to camp, and the games are played
    f.run_until(w.year.preseasonGames.back() + 1);
    REQUIRE(w.teams.at(me).joint.size() == 1);
    for (const auto& g : w.preseason) CHECK(g.played);
}

TEST_CASE("Preseason plan: no joint practices means none; handing it back clears your picks")
{
    Franchise f(DataDir(), {"default-32", 2032});
    World& w = f.w();
    const int day = preseason_plan_day(w);
    f.run_until(day);
    const std::string a = w.L.teams[0].id, b = w.L.teams[1].id;
    CHECK(preseason_no_joint(w, a) == "");
    CHECK(preseason_book_game(w, b, 2, w.L.teams[20].id, true) == "");
    CHECK(preseason_delegate(w, b) == "");
    CHECK(w.preseason.empty());
    f.run_until(day + 1);
    CHECK(w.teams.at(a).joint.empty()); // no club booked a joint practice with a team that said none
    CHECK(games_of(w, a) == static_cast<int>(w.year.preseasonGames.size()));
    for (const auto& g : w.preseason) CHECK_FALSE(g.picked);
}

TEST_CASE("Depth chart: every club has one from league creation; a head coach's follows every move")
{
    Franchise f(DataDir(), {"default-32", 2033});
    World& w = f.w();
    for (const auto& t : w.L.teams) CHECK(depth_holes(w, t.id).empty());
    f.run_until(w.year.start + 60); // the offseason
    const std::string team = w.L.teams[4].id;
    const std::string qb = w.teams.at(team).depth.chart.at("base_off").at("QB").front();
    REQUIRE(!qb.empty());
    REQUIRE(release_player(w, team, qb, "test").empty());
    f.run_until(w.today + 1);
    CHECK(w.teams.at(team).depth.chart.at("base_off").at("QB").front() != qb);
    CHECK(depth_holes(w, team).empty());
    // no starter changes counted before the regular season
    CHECK((w.depthAutoChanges.count(w.year.season) == 0 || w.depthAutoChanges.at(w.year.season).empty()));
}

TEST_CASE("Depth chart: yours keeps your order; a player who leaves leaves a hole the game covers for that day only")
{
    Franchise f(DataDir(), {"default-32", 2034});
    World& w = f.w();
    const std::string me = w.L.teams[0].id;
    w.teams.at(me).depth.owned = true;
    f.run_until(w.year.start + 60);
    auto& qbs = w.teams.at(me).depth.chart.at("base_off").at("QB");
    REQUIRE(qbs.size() >= 2);
    const std::string starter = qbs[0], backup = qbs[1];
    REQUIRE(release_player(w, me, starter, "test").empty());
    f.run_until(w.today + 1);
    const auto& after = w.teams.at(me).depth.chart.at("base_off").at("QB");
    REQUIRE(after.size() >= 2);
    CHECK(after[0].empty()); // a blank spot, not the backup moved up
    CHECK(after[1] == backup);
    const auto holes = depth_holes(w, me);
    CHECK(std::find(holes.begin(), holes.end(), std::make_pair(std::string("base_off"), std::string("QB"))) != holes.end());
    // a game day: the head coach covers the hole; afterwards your chart is back with its hole
    {
        GameDayCharts g(w);
        build_depth_chart(w, me);
        CHECK(!w.teams.at(me).depth.chart.at("base_off").at("QB").front().empty());
    }
    CHECK(w.teams.at(me).depth.chart.at("base_off").at("QB").front().empty());
    // you fill it: the backup to the top (he leaves his old place blank)
    CHECK(depth_place(w, me, "base_off", "QB", 0, backup) == "");
    CHECK(w.teams.at(me).depth.chart.at("base_off").at("QB").front() == backup);
    // a new signing isn't on your chart until you put him there
    f.run_until(w.today + 3);
    CHECK(w.teams.at(me).depth.chart.at("base_off").at("QB").front() == backup);
    // hand it to the head coach: no holes
    depth_delegate(w, me, true);
    CHECK_FALSE(w.teams.at(me).depth.owned);
    CHECK(depth_holes(w, me).empty());
}

TEST_CASE("Depth chart: holes hold Continue at the first preseason game until filled or handed over [slow]")
{
    SessionOptions o;
    o.seed = 2035;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    REQUIRE(w.teams.at(s.team()).depth.owned);
    // the Preseason plan stops Continue on the offseason programme's first day
    Stop st;
    for (int i = 0; i < 40 && st.kind != StopKind::PreseasonPlan; ++i) st = s.advance();
    REQUIRE(st.kind == StopKind::PreseasonPlan);
    CHECK(s.preseason_book_game(2, w.L.teams[12].id, true) == "");
    // open a hole: release your starting centre
    const std::string c = w.teams.at(s.team()).depth.chart.at("base_off").at("C").front();
    REQUIRE(s.release(c).empty());
    for (int i = 0; i < 200 && st.kind != StopKind::DepthChart; ++i) {
        st = s.advance();
        for (const auto& t : s.todos())
            if (t.open && t.kind != "depth_holes") s.todo_accept(t.id);
    }
    REQUIRE(st.kind == StopKind::DepthChart);
    const int held = w.today;
    CHECK(held == w.year.preseasonGames.front());
    st = s.advance(); // held: the day doesn't move
    CHECK(w.today == held);
    CHECK(st.kind == StopKind::DepthChart);
    CHECK(s.delegate_depth(true) == "");
    st = s.advance();
    CHECK(w.today > held);
    const PreseasonGame* g2 = preseason_game_of(w, s.team(), 2);
    REQUIRE(g2);
    CHECK((g2->home == s.team() && g2->away == w.L.teams[12].id));
}

TEST_CASE("Game-day check-in: the doctor's report is in, Continue holds for your 48, a save replays it; handed over, no hold [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2036;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    REQUIRE(w.teams.at(s.team()).activesOwned);
    CHECK(s.delegate_depth(true) == ""); // (the chart's holes are the other test's)
    Stop st;
    for (int i = 0; i < 400 && st.kind != StopKind::CheckIn; ++i) {
        st = s.advance();
        for (const auto& t : s.todos())
            if (t.open && t.kind != "actives") s.todo_accept(t.id);
    }
    REQUIRE(st.kind == StopKind::CheckIn);
    const int held = w.today;
    const int heldWeek = game_week_today(w);
    CHECK(heldWeek > 0);
    CHECK(w.morningDay == held); // the morning ran: this week's report is in
    const auto& reps = w.teams.at(s.team()).injuryReports;
    REQUIRE(!reps.empty());
    CHECK(reps.back().week == game_week_today(w));
    CHECK(s.actives_due());
    st = s.advance(); // held
    CHECK(w.today == held);
    CHECK(st.kind == StopKind::CheckIn);
    // the staff's 48; a man ruled Out can't dress; too many can't either
    auto mine = s.actives_proposal();
    REQUIRE(mine.size() >= 46);
    for (const auto& l : reps.back().lines)
        if (l.designation == "Out") {
            auto with = mine;
            with.back() = l.playerId;
            CHECK(s.set_actives(with) != "");
            break;
        }
    auto tooMany = mine;
    for (const Player* p : w.on_team(s.team(), Status::Roster))
        if (std::find(tooMany.begin(), tooMany.end(), p->id) == tooMany.end() && !w.injured(*p)) tooMany.push_back(p->id);
    if (tooMany.size() > 48) CHECK(s.set_actives(tooMany) != "");
    // one less than the staff's: 47 dress
    mine.pop_back();
    CHECK(s.set_actives(mine) == "");
    CHECK_FALSE(s.actives_due());
    CHECK(w.teams.at(s.team()).activesDay == held);
    // a save replays the check-in
    const std::string path = (std::filesystem::temp_directory_path() / "fsim_checkin.json").string();
    REQUIRE(s.save(path).empty());
    std::string err;
    auto l = GameSession::load(path, err);
    REQUIRE_MESSAGE(l, err);
    CHECK(l->fingerprint() == s.fingerprint());
    CHECK(l->w().teams.at(s.team()).actives == w.teams.at(s.team()).actives);
    st = s.advance();
    l->advance();
    CHECK(w.today > held);
    CHECK(l->fingerprint() == s.fingerprint());
    // handed to the head coach: the next game day passes without a check-in
    CHECK(s.delegate_actives(true) == "");
    const int next = w.year.weekGames[static_cast<std::size_t>(std::min<int>(static_cast<int>(w.year.weekGames.size()) - 1, heldWeek))];
    bool checkIn = false;
    for (int i = 0; i < 40 && w.today <= next; ++i) {
        st = s.advance();
        checkIn = checkIn || st.kind == StopKind::CheckIn;
        for (const auto& t : s.todos())
            if (t.open) s.todo_accept(t.id);
    }
    CHECK_FALSE(checkIn);
}
