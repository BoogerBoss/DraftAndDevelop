// MG24: schemes as data, stock playbooks, scheme fit, the weekly game plan and tendency reading (Topic 4 A, P7).
#include <doctest/doctest.h>

#include <algorithm>
#include <map>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/schemes.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 4242}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

} // namespace

TEST_CASE("schemes: data loads; packages, roles and plays are consistent")
{
    Lab L;
    const SchemeData& S = L.w.schemes;
    CHECK(S.offence.size() >= 5);
    CHECK(S.defence.size() >= 3);
    CHECK(S.coverage.size() >= 3);
    for (const auto* list : {&S.offence, &S.defence})
        for (const auto& s : *list) {
            CHECK(s.playbook.size() >= 5);
            for (const auto& [slot, role] : s.roleOverrides) CHECK_NOTHROW(L.w.pd.role(role));
        }
    // every team has its schemes and packages; a 3-4 plays two outside linebackers in its base package
    for (const auto& t : L.w.L.teams) {
        const TeamFile& tf = L.w.teams.at(t.id);
        CHECK_FALSE(tf.offScheme.empty());
        CHECK_FALSE(tf.defScheme.empty());
        CHECK_FALSE(tf.coverage.empty());
        CHECK_FALSE(tf.packages.empty());
    }
    REQUIRE(set_team_schemes(L.w, L.A, "power_run", "three_four", "man_press").empty());
    CHECK_FALSE(set_team_schemes(L.w, L.A, "nope", "three_four", "man_press").empty());
    int olb = 0;
    for (const auto& pk : team_packages(L.w, L.A))
        if (pk.id == "base_def")
            for (const auto& sl : pk.slots) olb += sl.role == "OLB";
    CHECK(olb == 2);
    build_depth_chart(L.w, L.A);
    const auto& chart = L.w.teams.at(L.A).depth.chart.at("base_def");
    for (const auto& pk : team_packages(L.w, L.A))
        if (pk.id == "base_def")
            for (const auto& sl : pk.slots)
                if (sl.role == "OLB") {
                    REQUIRE_FALSE(chart.at(sl.id).empty());
                    CHECK(L.w.player(chart.at(sl.id).front())->group != "DL"); // OLB is an Edge / LB role
                }
}

TEST_CASE("schemes: a fullback is worth less to an Air Raid team than to a power-run team")
{
    Lab L;
    REQUIRE(set_team_schemes(L.w, L.A, "air_raid", "four_three", "cover3").empty());
    REQUIRE(set_team_schemes(L.w, L.B, "power_run", "four_three", "cover3").empty());
    const Player* fb = nullptr;
    for (const auto& p : L.w.st.players)
        if (p.group == "FB" && p.status == Status::Roster) { fb = &p; break; }
    REQUIRE(fb);
    const double air = scheme_fit(L.w, L.A, *fb), power = scheme_fit(L.w, L.B, *fb);
    MESSAGE("fullback " << fb->overall << ": fit to Air Raid " << air << ", to power run " << power);
    CHECK(air < power - 3);
    // roster value carries the fit (value = ... + fitWeight x (fit - overall))
    const double fw = L.w.schemes.fitWeight;
    CHECK(fw > 0);
}

TEST_CASE("game plan: the coordinators attack the weaker unit; plans become readable when they repeat")
{
    Lab L;
    build_all_depth_charts(L.w);
    const GamePlan g = suggest_game_plan(L.w, L.A, L.B, 1);
    const double maxTilt = L.w.schemes.gamePlan.at("maxTilt").get<double>();
    MESSAGE("target " << g.target << " -> tilt " << g.tilt << ", pass rate " << g.passRate << ", blitz " << g.blitzRate << ", man " << g.manRate);
    CHECK(std::abs(g.tilt) <= maxTilt + 1e-9);
    if (std::abs(g.target) > 1) CHECK(g.tilt * g.target < 0); // their run defence weaker -> run more (lower pass rate)
    CHECK(g.featured.size() == 2);
    CHECK(g.rotation.count("DL"));
    // the same plan every week is an open book; a varied one is not
    TeamFile& tf = L.w.teams.at(L.A);
    tf.plans.clear();
    for (int wk = 1; wk <= 4; ++wk) { GamePlan p = g; p.week = wk; tf.plans.push_back(p); }
    CHECK(predictability(L.w, L.A) == doctest::Approx(1.0));
    const double read = tendency_read(L.w, L.B, L.A);
    CHECK(read > 0);
    tf.plans.clear();
    for (int wk = 1; wk <= 4; ++wk) { GamePlan p = g; p.week = wk; p.passRate = 0.4 + 0.08 * wk; p.blitzRate = 0.4 - 0.07 * wk; tf.plans.push_back(p); }
    CHECK(predictability(L.w, L.A) < 0.2);
    CHECK(tendency_read(L.w, L.B, L.A) < read);
    // being read costs strength in the placeholder result; targeting a weakness earns it
    GamePlan open = g, hidden = g;
    open.readOfUs = 0.8;
    hidden.readOfUs = 0.0;
    CHECK(game_plan_edge(open, g, L.w) < game_plan_edge(hidden, g, L.w));
}

TEST_CASE("game plan: in-game recommendations come from the playbook and follow the plan and the situation")
{
    Lab L;
    REQUIRE(set_team_schemes(L.w, L.A, "west_coast", "four_three", "cover3").empty());
    TeamFile& tf = L.w.teams.at(L.A);
    GamePlan pass;
    pass.passRate = 0.8;
    pass.blitzRate = 0.5;
    tf.plans = {pass};
    Rng r(9);
    std::map<std::string, int> kinds;
    PlaySituation s;
    for (int i = 0; i < 400; ++i) {
        const Play* p = recommend_play(L.w, L.A, "offence", s, r);
        REQUIRE(p);
        kinds[p->kind]++;
    }
    MESSAGE("first-and-10 calls at an 80 % pass plan: " << kinds["pass"] << " passes, " << kinds["run"] << " runs");
    CHECK(kinds["pass"] > kinds["run"]);
    PlaySituation gl;
    gl.yardLine = 98;
    CHECK(situation_tag(gl) == "goal_line");
    const Play* g = recommend_play(L.w, L.A, "offence", gl, r);
    REQUIRE(g);
    CHECK(std::find(g->situations.begin(), g->situations.end(), "goal_line") != g->situations.end());
    const Play* d = recommend_play(L.w, L.A, "defence", s, r);
    REQUIRE(d);
    CHECK((d->kind == "coverage" || d->kind == "pressure" || d->kind == "run_fit"));
    // deterministic
    Rng a(5), b(5);
    CHECK(recommend_play(L.w, L.A, "offence", s, a) == recommend_play(L.w, L.A, "offence", s, b));
}

TEST_CASE("game plan: a season records every team's weekly plans with an edge in the result")
{
    Franchise f{DataDir(), {"stage4-8", 77}};
    f.run_until(f.w().year.weekGames.at(3) + 1);
    for (const auto& t : f.w().L.teams) {
        const auto& plans = f.w().teams.at(t.id).plans;
        CHECK(plans.size() >= 3);
        for (const auto& p : plans) CHECK(std::abs(p.edge) < 3.0);
    }
}
