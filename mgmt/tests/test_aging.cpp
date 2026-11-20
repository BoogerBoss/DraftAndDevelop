// MG22A aging by position (docs/research/position-aging.md) on the weekly model (progression.md section 6): per-column
// ages from the position's base ages and his dials, the cliff, the RB and specialist decline levers, "Falling fast".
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
    s.share = 0.8;
    return g.make(s, rng);
}

struct Phases {
    double plateau = 0, slide = 0, cliff = 0; // mean overall change a year: before the overall peak end, end..cliff, the first 3 cliff years
    int nPlateau = 0, nSlide = 0, nCliff = 0;
};

// a starter (80 % of snaps, a reference season of practice) from 25 until he is far past his cliff
Phases decline_profile(const std::string& group, const std::string& role, int seeds = 30)
{
    Phases ph;
    for (std::uint64_t s = 1; s <= static_cast<std::uint64_t>(seeds); ++s) {
        Player p = make(group, role, 82, 25, s * 7919);
        for (int age = 25; age < p.cliffAge + 3 && age < 46; ++age) {
            p.age = age;
            refresh(fx().defs, p);
            const int before = p.overall;
            develop_season_standard(fx().defs, fx().data.prog, p, 0.8, false);
            const double d = p.overall - before;
            if (age >= p.cliffAge) { ph.cliff += d; ++ph.nCliff; }
            else if (age > (p.colAges[ColSpeed].end + p.colAges[ColTechnical].end) / 2) { ph.slide += d; ++ph.nSlide; } // past the overall peak end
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
        CHECK(ph.plateau > -1.0);  // holding his level in his prime
        if (ph.nSlide >= 10) CHECK(ph.slide < -0.3); // a handful of player-years can't judge it (DL: the technical prime outlasts the cliff)
        CHECK(ph.slide > -4.5);
        CHECK(ph.cliff < -2.5); // DL: the technical prime runs past the cliff age, so its cliff is the gentlest
        CHECK(ph.cliff > -12.0);
        CHECK(ph.cliff < ph.slide - 1.0);
    }
    CHECK(res["RB"].cliff < res["QB"].cliff);   // the steep RB lever
    CHECK(res["STK"].slide > res["RB"].slide);  // gentle specialist tails
}

TEST_CASE("aging: per-column ages follow the position base and his dials; K, P and LS take their own; the cliff after the physical end")
{
    const auto& gd = fx().defs.group("ST");
    REQUIRE(gd.roleAges.count("K"));
    REQUIRE(gd.roleAges.count("P"));
    std::map<std::string, double> cliff;
    for (const std::string role : {"K", "P", "LS"})
        for (std::uint64_t s = 1; s <= 30; ++s) {
            const Player p = make("ST", role, 75, 24, s);
            CHECK(p.cliffAge > p.colAges[ColSpeed].end);
            cliff[role] += p.cliffAge / 30.0;
        }
    MESSAGE("mean cliff: K " << cliff["K"] << ", P " << cliff["P"] << ", LS " << cliff["LS"]);
    CHECK(cliff["K"] > cliff["P"] - 1);
    CHECK(cliff["K"] >= 38);
    double qb = 0, rb = 0;
    int ordered = 0;
    for (std::uint64_t s = 1; s <= 40; ++s) {
        const Player q = make("QB", "", 75, 24, s);
        qb += q.cliffAge / 40.0;
        rb += make("RB", "", 75, 24, s).cliffAge / 40.0;
        // speed and movement peak and fall first; size holds a little longer; technical, then mental last
        ordered += q.colAges[ColSpeed].end <= q.colAges[ColSize].end && q.colAges[ColSize].end <= q.colAges[ColTechnical].end + 1 &&
                   q.colAges[ColTechnical].end <= q.colAges[ColMental].end;
        CHECK(q.colAges[ColSpeed].peak >= fx().data.prog.minPeak); // no peak before 21
    }
    MESSAGE("mean cliff: QB " << qb << ", RB " << rb << "; column order kept for " << ordered << " of 40");
    CHECK(qb > 35);
    CHECK(rb < 31.5);
    CHECK(ordered >= 36);
}

TEST_CASE("aging: the dials have outlier tails; long and short primes both happen (#2 section 5)")
{
    int longPrime = 0, shortPrime = 0, extreme = 0;
    const int n = 600;
    for (int s = 1; s <= n; ++s) {
        const Player p = make("WR", "", 70, 22, static_cast<std::uint64_t>(s) * 31);
        longPrime += p.dials.peakLength >= 2.0;
        shortPrime += p.dials.peakLength <= -2.0;
        extreme += std::fabs(p.dials.peakLength) >= 4.5; // past 3 sd: only the tails get there
    }
    MESSAGE("peak length: long (+2y) " << longPrime << ", short (-2y) " << shortPrime << ", beyond 3 sd " << extreme << " of " << n);
    CHECK(longPrime > n / 40); // both happen (sd 0.95 years plus the tails)
    CHECK(shortPrime > n / 40);
    CHECK(extreme >= 1);
    CHECK(extreme < n / 20);
}

TEST_CASE("aging: the scouting trend words end in \"Falling fast\" for a steep drop")
{
    const FogSettings fs = load_fog_settings(DataDir(), fx().defs);
    REQUIRE(fs.trend.size() >= 5);
    CHECK(fs.trend.back().label == "Falling fast");
    CHECK(fs.trend[fs.trend.size() - 2].label == "Declining");
}
