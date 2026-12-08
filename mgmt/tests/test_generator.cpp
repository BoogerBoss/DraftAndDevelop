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
        for (const auto& a : p.colAges) CHECK(a.peak < a.end);
        CHECK(p.pot.size() == p.ratings.size());
        CHECK(p.overallPotential <= f.data.prog.overallPotentialCap);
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

TEST_CASE("generator: a 32-team draft class from stacked rolls passes the broken-data guardrails (#2 sections 1, 10)")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(2027);
    std::vector<GuardrailCheck> checks;
    ClassStrength cs;
    std::map<std::string, double> trend;
    const auto cls = gen.draft_class(32, 2027, rng, &checks, &cs, &trend);
    CHECK(cls.size() >= 384);
    CHECK(cls.size() <= 390);
    for (const auto& c : checks) {
        INFO(c.check << " = " << c.value << " (allowed " << c.min << " - " << c.max << ")");
        CHECK(c.pass);
    }
    std::set<std::string> ids;
    int intl = 0, converts = 0, convertsLow = 0, hard = 0, reasons = 0;
    for (const auto& p : cls) {
        ids.insert(p.id);
        intl += p.international;
        CHECK(p.status == Status::DraftProspect);
        CHECK(p.teamId.empty());
        CHECK(p.age >= 20);
        CHECK(p.age <= 25);
        CHECK(p.bg.draftAge == p.age);
        if (p.bg.convert) { ++converts; convertsLow += p.proficiency.at(p.position) < 100; }
        hard += p.readability >= 0.6;
        reasons += !p.readReason.empty();
    }
    CHECK(ids.size() == cls.size());
    CHECK(converts > 0);
    CHECK(convertsLow == converts);
    CHECK(reasons == hard); // a hard read carries a visible reason
    CHECK(trend.size() == f.data.classGroupShares.size());
    CHECK(cs.groupLevel.size() == f.data.classGroupShares.size());
    MESSAGE("international prospects: " << intl << " of " << cls.size() << "; converts " << converts << "; hard reads " << hard << "; class " << cs.classLevel);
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

TEST_CASE("generator: every player has the full preference list with 2-4 big ones; the body is the only link between ratings")
{
    const auto& f = fx();
    const PlayerDefs& d = f.defs;
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(515);
    const auto cls = gen.draft_class(32, 2027, rng);
    int bigTotal = 0;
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
    }
    MESSAGE("mean big preferences " << double(bigTotal) / cls.size());
    // the same rolls on a heavier corner: a little slower, a little stronger (#2 section 3)
    Player light, heavy;
    for (Player* p : {&light, &heavy}) {
        p->group = "CB";
        p->position = "Outside";
        p->age = 22;
        p->body.heightIn = 72;
        p->body.armIn = 32;
    }
    light.body.weightLb = 185;
    heavy.body.weightLb = 205;
    RollSpec rs;
    rs.age = 22;
    Rng r1(77), r2(77);
    roll_development(d, f.data.prog, light, rs, r1);
    roll_development(d, f.data.prog, heavy, rs, r2);
    CHECK(heavy.ratings[static_cast<std::size_t>(d.rating("speed"))] < light.ratings[static_cast<std::size_t>(d.rating("speed"))]);
    CHECK(heavy.ratings[static_cast<std::size_t>(d.rating("strength"))] > light.ratings[static_cast<std::size_t>(d.rating("strength"))]);
    CHECK(heavy.ratings[static_cast<std::size_t>(d.rating("zone_coverage"))] == light.ratings[static_cast<std::size_t>(d.rating("zone_coverage"))]); // no area tilts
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
TEST_CASE("names: surnames that sound alike on air (Rob 2026-12-04)")
{
    // the same opening syllable, the same last four letters, or the same first letter and last three
    for (auto [a, b] : {std::pair{"Crawford", "Crawburn"}, {"Crawford", "Crawworth"}, {"Caldridge", "Caldbrook"}, {"Dalridge", "Dalward"},
                        {"Granwick", "Granwood"}, {"Stockbrook", "Stockdale"}, {"Greylow", "Gladlow"}, {"Ashwood", "Granwood"}})
        CHECK_MESSAGE(sound_alike(a, b), a << " / " << b);
    for (auto [a, b] : {std::pair{"Halsley", "Birchland"}, {"Wadman", "Redfield"}, {"Crawford", "Medard"}, {"Penlow", "Granwick"}})
        CHECK_FALSE_MESSAGE(sound_alike(a, b), a << " / " << b);
    CHECK(name_opening("Crawford") == "craw");
    CHECK(name_opening("Stockdale") == "stoc");
}

TEST_CASE("names: no two teammates sound alike, and surname openings spread over the league")
{
    const auto& f = fx();
    PlayerGenerator gen(f.defs, f.data);
    Rng rng(2026);
    std::map<std::string, int> opening;
    int players = 0;
    for (int t = 0; t < 32; ++t) {
        const auto r = gen.roster("T" + std::to_string(t), 0.0, 2027, rng);
        for (std::size_t i = 0; i < r.size(); ++i) {
            ++players;
            ++opening[name_opening(r[i].last)];
            for (std::size_t j = 0; j < i; ++j)
                CHECK_FALSE_MESSAGE(sound_alike(r[i].last, r[j].last), r[i].last << " / " << r[j].last << " on one team");
        }
    }
    int most = 0;
    for (const auto& [o, n] : opening) most = std::max(most, n);
    MESSAGE(players << " players, " << opening.size() << " openings, the most used " << most);
    // drawn blind, the busiest openings ("har", "car", "mar": ~75 names each in the list) land on ~35 players each
    CHECK(most <= 8);
    // and a draft class made after them (a new generator told about the league) leans on the unused openings too
    std::vector<Player> league;
    PlayerGenerator g2(f.defs, f.data);
    for (int t = 0; t < 4; ++t) {
        auto r = g2.roster("T" + std::to_string(t), 0.0, 2027, rng);
        league.insert(league.end(), r.begin(), r.end());
    }
    std::map<std::string, int> used;
    for (const auto& p : league) ++used[name_opening(p.last)];
    auto reused = [&](bool told) {
        PlayerGenerator g3(f.defs, f.data);
        if (told) g3.note(league);
        Rng cr(77);
        int k = 0;
        for (const auto& p : g3.draft_class(32, 2028, cr)) k += used.count(name_opening(p.last)) > 0;
        return k;
    };
    const int told = reused(true), blind = reused(false);
    MESSAGE("prospects sharing an opening with the 4 rosters: " << told << " told about them, " << blind << " not");
    CHECK(told * 10 < blind * 8);
}
