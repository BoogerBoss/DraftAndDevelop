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
        CHECK(p.preferences.size() == 13);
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
    CHECK(cls.size() == 384);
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
    CHECK(cls.size() == 96);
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

TEST_CASE("generator: every player has the full preference list with 2-4 big ones; route squeeze follows press")
{
    const auto& f = fx();
    const PlayerDefs& d = f.defs;
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(515);
    const auto cls = gen.draft_class(32, 2027, rng);
    int bigTotal = 0;
    double sxy = 0, sx = 0, sy = 0, sxx = 0, syy = 0;
    int n = 0;
    const int press = d.rating("press"), squeeze = d.rating("route_squeeze");
    for (const auto& p : cls) {
        REQUIRE(p.preferences.size() == d.preferences.size());
        int big = 0;
        for (const auto& pr : p.preferences) {
            CHECK(pr.importance >= 1);
            CHECK(pr.importance <= 20);
            big += pr.importance >= 12;
            if (pr.key == "home_country" && !p.international) CHECK(pr.importance == 1);
        }
        CHECK(big >= 2);
        CHECK(big <= 5); // 2-4 rolled big, plus a home country one for players born abroad
        bigTotal += big;
        if (p.group == "CB") {
            const double x = p.ratings[static_cast<std::size_t>(press)], y = p.ratings[static_cast<std::size_t>(squeeze)];
            sx += x; sy += y; sxy += x * y; sxx += x * x; syy += y * y; ++n;
        }
    }
    REQUIRE(n > 10);
    const double corr = (n * sxy - sx * sy) / std::sqrt((n * sxx - sx * sx) * (n * syy - sy * sy));
    MESSAGE("press / route squeeze correlation among CBs: " << corr << "; mean big preferences " << double(bigTotal) / cls.size());
    CHECK(corr > 0.3);
}

TEST_CASE("preferences: importance drifts with age (veterans care more about winning)")
{
    DataDir dir;
    const PlayerDefs d = load_player_defs(dir);
    std::vector<Preference> prefs;
    for (const auto& pd : d.preferences) prefs.push_back({pd.key, pd.directions.front(), 10, 10.0});
    for (int age = 25; age < 35; ++age) drift_preferences(d, prefs, age);
    auto imp = [&](const char* k) { for (const auto& p : prefs) if (p.key == k) return p.importance; return -1; };
    CHECK(imp("winning") > 10);
    CHECK(imp("money") < 10);
    CHECK(imp("climate") == 10);
    CHECK(d.coachPreferences.size() == 8);
    CHECK(preference_label(d.preferences, {"climate", -1, 10, 10.0}) == "Climate: Cold");
}
TEST_CASE("generator: never copies a notable real player's name, nor a famous surname at his position")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(4040);
    int n = 0;
    for (int k = 0; k < 6; ++k)
        for (const auto& p : gen.draft_class(32, 2027 + k, rng)) {
            ++n;
            CHECK_FALSE(f.data.blocklist.count(p.first + " " + p.last));
            auto sp = f.data.surnamePosition.find(p.last);
            if (sp != f.data.surnamePosition.end()) CHECK_FALSE(sp->second.count(p.group));
        }
    CHECK(n > 1000);
    CHECK(f.data.surnamePosition.at("Albright").count("ST"));
}