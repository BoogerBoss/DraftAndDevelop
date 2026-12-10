// Progression (docs/design/progression.md): the weekly step, per-rating potentials, the cost, the grade factor, the
// column multipliers, owed injury points (#33 section 4), position proficiency (#26), retirement, the guardrail.
#include <doctest/doctest.h>

#include "footballmgmt/development.h"
#include "footballmgmt/generator.h"

using namespace fmgmt;

namespace {

struct Fx {
    PlayerDefs defs = load_player_defs(DataDir());
    GeneratorData data = load_generator_data(DataDir(), defs);
    DevSettings dev = load_dev_settings(DataDir(), defs);
    const ProgSettings& prog() const { return data.prog; }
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

// a prospect from the stacked rolls (#2): his talent and the prospect level
Player prospect(const std::string& group, double talent, int age, std::uint64_t seed)
{
    PlayerGenerator g(fx().defs, fx().data);
    Rng rng(seed);
    PlayerSpec s;
    s.group = group;
    s.rolled = true;
    s.level = fx().prog().prospectLevel;
    s.talent = talent;
    s.age = age;
    s.status = Status::DraftProspect;
    return g.make(s, rng);
}

// a season of the weekly model: practice at `practice` x a reference season, snap share `share`, grade `grade`
int season(Player& p, double share, double practice = 1.0, double grade = 60, double weeks = 52)
{
    const auto& d = fx().defs;
    WeekInputs in;
    in.practice.assign(d.ratings.size(), 0.0);
    in.game.assign(d.ratings.size(), 0.0);
    refresh(d, p);
    const RoleDef& role = d.role(p.bestRole);
    double maxW = 0;
    for (const auto& [i, w] : role.weights) maxW = std::max(maxW, w);
    std::vector<bool> used(d.ratings.size(), false);
    for (const auto& [i, w] : role.weights) { used[static_cast<std::size_t>(i)] = true; in.game[static_cast<std::size_t>(i)] = share * w / maxW / weeks; }
    for (std::size_t i = 0; i < d.ratings.size(); ++i) in.practice[i] = practice * (used[i] ? 1.0 : 0.3) / weeks;
    in.practiceGrade = grade;
    in.envGrade = grade;
    in.activity = std::min(1.0, 0.5 + share);
    const int before = p.overall;
    for (int k = 0; k < static_cast<int>(weeks); ++k) develop_weeks(d, fx().prog(), p, in, 1.0);
    return p.overall - before;
}

} // namespace

TEST_CASE("development: early-decline guardrail - a 99-acceleration rookie is still 97+ at 26")
{
    const auto& f = fx();
    Player g;
    const auto curve = guardrail_curve(f.defs, f.dev, f.prog(), 12, &g);
    const double at26 = curve[static_cast<std::size_t>(f.dev.guardrailCheckAge - f.dev.guardrailStartAge)];
    MESSAGE("acceleration by age from 21: " << curve[0] << " " << curve[2] << " " << curve[5] << " " << curve[8] << " " << curve.back());
    CHECK(at26 >= f.dev.guardrailMin);
    CHECK(at26 <= 99);
    CHECK(curve[1] < 99.01);    // it slips a little every year from day one
    CHECK(curve.back() < at26); // and declines after the physical peak end
}

TEST_CASE("development: every rating has its own potential; overall potential is derived from them (progression section 2)")
{
    const auto& d = fx().defs;
    Player p = prospect("CB", 4, 21, 11);
    REQUIRE(p.pot.size() == p.ratings.size());
    for (std::size_t i = 0; i < p.pot.size(); ++i) CHECK(p.pot[i] >= p.ratings[i] - 1e-9);
    const int before = p.overallPotential;
    CHECK(before == std::max(p.overall, static_cast<int>(std::lround(role_potential(d, p, p.bestRole)))));
    // lowering one main rating's potential lowers overall potential
    const RoleDef& role = d.role(p.bestRole);
    int heaviest = role.weights.front().first;
    double hw = 0;
    for (const auto& [i, w] : role.weights)
        if (w > hw) { hw = w; heaviest = i; }
    p.pot[static_cast<std::size_t>(heaviest)] = p.ratings[static_cast<std::size_t>(heaviest)];
    refresh(d, p);
    CHECK(p.overallPotential < before);
    // the generation cap holds (92) for every generated player
    for (std::uint64_t s = 1; s <= 200; ++s) CHECK(prospect("QB", 20, 20, s).overallPotential <= fx().prog().overallPotentialCap);
}

TEST_CASE("development: young players with room grow; hard potentials stop; soft ones go at most +3 past")
{
    const auto& d = fx().defs;
    double young = 0;
    for (std::uint64_t s = 1; s <= 10; ++s) {
        Player p = prospect("WR", 0, 21, s);
        p.status = Status::Roster;
        int g = 0;
        for (int y = 0; y < 4; ++y) { g += season(p, 0.6); p.age++; }
        young += g;
        for (std::size_t i = 0; i < d.ratings.size(); ++i) {
            if (hard_column(d.ratings[i].column)) CHECK(p.ratings[i] <= p.pot[i] + 1e-6);
            else if (d.ratings[i].column != ColOutside) CHECK(p.ratings[i] <= p.pot[i] + fx().prog().softLimit + 1e-6);
        }
        CHECK(p.overall <= p.overallPotential + 3);
    }
    MESSAGE("mean 4-year growth of a 21-year-old: " << young / 10);
    CHECK(young / 10 > 4);
}

TEST_CASE("development: the cost - more room grows faster, near 99 grows slowly (5g); grades count, more on the bad side (5f)")
{
    CHECK(grade_factor(85) == doctest::Approx(1.3));
    CHECK(grade_factor(60) == doctest::Approx(1.0));
    CHECK(grade_factor(50) == doctest::Approx(0.7));
    CHECK(grade_factor(25) == doctest::Approx(0.25));
    CHECK(1.0 - grade_factor(50) > grade_factor(70) - 1.0); // harsher on the bad side
    double good = 0, bad = 0, roomy = 0, tight = 0;
    for (std::uint64_t s = 1; s <= 12; ++s) {
        Player p = prospect("LB", 0, 22, s);
        p.status = Status::Roster;
        Player a = p, b = p;
        good += season(a, 0.8, 1.0, 72);
        bad += season(b, 0.8, 1.0, 42);
        Player r = p, t = p;
        for (std::size_t i = 0; i < r.pot.size(); ++i) {
            if (fx().defs.ratings[i].column != ColTechnical) continue;
            r.pot[i] = std::min(99.0, r.ratings[i] + 15);
            t.pot[i] = std::min(99.0, t.ratings[i] + 1);
        }
        roomy += season(r, 0.8);
        tight += season(t, 0.8);
    }
    MESSAGE("a season at grade 72: " << good / 12 << ", at 42: " << bad / 12 << "; technical room 15: " << roomy / 12 << ", room 1: " << tight / 12);
    CHECK(good > bad + 6);
    CHECK(roomy > tight + 6);
}

TEST_CASE("development: playing time and practice grow a player; sitting and being unsigned speed decline after the peak")
{
    double bench = 0, starter = 0, noPractice = 0;
    for (std::uint64_t s = 1; s <= 12; ++s) {
        Player p = prospect("LB", 2, 22, s);
        p.status = Status::Roster;
        Player a = p, b = p, c = p;
        bench += season(a, 0.0);
        starter += season(b, 1.0);
        noPractice += season(c, 0.0, 0.0);
    }
    MESSAGE("a season: starter " << starter / 12 << ", bench " << bench / 12 << ", no practice, no snaps " << noPractice / 12);
    CHECK(starter > bench + 6);
    CHECK(bench > noPractice + 2);
    double in = 0, out = 0;
    for (std::uint64_t s = 1; s <= 10; ++s) {
        Player v = make("CB", 72, 31, s);
        Player a = v, b = v;
        develop_season_standard(fx().defs, fx().prog(), a, 0.5, false);
        develop_season_standard(fx().defs, fx().prog(), b, 0.0, true);
        in += a.overall - v.overall;
        out += b.overall - v.overall;
    }
    MESSAGE("a 31-year-old corner's season: playing " << in / 10 << ", unsigned " << out / 10);
    CHECK(out < in - 1);
}

TEST_CASE("development: learning speeds technical and mental growth (5e); natural growth follows his timing dial")
{
    const auto& d = fx().defs;
    double slow = 0, fast = 0;
    for (std::uint64_t s = 1; s <= 10; ++s) {
        Player p = prospect("S", 0, 21, s);
        p.status = Status::Roster;
        Player a = p, b = p;
        a.hidden[static_cast<std::size_t>(d.hidden_index("learning"))] = 2;
        b.hidden[static_cast<std::size_t>(d.hidden_index("learning"))] = 19;
        slow += season(a, 0.7);
        fast += season(b, 0.7);
    }
    CHECK(fast > slow + 1);
    // front-loaded timing puts more of his natural growth in year one than back-loaded
    Player p = prospect("WR", 0, 21, 7);
    p.dials.timing = 0.0;
    const double early = natural_fraction(p, ColTechnical);
    p.dials.timing = 2.0;
    const double late = natural_fraction(p, ColTechnical);
    MESSAGE("year-one natural share: front-loaded " << early << ", back-loaded " << late);
    CHECK(early > late * 2);
    p.age = p.colAges[ColTechnical].peak;
    CHECK(natural_fraction(p, ColTechnical) == 0.0); // natural growth stops at the column's peak
}

TEST_CASE("development: owed injury points come back faster than new growth, and the mark follows age (#33 section 4)")
{
    const auto& d = fx().defs;
    Player p = make("RB", 76, 25, 3);
    const auto sp = static_cast<std::size_t>(d.rating("speed"));
    p.pot[sp] = p.ratings[sp]; // no new room on speed: only owed points can come back
    Player hurt = p;
    hurt.mark[sp] = hurt.ratings[sp];
    hurt.ratings[sp] -= 4;
    Player poor = hurt, good = hurt;
    poor.hidden[static_cast<std::size_t>(d.hidden_index("recovery"))] = 2;
    good.hidden[static_cast<std::size_t>(d.hidden_index("recovery"))] = 19;
    season(poor, 0.7);
    season(good, 0.7);
    const double backPoor = poor.ratings[sp] - (p.ratings[sp] - 4), backGood = good.ratings[sp] - (p.ratings[sp] - 4);
    MESSAGE("of 4 owed speed points a season later: poor healer " << backPoor << ", good healer " << backGood);
    CHECK(backGood > backPoor);
    CHECK(backGood > 2.0);
    CHECK(development_label(d, fx().prog(), hurt) == "Recovering from injury");
}

TEST_CASE("development: position proficiency - practice tops out at 90, game snaps carry him past it, unused roles fall to their floor (#26)")
{
    const auto& d = fx().defs;
    Player p = make("OL", 70, 25, 9);
    p.position = "LG";
    p.proficiency["LG"] = 70;
    for (int k = 0; k < 120; ++k) proficiency_week(d, fx().dev, p, "", 0.0, 1.0); // a long time listed there, practice only
    MESSAGE("LG after 120 weeks of practice: " << p.proficiency["LG"]);
    CHECK(p.proficiency["LG"] == 90);
    for (int k = 0; k < 40; ++k) proficiency_week(d, fx().dev, p, "LG", 1.0, 1.0);
    CHECK(p.proficiency["LG"] > 95);
    p.proficiency["RG"] = 99;
    for (int k = 0; k < 52 * 4; ++k) proficiency_week(d, fx().dev, p, "LG", 1.0, 1.0);
    CHECK(p.proficiency["RG"] < 99);
    CHECK(p.proficiency["RG"] >= d.floor("LG", "RG"));
}

TEST_CASE("development: retirement chance rises with age and for unsigned players")
{
    const auto& f = fx();
    const Player young = make("RB", 70, 24, 5), old = make("RB", 70, 32, 6);
    CHECK(retirement_chance(f.defs, f.dev, young, false) <= 0.06);
    CHECK(retirement_chance(f.defs, f.dev, old, false) > retirement_chance(f.defs, f.dev, young, false));
    CHECK(retirement_chance(f.defs, f.dev, old, true) > retirement_chance(f.defs, f.dev, old, false));
}

TEST_CASE("development: deterministic, and no noise in the weekly step (#31)")
{
    Player p = prospect("QB", 3, 22, 8);
    p.status = Status::Roster;
    Player a = p, b = p;
    for (int y = 0; y < 5; ++y) {
        develop_season_standard(fx().defs, fx().prog(), a, 0.7, false);
        develop_season_standard(fx().defs, fx().prog(), b, 0.7, false);
    }
    CHECK(truth_hash({a}) == truth_hash({b}));
}

TEST_CASE("development: migration - a pre-rebuild player gets rating potentials, room and dials from what he has (Stage 1)")
{
    const auto& d = fx().defs;
    Player p = make("WR", 70, 24, 21);
    p.pot.clear();
    p.hidden.assign(d.hidden.size() + 1, 55); // the old 1-99 list with "potential" last
    migrate_player(d, fx().prog(), p, 78, true);
    CHECK(p.hidden.size() == d.hidden.size());
    CHECK(p.hidden.front() == 11);
    REQUIRE(p.pot.size() == p.ratings.size());
    MESSAGE("old potential 78, overall " << p.overall << " -> derived overall potential " << p.overallPotential);
    CHECK(std::abs(p.overallPotential - 78) <= 3);
    CHECK(p.colAges[ColTechnical].peak > 0);
}
