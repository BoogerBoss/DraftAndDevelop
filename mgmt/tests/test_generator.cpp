#include <doctest/doctest.h>

#include <cmath>
#include <set>

#include "footballmgmt/generator.h"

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

} // namespace

TEST_CASE("generator: a player hits his target overall with a sane, complete model")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(1);
    for (const char* g : {"QB", "RB", "WR", "OL", "DL", "Edge", "LB", "CB", "S", "TE", "FB"}) {
        PlayerSpec s;
        s.group = g;
        s.targetOverall = 75;
        s.age = 26;
        s.status = Status::Roster;
        const Player p = gen.make(s, rng);
        CHECK(std::abs(p.roleOverall.at(p.position) - 75) <= 2);
        CHECK(p.overall >= 73);
        CHECK(p.ratings.size() == f.defs.ratings.size());
        for (double r : p.ratings) { CHECK(r >= 1); CHECK(r <= 99); }
        CHECK(p.potential(f.defs) >= p.overall);
        for (const auto& a : p.ages) CHECK(a.peak < a.end);
        CHECK(p.proficiency.at(p.position) == 100);
        CHECK_FALSE(p.archetype.empty());
        CHECK_FALSE(p.personalityArchetype.empty());
        CHECK(p.preferences.size() >= 3);
        CHECK(p.preferences.size() <= 5);
        CHECK_FALSE(p.name().empty());
        CHECK_FALSE(p.college.empty());
        CHECK_FALSE(f.data.blocklist.count(p.name()));
    }
}

TEST_CASE("generator: same seed, same player; body fits the position")
{
    const auto& f = fx();
    PlayerGenerator a(f.defs, f.data), b(f.defs, f.data);
    Rng ra(42), rb(42);
    PlayerSpec s;
    s.group = "OL";
    s.targetOverall = 70;
    s.age = 24;
    const Player pa = a.make(s, ra), pb = b.make(s, rb);
    CHECK(truth_hash({pa}) == truth_hash({pb}));
    CHECK(pa.name() == pb.name());
    CHECK(pa.body.weightLb > 270);
    CHECK(pa.body.heightIn >= 73);
}

TEST_CASE("generator: a roster has 53 players by the roster shape plus the practice squad")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(7);
    const auto r = gen.roster("NY", 0.0, 2027, rng);
    int active = 0, ps = 0;
    std::map<std::string, int> groups;
    std::set<std::string> ids, stRoles;
    double starters = 0, deep = 0;
    int ns = 0, nd = 0;
    for (const auto& p : r) {
        ids.insert(p.id);
        if (p.status == Status::Roster) { ++active; groups[p.group]++; }
        else ++ps;
        if (p.group == "ST") stRoles.insert(p.position);
        if (p.snapsLastSeason >= 750) { starters += p.overall; ++ns; }
        else if (p.status == Status::Roster && p.snapsLastSeason < 150) { deep += p.overall; ++nd; }
        CHECK(p.age >= 21);
        CHECK(p.age <= 42);
        CHECK(p.teamId == "NY");
    }
    CHECK(active == 53);
    CHECK(ps == 16);
    CHECK(ids.size() == r.size());
    CHECK(groups["QB"] == 3);
    CHECK(groups["OL"] == 9);
    CHECK(stRoles.count("K"));
    CHECK(stRoles.count("P"));
    CHECK(stRoles.count("LS"));
    CHECK(starters / ns > deep / nd + 8);
}

TEST_CASE("generator: a 32-team draft class is a spread of prospect types inside the guardrails")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(2027);
    std::vector<GuardrailCheck> checks;
    const auto cls = gen.draft_class(32, 2027, rng, &checks);
    CHECK(cls.size() == 280);
    for (const auto& c : checks) {
        INFO(c.check << " = " << c.value << " (allowed " << c.min << " - " << c.max << ")");
        CHECK(c.pass);
    }
    std::set<std::string> profiles, ids;
    int intl = 0, converts = 0, convertsLow = 0;
    for (const auto& p : cls) {
        profiles.insert(p.prospectProfile);
        ids.insert(p.id);
        intl += p.international;
        CHECK(p.status == Status::DraftProspect);
        CHECK(p.teamId.empty());
        CHECK(p.age >= 20);
        CHECK(p.age <= 25);
        if (p.prospectType == "Position convert") { ++converts; convertsLow += p.proficiency.at(p.position) < 100; }
    }
    CHECK(profiles.size() == 4);
    CHECK(ids.size() == cls.size());
    CHECK(converts > 0);
    CHECK(convertsLow == converts);
    MESSAGE("international prospects: " << intl << " of " << cls.size());
}

TEST_CASE("generator: the 8-team league gets a smaller class through the same code")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(4);
    std::vector<GuardrailCheck> checks;
    const auto cls = gen.draft_class(8, 2027, rng, &checks);
    CHECK(cls.size() == 70);
}

TEST_CASE("generator: different seeds give different classes; same seed the same")
{
    const auto& f = fx();
    PlayerGenerator a(f.defs, f.data), b(f.defs, f.data), c(f.defs, f.data);
    Rng ra(9), rb(9), rc(10);
    CHECK(truth_hash(a.draft_class(32, 2027, ra)) == truth_hash(b.draft_class(32, 2027, rb)));
    Rng ra2(9);
    PlayerGenerator a2(f.defs, f.data);
    CHECK(truth_hash(a2.draft_class(32, 2027, ra2)) != truth_hash(c.draft_class(32, 2027, rc)));
}
