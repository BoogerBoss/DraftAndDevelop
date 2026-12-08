// #12 roster management: pins at every rank (Locked / Set), waiting pins with numbering moving up, pins removed when he
// leaves, lengths, saved charts and triggers (a promised starter's benching waits), the head coach's reset, hysteresis,
// snap limits, the cut-down table, waiver flags and the counter strip.
#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/depth.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/roster_view.h"
#include "footballmgmt/schemes.h"

using namespace fmgmt;

namespace {
struct ChartLab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    std::string team;
    std::string pkg, slot, role;
    ChartLab()
    {
        f.run_until(w.year.weekGames.front() - 3);
        team = w.L.teams[0].id;
        build_depth_chart(w, team);
        // a slot with at least three players and an Auto starter (not one promised a start: a franchise tag, say)
        auto promised = [&](const std::string& id) { const TagDef* t = w.depthData.tag(tag_of(w, id)); return t && t->promise == "start"; };
        for (const auto& pk : team_packages(w, team))
            if (pk.side == "offence")
                for (const auto& sl : pk.slots)
                    if (w.teams.at(team).depth.chart[pk.id][sl.id].size() >= 3 && slot.empty() && !promised(w.teams.at(team).depth.chart[pk.id][sl.id].front())) { pkg = pk.id; slot = sl.id; role = sl.role; }
    }
    const std::vector<std::string>& list() { return w.teams.at(team).depth.chart.at(pkg).at(slot); }
};
} // namespace

TEST_CASE("#12 pins at any rank: the third man pinned second; staff keep it")
{
    ChartLab L;
    REQUIRE_FALSE(L.slot.empty());
    const std::string third = L.list()[2];
    DepthPin pin{L.pkg, L.slot, third, 1, true, "indefinite"};
    REQUIRE(set_depth_pin(L.w, L.team, pin).empty());
    CHECK(L.list()[1] == third);
    build_all_depth_charts(L.w);
    CHECK(L.list()[1] == third); // a rebuild keeps it
    // delegated staff may overwrite Set pins, never Locked ones
    delegated_overwrite(L.w, L.team);
    CHECK(L.list()[1] == third);
}

TEST_CASE("#12 an unavailable pinned starter waits: everyone moves up, and he takes his number back")
{
    ChartLab L;
    REQUIRE_FALSE(L.slot.empty());
    const std::string second = L.list()[1];
    REQUIRE(set_depth_pin(L.w, L.team, DepthPin{L.pkg, L.slot, second, 0, false, "indefinite"}).empty());
    CHECK(L.list().front() == second);
    // hurt: he waits; the chart the sim reads (a game day's) skips him
    PlayerFile& f = L.w.file(second);
    f.injuryGames = 3;
    GameDayCharts gameDay(L.w);
    build_depth_chart(L.w, L.team);
    CHECK(std::find(L.list().begin(), L.list().end(), second) == L.list().end());
    CHECK(L.w.teams.at(L.team).depth.pins.size() == 1); // still pinned
    // healthy again: back at #1
    f.injuryGames = 0;
    build_depth_chart(L.w, L.team);
    CHECK(L.list().front() == second);
}

TEST_CASE("#12 a pin ends when he leaves the team or its length runs out (an FYI note)")
{
    ChartLab L;
    REQUIRE_FALSE(L.slot.empty());
    const std::string p = L.list()[1];
    REQUIRE(set_depth_pin(L.w, L.team, DepthPin{L.pkg, L.slot, p, 0, true, "indefinite"}).empty());
    release_player(L.w, L.team, p, "test");
    build_depth_chart(L.w, L.team);
    CHECK(L.w.teams.at(L.team).depth.pins.empty());
    CHECK_FALSE(L.w.teams.at(L.team).depth.notes.empty());
    // a dated pin ends after its date
    const std::string q = L.list()[1];
    DepthPin dated{L.pkg, L.slot, q, 0, false, "date", L.w.today + 2};
    REQUIRE(set_depth_pin(L.w, L.team, dated).empty());
    L.f.run_until(L.w.today + 4);
    build_depth_chart(L.w, L.team);
    CHECK(L.w.teams.at(L.team).depth.pins.empty());
}

TEST_CASE("#12 saved charts: save, apply by scope, a player-out trigger applies and ends; Head coach sets chart clears")
{
    ChartLab L;
    REQUIRE_FALSE(L.slot.empty());
    const std::string backup = L.list()[1], starter = L.list()[0];
    REQUIRE(set_depth_pin(L.w, L.team, DepthPin{L.pkg, L.slot, backup, 0, false, "indefinite"}).empty());
    SavedChart c;
    c.name = "Starter out";
    c.scope = "offence";
    c.trigger = "player_out";
    c.triggerPlayer = starter;
    REQUIRE(save_depth_chart(L.w, L.team, c).empty());
    head_coach_sets_chart(L.w, L.team);
    CHECK(L.w.teams.at(L.team).depth.pins.empty());
    // the starter is out: the trigger applies the saved chart before the game
    L.w.file(starter).injuryGames = 2;
    depth_game_day(L.w, "regular");
    CHECK(L.w.teams.at(L.team).depth.activeChart == "Starter out");
    CHECK(L.w.teams.at(L.team).depth.pins.size() == 1);
    // he's back: the previous chart returns
    L.w.file(starter).injuryGames = 0;
    depth_game_day(L.w, "regular");
    CHECK(L.w.teams.at(L.team).depth.activeChart.empty());
    CHECK(L.w.teams.at(L.team).depth.pins.empty());
    CHECK(save_depth_chart(L.w, L.team, SavedChart{"", "team"}).size() > 0);
    CHECK(delete_depth_chart(L.w, L.team, "Starter out").empty());
}

TEST_CASE("#12 hysteresis: an Auto starter keeps his job against a challenger within the margin")
{
    ChartLab L;
    REQUIRE_FALSE(L.slot.empty());
    const std::string starter = L.list()[0];
    auto& inc = L.w.teams.at(L.team).depth.incumbent;
    CHECK(inc.at(L.pkg + "/" + L.slot) == starter);
    // make the backup the incumbent: he keeps the job when the starter is within the margin
    const std::string backup = L.list()[1];
    // (#80: a young player's start bonus on a rebuilding team counts too)
    const double gs = staff_grade(L.w, L.team, *L.w.player(starter), L.role, "offence") + direction_young_bonus(L.w, L.team, *L.w.player(starter));
    const double gb = staff_grade(L.w, L.team, *L.w.player(backup), L.role, "offence") + direction_young_bonus(L.w, L.team, *L.w.player(backup));
    inc[L.pkg + "/" + L.slot] = backup;
    build_depth_chart(L.w, L.team);
    if (gs - gb < 2.0) CHECK(L.list()[0] == backup);
    else CHECK(L.list()[0] == starter);
}

TEST_CASE("#12 snap limits cut a starter's share; the cut-down table, counts, the counter strip")
{
    ChartLab L;
    REQUIRE_FALSE(L.slot.empty());
    const std::string starter = L.list()[0];
    const double before = snap_shares(L.w, L.team)[starter];
    REQUIRE(set_snap_limit(L.w, L.team, starter, "half").empty());
    CHECK(snap_shares(L.w, L.team)[starter] < before);
    CHECK(set_snap_limit(L.w, L.team, starter, "sometimes").size() > 0);
    const auto cut = cutdown_table(L.w, L.team);
    REQUIRE_FALSE(cut.empty());
    CHECK(cut.front().keepRank == 1);
    for (const auto& r : cut) CHECK(r.suggestedCut == (r.keepRank > L.w.rules.roster.rosterSize));
    CHECK_FALSE(position_counts(L.w, L.team).empty());
    const CounterStrip cs = counter_strip(L.w, L.team);
    CHECK(cs.active > 40);
    CHECK(cs.psMax == L.w.rules.roster.practiceSquadSize);
}
