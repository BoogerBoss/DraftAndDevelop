// #184 (person-bible Part 12): body groups, the body and physical rolls, leadership and motor, the drills, scout lines.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <vector>

#include "footballmgmt/fog.h"
#include "footballmgmt/generator.h"
#include "footballmgmt/measurables.h"
#include "footballmgmt/progression.h"

using namespace fmgmt;

namespace {

struct Fixture {
    PlayerDefs defs = load_player_defs(DataDir());
    GeneratorData data = load_generator_data(DataDir(), defs);
};
const Fixture& fx()
{
    static const Fixture f;
    return f;
}
double r(const PlayerDefs& d, const Player& p, const char* k) { return p.ratings[static_cast<std::size_t>(d.rating(k))]; }

} // namespace

TEST_CASE("person rolls: body groups split the line; every body inside its limits; staff roll their own")
{
    const auto& f = fx();
    const PlayerDefs& d = f.defs;
    CHECK(d.body_group("OL", "LT") == "Tackle");
    CHECK(d.body_group("OL", "C") == "Guard/center");
    CHECK(d.body_group("CB", "Outside") == "CB");
    CHECK(d.body("Tackle").height.mean > d.body("Guard/center").height.mean);
    PlayerGenerator gen(d, f.data);
    Rng rng(184);
    std::map<std::string, std::vector<double>> h;
    int lefties = 0, n = 0;
    for (int k = 0; k < 4; ++k)
        for (const auto& p : gen.draft_class(32, 2027 + k, rng)) {
            const BodyDef& b = d.body(p.body.group);
            CHECK(p.body.heightIn >= b.height.lo - 0.5);
            CHECK(p.body.heightIn <= b.height.hi + 0.5);
            CHECK(p.body.weightLb >= b.weight.lo);
            CHECK(p.body.weightLb <= b.weight.hi);
            CHECK(std::fabs(p.body.armIn * 8 - std::round(p.body.armIn * 8)) < 1e-9); // eighths
            CHECK(std::fabs(p.body.handIn * 8 - std::round(p.body.handIn * 8)) < 1e-9);
            h[p.body.group].push_back(p.body.heightIn);
            lefties += p.body.leftHanded;
            ++n;
        }
    auto mean = [](const std::vector<double>& v) { double s = 0; for (double x : v) s += x; return s / v.size(); };
    REQUIRE(h.count("Tackle"));
    REQUIRE(h.count("Guard/center"));
    CHECK(mean(h["Tackle"]) > mean(h["Guard/center"]) + 1.0);
    CHECK(std::fabs(mean(h["QB"]) - 75.0) < 0.8);
    CHECK(lefties > n * 0.05);
    CHECK(lefties < n * 0.16);
    // staff: the staff curve
    double hs = 0;
    for (int k = 0; k < 400; ++k) hs += roll_body_on(d, f.data.prog, "Staff", rng).heightIn;
    CHECK(std::fabs(hs / 400 - 70.0) < 0.6);
}

TEST_CASE("person rolls: physical ratings by position, limits held, squeezed past elite")
{
    const auto& f = fx();
    const PlayerDefs& d = f.defs;
    PlayerGenerator gen(d, f.data);
    Rng rng(1841);
    std::map<std::string, std::vector<double>> speed;
    int over = 0, cbs = 0;
    for (int k = 0; k < 6; ++k)
        for (const auto& p : gen.draft_class(32, 2027 + k, rng)) {
            speed[p.body.group].push_back(r(d, p, "speed"));
            for (const auto& [ri, pr] : d.physRolls) {
                const RollDef* rr = d.roll(ri, p.body.group);
                REQUIRE(rr);
                CHECK(p.ratings[static_cast<std::size_t>(ri)] >= rr->lo);
                CHECK(p.ratings[static_cast<std::size_t>(ri)] <= rr->hi);
                CHECK(p.pot[static_cast<std::size_t>(ri)] <= rr->hi + 1e-9);
            }
            if (p.body.group == "CB") { ++cbs; over += r(d, p, "speed") > d.roll(d.rating("speed"), "CB")->elite; }
        }
    auto mean = [](const std::vector<double>& v) { double s = 0; for (double x : v) s += x; return s / v.size(); };
    // corners faster than guards by about the table's gap (87 vs 49 typical), talent lift aside
    CHECK(mean(speed["CB"]) - mean(speed["Guard/center"]) > 30);
    CHECK(mean(speed["WR"]) > mean(speed["TE"]));
    // past elite is rare (the squeeze): well under 1 in 20 corners
    REQUIRE(cbs > 50);
    CHECK(over < cbs / 20 + 2);
}

TEST_CASE("person rolls: leadership and motor are traits; the drills read the scales")
{
    const auto& f = fx();
    const PlayerDefs& d = f.defs;
    PlayerGenerator gen(d, f.data);
    Rng rng(1842);
    const int li = d.trait("leadership"), mi = d.trait("motor");
    double lsum = 0;
    int n = 0, hi = 0;
    for (const auto& p : gen.draft_class(32, 2027, rng)) {
        const int l = p.personality[static_cast<std::size_t>(li)], m = p.personality[static_cast<std::size_t>(mi)];
        CHECK(l >= 1); CHECK(l <= 20); CHECK(m >= 1); CHECK(m <= 20);
        lsum += l;
        hi += l >= 16;
        ++n;
    }
    CHECK(std::fabs(lsum / n - 10.3) < 1.2);
    CHECK(hi < n / 10);
    CHECK(drill_from_rating(d, "forty", 99) == doctest::Approx(4.22));
    CHECK(drill_from_rating(d, "forty", 49) == doctest::Approx(5.195));
    CHECK(drill_from_rating(d, "split", 99) == doctest::Approx(1.40));
    CHECK(drill_from_rating(d, "shuttle", 99) == doctest::Approx(3.81));
    CHECK(drill_from_rating(d, "vertical", 99) == doctest::Approx(45.0));
    CHECK(drill_from_rating(d, "radar", 99) == doctest::Approx(62.0));
    CHECK(height_text(75) == "6'3\" (75 in)");
    CHECK(eighths_text(32.5) == "32 1/2");
    CHECK(eighths_text(9.875) == "9 7/8");
}

TEST_CASE("person rolls: route depths roll apart, without extreme gaps (#184 111)")
{
    const auto& f = fx();
    const PlayerDefs& d = f.defs;
    PlayerGenerator gen(d, f.data);
    Rng rng(1843);
    int wrs = 0, huge = 0;
    double gapSum = 0, widest = 0;
    for (int k = 0; k < 6; ++k)
        for (const auto& p : gen.draft_class(32, 2027 + k, rng)) {
            if (p.group != "WR") continue;
            const double a = r(d, p, "short_routes"), b = r(d, p, "medium_routes"), c = r(d, p, "deep_routes");
            const double gap = std::max({a, b, c}) - std::min({a, b, c});
            gapSum += gap;
            huge += gap >= 35;
            widest = std::max(widest, gap);
            ++wrs;
        }
    REQUIRE(wrs > 50);
    MESSAGE("route depths: " << wrs << " receivers, mean widest gap " << gapSum / wrs << ", 35+ apart " << huge << ", widest " << widest);
    CHECK(gapSum / wrs > 3);       // not one shared number
    // each depth its own roll: 254 receivers gave a mean widest gap of 15 points, 2.8 % at 35+, the widest 51
    CHECK(huge <= wrs / 20);       // outliers stay rare (under 5 %)
    CHECK(widest < 60);            // and never wild
}
