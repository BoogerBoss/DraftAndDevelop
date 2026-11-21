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
TEST_CASE("review: #25's yearly step - the potential band's year width over a career (own and others)")
{
    const PlayerDefs d = load_player_defs(DataDir());
    const FogSettings f = load_fog_settings(DataDir(), d);
    Player p;
    p.status = Status::Roster;
    auto row = [&](double hard, int entryAge, bool own) {
        std::vector<int> out;
        p.readability = hard;
        for (int y = 0; y < 6; ++y) {
            p.yearsPro = y;
            p.age = entryAge + y;
            out.push_back(roundi(potential_year_width(f, p, own)));
        }
        return out;
    };
    // #25 section 4's scenarios: yours easy 18 14 10 6 4 4; average 24 19 14 9 4 4; hard 30 24 18 12 6 4
    CHECK(row(0.0, 21, true) == std::vector<int>{18, 14, 10, 6, 4, 4});
    CHECK(row(0.5, 21, true) == std::vector<int>{24, 19, 14, 9, 4, 4});
    CHECK(row(1.0, 21, true) == std::vector<int>{30, 24, 18, 12, 6, 4});
    // drafted at 24, easy: 14 10 6 4 4
    CHECK(row(0.0, 24, true) == std::vector<int>{14, 10, 6, 4, 4, 4});
    // another team's player, average: never under 6
    CHECK(row(0.5, 21, false) == std::vector<int>{24, 19, 14, 9, 6, 6});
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
