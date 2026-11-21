// #9 AI valuation, #10 league moves and news, #11 section 1 projection engine (AV1-AV9).
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/valuation.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

std::vector<const Player*> roster(const World& w, const std::string& team)
{
    std::vector<const Player*> v = w.on_team(team, Status::Roster);
    return v;
}

} // namespace

TEST_CASE("AV1 projection: growth for the young, decline past the peak, a band that widens, team control by season")
{
    Lab L;
    const int first = horizon_first_season(L.w);
    const Player *young = nullptr, *old = nullptr;
    for (const auto& t : L.w.L.teams)
        for (const Player* p : roster(L.w, t.id)) {
            const Belief b = believed(L.w, t.id, *p);
            if (!young && p->age <= 22 && b.potential > b.overall + 8) young = p;
            if (!old && p->age >= 33 && p->group != "ST") old = p;
        }
    REQUIRE(young);
    REQUIRE(old);
    const Projection& py = project(L.w, young->teamId, *young);
    REQUIRE(py.seasons.size() == 4);
    CHECK(py.seasons[0].season == first);
    CHECK(py.seasons[3].median > py.seasons[0].median + 2);
    for (std::size_t y = 1; y < 4; ++y) CHECK(py.seasons[y].sd >= py.seasons[y - 1].sd - 1e-9);
    // never past what his team believes his potential is (plus scheme fit)
    const Belief by = believed(L.w, young->teamId, *young);
    CHECK(py.seasons[3].median <= std::max(by.potential, by.overall) + 10);
    const Projection& po = project(L.w, old->teamId, *old);
    CHECK(po.seasons[3].median < po.seasons[0].median - 3);
    // quantiles: below the median under 50 %, above it over
    CHECK(py.seasons[2].at(0.2) < py.seasons[2].median);
    CHECK(py.seasons[2].at(0.8) > py.seasons[2].median);

    // control: under contract with a cap hit, then a free-agency class with a keep chance under 1
    const Player* expiring = nullptr;
    for (const Player* p : roster(L.w, L.A))
        if (L.w.contracts.count(p->id) && L.w.contracts.at(p->id).last_real_season() == first) { expiring = p; break; }
    REQUIRE(expiring);
    const Projection& pe = project(L.w, L.A, *expiring);
    CHECK(pe.seasons[0].control == "contract");
    CHECK(pe.seasons[0].keep == doctest::Approx(1.0));
    CHECK(pe.seasons[0].capHit > 0);
    CHECK((pe.seasons[1].control == "ufa" || pe.seasons[1].control == "rfa" || pe.seasons[1].control == "erfa"));
    CHECK(pe.seasons[1].keep < 1.0);
    CHECK(pe.seasons[1].capHit == 0);
    // a later UFA season is less likely to be kept than the first
    if (pe.seasons[1].control == "ufa") CHECK(pe.seasons[2].keep <= pe.seasons[1].keep + 1e-9);
}

TEST_CASE("AV1 projection: each team's own view; cached for the day; an injury refreshes it and costs games")
{
    Lab L;
    // another team reads a player it barely knows with a wider band than his own team does
    const Player* p = nullptr;
    for (const Player* q : roster(L.w, L.B))
        if (q->age >= 25 && q->age <= 29 && known_pct(L.w, L.A, *q, TrFootball) < 60) { p = q; break; }
    REQUIRE(p);
    const Projection& mine = project(L.w, L.B, *p);
    const Projection& theirs = project(L.w, L.A, *p);
    CHECK(theirs.seasons[0].sd > mine.seasons[0].sd);
    // cached: the same object until something changes
    CHECK(&project(L.w, L.B, *p) == &mine);
    const double before = mine.seasons[0].games;
    CHECK(before == doctest::Approx(1.0));
    PlayerFile& f = L.w.file(p->id);
    f.injuryGames = 6;
    f.injuryLo = 4;
    f.injuryHi = 8;
    const Projection& hurt = project(L.w, L.B, *p);
    CHECK(hurt.seasons[0].games < 0.8);
    CHECK(hurt.seasons[1].games == doctest::Approx(1.0));
}

TEST_CASE("AV1 projected depth: best projected first per group and season; players not kept drop out")
{
    Lab L;
    const ProjectedDepth d = project_depth(L.w, L.A, 0.5);
    REQUIRE(d.seasons.size() == 4);
    for (const auto& season : d.seasons)
        for (const auto& [g, v] : season) {
            for (std::size_t i = 1; i < v.size(); ++i) CHECK(v[i - 1].overall >= v[i].overall);
            for (const auto& s : v) CHECK(s.keep >= 0.5);
        }
    // fewer players are projected to be held in Y4 than in Y1 (deals end)
    std::size_t y1 = 0, y4 = 0;
    for (const auto& [g, v] : d.seasons[0]) y1 += v.size();
    for (const auto& [g, v] : d.seasons[3]) y4 += v.size();
    CHECK(y4 < y1);
}

TEST_CASE("AV2 horizon: weights by lean sum to one; win-now GMs weight this season more; a lost season moves weight on")
{
    Lab L;
    auto& ph = L.w.teams.at(L.A).philosophy.scale;
    ph["win_now"] = 20;
    const auto now = horizon_weights(L.w, L.A);
    ph["win_now"] = 1;
    const auto later = horizon_weights(L.w, L.A);
    CHECK(now[0] + now[1] + now[2] + now[3] == doctest::Approx(1.0));
    CHECK(later[0] + later[1] + later[2] + later[3] == doctest::Approx(1.0));
    CHECK(now[0] > later[0] + 0.2);
    CHECK(later[3] > now[3]);
    // the owner's horizon moves the lean up to 2 points
    ph["win_now"] = 10;
    L.w.teams.at(L.A).owner.scales["horizon"] = 1;
    const double eager = effective_lean(L.w, L.A);
    L.w.teams.at(L.A).owner.scales["horizon"] = 20;
    const double patient = effective_lean(L.w, L.A);
    CHECK(eager == doctest::Approx(12.0));
    CHECK(patient == doctest::Approx(8.0));
}

TEST_CASE("AV2 season worth: (games left + playoff games) / season x (0.3 + 0.7 x odds); 2-9 sells, 8-3 buys")
{
    Lab L;
    const SeasonOutlook pre = season_outlook(L.w, L.A);
    CHECK(pre.gamesLeft == doctest::Approx(pre.fullSeason));
    CHECK(pre.worth > 0.3);
    CHECK(pre.worth <= 1.2);
    // fake a 2-9 start for A and an 8-3 start for B
    auto& res = L.w.season.results;
    res.clear();
    for (int i = 0; i < 11; ++i) {
        GameResult a;
        a.week = i + 1;
        a.home = L.A;
        a.away = "ZZZ";
        a.homeScore = i < 2 ? 21 : 10;
        a.awayScore = 14;
        res.push_back(a);
        GameResult b = a;
        b.home = L.B;
        b.homeScore = i < 8 ? 21 : 10;
        res.push_back(b);
    }
    L.w.season.season = horizon_first_season(L.w);
    L.w.season.complete = false;
    const SeasonOutlook bad = season_outlook(L.w, L.A), good = season_outlook(L.w, L.B);
    CHECK(bad.odds < 0.15);
    CHECK(good.odds > 0.6);
    CHECK(bad.worth < 0.25);
    CHECK(good.worth > 0.25);
    CHECK(good.worth > 2 * bad.worth);
}

TEST_CASE("AV2 player value: over replacement, from the team's own view; young growth vs a declining veteran by lean")
{
    Lab L;
    // replacement levels: every group has one, below its best players
    for (const char* g : {"QB", "RB", "WR", "OL", "DL", "LB", "CB", "S"}) {
        const double rep = replacement_level(L.w, g);
        CHECK(rep > 40);
        CHECK(rep < 80);
    }
    CHECK(value_curve(L.w, 85) > 4 * value_curve(L.w, 70));
    // a good young player and a declining veteran on A: the rebuild GM likes the young one more than the win-now GM
    const Player *young = nullptr, *vet = nullptr;
    for (const Player* p : roster(L.w, L.A)) {
        const Belief b = believed(L.w, L.A, *p);
        if (p->age <= 24 && b.potential > b.overall + 5 && b.overall >= 65 && (!young || b.overall > believed(L.w, L.A, *young).overall)) young = p;
        if (p->age >= 31 && b.overall >= 70 && p->group != "ST" && p->group != "QB" && (!vet || b.overall > believed(L.w, L.A, *vet).overall)) vet = p;
    }
    REQUIRE(young);
    REQUIRE(vet);
    auto& ph = L.w.teams.at(L.A).philosophy.scale;
    ph["win_now"] = 1;
    const double yR = player_value(L.w, L.A, *young).value, vR = player_value(L.w, L.A, *vet).value;
    ph["win_now"] = 20;
    const double yW = player_value(L.w, L.A, *young).value, vW = player_value(L.w, L.A, *vet).value;
    CHECK(yR / std::max(1e-9, vR) > yW / std::max(1e-9, vW));
    CHECK(vW > vR);
    // a cautious GM reads an unknown player lower than an aggressive one (the quantile)
    const Player* other = nullptr;
    for (const Player* p : roster(L.w, L.B))
        if (known_pct(L.w, L.A, *p, TrFootball) < 50 && believed(L.w, L.A, *p).overall >= 72) { other = p; break; }
    REQUIRE(other);
    ph["aggressive"] = 1;
    const double cautious = player_value(L.w, L.A, *other).value;
    ph["aggressive"] = 20;
    const double bold = player_value(L.w, L.A, *other).value;
    CHECK(bold > cautious);
}
