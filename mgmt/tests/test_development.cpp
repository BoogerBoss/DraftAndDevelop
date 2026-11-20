#include <doctest/doctest.h>

#include "footballmgmt/development.h"
#include "footballmgmt/generator.h"

using namespace fmgmt;

namespace {

struct Fx {
    PlayerDefs defs = load_player_defs(DataDir());
    GeneratorData data = load_generator_data(DataDir(), defs);
    DevSettings dev = load_dev_settings(DataDir(), defs);
};
const Fx& fx()
{
    static const Fx f;
    return f;
}

Player make(const std::string& group, double target, int age, std::uint64_t seed, Status st = Status::Roster)
{
    PlayerGenerator g(fx().defs, fx().data);
    Rng rng(seed);
    PlayerSpec s;
    s.group = group;
    s.targetOverall = target;
    s.age = age;
    s.status = st;
    return g.make(s, rng);
}

double grow(Player p, int years, const DevInputs& in, std::uint64_t seed)
{
    Rng rng(seed);
    const int start = p.overall;
    for (int y = 0; y < years; ++y) {
        develop_one_year(fx().defs, fx().dev, p, in, rng);
        p.age++;
    }
    return p.overall - start;
}

} // namespace

TEST_CASE("development: early-decline guardrail — a 99-acceleration rookie is still 97+ at 26")
{
    const auto& f = fx();
    for (std::uint64_t seed = 1; seed <= 20; ++seed) {
        Rng rng(seed);
        const auto curve = guardrail_curve(f.defs, f.dev, 10, rng);
        const double at26 = curve[static_cast<std::size_t>(f.dev.guardrailCheckAge - f.dev.guardrailStartAge)];
        CHECK(at26 >= f.dev.guardrailMin);
        CHECK(at26 <= 99);
        CHECK(curve[1] < 99.01); // it slips a little every year from day one
        CHECK(curve.back() < at26); // and declines after the physical peak end
    }
}

TEST_CASE("development: young players with room grow; veterans past their ends decline, physical first")
{
    const auto& f = fx();
    double young = 0, old = 0;
    for (std::uint64_t s = 1; s <= 10; ++s) {
        Player p = make("WR", 62, 21, s, Status::DraftProspect);
        DevInputs in;
        in.snapShare = 0.6;
        young += grow(p, 4, in, s);
        Player v = make("WR", 78, 32, s + 100);
        DevInputs vi;
        vi.snapShare = 0.8;
        Rng rng(s);
        const DevYear y = develop_one_year(f.defs, f.dev, v, vi, rng);
        old += y.overallAfter - y.overallBefore;
        CHECK(y.areaAfter[0] - y.areaBefore[0] < y.areaAfter[2] - y.areaBefore[2]); // physical falls more than mental
    }
    MESSAGE("mean 4-year growth of a 21-year-old: " << young / 10 << "; mean one-year change at 32: " << old / 10);
    CHECK(young / 10 > 5);
    CHECK(old / 10 < 0);
}

TEST_CASE("development: work ethic, playing time and coaching speed growth; out of the league speeds decline")
{
    double lazy = 0, driven = 0, bench = 0, starter = 0, poor = 0, good = 0;
    for (std::uint64_t s = 1; s <= 12; ++s) {
        Player p = make("LB", 60, 21, s, Status::DraftProspect);
        Player a = p, b = p;
        a.personality[static_cast<std::size_t>(fx().defs.trait("work_ethic"))] = 3;
        b.personality[static_cast<std::size_t>(fx().defs.trait("work_ethic"))] = 19;
        DevInputs in;
        in.snapShare = 0.5;
        lazy += grow(a, 3, in, s);
        driven += grow(b, 3, in, s);
        DevInputs none, full;
        none.snapShare = 0.0;
        full.snapShare = 1.0;
        bench += grow(p, 3, none, s);
        starter += grow(p, 3, full, s);
        DevInputs pc, gc;
        pc.coaching = 0.1;
        gc.coaching = 0.9;
        poor += grow(p, 3, pc, s);
        good += grow(p, 3, gc, s);
    }
    CHECK(driven > lazy + 3);
    CHECK(starter > bench + 3);
    CHECK(good > poor + 1);
    // unsigned veteran
    double in = 0, out = 0;
    for (std::uint64_t s = 1; s <= 10; ++s) {
        Player v = make("CB", 72, 31, s);
        DevInputs a, b;
        a.snapShare = 0.5;
        b.outOfLeague = true;
        in += grow(v, 1, a, s);
        out += grow(v, 1, b, s);
    }
    CHECK(out < in - 1);
}

TEST_CASE("development: injuries cost the affected ratings for good, less for good healers")
{
    const auto& f = fx();
    Player p = make("RB", 75, 25, 3);
    Player good = p, bad = p;
    good.hidden[static_cast<std::size_t>(f.defs.hidden_index("healing"))] = 95;
    bad.hidden[static_cast<std::size_t>(f.defs.hidden_index("healing"))] = 10;
    const double speed = p.ratings[static_cast<std::size_t>(f.defs.rating("speed"))];
    const std::vector<int> knee{f.defs.rating("speed"), f.defs.rating("acceleration"), f.defs.rating("change_of_direction"), f.defs.rating("agility")};
    const std::vector<int> knee2{f.defs.rating("balance")};
    const double lossGood = apply_injury(f.defs, f.dev, good, knee, knee2, 70);
    const double lossBad = apply_injury(f.defs, f.dev, bad, knee, knee2, 70);
    CHECK(lossBad > lossGood);
    CHECK(bad.ratings[static_cast<std::size_t>(f.defs.rating("speed"))] < speed);
    CHECK(bad.ratings[static_cast<std::size_t>(f.defs.rating("arm_strength"))] == p.ratings[static_cast<std::size_t>(f.defs.rating("arm_strength"))]);
    CHECK(bad.potential(f.defs) < p.potential(f.defs));
    // a secondary rating loses half; a rating his role doesn't use loses 30 %
    Player q = p;
    const double bal = q.ratings[static_cast<std::size_t>(f.defs.rating("balance"))];
    const double spd = q.ratings[static_cast<std::size_t>(f.defs.rating("speed"))];
    apply_injury(f.defs, f.dev, q, knee, knee2, 70);
    const double dS = spd - q.ratings[static_cast<std::size_t>(f.defs.rating("speed"))];
    const double dB = bal - q.ratings[static_cast<std::size_t>(f.defs.rating("balance"))];
    CHECK(dB <= dS * 0.5 + 0.01);
    CHECK(apply_injury(f.defs, f.dev, q, {}, {}, 70) == doctest::Approx(0));
}

TEST_CASE("development: retirement chance rises with age and for unsigned players")
{
    const auto& f = fx();
    const Player young = make("RB", 70, 24, 5), old = make("RB", 70, 32, 6);
    CHECK(retirement_chance(f.defs, f.dev, young, false) <= 0.06);
    CHECK(retirement_chance(f.defs, f.dev, old, false) > retirement_chance(f.defs, f.dev, young, false));
    CHECK(retirement_chance(f.defs, f.dev, old, true) > retirement_chance(f.defs, f.dev, old, false));
}

TEST_CASE("development: deterministic")
{
    Player p = make("QB", 66, 22, 8, Status::DraftProspect);
    Player a = p, b = p;
    Rng ra(4), rb(4);
    DevInputs in;
    in.snapShare = 0.7;
    for (int y = 0; y < 5; ++y) {
        develop_one_year(fx().defs, fx().dev, a, in, ra);
        develop_one_year(fx().defs, fx().dev, b, in, rb);
    }
    CHECK(truth_hash({a}) == truth_hash({b}));
}
