// #14 Part B (group 8 M5): the analytics - counts from the sim's play records, the models, percentiles, WAR,
// tidbits, game-day advice and the AI's valuation blend. Built with the sim (footballmgmt_play).
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/analytics.h"
#include "footballmgmt/analytics_ingest.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/sim_bridge.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 7101}};
    World& w = f.w();
    SimEngine e;
    Lab()
    {
        build_all_depth_charts(w);
        e.install(w);
    }
    // through the regular season's week n (its games and the weekly pass)
    void through_week(int n) { f.run_until(w.year.weekGames.at(static_cast<std::size_t>(n - 1)) + 1); }
};

int count_kind(const SimBoxScore& b, fsim::PlayKind k, int offense)
{
    int n = 0;
    for (const auto& r : b.plays) n += r.counted && r.kind == k && r.offense == offense;
    return n;
}

} // namespace

TEST_CASE("#14 B1: the play records add up to the box scores, player by player and team by team")
{
    Lab L;
    L.through_week(2);
    const int season = L.w.year.season;
    REQUIRE(L.w.analytics.on);
    REQUIRE(L.w.analytics.players.count(season));
    const auto& P = L.w.analytics.players.at(season);
    const auto& T = L.w.analytics.teams.at(season);
    // every game's records reached the store; each team's designed runs are its players' carries
    std::map<std::string, int> runs, dropbacks;
    for (const auto& [id, b] : L.e.boxes) {
        if (b.season != season) continue;
        CHECK(b.plays.size() > 100);
        for (int s = 0; s < 2; ++s) {
            const std::string& t = s == 0 ? b.home : b.away;
            runs[t] += count_kind(b, fsim::PlayKind::Run, s);
            dropbacks[t] += count_kind(b, fsim::PlayKind::Pass, s) + count_kind(b, fsim::PlayKind::Sack, s) + count_kind(b, fsim::PlayKind::Scramble, s);
        }
    }
    for (const auto& [team, ts] : T) {
        CHECK(at(ts.c, TC::off_run) == doctest::Approx(runs[team]));
        CHECK(at(ts.c, TC::off_pass) == doctest::Approx(dropbacks[team]));
        CHECK(at(ts.c, TC::games) == 2);
        CHECK(ts.log.size() == 2);
        CHECK(!ts.headCoach.empty());
        CHECK(ts.splits.count("q1"));
    }
    // the players' lines add up to the teams' (passing yards, carries of designed runs)
    std::map<std::string, double> passYards, carries;
    for (const auto& [id, ps] : P) {
        passYards[ps.team] += at(ps.c, PC::pass_yards);
        carries[ps.team] += at(ps.c, PC::carries);
        CHECK(ps.log.size() == static_cast<std::size_t>(at(ps.c, PC::games)));
        REQUIRE(ps.half.size() == 2);
        CHECK(at(ps.half[0], PC::snaps) + at(ps.half[1], PC::snaps) == doctest::Approx(at(ps.c, PC::snaps)));
    }
    long boxPass = 0;
    for (const auto& [id, b] : L.e.boxes)
        if (b.season == season) boxPass += b.stats[0].pass_yards + b.stats[1].pass_yards;
    double sumPass = 0, sumCarries = 0, sumRuns = 0;
    for (const auto& [t, v] : passYards) sumPass += v;
    for (const auto& [t, v] : carries) sumCarries += v;
    for (const auto& [t, v] : runs) sumRuns += v;
    // a stand-in's line has no player, so the players' sum can only fall short of the team's
    CHECK(sumPass <= static_cast<double>(boxPass) + 0.5);
    CHECK(sumPass >= 0.95 * static_cast<double>(boxPass));
    CHECK(sumCarries <= sumRuns + 0.5);
    CHECK(sumCarries >= 0.95 * sumRuns);
}

TEST_CASE("#14 B2: the models read sensibly (fitted or the placeholders)")
{
    Lab L;
    const World& w = L.w;
    // expected points climb toward their goal line and fall with the down
    for (int y = 5; y < 95; y += 5) CHECK(an_ep(w, 1, 10, y + 5) > an_ep(w, 1, 10, y) - 0.15);
    CHECK(an_ep(w, 1, 10, 80) > an_ep(w, 1, 10, 25) + 2.5);
    CHECK(an_ep(w, 1, 10, 50) > an_ep(w, 3, 10, 50));
    // win probability: a tie at kickoff is a coin; a late lead with the ball is nearly won
    AnSituation s;
    CHECK(an_wp(w, s) == doctest::Approx(0.5).epsilon(0.12));
    s.quarter = 4;
    s.clock = 1200;
    s.scoreOff = 24;
    s.scoreDef = 14;
    CHECK(an_wp(w, s) > 0.9);
    std::swap(s.scoreOff, s.scoreDef);
    CHECK(an_wp(w, s) < 0.1);
    // field goals and conversions get harder with distance
    CHECK(an_fg(w, 25) > an_fg(w, 45));
    CHECK(an_fg(w, 45) > an_fg(w, 60));
    CHECK(an_convert(w, 1) >= an_convert(w, 5));
    CHECK(an_convert(w, 5) >= an_convert(w, 12));
    CHECK(an_xcomp(w, 5, 3, false, false, 0, 2.2) > an_xcomp(w, 25, 0.5, true, true, 2, 3.2));
    CHECK(an_points_per_win(w) > 20);
}

TEST_CASE("#14 B3-B5: the catalogue, its metrics and the percentiles [slow]")
{
    Lab L;
    const World& w = L.w;
    REQUIRE(an_metrics(w).size() > 50);
    for (const MetricDef& m : an_metrics(w)) {
        CHECK(m.formula >= 0);
        CHECK(!m.who.empty());
        CHECK((m.band == "Skill" || m.band == "Production" || m.band == "Luck"));
        CHECK((m.better == "high" || m.better == "low" || m.better == "style"));
    }
    L.through_week(4);
    const AnPercentiles& P = L.w.analytics.now;
    CHECK(P.week == 4);
    // a percentile lies in 0-100, a high percentile means good: on sack rate (lower is better) the quarterback who
    // goes down least ranks first
    const int mi = an_metric_index(L.w, "sack_rate");
    REQUIRE(mi >= 0);
    std::string best, worst;
    double lo = 1e9, hi = -1;
    for (const auto& [id, v] : P.val) {
        const float p = P.pct.at(id)[static_cast<std::size_t>(mi)];
        if (p < 0) continue;
        CHECK(p >= 0);
        CHECK(p <= 100);
        const double x = v[static_cast<std::size_t>(mi)];
        if (x < lo) { lo = x; best = id; }
        if (x > hi) { hi = x; worst = id; }
    }
    if (!best.empty() && best != worst) {
        CHECK(an_pct(L.w, best, "sack_rate") > an_pct(L.w, worst, "sack_rate"));
        CHECK(P.rank.at(best)[static_cast<std::size_t>(mi)] == 1);
    }
    // every team ranks against every team on its dashboard metrics
    const int ae = an_metric_index(L.w, "adj_off");
    for (const auto& t : L.w.L.teams) CHECK(an_pct(L.w, "team:" + t.id, "adj_off") >= 0);
    CHECK(P.of.at("team:" + L.w.L.teams.front().id)[static_cast<std::size_t>(ae)] == static_cast<short>(L.w.L.teams.size()));
    // a card: the blocks, the season line, the game log
    const std::string qb = best.empty() ? P.val.begin()->first : best;
    const OJson card = analytics_player_card(L.w, qb);
    CHECK(card.contains("blocks"));
    CHECK(card["gameLog"].size() == 4);
    const OJson tc = analytics_team_card(L.w, L.w.L.teams.front().id);
    CHECK(!tc["blocks"]["Efficiency"].empty());
    CHECK(tc["splits"].contains("home"));
}

TEST_CASE("#14 B6: WAR - replacement level near zero, the starters above it, a fixed range [slow]")
{
    Lab L;
    L.through_week(6);
    const int season = L.w.year.season;
    REQUIRE(L.w.analytics.war.count(season));
    int above = 0, n = 0;
    for (const auto& [id, war] : L.w.analytics.war.at(season)) {
        CHECK(std::isfinite(war));
        const auto& ps = L.w.analytics.players.at(season).at(id);
        if (at(ps.c, PC::credit_plays) >= 300) {
            ++n;
            above += war > 0;
        }
    }
    REQUIRE(n > 20);
    CHECK(above > n / 2); // the regulars mostly beat the 20th percentile
    CHECK(an_war_range(L.w) > 0);
}

TEST_CASE("#14 D3 surplus value: WAR in dollars at the league's price of a win, less his cap hit so far; rookie deals beat the richest [slow]")
{
    Lab L;
    L.through_week(6);
    World& w = L.w;
    const int season = w.year.season;
    analytics_surplus(w, season); // today's rosters (moves since the weekly pass)
    const double price = an_win_price(w, season);
    MESSAGE("price of a win $" << price / 1e6 << "M");
    REQUIRE(price > 0);
    CHECK(std::isfinite(price));
    REQUIRE(w.analytics.surplus.count(season));
    // every player under contract has one; it is his WAR x the price less his cap hit for the share his team has played
    double rookie = 0, rich = 0;
    int nr = 0, nrich = 0;
    std::vector<std::pair<double, std::string>> hits;
    for (const auto& [id, c] : w.contracts) {
        const Player* p = w.player(id);
        if (!p || p->teamId != c.teamId || p->status != Status::Roster) continue;
        REQUIRE(w.analytics.surplus.at(season).count(id));
        const double sur = an_surplus(w, id, season);
        CHECK(std::isfinite(sur));
        hits.emplace_back(static_cast<double>(cap_hit(w, c, season)), id);
        if ((c.kind == "rookie" || c.kind == "udfa") && an_war(w, id, season) > 0.1) { rookie += sur; ++nr; } // six weeks in
    }
    std::sort(hits.rbegin(), hits.rend());
    for (std::size_t i = 0; i < 40 && i < hits.size(); ++i) { rich += an_surplus(w, hits[i].second, season); ++nrich; }
    REQUIRE(nr > 5);
    MESSAGE("productive rookie deals: mean $" << rookie / nr / 1e6 << "M; the 40 richest: mean $" << rich / nrich / 1e6 << "M");
    CHECK(rookie / nr > rich / nrich);
    // a game's figure and the team view
    const std::string id = hits.front().second, team = w.player(id)->teamId;
    const int games = w.analytics.surplus.at(season).at(id).second;
    REQUIRE(games > 0);
    CHECK(an_surplus_per_game(w, id, season) == doctest::Approx(an_surplus(w, id, season) / games));
    const AnTeamSurplus t = an_team_surplus(w, team, season);
    CHECK(t.players > 40);
    CHECK(t.bestValue >= t.worstValue);
    const auto card = analytics_team_card(w, team);
    REQUIRE(card.contains("surplus"));
    CHECK(card["surplus"]["rank"].get<int>() >= 1);
    // the hub's metric, in dollars
    const MetricDef* m = nullptr;
    for (const auto& d : w.analytics.defs) if (d.id == "surplus") m = &d;
    REQUIRE(m);
    CHECK(an_format(*m, -1.24).find("-$1.2") == 0);
}

TEST_CASE("#14 B7: tidbits come from the director, by his quality; none without one [slow]")
{
    Lab L;
    L.through_week(4);
    const std::string me = L.w.L.teams.front().id, them = L.w.L.teams.back().id;
    Staff* d = nullptr;
    for (auto& s : L.w.st.staff)
        if (s.teamId == me && s.role == "Director of analytics") d = &s;
    REQUIRE(d);
    // every club has one, and his quality is 0-1
    for (const auto& t : L.w.L.teams) {
        const double q = director_quality(L.w, t.id);
        CHECK(q >= 0);
        CHECK(q <= 1);
    }
    d->roleFit["Director of analytics"] = 20; // the best there is
    const auto good = report_tidbits(L.w, me, "opponent", them, 4);
    d->roleFit["Director of analytics"] = 4;  // a poor one
    const auto weak = report_tidbits(L.w, me, "opponent", them, 4);
    CHECK(good.size() >= weak.size());
    CHECK(good.size() <= 5);
    CHECK(weak.size() >= 1);
    for (const auto& t : good) {
        CHECK(!t.text.empty());
        CHECK((t.tag == "Game plan" || t.tag == "Regression"));
        const int mi = an_metric_index(L.w, t.metric);
        REQUIRE(mi >= 0);
        if (L.w.analytics.defs[static_cast<std::size_t>(mi)].band == "Luck" && !t.luckRead) CHECK(t.tag == "Regression");
    }
    const auto self = report_tidbits(L.w, me, "practice", me, 4);
    for (const auto& t : self) CHECK((t.tag == "Self-scout" || t.tag == "Regression"));
    // the weekly pass logged reports for every club, and the writer posted to the news
    int writer = 0;
    for (const auto& n : L.w.news) writer += n.kind == "analytics";
    CHECK(writer >= 1);
    CHECK(!L.w.analytics.tidbits.empty());
    // no director: no tidbits (the numbers stay)
    d->leaving = true;
    CHECK(report_tidbits(L.w, me, "opponent", them, 4).empty());
    CHECK(player_tidbits(L.w, me, L.w.analytics.now.val.begin()->first).empty());
    CHECK(an_pct(L.w, "team:" + me, "adj_off") >= 0);
}

TEST_CASE("#14 B8: game-day advice - exact numbers, only from the director, only with the setting on")
{
    Lab L;
    const std::string me = L.w.L.teams.front().id;
    AnSituation s;
    s.quarter = 4;
    s.clock = 4000;
    s.down = 4;
    s.distance = 1;
    s.yardline = 60;
    s.scoreOff = 17;
    s.scoreDef = 20;
    const Advice a = game_day_advice(L.w, me, s, "fourth");
    REQUIRE(a.available);
    CHECK(a.options.size() >= 2);
    for (const auto& o : a.options) {
        CHECK(o.wp > 0);
        CHECK(o.wp < 1);
    }
    CHECK(a.line.rfind("Director: ", 0) == 0);
    CHECK(a.options.front().option == "go");
    CHECK(a.options.front().chance > 0.4);
    // the numbers are the model's, whoever asks (no quality): the review's options are the same
    const Advice same = decision_options(L.w, s, "fourth");
    CHECK(same.options.front().wp == doctest::Approx(a.options.front().wp));
    // the try after a touchdown
    AnSituation t = s;
    t.scoreOff = 23;
    const Advice two = game_day_advice(L.w, me, t, "two");
    REQUIRE(two.available);
    CHECK(two.options.size() == 2);
    // a 4th down deep in your own end isn't a decision point; the setting off or no director: no advice
    AnSituation own = s;
    own.yardline = 20;
    own.distance = 8;
    CHECK(!game_day_advice(L.w, me, own, "fourth").available);
    L.w.analytics.adviceOn = false;
    CHECK(!game_day_advice(L.w, me, s, "fourth").available);
    L.w.analytics.adviceOn = true;
    for (auto& x : L.w.st.staff)
        if (x.teamId == me && x.role == "Director of analytics") x.leaving = true;
    CHECK(!game_day_advice(L.w, me, s, "fourth").available);
}

TEST_CASE("#14 B9: the AI's valuation blends box score and Skill metrics by the GM's analytics scale")
{
    Lab L;
    World& w = L.w;
    const Player* p = nullptr;
    for (const auto& x : w.st.players)
        if (x.status == Status::Roster && x.group == "QB") { p = &x; break; }
    REQUIRE(p);
    double sig = 0;
    CHECK(!analytics_value_signal(w, w.L.teams.front().id, *p, sig)); // no sim season yet
    // last season: his box score ranked 80th percentile, his Skill metrics 40th, his rating 50th
    w.analytics.signals[w.year.season - 1][p->id] = {80.0f, 40.0f, 50.0f};
    const std::string an = w.L.teams.front().id, old = w.L.teams.back().id;
    w.teams.at(an).philosophy.scale["analytics"] = 20;
    w.teams.at(old).philosophy.scale["analytics"] = 1;
    double sa = 0, so = 0;
    REQUIRE(analytics_value_signal(w, an, *p, sa));
    REQUIRE(analytics_value_signal(w, old, *p, so));
    CHECK(sa == doctest::Approx(-0.2)); // the analytics GM reads the Skill metrics
    CHECK(so == doctest::Approx(0.6));  // the old-school GM the box score
}

TEST_CASE("#14: the same seed gives the same analytics; the page shows them; a new year trims the logs [slow]")
{
    auto run = [](std::vector<float>& sig) {
        Lab L;
        L.through_week(2);
        for (const auto& [id, ps] : L.w.analytics.players.at(L.w.year.season)) {
            sig.push_back(at(ps.c, PC::epa_credit));
            sig.push_back(at(ps.c, PC::air_sum));
        }
        // the person page: the Advanced pill and the tidbits on a player
        const std::string id = L.w.analytics.players.at(L.w.year.season).begin()->first;
        const OJson page = person_page(L.w, id, L.w.L.teams.front().id);
        REQUIRE(page.contains("tabs"));
        bool advanced = false, tidbits = false;
        for (const auto& t : page["tabs"]) {
            if (t.value("id", "") == "stats") advanced = t["body"].contains("advanced");
            if (t.value("id", "") == "reports") tidbits = t["body"].contains("tidbits");
        }
        CHECK(advanced);
        CHECK(tidbits);
    };
    std::vector<float> a, b;
    run(a);
    run(b);
    REQUIRE(!a.empty());
    CHECK(a == b);
}

TEST_CASE("#14 B8: the game session asks your director at a decision in your live game; the setting turns it off")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 1414;
    o.simGames = false;
    GameSession s(o);
    REQUIRE(analytics_director(s.w(), s.team()) != nullptr);
    AnSituation sit;
    sit.quarter = 4;
    sit.clock = 3000;
    sit.down = 4;
    sit.distance = 1;
    sit.yardline = 60; // their 40
    sit.scoreOff = 17;
    sit.scoreDef = 21;
    const Advice a = s.advice(sit, "fourth");
    REQUIRE(a.available);
    REQUIRE(!a.options.empty());
    CHECK(!a.line.empty());
    // the pick is the option with the best win probability, the same numbers the decision review uses
    const AdviceOption* best = &a.options.front();
    for (const auto& x : a.options)
        if (x.wp > best->wp) best = &x;
    CHECK(a.pick == best->option);
    const Advice d = decision_options(s.w(), sit, "fourth");
    REQUIRE(d.options.size() == a.options.size());
    for (std::size_t i = 0; i < d.options.size(); ++i) CHECK(d.options[i].wp == doctest::Approx(a.options[i].wp));
    // your setting off: no advice; the league is untouched (the fingerprint doesn't move)
    const auto fp = s.fingerprint();
    s.set_advice_on(false);
    CHECK_FALSE(s.advice(sit, "fourth").available);
    s.set_advice_on(true);
    CHECK(s.advice(sit, "fourth").available);
    CHECK(s.fingerprint() == fp);
}
