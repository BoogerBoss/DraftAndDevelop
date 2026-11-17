#include <doctest/doctest.h>

#include "footballmgmt/soak.h"

using namespace fmgmt;

TEST_CASE("league state: a generated league has full rosters and a draft class")
{
    DataDir dir;
    const PlayerDefs defs = load_player_defs(dir);
    const GeneratorData gen = load_generator_data(dir, defs);
    const LeagueState st = generate_league(dir, {"default-32", 2027}, defs, gen);
    for (const auto& t : st.league.teams) {
        CHECK(st.team_players(t.id, false).size() == 53);
        CHECK(st.team_players(t.id, true).size() == 69);
    }
    CHECK(st.draft_class().size() == 384);
    const auto str = team_strength(st, gen);
    double lo = 99, hi = -99;
    for (const auto& [t, v] : str) { lo = std::min(lo, v); hi = std::max(hi, v); }
    MESSAGE("team strength range " << lo << " to " << hi);
    CHECK(hi - lo > 2);
    CHECK(hi - lo < 20);
}

TEST_CASE("soak: ten seasons pass every stat-sanity check and are deterministic")
{
    DataDir dir;
    const PlayerDefs defs = load_player_defs(dir);
    const GeneratorData gen = load_generator_data(dir, defs);
    const DevSettings dev = load_dev_settings(dir, defs);
    const LeagueState st = generate_league(dir, {"default-32", 2027}, defs, gen);
    const SoakResult r = run_soak(dir, st, defs, gen, dev);
    CHECK(r.seasons.size() == 10);
    for (const auto& c : r.sanity) {
        INFO(c.check << " = " << c.value << " (allowed " << c.min << " to " << c.max << ")");
        CHECK(c.pass);
    }
    for (const auto& s : r.perSeason) MESSAGE(s.season << ": mean " << s.meanOverall << ", age " << s.meanAge << ", 90+ " << s.elite << ", retired " << s.retirements << ", released " << s.released);
    int guard = 0;
    for (const auto& t : r.tracked) {
        guard += t.guardrail;
        CHECK(t.years.size() == 10);
    }
    CHECK(guard == 1);
    const SoakResult r2 = run_soak(dir, st, defs, gen, dev);
    REQUIRE(r2.tracked.size() == r.tracked.size());
    for (std::size_t i = 0; i < r.tracked.size(); ++i) CHECK(r2.tracked[i].years.back().overall == r.tracked[i].years.back().overall);
}
