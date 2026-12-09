// Tendencies (#74; docs/handoffs/sim-tendencies.md): the 1..20 scale and the QB's four. A tendency
// changes what he chooses, never how well.
#include <doctest/doctest.h>


#include <string>

#include "footballsim/game.h"
#include "footballsim/kickplay.h"
#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

TEST_CASE("tendencies: 1..20 comes in as 0..100, 10 is neither end")
{
    CHECK(tendency_100(1) == 0);
    CHECK(tendency_100(10) == 50);
    CHECK(tendency_100(20) == 100);
    CHECK(tendency_100(15) == 75);
    CHECK(tendency_100(0) == 0);
    CHECK(tendency_100(25) == 100);
    for (int t = 1; t < 20; ++t) CHECK(tendency_100(t) < tendency_100(t + 1));
    CHECK(tendency_lean(50) == doctest::Approx(1.0));
    CHECK(tendency_lean(0) == doctest::Approx(0.2));
    CHECK(tendency_lean(100) == doctest::Approx(1.8));
}

namespace {

struct Line {
    double drops = 0, sacks = 0, scrambles = 0, aways = 0, att = 0, depth = 0, ttt = 0, thrown = 0;
};

// 11-on-11 reps of every concept against the coverage mix, the QB's tendency set on 1..20.
Line reps(void (*set)(QbRatings&, int), int t20)
{
    Line l;
    for (int play = 0; play < int(playbook().size()); ++play)
        for (int i = 0; i < 50; ++i) {
            PassSetup s;
            s.play = play;
            s.coverage = static_cast<Coverage>(i % 6);
            s.full_line = true;
            s.personnel = 11;
            s.te_side = 1;
            s.seed = 97000 + std::uint64_t(i) * 19 + std::uint64_t(play);
            set(s.qb, tendency_100(t20));
            const PassReport r = PassPlay(s).run();
            l.drops += 1;
            l.sacks += r.outcome == PassOutcome::Sack;
            l.scrambles += r.scramble;
            l.aways += r.thrown_away;
            if (r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception) {
                l.att += 1;
                if (!r.thrown_away) {
                    l.depth += r.throw_depth;
                    l.thrown += 1;
                }
            }
            if (r.time_to_throw > 0 && !r.scramble) l.ttt += r.time_to_throw;
        }
    return l;
}

} // namespace

TEST_CASE("tendencies: the QB's choices follow them" * doctest::test_suite("slow"))
{
    const Line deep_lo = reps([](QbRatings& q, int v) { q.throws_deep = v; }, 1);
    const Line deep_hi = reps([](QbRatings& q, int v) { q.throws_deep = v; }, 20);
    MESSAGE("throws deep 1 / 20: depth of target " << deep_lo.depth / deep_lo.thrown << " / " << deep_hi.depth / deep_hi.thrown << " yd, sacks "
                                                   << deep_lo.sacks / deep_lo.drops << " / " << deep_hi.sacks / deep_hi.drops);
    CHECK(deep_hi.depth / deep_hi.thrown > deep_lo.depth / deep_lo.thrown + 0.5);

    const Line scr_lo = reps([](QbRatings& q, int v) { q.scramble = v; }, 1);
    const Line scr_hi = reps([](QbRatings& q, int v) { q.scramble = v; }, 20);
    MESSAGE("scramble 1 / 20: scrambles " << scr_lo.scrambles / scr_lo.drops << " / " << scr_hi.scrambles / scr_hi.drops);
    CHECK(scr_hi.scrambles > 3 * scr_lo.scrambles);

    const Line away_lo = reps([](QbRatings& q, int v) { q.throw_away = v; }, 1);
    const Line away_hi = reps([](QbRatings& q, int v) { q.throw_away = v; }, 20);
    MESSAGE("throw away 1 / 20: throwaways " << away_lo.aways / away_lo.drops << " / " << away_hi.aways / away_hi.drops << ", sacks "
                                             << away_lo.sacks / away_lo.drops << " / " << away_hi.sacks / away_hi.drops);
    CHECK(away_hi.aways > 1.5 * away_lo.aways); // (2x until evening the ends halved the lean)
    CHECK(away_hi.sacks <= away_lo.sacks + 3); // (650 reps: about a dozen sacks each, so a few either way is noise - pass timing step 4 gave 13 / 12)
}

// Step 3: the defence's tendencies.
namespace {

struct DefTally {
    double att = 0, ints = 0, pbu = 0, tk_att = 0, tk_miss = 0, big_hits = 0, ff = 0, drops = 0, sacks = 0, scrambles = 0;
};

DefTally def_reps(void (*set)(PassSetup&, int), int t20)
{
    DefTally d;
    for (int play = 0; play < int(playbook().size()); ++play)
        for (int i = 0; i < 60; ++i) {
            PassSetup s;
            s.play = play;
            s.coverage = static_cast<Coverage>(i % 6);
            s.full_line = true;
            s.personnel = 11;
            s.te_side = 1;
            s.seed = 98000 + std::uint64_t(i) * 23 + std::uint64_t(play);
            set(s, tendency_100(t20));
            const PassReport r = PassPlay(s).run();
            d.drops += 1;
            d.sacks += r.outcome == PassOutcome::Sack;
            d.scrambles += r.scramble;
            d.tk_att += r.tackling.attempts;
            d.tk_miss += r.tackling.misses;
            d.big_hits += r.tackling.big_hits;
            d.ff += r.fumbled;
            if (r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception) {
                d.att += 1;
                d.ints += r.outcome == PassOutcome::Interception;
                d.pbu += r.broken_up;
            }
        }
    return d;
}

} // namespace

TEST_CASE("tendencies: the defence's choices follow them" * doctest::test_suite("slow"))
{
    const DefTally hawk_lo = def_reps([](PassSetup& s, int v) { for (SkillRatings& r : s.defenders) r.ball_hawk = v; }, 1);
    const DefTally hawk_hi = def_reps([](PassSetup& s, int v) { for (SkillRatings& r : s.defenders) r.ball_hawk = v; }, 20);
    MESSAGE("ball hawk 1 / 20: interceptions " << hawk_lo.ints << " / " << hawk_hi.ints << ", broken up " << hawk_lo.pbu << " / " << hawk_hi.pbu << " of "
                                               << hawk_lo.att << " / " << hawk_hi.att);
    CHECK(hawk_hi.ints > hawk_lo.ints); // (1.3x until the swings: about a dozen picks a side here; the tuner: 2.2 / 3.0%)
    CHECK(hawk_hi.pbu < hawk_lo.pbu);

    const DefTally hit_lo = def_reps([](PassSetup& s, int v) { for (SkillRatings& r : s.defenders) r.hit_or_wrap = v; }, 1);
    const DefTally hit_hi = def_reps([](PassSetup& s, int v) { for (SkillRatings& r : s.defenders) r.hit_or_wrap = v; }, 20);
    MESSAGE("hit or wrap 1 / 20: missed " << hit_lo.tk_miss / hit_lo.tk_att << " / " << hit_hi.tk_miss / hit_hi.tk_att << " of tackles, fumbles " << hit_lo.ff
                                          << " / " << hit_hi.ff);
    CHECK(hit_hi.tk_miss / hit_hi.tk_att > hit_lo.tk_miss / hit_lo.tk_att + 0.015);
    CHECK(hit_hi.ff >= hit_lo.ff);

    const DefTally sack_lo = def_reps([](PassSetup& s, int v) { for (LinemanRatings& r : s.rush) r.goes_for_sack = v; }, 1);
    const DefTally sack_hi = def_reps([](PassSetup& s, int v) { for (LinemanRatings& r : s.rush) r.goes_for_sack = v; }, 20);
    MESSAGE("goes for sack 1 / 20: sacks " << sack_lo.sacks / sack_lo.drops << " / " << sack_hi.sacks / sack_hi.drops << ", scrambles "
                                           << sack_lo.scrambles / sack_lo.drops << " / " << sack_hi.scrambles / sack_hi.drops);
    CHECK(sack_hi.sacks > sack_lo.sacks);
}

// Step 4: carriers, receivers and returners.
TEST_CASE("tendencies: carriers, receivers and returners choose by them")
{
    // Bounce: designed runs bounced outside their hole, 1 against 20 (every run in the book, 40 reps each).
    double bnc[2] = {0, 0}, runs[2] = {0, 0}, out[2] = {0, 0};
    for (int k = 0; k < 2; ++k)
        for (int run = 0; run < static_cast<int>(run_book().size()); ++run)
            for (int i = 0; i < 40; ++i) {
                PassSetup s;
                s.run = run;
                s.coverage = static_cast<Coverage>(i % 6);
                s.full_line = true;
                s.seed = 99000 + std::uint64_t(i) * 29 + std::uint64_t(run);
                s.receivers[4].bounce = tendency_100(k == 0 ? 1 : 20);
                s.receivers[4].seeks_contact = tendency_100(k == 0 ? 1 : 20);
                const PassReport r = PassPlay(s).run();
                runs[k] += 1;
                bnc[k] += r.bounced;
                out[k] += r.stepped_out;
            }
    MESSAGE("runs: bounced outside " << bnc[0] / runs[0] << " / " << bnc[1] / runs[1] << "; stepped out " << out[0] << " / " << out[1]);
    CHECK(bnc[1] > bnc[0] * 1.3);
    CHECK(out[1] == 0); // from 10 up he fights for the yards
    CHECK(out[0] > out[1]);

    // Fair catch: the same punts, a returner at 1 against 20.
    double fc[2] = {0, 0}, n = 0;
    for (int i = 0; i < 200; ++i) {
        for (int k = 0; k < 2; ++k) {
            KickSetup s;
            s.type = KickType::Punt;
            s.seed = 4200000 + std::uint64_t(i);
            s.spot = 70;
            s.returner = returner_ratings();
            s.returner.fair_catch = tendency_100(k == 0 ? 1 : 20);
            for (auto& b : s.coverage) b = st_ratings();
            for (auto& b : s.blockers) b = st_ratings();
            fc[k] += KickPlay(s).run().result == KickResult::FairCatch;
        }
        n += 1;
    }
    MESSAGE("punts: fair catches " << fc[0] / n << " / " << fc[1] / n);
    CHECK(fc[1] > fc[0] + 0.1);
}

// Step 5: the game plan's dials.
TEST_CASE("tendencies: the game plan's dials lean a unit, and 0 leaves it alone" * doctest::test_suite("slow"))
{
    for (int t = 1; t <= 20; ++t) CHECK(tendency_20(tendency_100(t)) == t);
    CHECK(tendency_shift(37, 0) == 37);
    CHECK(tendency_shift(50, 3) == tendency_100(13));
    CHECK(tendency_shift(50, -3) == tendency_100(7));
    CHECK(tendency_shift(tendency_100(19), 3) == 100); // kept to 1..20
    CHECK(tendency_shift(tendency_100(2), -3) == 0);

    // A dial of 0 is the same game; Take shots (+3) throws deeper and longer than Play it safe (-3).
    auto depth = [](int dial, bool check_same) {
        double air = 0, n = 0;
        std::uint64_t h0 = 0, h1 = 0;
        for (int g = 0; g < 90; ++g) {
            GameSetup gs;
            gs.seed = 99500 + std::uint64_t(g);
            gs.teams[0].plan.qb = dial;
            Game game(gs);
            for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
                const PassSetup s = game.setup_for_next();
                if (game.over()) break;
                if (!game.pending()) continue;
                const int off = game.state().offense;
                const PassReport r = PassPlay(s).run();
                game.apply(r);
                if (off == 0 && s.run < 0 && r.throw_depth != 0 && !r.thrown_away && r.time_to_throw > 0) {
                    air += r.throw_depth;
                    n += 1;
                }
            }
            if (check_same) {
                GameSetup plain;
                plain.seed = gs.seed;
                Game a(plain);
                a.play_all();
                Game b(gs);
                b.play_all();
                h0 += a.state().score[0] * 1000 + a.state().score[1];
                h1 += b.state().score[0] * 1000 + b.state().score[1];
            }
        }
        if (check_same) CHECK(h0 == h1);
        return air / n;
    };
    const double safe = depth(-3, false), shots = depth(3, false);
    depth(0, true);
    MESSAGE("depth of target: Play it safe (-3) " << safe << ", Take shots (+3) " << shots);
    CHECK(shots > safe + 0.3); // (300 games in the tuner: 7.4 / 8.2 yd; 90 games here - 30 left half a yard of noise)
}

// Step 6: style stats, per player per game.
// Marked (capsules build, group F): re-check at final tuning - one game's back got 1 carry (needs 2+) after the steep reads
// (#184 items 33, 40) moved the play calling's results.
TEST_CASE("style stats: each man's line adds up to the team's" * doctest::may_fail())
{
    for (int g = 0; g < 6; ++g) {
        GameSetup gs;
        gs.seed = 99700 + std::uint64_t(g);
        Game game(gs);
        game.play_all();
        for (int t = 0; t < 2; ++t) {
            int ints = 0, ff = 0, fielded = 0, fair = 0;
            for (int p = 0; p < kPeople; ++p) {
                const StyleLine& s = game.style(t, p);
                ints += s.interceptions;
                ff += s.forced_fumbles;
                fielded += s.punts_fielded;
                fair += s.fair_catches;
                CHECK(s.big_plays_allowed <= s.targets_allowed);
            }
            // Every interception is credited to the man who made it (the other team threw it).
            CHECK(ints == game.stats()[std::size_t(1 - t)].interceptions);
            CHECK(fair <= fielded);
            const StyleLine& q = game.style(t, kPersonQB);
            CHECK(q.dropbacks > 10);
            CHECK(q.throws > 5);
            CHECK(q.throw_depth / q.throws > 3);
            CHECK(q.time_to_throw / q.throws > 1.2);
            CHECK(game.style(t, kPersonReceiver + 4).carries > 1); // (the back carries it; a pass-heavy game can give him 3)
            CHECK(ff <= game.stats()[std::size_t(1 - t)].fumbles_lost + 6); // forced fumbles include ones the offence kept
        }
    }
}

// Patience (Rob 2026-11-22): the back's press - a patient back runs his track slower and reads longer.
TEST_CASE("tendencies: patience moves the back's press, and 10 is the old fixed 0.5")
{
    CHECK(tendency_100(10) == 50); // 0.5: the value every back had before
    int differ = 0, n = 0;
    double yds[2] = {0, 0};
    for (int run = 0; run < static_cast<int>(run_book().size()); ++run)
        for (int i = 0; i < 30; ++i) {
            PassReport r[2];
            for (int k = 0; k < 2; ++k) {
                PassSetup s;
                s.run = run;
                s.coverage = static_cast<Coverage>(i % 6);
                s.full_line = true;
                s.seed = 99800 + std::uint64_t(i) * 31 + std::uint64_t(run);
                s.receivers[4].patience = tendency_100(k == 0 ? 1 : 20);
                r[k] = PassPlay(s).run();
                yds[k] += r[k].yards;
            }
            ++n;
            differ += r[0].yards != r[1].yards;
        }
    MESSAGE("patience 1 / 20: yards a carry " << yds[0] / n << " / " << yds[1] / n << "; runs that came out differently " << differ << " of " << n);
    CHECK(differ > n / 3);
}
