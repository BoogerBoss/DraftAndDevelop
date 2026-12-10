#include <doctest/doctest.h>

#include "footballmgmt/player.h"

using namespace fmgmt;

namespace {

const PlayerDefs& defs()
{
    static const PlayerDefs d = load_player_defs(DataDir());
    return d;
}

Player blank(const std::string& group, const std::string& role, double all = 50)
{
    const auto& d = defs();
    Player p;
    p.id = "T1";
    p.group = group;
    p.position = role;
    p.ratings.assign(d.ratings.size(), all);
    p.hidden.assign(d.hidden.size(), 50);
    p.tendencies.assign(d.tendencies.size(), 50);
    p.personality.assign(d.traits.size(), 10);
    for (const auto& r : d.graded_roles(group)) p.proficiency[r] = r == role ? 100 : d.floor(role, r);
    return p;
}

} // namespace

TEST_CASE("player model: the full lists from the design load")
{
    const auto& d = defs();
    CHECK(d.ratings.size() == 76); // 77 + route squeeze + hand fighting (2026-11-16); #184: recovery, leadership, hustle out
    CHECK(d.derived.size() == 3);
    CHECK(d.hidden.size() == 9); // #27: potential left the hidden traits; #184 107: concentration cut
    CHECK(d.tendencies.size() == 19); // #74 15, + #95 the four coach-only (appended last)
    CHECK(d.traits.size() == 11); // #184: + leadership, motor
    CHECK(d.groups.size() == 12);
    CHECK(d.groupOrder.front() == "QB");
    CHECK(d.groupOrder.back() == "ST");
    CHECK(d.hidden.size() == 9); // #27: hidden traits 1-20, no potential among them (#184 107: concentration cut)
    CHECK(d.ratings[static_cast<std::size_t>(d.rating("speed"))].column == ColSpeed);
    CHECK(d.ratings[static_cast<std::size_t>(d.rating("arm_strength"))].column == ColSize);
    CHECK(d.ratings[static_cast<std::size_t>(d.rating("short_routes"))].column == ColTechnical);
    CHECK(d.ratings[static_cast<std::size_t>(d.rating("reading_offense"))].column == ColMental);
    CHECK(d.ratings[static_cast<std::size_t>(d.rating("reading_defense"))].column == ColMental); // #184 84
    CHECK_THROWS(d.rating("leadership")); // #184 73: a personality trait now
    CHECK(d.trait("leadership") >= 0);
    CHECK(d.trait("motor") >= 0);
    CHECK(d.hidden_index("clutch") >= 0);
    // the juke breakdown (P3)
    const auto& juke = d.derived[0];
    CHECK(juke.key == "juke");
    CHECK(juke.from.size() == 5);
    // tendency names from pass 3 (P2)
    CHECK_NOTHROW(d.tendency("willingness"));
    CHECK_NOTHROW(d.tendency("over_the_middle"));
    CHECK_NOTHROW(d.rating("returns"));
    // left / right splits and slot corner as its own role
    for (const char* r : {"LT", "RT", "LG", "RG", "LDE", "RDE", "Nickel"}) CHECK_NOTHROW(d.role(r));
    CHECK(d.floor("LG", "RG") == 90);
    CHECK(d.floor("RG", "C") == 70);
}

TEST_CASE("player model: role overall is the weighted average; out of position scales technique, not physicals")
{
    const auto& d = defs();
    Player p = blank("OL", "LG", 70);
    p.ratings[static_cast<std::size_t>(d.rating("strength"))] = 90;
    refresh(d, p);
    const double lg = role_overall(d, p, "LG");
    CHECK(lg > 70);
    CHECK(lg < 74);
    // at C (floor 70) technical ratings count 70 %, strength stays 90
    const double c = role_overall(d, p, "C");
    CHECK(c < lg - 10);
    CHECK(p.bestRole == "LG");
    CHECK(p.overall == p.roleOverall.at("LG"));
    // raising proficiency at C raises the C grade
    p.proficiency["C"] = 100;
    CHECK(role_overall(d, p, "C") > c + 10);
}

TEST_CASE("player model: juke is the average of its five parts")
{
    const auto& d = defs();
    Player p = blank("RB", "HB");
    const char* parts[] = {"spin", "dead_leg", "jump_cut", "hurdle", "stop_and_go"};
    const int vals[] = {90, 80, 70, 60, 50};
    for (int i = 0; i < 5; ++i) p.ratings[static_cast<std::size_t>(d.rating(parts[i]))] = vals[i];
    CHECK(derived_rating(d, p, d.derived[0]) == 70);
}

TEST_CASE("player model: archetype is the closest profile and follows the ratings")
{
    const auto& d = defs();
    Player p = blank("QB", "QB", 70);
    p.tendencies[static_cast<std::size_t>(d.tendency("scramble"))] = 90;
    p.ratings[static_cast<std::size_t>(d.rating("speed"))] = 88;
    p.ratings[static_cast<std::size_t>(d.rating("quickness"))] = 85;
    p.ratings[static_cast<std::size_t>(d.rating("throw_on_run"))] = 85;
    p.ratings[static_cast<std::size_t>(d.rating("pocket_presence"))] = 55;
    refresh(d, p);
    CHECK((p.archetype == "Scrambler" || p.archetype == "Dual threat"));
    // turn him into a statue with a cannon
    p.tendencies[static_cast<std::size_t>(d.tendency("scramble"))] = 10;
    p.tendencies[static_cast<std::size_t>(d.tendency("throws_deep"))] = 95;
    p.ratings[static_cast<std::size_t>(d.rating("speed"))] = 55;
    p.ratings[static_cast<std::size_t>(d.rating("quickness"))] = 55;
    p.ratings[static_cast<std::size_t>(d.rating("arm_strength"))] = 97;
    p.ratings[static_cast<std::size_t>(d.rating("deep_accuracy"))] = 88;
    refresh(d, p);
    CHECK(p.archetype == "Gunslinger");
}

TEST_CASE("player model: personality label from traits, Steady when close to no profile")
{
    const auto& d = defs();
    std::vector<int> t(d.traits.size(), 10);
    CHECK(derive_personality(d, t) == "Steady");
    t[static_cast<std::size_t>(d.trait("ego"))] = 19;
    t[static_cast<std::size_t>(d.trait("media"))] = 16;
    t[static_cast<std::size_t>(d.trait("coachability"))] = 5;
    CHECK(derive_personality(d, t) == "Diva");
    std::vector<int> g(d.traits.size(), 10);
    g[static_cast<std::size_t>(d.trait("work_ethic"))] = 19;
    g[static_cast<std::size_t>(d.trait("competitiveness"))] = 14;
    g[static_cast<std::size_t>(d.trait("ego"))] = 5;
    g[static_cast<std::size_t>(d.trait("financial_ambition"))] = 7;
    CHECK(derive_personality(d, g) == "Grinder");
}

TEST_CASE("player model: truth hash changes with any true value")
{
    const auto& d = defs();
    std::vector<Player> ps{blank("WR", "Slot")};
    const auto h0 = truth_hash(ps);
    CHECK(truth_hash(ps) == h0);
    ps[0].ratings[static_cast<std::size_t>(d.rating("speed"))] += 1;
    CHECK(truth_hash(ps) != h0);
}
