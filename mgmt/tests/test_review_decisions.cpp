#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/development.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/generator.h"

using namespace fmgmt;

// MG18D: Rob's Topics 1-2 review decisions (docs/handoffs/topics-1-2-review-decisions.md).

TEST_CASE("review: potential is a soft ceiling for technical and mental ratings - invested growth goes a little past it, never past +3; hard ones stop")
{
    DataDir dir;
    const PlayerDefs d = load_player_defs(dir);
    const GeneratorData g = load_generator_data(dir, d);
    PlayerGenerator gen(d, g);
    Rng rng(77);
    PlayerSpec spec;
    spec.group = "WR";
    spec.role = "Boundary";
    spec.targetOverall = 74;
    spec.age = 22;
    spec.status = Status::Roster;
    Player young = gen.make(spec, rng);
    young.pot = young.ratings; // already at every potential
    refresh(d, young);
    const int pot = young.overallPotential;
    int best = 0;
    for (int y = 0; y < 6; ++y) {
        develop_season_standard(d, g.prog, young, 1.0, false);
        best = std::max(best, young.overall);
        CHECK(young.overall <= pot + 3); // the hard limit
    }
    MESSAGE("a 22-year-old at potential " << pot << " with full investment peaks at " << best);
    CHECK(best > pot); // effort shows
    for (std::size_t i = 0; i < d.ratings.size(); ++i)
        if (hard_column(d.ratings[i].column)) CHECK(young.ratings[i] <= young.pot[i] + 1e-6); // hard potentials stop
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
