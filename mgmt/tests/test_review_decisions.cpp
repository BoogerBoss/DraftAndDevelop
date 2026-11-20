#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/development.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/generator.h"

using namespace fmgmt;

// MG18D: Rob's Topics 1-2 review decisions (docs/handoffs/topics-1-2-review-decisions.md).

TEST_CASE("review: potential is a soft ceiling — invested growth goes a little past it, young players only, never past the limit")
{
    DataDir dir;
    const PlayerDefs d = load_player_defs(dir);
    const GeneratorData g = load_generator_data(dir, d);
    DevSettings s = load_dev_settings(dir, d);
    s.growthNoise = s.declineNoise = 0; // #31: no luck slider; this check wants the plain curve
    CHECK(s.softLimit == doctest::Approx(3));
    PlayerGenerator gen(d, g);
    Rng rng(77);
    PlayerSpec spec;
    spec.group = "WR";
    spec.role = "Boundary";
    spec.targetOverall = 74;
    spec.age = 22;
    spec.status = Status::Roster;
    Player young = gen.make(spec, rng);
    const int potIdx = d.hidden_index("potential");
    young.hidden[static_cast<std::size_t>(potIdx)] = young.overall; // already at his potential
    const int pot = young.overall;
    Player old = young;
    old.age = 32;
    DevInputs in;
    in.snapShare = 1.0;
    in.coaching = 0.9;
    in.practiceFocus = 1.0;
    int bestYoung = 0;
    for (int y = 0; y < 6; ++y) {
        Rng r(1000 + y);
        develop_one_year(d, s, young, in, r);
        bestYoung = std::max(bestYoung, young.overall);
        CHECK(young.overall <= pot + 3); // the hard limit
    }
    MESSAGE("a 22-year-old at potential " << pot << " with full investment peaks at " << bestYoung);
    CHECK(bestYoung > pot); // effort shows
    Rng r2(5);
    const int before = old.overall;
    develop_one_year(d, s, old, in, r2);
    CHECK(old.overall <= before); // past his peak: no overshoot
}

TEST_CASE("review: the potential band's minimum width loosens with accrued seasons")
{
    const FogSettings f = load_fog_settings(DataDir(), load_player_defs(DataDir()));
    CHECK(f.potential_min_width(22, 0) == 24);
    CHECK(f.potential_min_width(22, 2) == 18);
    CHECK(f.potential_min_width(24, 5) == f.potential_min_width(30, 0)); // never below the floor
}

TEST_CASE("review: name lists near the design target; renamed colleges are gone")
{
    DataDir dir;
    const Json n = dir.load("players/names/names.json");
    CHECK(n.at("first").size() >= 1100);
    CHECK(n.at("last").size() >= 4800);
    const std::string colleges = dir.load("players/names/colleges.json").dump();
    for (const char* gone : {"Red River University", "Everglades University", "Keystone University", "Sunshine Conference", "Great Lakes Athletic", "Golden Bay University"})
        CHECK(colleges.find(gone) == std::string::npos);
    CHECK(colleges.find("Sawgrass University") != std::string::npos);
}
