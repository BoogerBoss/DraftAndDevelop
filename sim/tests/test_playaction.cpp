// Play-action beyond the fake itself (docs/rulebook.md section 13, *Play-action*): the rush plays
// the run fake, and the bootleg.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

int concept_index(const char* name)
{
    for (int i = 0; i < int(playbook().size()); ++i)
        if (std::string(playbook()[std::size_t(i)].name) == name) return i;
    return -1;
}

PassSetup pa_setup(std::uint64_t seed, int play, int te_side)
{
    PassSetup s;
    s.full_line = true;
    s.seed = seed;
    s.personnel = 11;
    s.te_side = te_side;
    s.coverage = Coverage::Cover3;
    s.play = play;
    return s;
}

} // namespace

TEST_CASE("on play-action the rush plays the fake first")
{
    const int pa = concept_index("PA cross"), plain = concept_index("Y-option");
    REQUIRE(pa >= 0);
    REQUIRE(plain >= 0);
    double depth_pa = 0, depth_plain = 0;
    int n = 0;
    for (int k = 0; k < 40; ++k) {
        for (int which = 0; which < 2; ++which) {
            PassPlay p(pa_setup(870000 + std::uint64_t(k), which ? plain : pa, (k & 1) ? 1 : -1));
            while (p.world().time() < Scalar(0.9)) p.step();
            double d = 0;
            for (int i = 0; i < 4; ++i) d += p.world().body(p.rusher(i)).pos.x;
            (which ? depth_plain : depth_pa) += d / 4;
        }
        ++n;
    }
    MESSAGE("the rushers' depth at 0.9 s: play-action " << depth_pa / n << " m, a straight drop " << depth_plain / n << " m");
    CHECK(depth_pa / n > depth_plain / n + 0.3); // they're still near the line, playing the run
}

TEST_CASE("the bootleg: the fake toward the tight end, the QB rolls out the other way")
{
    const int boot = concept_index("Boot");
    REQUIRE(boot >= 0);
    CHECK(playbook()[std::size_t(boot)].boot);
    int rolled = 0, faked = 0, n = 0;
    for (int k = 0; k < 30; ++k) {
        const int te = (k & 1) ? 1 : -1;
        PassPlay p(pa_setup(880000 + std::uint64_t(k), boot, te));
        const Scalar back_start = p.world().body(p.receiver(4)).pos.y;
        Scalar back_y = back_start;
        while (p.phase() == PlayPhase::Dropback && p.world().time() < Scalar(1.8)) {
            p.step();
            if (p.world().time() < Scalar(0.6)) back_y = p.world().body(p.receiver(4)).pos.y;
        }
        const Scalar qb_y = p.world().body(p.qb()).pos.y;
        ++n;
        if (qb_y * Scalar(-te) > yards(3)) ++rolled; // away from the tight end
        if ((back_y - back_start) * Scalar(te) > yards(0.3)) ++faked; // the back's fake goes toward him
    }
    MESSAGE("boot: rolled out " << rolled << " of " << n << ", the fake toward the tight end " << faked);
    CHECK(rolled > n * 3 / 4);
    CHECK(faked > n * 3 / 4);
}

TEST_CASE("play-action and boots show up in games and are deterministic")
{
    const int boot = concept_index("Boot");
    PassSetup s = pa_setup(91, boot, -1);
    PassPlay a(s), b(s);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());
    int boots = 0;
    for (int g = 0; g < 8; ++g) {
        GameSetup gs;
        gs.seed = 6200 + std::uint64_t(g) * 13;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup ps = game.setup_for_next();
            if (game.over()) break;
            if (ps.run < 0 && ps.play == boot) ++boots;
            game.apply(PassPlay(ps).run());
        }
    }
    CHECK(boots > 0);
}
