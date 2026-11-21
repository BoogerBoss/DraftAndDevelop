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
