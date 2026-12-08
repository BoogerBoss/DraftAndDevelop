// 13 and 22 personnel, a tight end or fullback staying in, and pre-snap motion (docs/rulebook.md
// section 22).
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

PassSetup heavy(std::uint64_t seed, int personnel, int te_side)
{
    PassSetup s;
    s.full_line = true;
    s.seed = seed;
    s.personnel = personnel;
    s.te_side = te_side;
    s.coverage = Coverage::Cover3;
    return s;
}

} // namespace

TEST_CASE("13 and 22: a wing tight end in the #1's place on his side, against the base defence")
{
    for (int te : {1, -1}) {
        PassPlay p13(heavy(1, 13, te));
        REQUIRE(p13.wing() == (te > 0 ? 0 : 3));
        CHECK(p13.second_tight_end() >= 0);
        CHECK(p13.fullback() < 0);
        const Vec2 w = p13.world().body(p13.receiver(p13.wing())).pos;
        CHECK(w.x == doctest::Approx(-yards(1.0)));
        CHECK(w.y == doctest::Approx(Scalar(te) * yards(5.8)));
        CHECK(p13.linebacker(2));
        CHECK(p13.linebacker(3));

        PassPlay p22(heavy(1, 22, te));
        CHECK(p22.wing() == (te > 0 ? 0 : 3));
        CHECK(p22.fullback() >= 0);
        CHECK(p22.second_tight_end() < 0);
    }
}

TEST_CASE("13 and 22 run the ball about as well as 12 and 21")
{
    double y[4] = {}, n[4] = {};
    const int pers[4] = {12, 21, 13, 22};
    for (int k = 0; k < 20; ++k)
        for (int r = 0; r < int(run_book().size()); ++r)
            for (int p = 0; p < 4; ++p) {
                PassSetup s = heavy(970000 + std::uint64_t(k) * 31 + std::uint64_t(r), pers[p], (k & 1) ? 1 : -1);
                s.run = r;
                y[p] += PassPlay(s).run().yards;
                n[p] += 1;
            }
    MESSAGE("Cover 3 runs: 12 " << y[0] / n[0] << ", 21 " << y[1] / n[1] << ", 13 " << y[2] / n[2] << ", 22 " << y[3] / n[3]);
    CHECK(y[2] / n[2] > y[0] / n[0] - 0.7);
    CHECK(y[3] / n[3] > y[1] / n[1] - 0.7);
}

TEST_CASE("staying in: he blocks and isn't thrown to until his check-release")
{
    int stayed = 0, targeted = 0, n = 0;
    for (int k = 0; k < 40; ++k) {
        PassSetup s = heavy(980000 + std::uint64_t(k), 21, (k & 1) ? 1 : -1);
        s.coverage = Coverage::Cover0;
        s.play = play_id("dagger"); // dagger: a five-step drop
        s.stay_in = 1;
        PassPlay p(s);
        const int fb = p.fullback();
        const bool in = p.stays_in(fb);
        const PassReport r = p.run();
        ++n;
        if (!in) continue;
        ++stayed;
        // Thrown to only after his check-release (1 s, nobody came).
        if (r.target == fb && r.time_to_throw < 1.0) ++targeted;
    }
    MESSAGE("fullback stayed in " << stayed << " of " << n << " (not when he's the first read), thrown to before his release " << targeted);
    CHECK(stayed > n / 3);
    CHECK(targeted == 0);
    // The AI's rule: nobody stays in.
    PassSetup s = heavy(5, 21, 1);
    s.play = play_id("dagger");
    PassPlay p(s);
    CHECK_FALSE(p.stays_in(p.fullback()));
}

TEST_CASE("motion: games call it from 10 and 11 on dropbacks; it shows; heavy sets come up in short yardage")
{
    PassSetup s = heavy(9, 11, 1);
    s.play = play_id("smash");
    s.motion = true;
    PassPlay a(s), b(s);
    CHECK(a.motion() == 2);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());
    CHECK(a.report().motion);

    int motions = 0, passes = 0, p13 = 0, p22 = 0;
    for (int g = 0; g < 12; ++g) {
        GameSetup gs;
        gs.seed = 7300 + std::uint64_t(g) * 11;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup ps = game.setup_for_next();
            if (game.over()) break;
            if (ps.run < 0 && (ps.personnel == 10 || ps.personnel == 11)) {
                ++passes;
                motions += ps.motion ? 1 : 0;
            }
            p13 += ps.personnel == 13 ? 1 : 0;
            p22 += ps.personnel == 22 ? 1 : 0;
            game.apply(PassPlay(ps).run());
        }
    }
    MESSAGE("motion on " << double(motions) / passes << " of 10 / 11 dropbacks; 13 personnel " << p13 << " snaps, 22 " << p22);
    CHECK(double(motions) / passes > 0.35);
    CHECK(double(motions) / passes < 0.65);
    CHECK(p13 > 0);
    CHECK(p22 > 0);
}
