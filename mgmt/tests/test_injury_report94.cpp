// #94 (Rob 2026-11-24): the injury report reworked. "There are no injury report lies": the doctor's Injuries section of
// the practice report, honest for every team; designations are chances with a game-day readiness roll; a poor doctor is
// a step off more often than a good one.
#include <doctest/doctest.h>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 9494}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
    std::vector<Player*> starters;
    Lab()
    {
        build_all_depth_charts(w);
        for (const auto& [slot, ids] : w.teams.at(A).depth.chart.at("base_off"))
            if (!ids.empty()) starters.push_back(w.player(ids.front()));
        for (Player* p : starters)
            for (const char* k : {"resilience", "competitiveness"}) p->personality[static_cast<std::size_t>(w.pd.trait(k))] = 20; // all willing
    }
    void hurt(Player* p, const char* type, const char* tier, int games)
    {
        PlayerFile& f = w.file(p->id);
        f.injuryType = type;
        f.injuryTier = tier;
        f.injuryPart = w.healthData.at("injuryTypes").at(type).at("part").get<std::string>();
        f.injuryGames = games;
        f.injuryLo = f.injuryHi = games;
        f.injuryDay = w.today;
    }
    const InjuryReportLine* line(const Player* p) const
    {
        for (const auto& l : w.teams.at(A).injuryReports.back().lines)
            if (l.playerId == p->id) return &l;
        return nullptr;
    }
    void set_diagnosis(int v)
    {
        for (auto& s : w.st.staff)
            if (s.teamId == A && s.role == "Team doctor") s.ratings[static_cast<std::size_t>(w.sd.rating("diagnosis"))] = v;
    }
};

} // namespace

TEST_CASE("#94: honest for every team - Out is a fact (a Serious injury, games left), a one-game sitter may heal in time")
{
    Lab L;
    REQUIRE(L.starters.size() >= 4);
    L.hurt(L.starters[0], "hamstring_strain", "Minor", 1);
    L.hurt(L.starters[1], "mcl_sprain", "Serious", 5);
    L.hurt(L.starters[2], "high_ankle_sprain", "Moderate", 3); // not cleared to play hurt yet
    L.hurt(L.starters[3], "high_ankle_sprain", "Moderate", 1);
    L.w.teams.at(L.A).hurtCalls[L.starters[3]->id] = "sit"; // sat by the call, one game left
    health_week(L.w, L.A, 1);
    const auto* a = L.line(L.starters[0]);
    const auto* b = L.line(L.starters[1]);
    const auto* c = L.line(L.starters[2]);
    const auto* d = L.line(L.starters[3]);
    REQUIRE(a);
    REQUIRE(b);
    REQUIRE(c);
    REQUIRE(d);
    CHECK(a->chance > 0.5);
    CHECK(a->trueDesignation == "Questionable");
    CHECK(a->designation != "Out");
    CHECK(b->chance == 0.0);
    CHECK(b->designation == "Out");
    CHECK(b->days[0] == "Out");
    CHECK_FALSE(b->timeline.empty()); // a longer injury gets a public word
    CHECK(c->designation == "Out");
    CHECK(d->chance > 0.0); // his body may be ready by Sunday: about one in four
    CHECK(d->chance < 0.5);
    CHECK(d->trueDesignation == "Doubtful");
    // game day: Out never plays
    health_game_day(L.w, L.A, 1);
    CHECK_FALSE(L.line(L.starters[1])->played);
    CHECK_FALSE(L.line(L.starters[2])->played);
    CHECK(L.w.injured(*L.starters[1]));
    CHECK(L.w.injured(*L.starters[2]));
    // a one-game sitter who is ready plays healed (no playing-hurt flag)
    if (L.line(L.starters[3])->played) {
        CHECK_FALSE(L.w.injured(*L.starters[3]));
        CHECK_FALSE(L.w.files.at(L.starters[3]->id).playingThrough);
    }
}

TEST_CASE("#94: designations are chances - Questionable mostly plays, Doubtful sometimes, Out never")
{
    Lab L;
    REQUIRE(L.starters.size() >= 4);
    int qN = 0, qP = 0, dN = 0, dP = 0, oP = 0;
    Rng r(94);
    for (int trial = 0; trial < 250; ++trial) {
        ++L.w.today; // a fresh draw each time
        for (int i = 0; i < 4; ++i) L.hurt(L.starters[static_cast<std::size_t>(i)], "hamstring_strain", "Minor", r.chance(0.5) ? 1 : 2);
        health_week(L.w, L.A, 1);
        health_game_day(L.w, L.A, 1);
        for (int i = 0; i < 4; ++i) {
            const Player* p = L.starters[static_cast<std::size_t>(i)];
            const auto* l = L.line(p);
            REQUIRE(l);
            CHECK(l->played == !L.w.injured(*p)); // ready means available, not ready means out
            if (l->designation == "Questionable") { ++qN; qP += l->played; }
            if (l->designation == "Doubtful") { ++dN; dP += l->played; }
            if (l->designation == "Out") oP += l->played;
        }
    }
    MESSAGE("Questionable " << qP << " of " << qN << " played; Doubtful " << dP << " of " << dN);
    REQUIRE(qN > 100);
    REQUIRE(dN > 100);
    CHECK(qP > qN * 55 / 100);
    CHECK(qP < qN * 90 / 100);
    CHECK(dP > dN * 10 / 100);
    CHECK(dP < dN * 45 / 100);
    CHECK(oP == 0);
}

TEST_CASE("#94: a poor doctor's designation is a step off more often than a good one's")
{
    auto offRate = [](int diagnosis) {
        Lab L;
        L.set_diagnosis(diagnosis);
        int n = 0, off = 0;
        Rng r(41);
        for (int trial = 0; trial < 200; ++trial) {
            ++L.w.today;
            for (int i = 0; i < 4; ++i) L.hurt(L.starters[static_cast<std::size_t>(i)], "hamstring_strain", "Minor", r.chance(0.5) ? 1 : 2);
            health_week(L.w, L.A, 1);
            for (const auto& l : L.w.teams.at(L.A).injuryReports.back().lines)
                if (l.trueDesignation != "Out") { ++n; off += l.designation != l.trueDesignation; }
        }
        return n > 0 ? 100.0 * off / n : -1.0;
    };
    const double poor = offRate(4), good = offRate(17);
    MESSAGE("a step off: poor doctor " << poor << " %, good doctor " << good << " %");
    CHECK(poor > good);
    CHECK(poor > 8.0);
    CHECK(good < 8.0);
}
