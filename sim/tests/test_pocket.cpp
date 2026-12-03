// The QB in the pocket (docs/research/football-philosophy/12 7.1-7.3): step up, escape,
// scramble, throw it away, slip a sack.
#include <doctest/doctest.h>

#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

struct Tally {
    int plays = 0, scrambles = 0, escapes = 0, throwaways = 0, slips = 0, sacks = 0, away_caught = 0;
};

Tally run_many(int cov, int n, bool classic, std::uint64_t seed0) // cov -1: every call in turn
{
    Tally t;
    for (int i = 0; i < n; ++i) {
        PassSetup s;
        s.play = play_of({"smash", "dagger", "curl_flat", "mesh"}, i); // smash, dagger, curl-flat, mesh
        s.coverage = cov < 0 ? Coverage(i % kCoverageCount) : Coverage(cov);
        s.full_line = true;
        s.seed = seed0 + std::uint64_t(i);
        s.classic_qb = classic;
        const PassReport r = PassPlay(s).run();
        ++t.plays;
        if (r.scramble) ++t.scrambles;
        if (r.escaped) ++t.escapes;
        if (r.thrown_away) ++t.throwaways;
        if (r.sack_avoided) ++t.slips;
        if (r.outcome == PassOutcome::Sack) ++t.sacks;
        if (r.thrown_away && (r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Interception)) ++t.away_caught;
    }
    return t;
}

} // namespace

TEST_CASE("the QB escapes, scrambles, throws it away and slips sacks; the classic QB does none of it")
{
    const Tally t = run_many(-1, 1000, false, 40000);
    MESSAGE("of 1000 (every call): scrambles " << t.scrambles << ", escapes " << t.escapes << ", throwaways " << t.throwaways << ", sacks slipped " << t.slips
                                 << ", sacks " << t.sacks);
    CHECK(t.scrambles > 0);
    CHECK(t.escapes > 0);
    CHECK(t.throwaways > 0);
    CHECK(t.slips > 0);
    CHECK(t.away_caught == 0); // a throwaway goes out of bounds
    const Tally c = run_many(-1, 300, true, 40000);
    CHECK(c.scrambles == 0);
    CHECK(c.escapes == 0);
    CHECK(c.slips == 0);
}

TEST_CASE("man coverage with nobody in the middle invites the scramble" * doctest::test_suite("slow"))
{
    const Tally man = run_many(int(Coverage::Man2), 1500, false, 41000), zone = run_many(int(Coverage::Cover2), 1500, false, 41000);
    MESSAGE("scrambles: 2-Man " << man.scrambles << "/1500, Cover 2 " << zone.scrambles << "/1500");
    CHECK(man.scrambles > zone.scrambles);
}

TEST_CASE("the pocket is deterministic")
{
    PassSetup s;
    s.play = play_id("dagger");
    s.coverage = Coverage::Man2;
    s.full_line = true;
    s.seed = 777;
    PassPlay a(s), b(s);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());
}
