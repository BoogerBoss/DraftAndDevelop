// #14 Part C: the data hub's reads (hub.h) - the season it opens on, any season's ranking, leaderboards, career
// lines, records and the tidbits you may see. Built with the sim (footballmgmt_play).
#include <doctest/doctest.h>

#include <cmath>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/hub_play.h"
#include "footballmgmt/sim_bridge.h"

using namespace fmgmt;

namespace {

struct HubLab {
    Franchise f{DataDir(), {"stage4-8", 7101}};
    World& w = f.w();
    SimEngine e;
    HubLab()
    {
        build_all_depth_charts(w);
        e.install(w);
    }
    void through_week(int n) { f.run_until(w.year.weekGames.at(static_cast<std::size_t>(n - 1)) + 1); }
};

} // namespace

TEST_CASE("#14 C4: the hub opens on last season until this one's second week is in")
{
    HubLab L;
    L.through_week(1);
    World& w = L.w;
    const int season = w.year.season;
    REQUIRE(w.analytics.on);
    CHECK(hub_seasons(w) == std::vector<int>{season});
    CHECK(hub_games_in(w, season) == 1);
    CHECK(hub_default_season(w) == season); // no last season: this one, filling in

    // a stored last season (this one's counts copied back a year): week 1 opens on it
    w.analytics.players[season - 1] = w.analytics.players.at(season);
    w.analytics.teams[season - 1] = w.analytics.teams.at(season);
    CHECK(hub_seasons(w) == std::vector<int>{season, season - 1});
    CHECK(hub_default_season(w) == season - 1);
    // its ranking is computed (the stored one is this season's) and leaves the stored one alone
    const AnPercentiles before = w.analytics.now;
    const AnPercentiles last = hub_percentiles(w, season - 1);
    CHECK(last.season == season - 1);
    CHECK(!last.val.empty());
    CHECK(w.analytics.now.season == before.season);
    CHECK(w.analytics.now.pct == before.pct);
    // the career line adds the seasons up
    const auto& ps = w.analytics.players.at(season);
    REQUIRE(!ps.empty());
    const std::string id = ps.begin()->first;
    CHECK(hub_player_seasons(w, id) == std::vector<int>{season - 1, season});
    CHECK(at(hub_career(w, id), PC::snaps) == doctest::Approx(2 * at(ps.begin()->second.c, PC::snaps)));

    L.through_week(2);
    CHECK(hub_games_in(w, season) == 2);
    CHECK(hub_default_season(w) == season); // week 2 in: this season leads
}

TEST_CASE("#14 C3: any season's ranking matches the weekly one; leaderboards; the tidbits you may see; records")
{
    HubLab L;
    L.through_week(3);
    const World& w = L.w;
    const int season = w.year.season;
    const AnPercentiles& now = w.analytics.now;
    REQUIRE(now.season == season);
    // the same ranking from the read-only computation
    const AnPercentiles again = analytics_percentiles_of(w, season, now.week);
    CHECK(again.pct == now.pct);
    CHECK(again.rank == now.rank);

    // leaderboards: qualified rows first, best first, every row in the metric's groups; the unqualified only on request
    int boards = 0;
    for (const MetricDef& m : an_metrics(w)) {
        const auto q = hub_leaderboard(w, now, m, season, "", false);
        const auto all = hub_leaderboard(w, now, m, season, "", true);
        CHECK(all.size() >= q.size());
        for (std::size_t i = 0; i < q.size(); ++i) {
            CHECK(q[i].qualified);
            CHECK(q[i].pct >= 0);
            // (WAR and surplus qualify kickers and punters on their kicks, a lower bar: war.minKicks)
            const bool kickBar = (m.id == "war" || m.id == "surplus") && (q[i].group == "K" || q[i].group == "P");
            if (!kickBar) CHECK(q[i].sample >= m.threshold - 1e-6);
            if (m.team) CHECK(q[i].group == "team");
            else CHECK(std::find(m.who.begin(), m.who.end(), q[i].group) != m.who.end());
            if (i > 0) {
                if (m.better == "low") CHECK(q[i - 1].value <= q[i].value);
                else CHECK(q[i - 1].value >= q[i].value);
            }
        }
        for (std::size_t i = q.size(); i < all.size(); ++i) CHECK(!all[i].qualified);
        boards += !q.empty();
        if (!m.team && !q.empty()) {
            const auto g = hub_leaderboard(w, now, m, season, q.front().group, true);
            for (const auto& r : g) CHECK(r.group == q.front().group);
        }
        // the card blocks: players' small samples apart, teams' in their four blocks
        const auto& blocks = m.team ? hub_team_blocks() : hub_player_blocks();
        CHECK(std::find(blocks.begin(), blocks.end(), hub_block(m, true)) != blocks.end());
        if (!m.team) CHECK(hub_block(m, false) == "Small sample");
    }
    CHECK(boards > 20);

    // tidbits: your director's and the writer's, never another club's reports
    const std::string me = w.L.teams.front().id;
    const auto mine = hub_tidbits(w, me);
    std::size_t others = 0;
    for (const Tidbit& t : w.analytics.tidbits) others += !t.team.empty() && t.team != me;
    CHECK(others > 0);
    CHECK(!mine.empty());
    for (const Tidbit* t : mine) CHECK((t->team == me || (t->team.empty() && t->where == "writer")));
    for (std::size_t i = 1; i < mine.size(); ++i) CHECK(mine[i - 1]->week >= mine[i]->week);
    for (const Tidbit* t : hub_tidbits(w, me, "", "", "Self-scout")) CHECK(t->tag == "Self-scout");
    for (const Tidbit* t : hub_tidbits(w, me, me)) CHECK(hub_subject_team(w, t->subject) == me);

    // records: the season best is at least every season line, the game best at least every game; a team's are its own
    const auto& ps = w.analytics.players.at(season);
    for (bool game : {false, true}) {
        const auto rec = hub_records(w, game);
        CHECK(rec.size() >= 8);
        for (const HubRecord& r : rec) {
            CHECK(r.game == game);
            CHECK(w.player(r.playerId) != nullptr);
            if (r.stat != "Passing yards") continue;
            for (const auto& [id, p] : ps) {
                if (!game) CHECK(at(p.c, PC::pass_yards) <= r.value);
                else
                    for (const auto& g : p.log) CHECK(at(g.c, PC::pass_yards) <= r.value);
            }
        }
        for (const HubRecord& r : hub_records(w, game, me)) CHECK(r.team == me);
    }
}

TEST_CASE("#14 C6: a game's win probability, its swings and its 4th-down calls against the model")
{
    HubLab L;
    L.through_week(2);
    const World& w = L.w;
    const int season = w.year.season;
    int games = 0;
    for (const auto& [id, b] : L.e.boxes) {
        if (b.season != season) continue;
        ++games;
        REQUIRE(!b.plays.empty());
        const GameWp g = hub_game_wp(w, b, 8);
        REQUIRE(g.home.size() == b.plays.size() + 1);
        CHECK(g.quarter.size() == g.home.size());
        for (double p : g.home) CHECK((p >= 0 && p <= 1));
        // it ends on the result
        CHECK(g.home.back() == (b.score[0] > b.score[1] ? 1.0 : b.score[0] < b.score[1] ? 0.0 : 0.5));
        // the swings: the biggest first, at most 8, each the move across its play
        CHECK(g.swings.size() <= 8);
        CHECK(!g.swings.empty());
        for (std::size_t i = 0; i < g.swings.size(); ++i) {
            const WpSwing& s = g.swings[i];
            CHECK(s.before == doctest::Approx(g.home[static_cast<std::size_t>(s.play)]));
            CHECK(s.after == doctest::Approx(g.home[static_cast<std::size_t>(s.play) + 1]));
            CHECK(!s.text.empty());
            if (i > 0) CHECK(std::abs(g.swings[i - 1].after - g.swings[i - 1].before) >= std::abs(s.after - s.before) - 1e-12);
        }
        // the 4th downs: one per call, each against the model's options; the call's cost is never negative
        std::map<std::string, int> calls;
        for (const WpDecision& d : g.decisions) {
            ++calls[d.team];
            CHECK(d.down == 4);
            CHECK(!d.model.options.empty());
            CHECK(d.wpLost >= -1e-12);
            CHECK(d.line.rfind("Director: ", 0) == 0);
            CHECK((d.chose == "go" || d.chose == "punt" || d.chose == "field goal"));
            if (d.chose == d.model.pick) CHECK(d.wpLost == doctest::Approx(0));
        }
        // the same calls the decision review counted for this game
        for (const std::string& t : {b.home, b.away}) {
            const auto& log = w.analytics.teams.at(season).at(t).log;
            for (const AnTeamGame& tg : log)
                if (tg.week == b.week && (tg.opp == (t == b.home ? b.away : b.home))) CHECK(at(tg.c, TC::fourth_n) == calls[t]);
        }
    }
    CHECK(games == 8);
}

TEST_CASE("#14 C5/C7: the reports' latest tidbits; searching by any stat or metric")
{
    HubLab L;
    L.through_week(3);
    const World& w = L.w;
    const int season = w.year.season;
    const std::string me = w.L.teams.front().id;
    // the practice report: this club's own director's, the newest week, on its own team
    int week = -1;
    const auto practice = hub_report(w, me, "practice", "", &week);
    REQUIRE(!practice.empty());
    CHECK(week == 3);
    for (const Tidbit* t : practice) {
        CHECK(t->team == me);
        CHECK(t->where == "practice");
        CHECK(t->week == week);
        CHECK(hub_subject_team(w, t->subject) == me);
    }
    // the opponent report on a team it played: its own director's, never another club's
    for (const Tidbit* t : hub_report(w, me, "opponent", "", &week)) {
        CHECK(t->team == me);
        CHECK(t->where == "opponent");
    }

    // search: every stat has a value for the players it covers; filters keep exactly the players that pass
    const AnPercentiles& P = w.analytics.now;
    const auto& stats = hub_stats(w);
    CHECK(stats.size() > 50);
    const auto& ps = w.analytics.players.at(season);
    std::string qb;
    for (const auto& [id, p] : ps)
        if (an_group_of(w, id) == "QB" && at(p.c, PC::pass_att) > 60) qb = id;
    REQUIRE(!qb.empty());
    double v = 0;
    float pct = -1;
    REQUIRE(hub_stat_value(w, P, season, qb, "c:pass_yards", v, pct));
    CHECK(v == doctest::Approx(at(ps.at(qb).c, PC::pass_yards)));
    CHECK(pct == -1);
    REQUIRE(hub_stat_value(w, P, season, qb, "m:epa_db", v, pct));
    CHECK(hub_passes(w, P, season, qb, {"c:pass_yards", v - 1e9, false, -1}));
    CHECK(hub_passes(w, P, season, qb, {"c:pass_yards", at(ps.at(qb).c, PC::pass_yards), false, -1}));
    CHECK(!hub_passes(w, P, season, qb, {"c:pass_yards", at(ps.at(qb).c, PC::pass_yards) + 1, false, -1}));
    CHECK(hub_passes(w, P, season, qb, {"c:pass_yards", at(ps.at(qb).c, PC::pass_yards), true, -1}));
    CHECK(hub_passes(w, P, season, qb, {}));
    CHECK(!hub_passes(w, P, season, qb, {"m:not_a_metric", 0, false, -1}));
    if (pct >= 0) {
        CHECK(hub_passes(w, P, season, qb, {"m:epa_db", 0, false, pct}));
        CHECK(!hub_passes(w, P, season, qb, {"m:epa_db", 0, false, pct + 0.5f}));
    }
}
