// QB realism (docs/handoffs/sim-qb-realism.md): under-centre drops (step 2).
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

PassSetup uc_setup(int play, bool uc, std::uint64_t seed)
{
    PassSetup s;
    s.play = play;
    s.coverage = Coverage::Cover3;
    s.full_line = true;
    s.personnel = 11;
    s.te_side = 1;
    s.under_center = uc;
    s.seed = seed;
    return s;
}

} // namespace

TEST_CASE("under centre: he lines up 1.4 yd deep, sets later than in the gun, and the bubble stays in the gun")
{
    PassPlay uc(uc_setup(2, true, 9100)), gun(uc_setup(2, false, 9100));
    CHECK(uc.report().under_center);
    CHECK_FALSE(gun.report().under_center);
    CHECK(uc.world().body(uc.qb()).pos.x == doctest::Approx(-yards(1.4)).epsilon(0.001));
    CHECK(gun.world().body(gun.qb()).pos.x == doctest::Approx(-yards(5)).epsilon(0.001));
    for (Drop d : {Drop::Quick, Drop::Rhythm, Drop::Deep}) CHECK(drop_set_time_uc(d) > drop_set_time(d));
    PassPlay bubble(uc_setup(10, true, 9100));
    CHECK_FALSE(bubble.report().under_center);
}

TEST_CASE("under centre: the drop takes longer, sacks stay near the gun's")
{
    double t[2] = {0, 0}, n[2] = {0, 0}, sacks[2] = {0, 0}, drops[2] = {0, 0};
    for (int uc = 0; uc < 2; ++uc)
        for (int play : {0, 2, 3, 5, 12})
            for (int i = 0; i < 120; ++i) {
                const PassReport r = PassPlay(uc_setup(play, uc == 1, 93000 + std::uint64_t(i) * 7 + std::uint64_t(play))).run();
                drops[uc] += 1;
                sacks[uc] += r.outcome == PassOutcome::Sack;
                if (r.outcome != PassOutcome::Sack && !r.scramble && r.time_to_throw > 0) {
                    t[uc] += r.time_to_throw;
                    n[uc] += 1;
                }
            }
    const double gun_t = t[0] / n[0], uc_t = t[1] / n[1], gun_s = sacks[0] / drops[0], uc_s = sacks[1] / drops[1];
    MESSAGE("time to throw: gun " << gun_t << " s, under centre " << uc_t << " s; sacks gun " << gun_s << ", under centre " << uc_s);
    CHECK(uc_t > gun_t);
    CHECK(uc_s < gun_s * 1.5 + 0.02);
}

TEST_CASE("the play caller goes under centre on about a fifth of passes, more from heavy sets and on play-action")
{
    int passes = 0, uc = 0, heavy = 0, heavy_uc = 0, light = 0, light_uc = 0;
    for (int g = 0; g < 30; ++g) {
        GameSetup gs;
        gs.seed = 9300 + std::uint64_t(g);
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup s = game.setup_for_next();
            if (game.over()) break;
            if (!game.pending()) continue;
            if (s.run < 0 && s.play >= 0) {
                ++passes;
                uc += s.under_center;
                if (s.personnel == 12 || s.personnel == 21 || s.personnel == 13 || s.personnel == 22) {
                    ++heavy;
                    heavy_uc += s.under_center;
                } else {
                    ++light;
                    light_uc += s.under_center;
                }
            }
            CHECK_FALSE((s.under_center && s.run >= 0));
            game.apply(PassPlay(s).run());
        }
    }
    REQUIRE(passes > 500);
    const double share = double(uc) / passes;
    MESSAGE("under centre on " << share << " of passes; heavy sets " << double(heavy_uc) / std::max(1, heavy) << ", 10 / 11 " << double(light_uc) / std::max(1, light));
    CHECK(share > 0.12);
    CHECK(share < 0.28);
    CHECK(double(heavy_uc) / std::max(1, heavy) > double(light_uc) / std::max(1, light));
}
