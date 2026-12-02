// Group 10 M2: #17 cap changes - year types, TV deals, the price index, December and cap day, the floor, AI planning.
#include <doctest/doctest.h>

#include <cmath>
#include <set>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/owner.h"

using namespace fmgmt;

namespace {

void set_cap_raters(World& w, const std::string& team, double rating)
{
    const std::size_t k = static_cast<std::size_t>(w.sd.rating("cap_management"));
    for (auto& st : w.st.staff)
        if (st.teamId == team && (st.role == "General manager" || st.role == "Assistant GM" || st.role == "President of business operations") && k < st.ratings.size())
            st.ratings[k] = rating;
}

} // namespace

TEST_CASE("cap17: the model alone - growth varies by year type, never falls, TV deals 5-11 seasons with every size of jump")
{
    Franchise f(DataDir(), {"stage4-8", 7201});
    const Json& E = f.w().businessData.at("capEconomy");
    std::vector<int> lens;
    std::vector<double> gs;
    std::set<std::string> types, cats;
    int sameType = 0, pairs = 0;
    for (int seed = 1; seed <= 20; ++seed) {
        const auto run = cap_model_run(E, static_cast<std::uint64_t>(seed), 50, &lens);
        REQUIRE(run.size() == 50);
        for (std::size_t i = 0; i < run.size(); ++i) {
            CHECK(run[i].growth >= 0.0);
            gs.push_back(run[i].growth);
            types.insert(run[i].type);
            if (!run[i].tvCategory.empty()) cats.insert(run[i].tvCategory);
            if (i > 0) { ++pairs; sameType += run[i].type == run[i - 1].type; }
        }
    }
    double m = 0, v = 0;
    for (double g : gs) m += g;
    m /= static_cast<double>(gs.size());
    for (double g : gs) v += (g - m) * (g - m);
    const double sd = std::sqrt(v / static_cast<double>(gs.size()));
    MESSAGE("mean growth " << 100 * m << " %, sd " << 100 * sd);
    CHECK(m > 0.05);
    CHECK(m < 0.07);
    CHECK(sd > 0.025);
    CHECK(types.size() == 3);
    CHECK(cats.size() == 4);
    for (int l : lens) {
        CHECK(l >= 5);
        CHECK(l <= 11);
    }
    // streaks are odds: last year's type is likelier than its base chance alone (0.15^2 + 0.65^2 + 0.2^2 = 0.485)
    CHECK(static_cast<double>(sameType) / pairs > 0.5);
    // expected growth (the projection's base): about 4.8 % a year, jumps about 11 %
    CHECK(expected_base_growth(E) == doctest::Approx(0.04775).epsilon(0.01));
    CHECK(expected_tv_jump(E) > 0.09);
}

TEST_CASE("cap17: at the start this season's cap is exact, next season's only projected; the running TV deal has 1-8 seasons left")
{
    Franchise f(DataDir(), {"stage4-8", 7202});
    World& w = f.w();
    const int s = w.year.season;
    REQUIRE(w.capEco.ready);
    CHECK(w.capEco.model == "revenue");
    CHECK(w.capBySeason.count(s) == 1);
    CHECK(w.capBySeason.count(s + 1) == 0); // nothing fixed ahead (pro timing)
    CHECK(league_cap(w, s + 1) > league_cap(w, s));
    CHECK(w.capEco.tv.end >= s);
    CHECK(w.capEco.tv.end <= s + 7);
    CHECK(w.capEco.tv.end - w.capEco.tv.start + 1 >= 5);
    CHECK(price_index(w, s) == doctest::Approx(std::pow(1.06, s - w.figures.baseSeason)));
    CHECK(price_index(w, s + 1) > price_index(w, s));
    const CapRange wide = public_cap_range(w, s + 2);
    CHECK(wide.lo < league_cap(w, s + 2));
    CHECK(wide.hi > league_cap(w, s + 2));
}

TEST_CASE("cap17: December gives a range (each staff narrows it by cap management), cap day sets the cap inside it [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 7203});
    World& w = f.w();
    const int s = w.year.season;
    const std::string good = w.L.teams[0].id, poor = w.L.teams[1].id;
    set_cap_raters(w, good, 20);
    set_cap_raters(w, poor, 1);
    const int dec = w.year.day_of("december_projection"), capDay = w.year.day_of("cap_day");
    f.run_until(dec + 1);
    const CapSeason& cs = w.capEco.seasons.at(s + 1);
    REQUIRE(cs.lo > 0);
    CHECK_FALSE(cs.type.empty());
    CHECK_FALSE(cs.announced);
    CHECK(cs.lo <= league_cap(w, s + 1));
    CHECK(league_cap(w, s + 1) <= cs.hi);
    CHECK(w.capBySeason.count(s + 1) == 0);
    const CapRange g = staff_cap_range(w, good, s + 1), p = staff_cap_range(w, poor, s + 1);
    CHECK(g.lo >= cs.lo);
    CHECK(g.hi <= cs.hi);
    CHECK(g.hi - g.lo < (cs.hi - cs.lo) / 2); // a third of the range at 20
    CHECK(p.hi - p.lo >= (cs.hi - cs.lo) * 9 / 10); // about the public range at 1
    CHECK(league_events(w, s, "cap_projection").size() == 1);
    f.run_until(capDay + 1);
    REQUIRE(w.capBySeason.count(s + 1) == 1);
    const Money cap = w.capBySeason.at(s + 1);
    CHECK(cap >= cs.lo - 100000);
    CHECK(cap <= cs.hi + 100000);
    CHECK(cap >= league_cap(w, s));
    CHECK(w.capEco.seasons.at(s + 1).announced);
    CHECK(price_index(w, s + 1) == doctest::Approx(price_index(w, s) * (1.0 + w.capEco.seasons.at(s + 1).base)));
    CHECK(staff_cap_range(w, good, s + 1).lo == cap); // exact once announced
    CHECK(planning_cap(w, poor, s + 1) == cap);
    const auto cd = league_events(w, s, "cap_day");
    REQUIRE(cd.size() == 1);
    CHECK(cd[0]->text.find("year") != std::string::npos); // "a Normal year"
}

TEST_CASE("cap17: a signed TV deal's jump lands in full on its first season's cap, and TV money rises with it [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 7204});
    World& w = f.w();
    const int s = w.year.season;
    CapEconomy& ce = w.capEco;
    ce.tv.end = s;
    ce.tv.status = "signed";
    ce.tv.category = "solid";
    ce.tv.jump = 0.12;
    ce.tv.nextLength = 8;
    CHECK(tv_jump_in(w, s + 1));
    CHECK(cap_outlook(w, w.L.teams[0].id, s + 1) == "big");
    const double tvBefore = league_tv_money_m(w, s);
    f.run_until(w.year.day_of("cap_day") + 1);
    const double g = static_cast<double>(league_cap(w, s + 1)) / static_cast<double>(league_cap(w, s)) - 1.0;
    CHECK(g >= 0.12 - 0.015 - 0.002);
    CHECK(w.capEco.seasons.at(s + 1).tvCategory == "solid");
    CHECK(tv_factor(w, s + 1) == doctest::Approx(1.0 + 0.12 * 1.3));
    CHECK(league_tv_money_m(w, s + 1) > tvBefore * 1.15);
    f.run_until(w.year.nextStart + 1);
    CHECK(ce.tv.start == s + 1);
    CHECK(ce.tv.end == s + 8);
    CHECK(ce.tv.status == "running");
}

TEST_CASE("cap17: talks open the league year before the deal's last season; the deal is signed between October and cap day [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 7205});
    World& w = f.w();
    const int s = w.year.season;
    CapEconomy& ce = w.capEco;
    ce.tv.end = s + 1;
    ce.tv.status = "talks";
    ce.tv.signDay = -1;
    const int capDay = w.year.day_of("cap_day");
    f.run_until(capDay);
    CHECK(ce.tv.status == "signed");
    CHECK(ce.tv.signDay >= day_number(s, 10, 1));
    CHECK(ce.tv.signDay < capDay);
    CHECK(ce.tv.nextLength >= 5);
    CHECK(league_events(w, s, "tv_deal").size() == 1);
    CHECK(tv_jump_in(w, s + 2) == (ce.tv.jump > 0));
    CHECK_FALSE(tv_jump_in(w, s + 1));
}

TEST_CASE("cap17: the cap never falls; the Fixed model grows by its percent; the league sets the cap with the business layer off [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 7206});
    World& w = f.w();
    const int s = w.year.season;
    const Money now = league_cap(w, s);
    CapSeason& cs = w.capEco.seasons[s + 1];
    cs.type = "flat";
    cs.base = -0.05; // a falling year can't happen in the draws; forced here
    cs.lo = cs.hi = now;
    w.capEco.tv.status = "running";
    w.capEco.tv.end = s + 5;
    cap_economy_cap_day(w);
    CHECK(league_cap(w, s + 1) == now);

    Franchise g(DataDir(), {"stage4-8", 7207});
    World& x = g.w();
    x.capEco.model = "fixed";
    x.businessData["layer"] = "off";
    const int t = x.year.season;
    g.run_until(x.year.day_of("cap_day") + 1);
    REQUIRE(x.capBySeason.count(t + 1) == 1);
    const double gr = static_cast<double>(x.capBySeason.at(t + 1)) / static_cast<double>(x.capBySeason.at(t)) - 1.0;
    CHECK(gr == doctest::Approx(x.rules.leagueAndCap.capGrowthPercent / 100.0).epsilon(0.01));
    CHECK(price_index(x, t + 1) == doctest::Approx(price_index(x, t) * (1.0 + x.rules.leagueAndCap.capGrowthPercent / 100.0)));
}

TEST_CASE("cap17: AI clubs plan with their staff's read - cautious at its low end, aggressive at its midpoint; raises follow the projected growth [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 7208});
    World& w = f.w();
    const int s = w.year.season;
    f.run_until(w.year.day_of("december_projection") + 1);
    const std::string a = w.L.teams[0].id, b = w.L.teams[1].id;
    w.capEco.staffRange[b] = w.capEco.staffRange[a];
    w.teams.at(a).philosophy.scale["aggressive"] = 1;
    w.teams.at(b).philosophy.scale["aggressive"] = 20;
    const CapRange r = staff_cap_range(w, a, s + 1);
    REQUIRE(r.hi > r.lo);
    CHECK(planning_cap(w, a, s + 1) == r.lo);
    CHECK(std::llabs(planning_cap(w, b, s + 1) - (r.lo + r.hi) / 2) <= 100000);
    CHECK(next_cap_budget(w, a) >= planning_cap(w, a, s + 1));
    const double g = planned_cap_growth(w, "", s, 4);
    CHECK(g > 0.02);
    CHECK(g < 0.15);
    const Player* p = nullptr;
    for (const auto& pl : w.st.players)
        if (pl.status == Status::Roster && pl.age <= 26 && pl.overall >= 75) { p = &pl; break; }
    REQUIRE(p);
    const ContractTerms t = market_terms(w, *p, 20000000);
    if (t.years > 1) CHECK(t.raisePerYear == doctest::Approx(std::clamp(planned_cap_growth(w, "", s, t.years + 1), 0.0, 0.15)));
}

TEST_CASE("cap17: the cash floor - the tracker's words, and a missed floor is the owner's to pay and costs the Money standing")
{
    Franchise f(DataDir(), {"stage4-8", 7209});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const FloorTracker tr = floor_tracker(w, team);
    CHECK(tr.floor > 0);
    CHECK(tr.first <= w.year.season);
    CHECK(tr.last >= w.year.season);
    CHECK((tr.word == "On track" || tr.word == "Behind" || tr.word == "Short"));
    // a block's end with every club short: the owner pays, the Money area drops
    auto& lc = w.st.league.rules.leagueAndCap;
    const int s = w.year.season + 1;
    lc.capFloorBlockYears = {s - 3, s};
    for (auto& [id, t] : w.teams)
        for (int y = s - 3; y < s; ++y) t.cap.cash[y] = league_cap(w, y) / 2;
    const double before = w.teams.at(team).owner.areas.at("money");
    cap_floor_settle(w, s);
    CHECK(w.teams.at(team).business.floorPaidM.count(s) == 1);
    CHECK(w.teams.at(team).owner.areas.at("money") < before);
    CHECK(w.teams.at(team).cap.cash[s] == 0); // not the club's cash for the new block
}
