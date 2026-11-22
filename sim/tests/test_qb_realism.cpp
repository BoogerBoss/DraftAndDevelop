// QB realism (docs/handoffs/sim-qb-realism.md): under-centre drops (step 2), the split QB ratings (step 3).
#include <doctest/doctest.h>

#include <cmath>
#include <string>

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

// Step 3: the split QB ratings (research 12 section 9).
TEST_CASE("split QB ratings: unsupplied ones play as decisions and accuracy, and 75s play as today")
{
    QbRatings q;
    q.decisions = 63;
    q.accuracy = 88;
    CHECK(q.presnap_r() == 63);
    CHECK(q.recognition_r() == 63);
    CHECK(q.progressions_r() == 63);
    CHECK(q.anticipation_r() == 63);
    CHECK(q.acc_short_r() == 88);
    CHECK(q.acc_medium_r() == 88);
    CHECK(q.acc_deep_r() == 88);
    // Supplied at the same values, every play comes out the same.
    for (int play : {0, 2, 3, 5, 7, 12}) {
        for (int i = 0; i < 20; ++i) {
            PassSetup a = uc_setup(play, false, 94000 + std::uint64_t(i) * 11 + std::uint64_t(play));
            a.qb.decisions = a.qb.accuracy = 75;
            PassSetup b = a;
            b.qb.presnap = b.qb.recognition = b.qb.progressions = b.qb.anticipation = 75;
            b.qb.acc_short = b.qb.acc_medium = b.qb.acc_deep = 75;
            const PassReport ra = PassPlay(a).run(), rb = PassPlay(b).run();
            CHECK(ra.outcome == rb.outcome);
            CHECK(ra.yards == rb.yards);
            CHECK(ra.time_to_throw == rb.time_to_throw);
        }
    }
}

TEST_CASE("split QB ratings: deep accuracy shows on deep throws, not short ones")
{
    // [0] deep accuracy 40, [1] deep accuracy 99; everything else 75.
    double deep_n[2] = {0, 0}, deep_c[2] = {0, 0}, short_n[2] = {0, 0}, short_c[2] = {0, 0};
    for (int k = 0; k < 2; ++k)
        for (int play = 0; play < 13; ++play)
            for (int i = 0; i < 60; ++i) {
                PassSetup s = uc_setup(play, false, 95000 + std::uint64_t(i) * 13 + std::uint64_t(play));
                s.qb.decisions = s.qb.accuracy = 75;
                s.qb.acc_deep = k == 0 ? 40 : 99;
                const PassReport r = PassPlay(s).run();
                if (r.outcome != PassOutcome::Complete && r.outcome != PassOutcome::Incomplete && r.outcome != PassOutcome::Interception) continue;
                const bool caught = r.outcome == PassOutcome::Complete;
                if (r.throw_depth >= 22) {
                    deep_n[k] += 1;
                    deep_c[k] += caught;
                } else if (r.throw_depth < 8) {
                    short_n[k] += 1;
                    short_c[k] += caught;
                }
            }
    REQUIRE(deep_n[0] > 20);
    const double d0 = deep_c[0] / deep_n[0], d1 = deep_c[1] / deep_n[1], s0 = short_c[0] / short_n[0], s1 = short_c[1] / short_n[1];
    MESSAGE("deep (22+ yd) caught: accuracy 40 " << d0 << " of " << deep_n[0] << ", 99 " << d1 << " of " << deep_n[1] << "; short (under 8): " << s0 << ", " << s1);
    CHECK(d1 > d0 + 0.08);
    CHECK(std::abs(s1 - s0) < 0.03);
}

TEST_CASE("split QB ratings: each mental one reaches the play")
{
    // [0] the rating at 20, [1] at 99; the rest 75. Measures what each one drives.
    struct Probe {
        const char* name;
        void (*set)(QbRatings&, int);
    };
    const Probe probes[] = {
        {"progressions", [](QbRatings& q, int v) { q.progressions = v; }},
        {"recognition", [](QbRatings& q, int v) { q.recognition = v; }},
        {"presnap", [](QbRatings& q, int v) { q.presnap = v; }},
        {"anticipation", [](QbRatings& q, int v) { q.anticipation = v; }},
    };
    for (const Probe& p : probes) {
        double ttt[2] = {0, 0}, n[2] = {0, 0}, later[2] = {0, 0}, yds[2] = {0, 0}, plays[2] = {0, 0};
        int differ = 0;
        for (int play = 0; play < 13; ++play)
            for (int i = 0; i < 40; ++i) {
                PassReport r[2];
                for (int k = 0; k < 2; ++k) {
                    PassSetup s = uc_setup(play, false, 96000 + std::uint64_t(i) * 17 + std::uint64_t(play));
                    s.coverage = static_cast<Coverage>(i % 6);
                    s.qb.decisions = s.qb.accuracy = 75;
                    p.set(s.qb, k == 0 ? 20 : 99);
                    r[k] = PassPlay(s).run();
                    plays[k] += 1;
                    yds[k] += r[k].yards;
                    if (r[k].time_to_throw > 0) {
                        ttt[k] += r[k].time_to_throw;
                        n[k] += 1;
                        later[k] += r[k].read_step >= 2;
                    }
                }
                differ += r[0].outcome != r[1].outcome || r[0].time_to_throw != r[1].time_to_throw;
            }
        MESSAGE(std::string(p.name) << " 20 / 99: time to throw " << ttt[0] / n[0] << " / " << ttt[1] / n[1] << " s, third read or later " << later[0] / n[0]
                       << " / " << later[1] / n[1] << ", yards a play " << yds[0] / plays[0] << " / " << yds[1] / plays[1] << "; plays that differ "
                       << differ << " of " << plays[0]);
        CHECK(differ > 0);
    }
}
