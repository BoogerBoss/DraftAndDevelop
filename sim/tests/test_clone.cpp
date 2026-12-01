// A copied play (PassPlay::clone / KickPlay::clone; animation step 2's look-ahead): a copy taken mid-play plays on
// exactly as the original does, and running the copy leaves the original untouched.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/tackledrill.h"

using namespace fsim;

TEST_CASE("a cloned play plays on exactly like the original, and running it doesn't touch the original")
{
    GameSetup gs;
    gs.seed = 2024;
    Game g(gs);
    int checked = 0, with_contact = 0;
    for (int snap = 0; snap < 60 && !g.over(); ++snap) {
        const PassSetup s = g.setup_for_next();
        if (g.over() || !g.pending()) break;
        PassPlay ref(s);   // played straight through
        PassPlay play(s);  // cloned along the way
        const PassReport want = ref.run();
        for (int t = 0; !play.over(); ++t) {
            if (t % 25 == 10) {
                // Run a copy 0.3 s ahead (what the presentation does), then check the original carries on as before.
                auto ahead = play.clone();
                for (int k = 0; k < 18 && !ahead->over(); ++k) ahead->step();
                with_contact += ahead->contact() != nullptr;
                // ... and a copy run to the end matches the straight run.
                auto copy = play.clone();
                const PassReport got = copy->run();
                CHECK(got.yards == want.yards);
                CHECK(got.outcome == want.outcome);
                CHECK(got.end_time == want.end_time);
                ++checked;
            }
            play.step();
        }
        CHECK(play.hash() == ref.hash());
        CHECK(play.report().yards == want.yards);
        g.apply(play.report());
    }
    MESSAGE(checked << " copies checked (" << with_contact << " with a ball carrier in contact)");
    CHECK(checked > 100);
    CHECK(with_contact > 0);
}

TEST_CASE("a cloned kick plays on exactly like the original")
{
    GameSetup gs;
    gs.seed = 77;
    Game g(gs);
    g.play_all();
    int checked = 0;
    for (const KickRecord& k : g.kicks()) {
        if (k.field_goal) continue;
        KickPlay ref(k.setup);
        ref.run();
        KickPlay play(k.setup);
        for (int t = 0; !play.over(); ++t) {
            if (t % 40 == 20) {
                auto copy = play.clone();
                copy->run();
                CHECK(copy->hash() == ref.hash());
                ++checked;
            }
            play.step();
        }
        CHECK(play.hash() == ref.hash());
    }
    CHECK(checked > 10);
}

TEST_CASE("a cloned tackle drill plays on exactly like the original")
{
    int checked = 0;
    for (std::uint64_t seed = 1; seed <= 12; ++seed) {
        TackleDrillSetup s;
        s.seed = seed;
        s.layout = TackleLayout(seed % 3);
        s.tacklers.resize(1 + seed % 3);
        TackleDrill ref(s);
        ref.run();
        TackleDrill drill(s);
        for (int t = 0; !drill.over(); ++t) {
            if (t % 15 == 5) {
                auto copy = drill.clone();
                copy->run();
                CHECK(copy->hash() == ref.hash());
                ++checked;
            }
            drill.step();
        }
        CHECK(drill.hash() == ref.hash());
    }
    CHECK(checked > 20);
}
