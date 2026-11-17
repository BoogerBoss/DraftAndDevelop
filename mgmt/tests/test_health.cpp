// MG26: injuries with fogged recovery ranges, playing hurt, the Wednesday report, travel, seasonal bands,
// coach traits and facilities (Topic 4 C-D, #11, T1, P3, P5, P6).
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2626}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

} // namespace

TEST_CASE("health: an injury has a body part, a severity and a recovery range the team sees")
{
    Lab L;
    Rng r(3);
    int covered = 0, n = 0;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (n >= 20) break;
        inflict_injury(L.w, L.A, p->id, "injury", r);
        const PlayerFile& f = L.w.files.at(p->id);
        CHECK_FALSE(f.injuryPart.empty());
        CHECK(f.injuryGames >= 1);
        CHECK(f.injurySeverity >= 1);
        CHECK(f.injuryLo <= f.injuryHi);
        covered += f.injuryLo <= f.injuryGames && f.injuryGames <= f.injuryHi;
        ++n;
    }
    MESSAGE("true games inside the team's range: " << covered << " of " << n);
    CHECK(covered >= n * 6 / 10);
    // a severe knee injury costs speed for good
    Player* p = L.w.on_team(L.A, Status::Roster).back();
    const double speed = p->ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))];
    L.w.policy.injuryGamesOut = {{12, 1.0}};
    inflict_injury(L.w, L.A, p->id, "injury", r, "knee");
    CHECK(L.w.files.at(p->id).injurySeverity >= L.w.healthData.at("permanentFrom").get<int>());
    CHECK(p->ratings[static_cast<std::size_t>(L.w.pd.rating("speed"))] < speed);
}

TEST_CASE("health: the Wednesday report lists the hurt; a willing starter plays through a knock")
{
    Lab L;
    build_all_depth_charts(L.w);
    Rng r(5);
    L.w.policy.injuryGamesOut = {{1, 1.0}};
    int listed = 0;
    for (Player* p : L.w.on_team(L.A, Status::Roster)) {
        inflict_injury(L.w, L.A, p->id, "injury", r);
        if (++listed >= 12) break;
    }
    health_week(L.w, L.A, 1);
    REQUIRE_FALSE(L.w.teams.at(L.A).injuryReports.empty());
    const auto& rep = L.w.teams.at(L.A).injuryReports.back();
    CHECK(rep.lines.size() >= 10);
    int through = 0;
    for (const auto& l : rep.lines) {
        const PlayerFile& f = L.w.files.at(l.playerId);
        if (f.playingThrough) {
            ++through;
            CHECK(l.truth == "Questionable");
            CHECK_FALSE(L.w.injured(*L.w.player(l.playerId))); // he's available
        }
    }
    MESSAGE("playing through: " << through << " of " << rep.lines.size());
}

TEST_CASE("health: travel tiers, east-bound trips and rotation")
{
    Lab L;
    double maxPen = 0;
    for (const auto& t : L.w.L.teams)
        for (const auto& u : L.w.L.teams)
            if (t.id != u.id) {
                const double pen = travel_penalty(L.w, t.id, u.id);
                CHECK(pen >= 0);
                maxPen = std::max(maxPen, pen);
            }
    MESSAGE("largest travel penalty " << maxPen);
    CHECK(maxPen > 0);
    CHECK(rotation_backup_share(L.w, L.A, "DL") == doctest::Approx(0.0)); // no plan yet: normal
}

TEST_CASE("health: seasonal fog bands are wide for rookies and lean toward last year's version")
{
    Lab L;
    const Player* rookie = nullptr;
    const Player* vet = nullptr;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (!rookie && p->yearsPro == 0) rookie = p;
        if (!vet && p->yearsPro >= 6) vet = p;
    }
    REQUIRE(vet);
    if (rookie) CHECK(season_band(L.w, L.A, *rookie).second > season_band(L.w, L.A, *vet).second);
    Player declined = *vet;
    declined.prevOverall = vet->overall + 6;
    const auto b = season_band(L.w, L.A, declined);
    MESSAGE("a veteran 6 down on last year: seen at " << b.first << " +/- " << b.second << " (true " << declined.overall << ")");
    CHECK(b.first > declined.overall); // the regression is hidden early in the season
}

TEST_CASE("health: every coach has 1-2 special traits; facilities are bought, built and felt")
{
    Lab L;
    std::set<std::string> roles;
    for (const auto& r : L.w.traitData.at("coachRoles")) roles.insert(r.get<std::string>());
    for (const auto& s : L.w.st.staff) {
        if (!roles.count(s.role)) { CHECK(s.traits.empty()); continue; }
        CHECK(s.traits.size() >= 1);
        CHECK(s.traits.size() <= 2);
    }
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        const double c = coaching_input(L.w, L.A, *p);
        CHECK(c >= 0);
        CHECK(c <= 1);
    }
    auto& fac = L.w.teams.at(L.A).facilities;
    REQUIRE(fac.size() == 5);
    fac["training"].level = 2;
    const double before = facility_effect(L.w, L.A, "training");
    REQUIRE(buy_facility_level(L.w, L.A, "training", 5).empty());
    CHECK_FALSE(buy_facility_level(L.w, L.A, "training", 5).empty()); // already building
    L.w.today = fac["training"].readyDay;
    facilities_daily(L.w);
    CHECK(fac["training"].level == 5);
    CHECK(facility_effect(L.w, L.A, "training") > before);
}
