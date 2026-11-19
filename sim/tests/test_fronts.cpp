// Called fronts, slants and the E-T stunt (docs/rulebook.md section 16, *Fronts*).
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

PassSetup base(std::uint64_t seed, Front f, int te_side = 1)
{
    PassSetup s;
    s.full_line = true;
    s.seed = seed;
    s.personnel = 11;
    s.te_side = te_side;
    s.front = f;
    return s;
}

struct Rush {
    double n = 0, sacks = 0;
};

Rush rush(Front f, int slant, int reps)
{
    Rush r;
    for (int k = 0; k < reps; ++k)
        for (int cv = 0; cv < kCoverageCount; ++cv)
            for (int c = 0; c < int(playbook().size()); ++c) {
                PassSetup s = base(830000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17 + std::uint64_t(c), f, (k & 1) ? 1 : -1);
                s.coverage = Coverage(cv);
                s.play = c;
                s.slant = slant;
                const PassReport rep = PassPlay(s).run();
                r.n += 1;
                r.sacks += rep.outcome == PassOutcome::Sack ? 1 : 0;
            }
    return r;
}

} // namespace

TEST_CASE("fronts line up where they should, strength to the tight end")
{
    {
        PassPlay p(base(1, Front::Over, 1)); // tight end left: the 3-technique on the left
        CHECK(p.world().body(p.rusher(1)).pos.y == doctest::Approx(2.0));
        CHECK(p.world().body(p.rusher(2)).pos.y == doctest::Approx(-0.6));
    }
    {
        PassPlay p(base(1, Front::Over, -1)); // mirrored
        CHECK(p.world().body(p.rusher(2)).pos.y == doctest::Approx(-2.0));
        CHECK(p.world().body(p.rusher(1)).pos.y == doctest::Approx(0.6));
    }
    {
        PassPlay p(base(1, Front::Wide));
        CHECK(p.world().body(p.rusher(0)).pos.y == doctest::Approx(5.0));
        CHECK(p.world().body(p.rusher(3)).pos.y == doctest::Approx(-5.0));
    }
    {
        // The goal-line front: ends in the B gaps, and the box walked up.
        PassSetup s = base(1, Front::GoalLine);
        s.coverage = Coverage::Cover3;
        PassPlay gl(s);
        s.front = Front::Even;
        PassPlay ev(s);
        CHECK(gl.world().body(gl.rusher(0)).pos.y == doctest::Approx(2.1));
        Scalar box_gl = 0, box_ev = 0;
        for (int d = 0; d < 7; ++d) {
            const Vec2 a = gl.world().body(gl.defender(d)).pos, b = ev.world().body(ev.defender(d)).pos;
            if (b.x <= yards(7) && fsim::abs(b.y) <= yards(6)) {
                box_gl += a.x;
                box_ev += b.x;
            }
        }
        CHECK(box_gl < box_ev - yards(1));
    }
}

TEST_CASE("the shifted fronts rush the passer about like the even front")
{
    const Rush even = rush(Front::Even, 0, 6), over = rush(Front::Over, 0, 6), wide = rush(Front::Wide, 0, 6), slant = rush(Front::Even, 1, 6);
    MESSAGE("sacks: even " << even.sacks / even.n << ", over " << over.sacks / over.n << ", wide 9 " << wide.sacks / wide.n << ", even slanting "
                           << slant.sacks / slant.n);
    // (Before the tackle set to the end's width the wide 9 sacked the QB on 29% of dropbacks.)
    for (const Rush* r : {&over, &wide, &slant}) {
        CHECK(r->sacks / r->n < 1.8 * even.sacks / even.n); // (small samples: about 400 dropbacks each)
        CHECK(r->sacks / r->n > 0.5 * even.sacks / even.n);
    }
}

TEST_CASE("the goal-line front stops 3rd and 1 more often; a slant into the run stops it, away it opens")
{
    double conv[2] = {}, n[2] = {}, toward = 0, nt = 0, away = 0, na = 0;
    for (int k = 0; k < 20; ++k)
        for (int cv = 0; cv < kCoverageCount; ++cv)
            for (int r = 0; r < int(run_book().size()); ++r) {
                for (int f = 0; f < 2; ++f) {
                    PassSetup s = base(840000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17 + std::uint64_t(r), f ? Front::GoalLine : Front::Even,
                                       (k & 1) ? 1 : -1);
                    s.personnel = 12;
                    s.coverage = Coverage(cv);
                    s.run = r;
                    s.down = 3;
                    s.to_go = 1;
                    const PassReport rep = PassPlay(s).run();
                    conv[f] += rep.yards >= 1 ? 1 : 0;
                    n[f] += 1;
                }
                PassSetup s = base(850000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17 + std::uint64_t(r), Front::Even, (k & 1) ? 1 : -1);
                s.coverage = Coverage(cv);
                s.run = r;
                s.slant = (k & 2) ? 1 : -1;
                const PassReport rep = PassPlay(s).run();
                if (run_book()[std::size_t(r)].hole_y * Scalar(s.slant) > 0) {
                    toward += rep.yards;
                    nt += 1;
                } else {
                    away += rep.yards;
                    na += 1;
                }
            }
    MESSAGE("3rd and 1: even " << conv[0] / n[0] << ", goal line " << conv[1] / n[1] << "; slant toward the run " << toward / nt << " a carry, away "
                               << away / na);
    CHECK(conv[1] / n[1] < conv[0] / n[0] - 0.03);
    CHECK(toward / nt < away / na - 0.25); // 4.1 against 4.5 (an end slanting out on the tight end's side takes the D gap)
}

TEST_CASE("the E-T stunt: the end crashes inside, the tackle loops outside")
{
    int crashed = 0, failed = 0, looped = 0, n = 0;
    for (int k = 0; k < 40; ++k) {
        PassSetup s = base(860000 + std::uint64_t(k), Front::Even);
        s.coverage = Coverage::Cover3;
        s.play = k % int(playbook().size());
        s.stunt = true;
        s.stunt_kind = StuntKind::ET;
        PassPlay p(s);
        const int side = p.stunt_side();
        REQUIRE(side != 0);
        const BodyId tackle = p.rusher(side > 0 ? 1 : 2), end = p.rusher(side > 0 ? 0 : 3);
        Scalar end_in = 1e9, tackle_out = 0;
        while (p.phase() == PlayPhase::Dropback && p.world().time() < 2) {
            p.step();
            const Scalar ty = p.world().body(tackle).pos.y * Scalar(side), ey = p.world().body(end).pos.y * Scalar(side);
            tackle_out = max(tackle_out, ty);
            end_in = min(end_in, ey);
        }
        ++n;
        if (end_in < yards(3.5)) ++crashed; // in from 4.3 yd
        // A clean pass-off: the guard keeps the looper; late, the guard gets back to him; free, he
        // gets round the end.
        if (p.report().passoff == 3) {
            ++failed;
            if (tackle_out > yards(2.5)) ++looped; // out from 0.9 yd, past the guard
        }
        CHECK(p.report().stunt);
    }
    MESSAGE("E-T: the end crashed inside on " << crashed << " of " << n << "; the looper went free on " << failed << ", the tackle looped round on "
                                             << looped);
    CHECK(crashed > n / 2); // the hand fight decides it: the tackle walls him off some of the time
    REQUIRE(failed > 0);
    CHECK(looped > failed / 2);
}

TEST_CASE("fronts, slants and stunts are deterministic and all show up in games")
{
    PassSetup s = base(77, Front::Under, -1);
    s.coverage = Coverage::Cover1;
    s.play = 2;
    s.slant = 1;
    s.stunt = true;
    s.stunt_kind = StuntKind::ET;
    PassPlay a(s), b(s);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());

    int fronts[kFrontCount] = {}, slants = 0, et = 0;
    for (int g = 0; g < 10; ++g) {
        GameSetup gs;
        gs.seed = 5100 + std::uint64_t(g) * 7;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup ps = game.setup_for_next();
            if (game.over()) break;
            ++fronts[int(ps.front)];
            slants += ps.slant != 0 ? 1 : 0;
            et += ps.stunt && ps.stunt_kind == StuntKind::ET ? 1 : 0;
            game.apply(PassPlay(ps).run());
        }
    }
    for (int f = 0; f < kFrontCount; ++f) CHECK(fronts[f] > 0);
    CHECK(slants > 0);
    CHECK(et > 0);
}
