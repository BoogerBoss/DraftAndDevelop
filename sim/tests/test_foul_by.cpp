// Who was flagged (Rob 2026-12-02: the booth names him): every flag on one team records its man, on the right side of
// the ball, the same on a replay; a false start is a lineman, offside a down lineman.
#include <doctest/doctest.h>

#include "footballsim/game.h"

using namespace fsim;

namespace {
bool offense_person(int p)
{
    return (p >= kPersonReceiver && p < kPersonRush) || p == kPersonTE || p == kPersonBenchRB || p == kPersonBenchWR ||
           p == kPersonBenchOL || p == kPersonQB;
}
} // namespace

TEST_CASE("foul_by: the man flagged is recorded, on the fouling side")
{
    int flags = 0, known = 0;
    for (std::uint64_t seed = 1; seed <= 6; ++seed) {
        GameSetup s;
        s.seed = seed;
        Game g(s);
        g.play_all();
        GameSetup s2 = s;
        Game again(s2);
        again.play_all();
        REQUIRE(g.plays().size() == again.plays().size());
        for (std::size_t i = 0; i < g.plays().size(); ++i) {
            const PlayRecord& r = g.plays()[i];
            CHECK(r.foul_by == again.plays()[i].foul_by);
            if (!r.foul || r.foul_team < 0) {
                CHECK(r.foul_by == -1);
                continue;
            }
            ++flags;
            if (r.foul_by < 0) continue;
            ++known;
            const bool on_offense = r.foul_team == r.offense;
            CHECK_MESSAGE(offense_person(r.foul_by) == on_offense, "foul " << int(r.foul) << " by " << int(r.foul_by));
            if (r.foul == std::uint8_t(Foul::FalseStart)) CHECK((r.foul_by >= kPersonLine && r.foul_by < kPersonRush));
            if (r.foul == std::uint8_t(Foul::Offside)) CHECK((r.foul_by >= kPersonRush && r.foul_by < kPersonDefender));
        }
    }
    MESSAGE("flags " << flags << ", the man known " << known);
    CHECK(flags > 20);
    CHECK(known * 10 >= flags * 9); // nearly all
}
