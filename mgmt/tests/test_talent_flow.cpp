// MG24T: league age and talent flow (Rob's mg23-tuning note): a starting league at real ages with aged
// veterans, value for money in roster decisions, the talent-flow split and checks read at equilibrium.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/development.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/generator.h"

using namespace fmgmt;

TEST_CASE("talent flow: a generated veteran keeps his overall but carries his age (physical down)")
{
    const PlayerDefs pd = load_player_defs(DataDir());
    const GeneratorData gd = load_generator_data(DataDir(), pd);
    const DevSettings dev = load_dev_settings(DataDir(), pd);
    PlayerGenerator g(pd, gd);
    double dOverall = 0, dPhys = 0;
    int n = 0;
    for (std::uint64_t s = 1; s <= 30; ++s) {
        Rng r(s);
        PlayerSpec sp;
        sp.group = "WR";
        sp.targetOverall = 78;
        sp.age = 32;
        sp.status = Status::Roster;
        Player p = g.make(sp, r);
        const Player before = p;
        const int prime = pre_age_veteran(pd, dev, p, gd.preAgeFrom, gd.preAgeSnapShare, s);
        CHECK(prime >= p.overall);
        dOverall += p.overall - before.overall;
        dPhys += area_score(pd, p, Area::Physical) - area_score(pd, before, Area::Physical);
        ++n;
    }
    MESSAGE("pre-aged 32-year-old WRs: overall change " << dOverall / n << ", physical area change " << dPhys / n);
    CHECK(std::abs(dOverall / n) < 3.0);
    CHECK(dPhys / n < -1.0);
}

TEST_CASE("talent flow: the starting league has real ages; value for money; the flow adds up")
{
    Franchise f{DataDir(), {"stage4-8", 31}};
    World& w = f.w();
    // starting rosters (before the first draft): older than the old triangles, with real veterans
    double sum = 0;
    int n = 0, n30 = 0;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster && !p.teamId.empty()) { sum += p.age; ++n; n30 += p.age >= 30; }
    MESSAGE("generated rosters: mean age " << sum / n << ", 30+ " << 100.0 * n30 / n << " %");
    CHECK(sum / n > 26.2);
    CHECK(100.0 * n30 / n > 14);
    // value for money: the same player is worth less to a cap-tight team when he costs more than a minimum replacement
    const Player* paid = nullptr;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster && !p.teamId.empty() && release_saving(w, p.id) > 3 * minimum_salary(w, 0, cap_season(w))) { paid = &p; break; }
    REQUIRE(paid);
    const double withCost = w.value(*paid, paid->teamId);
    const double perM = w.policy.costPerMillion;
    w.policy.costPerMillion = 0;
    w.roomCache.clear();
    const double free = w.value(*paid, paid->teamId);
    w.policy.costPerMillion = perM;
    w.roomCache.clear();
    CHECK(withCost < free);
    CHECK(w.cap_tightness(paid->teamId) >= w.policy.costMinTight);
    CHECK(w.cap_tightness(paid->teamId) <= 1.0);
    // two seasons: the second snapshot splits the change in mean overall into parts that add up
    f.run_league_year();
    f.run_league_year();
    REQUIRE(w.seasonSnapshots.size() == 2);
    const Json& fl = w.seasonSnapshots[1].at("talentFlow");
    REQUIRE(fl.contains("perPlayer"));
    double parts = 0;
    for (auto it = fl.at("perPlayer").begin(); it != fl.at("perPlayer").end(); ++it) parts += it.value().get<double>();
    MESSAGE("mean overall change " << fl.at("meanChange").get<double>() << " = parts " << parts);
    CHECK(parts == doctest::Approx(fl.at("meanChange").get<double>()).epsilon(0.02).scale(1.0));
    CHECK(fl.at("counts").at("rookiesIn").get<int>() > 0);
    // checks at equilibrium carry trend checks
    bool trend = false;
    for (const auto& c : franchise_sanity(w)) trend = trend || c.group == "trend";
    CHECK(trend);
}
