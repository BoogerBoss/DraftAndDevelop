// MG22A: aging by position (docs/research/position-aging.md): per-area ages, per-role specialist ages,
// the cliff, the RB and specialist decline levers, rookie TEs further below potential, "Falling fast".
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/development.h"
#include "footballmgmt/fog.h"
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

Player make(const std::string& group, const std::string& role, double target, int age, std::uint64_t seed, Status st = Status::Roster)
{
    PlayerGenerator g(fx().defs, fx().data);
    Rng rng(seed);
    PlayerSpec s;
    s.group = group;
    s.role = role;
    s.targetOverall = target;
    s.age = age;
    s.status = st;
    return g.make(s, rng);
}

struct Phases {
    double plateau = 0, slide = 0, cliff = 0; // mean overall change a year: before the overall peak end, end..cliff, the first 3 cliff years
    int nPlateau = 0, nSlide = 0, nCliff = 0;
};

// a starter (80 % of snaps, average coaching) from 25 until he is far past his cliff
Phases decline_profile(const std::string& group, const std::string& role, int seeds = 40)
{
    Phases ph;
    for (std::uint64_t s = 1; s <= static_cast<std::uint64_t>(seeds); ++s) {
        Player p = make(group, role, 82, 25, s * 7919);
        DevInputs in;
        in.snapShare = 0.8;
        Rng rng(s);
        for (int age = 25; age < p.cliffAge + 3 && age < 46; ++age) {
            p.age = age;
            const DevYear y = develop_one_year(fx().defs, fx().dev, p, in, rng);
            const double d = y.overallAfter - y.overallBefore;
            if (age >= p.cliffAge) { ph.cliff += d; ++ph.nCliff; }
            else if (age > (p.ages[0].end + p.ages[1].end) / 2) { ph.slide += d; ++ph.nSlide; } // past the overall peak end (between the physical and technical ends)
            else if (age >= 26) { ph.plateau += d; ++ph.nPlateau; }
        }
    }
    ph.plateau /= std::max(1, ph.nPlateau);
    ph.slide /= std::max(1, ph.nSlide);
    ph.cliff /= std::max(1, ph.nCliff);
    return ph;
}

} // namespace

TEST_CASE("aging: decline is gentle-to-moderate from peak end to the cliff, steep from it (position-aging.md 1b)")
{
    const std::vector<std::pair<std::string, std::string>> groups{{"QB", ""}, {"RB", ""}, {"WR", ""}, {"TE", ""}, {"OL", ""}, {"DL", ""},
                                                                   {"Edge", ""}, {"LB", ""}, {"CB", ""}, {"S", ""}, {"ST", "K"}, {"ST", "P"}};
    std::map<std::string, Phases> res;
    for (const auto& [g, r] : groups) {
        const Phases ph = decline_profile(g, r);
        res[g + r] = ph;
        MESSAGE(g << (r.empty() ? "" : "/" + r) << ": plateau " << ph.plateau << " a year, peak end to cliff " << ph.slide << " (" << ph.nSlide
                  << " player-years), from the cliff " << ph.cliff);
        if (g == "ST") continue; // specialists: checked below
        if (g != "QB") CHECK(ph.slide < -1.0); // QBs keep a long, gentle prime (lever 1: physical is 5 % of the QB overall)
        CHECK(ph.slide > -4.0);
        CHECK(ph.cliff < -4.5);
        CHECK(ph.cliff > -11.0); // RBs fall hardest
        CHECK(ph.cliff < ph.slide - 1.5);
    }
    CHECK(res["RB"].slide < res["WR"].slide);    // the steep RB lever
    CHECK(res["STK"].slide > res["QB"].slide);   // gentle specialist tails
}

TEST_CASE("aging: K, P and LS take their own ages; everyone gets a cliff in the group's range, after the physical end")
{
    const auto& gd = fx().defs.group("ST");
    REQUIRE(gd.roleAges.count("K"));
    REQUIRE(gd.roleAges.count("P"));
    std::map<std::string, double> cliff;
    for (const std::string role : {"K", "P", "LS"})
        for (std::uint64_t s = 1; s <= 30; ++s) {
            const Player p = make("ST", role, 75, 24, s);
            CHECK(p.cliffAge > p.ages[0].end);
            cliff[role] += p.cliffAge / 30.0;
        }
    MESSAGE("mean cliff: K " << cliff["K"] << ", P " << cliff["P"] << ", LS " << cliff["LS"]);
    CHECK(cliff["K"] > cliff["P"]);
    CHECK(cliff["K"] >= 39);
    double qb = 0, rb = 0;
    for (std::uint64_t s = 1; s <= 40; ++s) {
        qb += make("QB", "", 75, 24, s).cliffAge / 40.0;
        rb += make("RB", "", 75, 24, s).cliffAge / 40.0;
    }
    MESSAGE("mean cliff: QB " << qb << ", RB " << rb);
    CHECK(qb > 35);
    CHECK(rb < 31.5);
}

TEST_CASE("aging: a serious injury brings the cliff forward a year")
{
    Player p = make("WR", "", 80, 28, 5);
    const int before = p.cliffAge;
    apply_injury(fx().defs, fx().dev, p, fx().dev.injuryBodyParts.begin()->first, 9);
    CHECK(p.cliffAge == std::max(p.age + 1, before - 1));
    const int after = p.cliffAge;
    apply_injury(fx().defs, fx().dev, p, fx().dev.injuryBodyParts.begin()->first, 2);
    CHECK(p.cliffAge == after); // a minor one does not
}

TEST_CASE("aging: rookie TEs start further below their potential than rookie WRs")
{
    double te = 0, wr = 0;
    for (std::uint64_t s = 1; s <= 60; ++s) {
        const Player t = make("TE", "", 62, 21, s, Status::DraftProspect);
        const Player w = make("WR", "", 62, 21, s, Status::DraftProspect);
        te += (t.potential(fx().defs) - t.overall) / 60.0;
        wr += (w.potential(fx().defs) - w.overall) / 60.0;
    }
    MESSAGE("mean rookie gap: TE " << te << ", WR " << wr);
    CHECK(te > wr + 2);
}

TEST_CASE("aging: the scouting trend words end in \"Falling fast\" for a steep drop")
{
    const FogSettings fs = load_fog_settings(DataDir(), fx().defs);
    REQUIRE(fs.trend.size() >= 5);
    CHECK(fs.trend.back().label == "Falling fast");
    CHECK(fs.trend[fs.trend.size() - 2].label == "Declining");
}
