// #90 momentum (docs/design/proposals/90-momentum.md; rulebook section 43): the meter and its levels, the crowd, the
// ratings it moves and who feels it less.
#include <doctest/doctest.h>

#include <cmath>

#include "footballsim/game.h"

using namespace fsim;

namespace {

struct Levels {
    double snaps = 0, even = 0, top = 0, home_side = 0, away_side = 0, timeouts = 0, hits = 0;
};

template <class F> Levels levels(int n, std::uint64_t base, F set)
{
    Levels l;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = base + std::uint64_t(g);
        set(gs);
        Game game(gs);
        game.play_all();
        for (int k = 0; k < 11; ++k) {
            const double v = game.level_snaps()[std::size_t(k)];
            l.snaps += v;
            if (k == 5) l.even += v;
            if (k == 0 || k == 10) l.top += v;
            if (k > 5) l.home_side += v;
            if (k < 5) l.away_side += v;
        }
        l.timeouts += game.momentum_timeouts(0) + game.momentum_timeouts(1);
        for (const PlayRecord& p : game.plays()) l.hits += p.big_hit;
    }
    return l;
}

} // namespace

TEST_CASE("#90 the meter's levels: mostly even, now and then rolling, rarely on fire; off, always even" * doctest::test_suite("slow"))
{
    const Levels l = levels(80, 90100, [](GameSetup&) {});
    MESSAGE("snaps even " << l.even / l.snaps << ", at level 5 " << l.top / l.snaps << "; momentum timeouts a game " << l.timeouts / 80
                          << ", big hits a game " << l.hits / 80);
    CHECK(l.even / l.snaps > 0.30);
    CHECK(l.even / l.snaps < 0.55);
    CHECK(l.top > 0);
    CHECK(l.top / l.snaps < 0.05);
    CHECK(l.hits / 80 > 0.5);
    CHECK(l.hits / 80 < 5);
    for (std::uint64_t seed : {90150ull, 90151ull}) {
        GameSetup gs;
        gs.seed = seed;
        gs.rules.momentum.on = false;
        Game game(gs);
        game.play_all();
        CHECK(game.momentum() == 0);
        for (const PlayRecord& p : game.plays()) CHECK(p.momentum == 0);
    }
}

TEST_CASE("#90 home-field advantage comes from the crowd: the meter leans home; at a neutral site it doesn't" * doctest::test_suite("slow"))
{
    const Levels home = levels(100, 90200, [](GameSetup&) {});
    const Levels neutral = levels(100, 90200, [](GameSetup& gs) { gs.neutral = true; });
    MESSAGE("snaps leaning home / away: crowd " << home.home_side / home.snaps << " / " << home.away_side / home.snaps << "; neutral "
                                              << neutral.home_side / neutral.snaps << " / " << neutral.away_side / neutral.snaps);
    CHECK(home.home_side > 1.15 * home.away_side);
    CHECK(std::abs(neutral.home_side - neutral.away_side) < 0.15 * (neutral.home_side + neutral.away_side));
}

TEST_CASE("#90 a level moves the listed ratings; a leader feels a swing against him half as much" * doctest::test_suite("slow"))
{
    // Everything else that moves a rating from snap to snap off, so what's left is the momentum.
    auto run = [](int leadership) {
        double against = 0, n = 0, with = 0, nw = 0;
        for (int g = 0; g < 24; ++g) {
            GameSetup gs;
            gs.seed = 90300 + std::uint64_t(g);
            Rules& r = gs.rules;
            r.energy.on = false;
            r.injuries.on = false;
            r.off_day_chance = {0, 0, 0};
            r.lapse_rate = {0, 0, 0};
            r.clutch_shift = 0;
            r.resilience_dip = {0, 0, 0};
            for (Team& t : gs.teams) t.receivers[0].leadership = leadership;
            Game game(gs);
            for (int guard = 0; guard < 400 && !game.over(); ++guard) {
                const PassSetup s = game.setup_for_next();
                if (game.over() || !game.pending()) break;
                const int o = game.state().offense;
                const int lvl = game.team_level(o);
                const double d = s.receivers[0].catching - game.game_day(o).receivers[0].catching;
                if (lvl <= -2) {
                    against += d / lvl;
                    ++n;
                } else if (lvl >= 2) {
                    with += d / lvl;
                    ++nw;
                }
                game.apply(PassPlay(s).run());
            }
        }
        return std::pair<double, double>{n > 0 ? against / n : 0, nw > 0 ? with / nw : 0};
    };
    const auto [avg_against, avg_with] = run(10);
    const auto [lead_against, lead_with] = run(20);
    MESSAGE("points a level: average man with it " << avg_with << ", against " << avg_against << "; a leader with it " << lead_with << ", against "
                                                   << lead_against);
    CHECK(avg_with == doctest::Approx(1.0).epsilon(0.15));
    CHECK(avg_against == doctest::Approx(1.0).epsilon(0.15));
    CHECK(lead_against == doctest::Approx(0.5).epsilon(0.25));
    CHECK(lead_with == doctest::Approx(1.0).epsilon(0.15));
}
