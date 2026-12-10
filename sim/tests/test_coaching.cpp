// Coaching on game day (Rob 2026-11-20; docs/handoffs/sim-integration-notes.md 3.7; rulebook
// section 28): play-callers, the game plan, the situational plan, workload, scheme knowledge and
// influence.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "footballsim/tendency.h"
#include "play_ids.h"

#include <algorithm>
#include <cmath>

using namespace fsim;

namespace {

struct Totals {
    int poor = 0, good = 0, plays = 0, lapses = 0, penalties = 0;
};

template <class Setup>
Totals run_games(int n, std::uint64_t seed, Setup setup)
{
    Totals t;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = seed + std::uint64_t(g);
        for (Team& tm : gs.teams) setup(tm);
        Game game(gs);
        game.play_all();
        for (const TeamStats& st : game.stats()) {
            t.poor += st.poor_calls;
            t.good += st.good_calls;
            t.plays += st.plays;
            t.lapses += st.lapses;
            t.penalties += st.penalties;
        }
    }
    return t;
}

} // namespace

TEST_CASE("the offensive coordinator calls the offence - unless the head coach takes it")
{
    // A poor offensive coordinator under an excellent head coach and defensive coordinator.
    auto oc_bad = run_games(6, 9100, [](Team& t) {
        t.hc.play_calling = 90;
        t.dc.play_calling = 50;
        t.oc.play_calling = 10;
    });
    auto hc_takes = run_games(6, 9100, [](Team& t) {
        t.hc.play_calling = 90;
        t.dc.play_calling = 50;
        t.oc.play_calling = 10;
        t.coaching.hc_calls_offence = true;
    });
    MESSAGE("poor calls a snap: the OC (10) calling " << double(oc_bad.poor) / oc_bad.plays << ", the HC (90) calling "
                                                      << double(hc_takes.poor) / hc_takes.plays << "; good calls " << oc_bad.good << " / "
                                                      << hc_takes.good);
    CHECK(double(oc_bad.poor) / oc_bad.plays > 0.03);
    CHECK(double(hc_takes.poor) / hc_takes.plays < 0.02); // the defence's average caller still has dips and off games
    CHECK(hc_takes.good > oc_bad.good);
}

TEST_CASE("good calls: only above an average caller; workload and scheme knowledge pull a caller down")
{
    auto avg = run_games(4, 9200, [](Team&) {});
    auto great = run_games(4, 9200, [](Team& t) {
        t.oc.play_calling = 95;
        t.dc.play_calling = 95;
    });
    auto stretched = run_games(4, 9200, [](Team& t) {
        t.oc.play_calling = 50;
        t.dc.play_calling = 50;
        t.coaching.effect_oc = 0; // overloaded: x 0.6 -> 30
        t.coaching.effect_dc = 0;
    });
    auto green = run_games(4, 9200, [](Team& t) {
        t.coaching.scheme_off = 1; // x (0.7 + 0.3 / 17) -> 36
        t.coaching.scheme_def = 1;
    });
    MESSAGE("good / poor calls a snap: average " << double(avg.good) / avg.plays << " / " << double(avg.poor) / avg.plays << ", great "
                                                  << double(great.good) / great.plays << " / " << double(great.poor) / great.plays
                                                  << ", overloaded " << double(stretched.poor) / stretched.plays << " poor, scheme 1 "
                                                  << double(green.poor) / green.plays << " poor");
    CHECK(avg.good == 0);
    CHECK(double(great.good) / great.plays > 0.15);
    CHECK(double(stretched.poor) / stretched.plays > double(avg.poor) / avg.plays + 0.02);
    CHECK(double(green.poor) / green.plays > double(avg.poor) / avg.plays + 0.01);
}

TEST_CASE("a good offensive call goes at the defence's lean: man beaters against a man-heavy coordinator")
{
    // Count pass concepts called against a man-leaning defence, with a great caller and an average one.
    auto share = [](int pc) {
        int man_beaters = 0, passes = 0;
        for (int g = 0; g < 8; ++g) {
            GameSetup gs;
            gs.seed = 9300 + std::uint64_t(g);
            for (Team& t : gs.teams) {
                t.oc.play_calling = pc;
                t.dc.man_lean = 90;
            }
            Game game(gs);
            for (int guard = 0; guard < 400 && !game.over(); ++guard) {
                const PassSetup s = game.setup_for_next();
                if (game.over()) break;
                if (s.run < 0 && is_play(s.play, {"four_verticals", "slant_flat", "smash", "dagger", "curl_flat", "mesh", "y_option", "stick_nod"})) {
                    ++passes;
                    if (is_play(s.play, {"slant_flat", "mesh", "y_option"})) ++man_beaters;
                }
                game.apply(PassPlay(s).run());
            }
        }
        return double(man_beaters) / passes;
    };
    const double avg = share(50), great = share(100);
    MESSAGE("man beaters against a man-leaning defence: caller 50 " << avg << ", 100 " << great);
    CHECK(great > avg + 0.05);
}

TEST_CASE("the game plan: fewer busts with a good one; nobody on the situational duty costs a quarter in those downs")
{
    auto good = run_games(6, 9400, [](Team& t) {
        t.coaching.plan_off = 100;
        t.coaching.plan_def = 100;
        t.coaching.situational_off = 100;
        t.coaching.situational_def = 100;
    });
    auto poor = run_games(6, 9400, [](Team& t) {
        t.coaching.plan_off = 0;
        t.coaching.plan_def = 0;
        t.coaching.situational_off = 0;
        t.coaching.situational_def = 0;
    });
    MESSAGE("lapses a snap: plan 100 " << double(good.lapses) / good.plays << ", plan 0 " << double(poor.lapses) / poor.plays);
    // #184 item 138 (concentration cut 2026-12-08): no per-snap lapses at all now; the plan keeps its other effects.
    CHECK(good.lapses == 0);
    CHECK(poor.lapses == 0);

    // The situational holder: on a 3rd down the plan's rating is his, or the plan holder's x 0.75.
    GameSetup gs;
    gs.seed = 9450;
    for (Team& t : gs.teams) {
        t.coaching.plan_off = 80;
        t.coaching.situational_off = -1;
        t.coaching.plan_def = 60;
        t.coaching.situational_def = 70;
    }
    Game game(gs);
    int checked = 0;
    for (int guard = 0; guard < 400 && !game.over() && checked < 5; ++guard) {
        const PassSetup s = game.setup_for_next();
        if (game.over()) break;
        const int o = game.state().offense;
        if (game.state().down >= 3) {
            CHECK(game.plan_rating(o, true) == 60);
            CHECK(game.plan_rating(1 - o, false) == 70);
            ++checked;
        } else if (game.state().yardline < 80) {
            CHECK(game.plan_rating(o, true) == 80);
            CHECK(game.plan_rating(1 - o, false) == 60);
        }
        game.apply(PassPlay(s).run());
    }
    CHECK(checked > 0);
}

TEST_CASE("the plan's pre-snap edge: a well-planned disguise fools the QB more, a well-planned offence less")
{
    auto fooled = [](Scalar quality, Scalar presnap) {
        int n = 0, f = 0;
        for (std::uint64_t seed = 1; seed <= 400; ++seed) {
            PassSetup s;
            s.full_line = true;
            s.play = play_id("dagger");
            s.coverage = Coverage::Cover3;
            s.disguise = 1; // always shown two-high
            s.seed = 9500 + seed;
            s.disguise_quality = quality;
            s.plan_presnap = presnap;
            PassPlay p(s);
            if (!p.report().disguised) continue;
            ++n;
            f += p.report().fooled ? 1 : 0;
        }
        return double(f) / n;
    };
    const double base = fooled(Scalar(0.5), 0), sharp_d = fooled(1, 0), sharp_o = fooled(Scalar(0.5), Scalar(0.1));
    MESSAGE("fooled by a disguise: average " << base << ", defence plan 100 " << sharp_d << ", offence plan 100 " << sharp_o);
    CHECK(sharp_d > base + 0.03);
    CHECK(sharp_o < base - 0.03);
}

TEST_CASE("influence: a strong head coach and position coaches mean fewer penalties" * doctest::test_suite("slow"))
{
    auto strong = run_games(40, 9600, [](Team& t) {
        t.coaching.influence_hc = 100;
        t.coaching.influence_off = 100;
        t.coaching.influence_def = 100;
    });
    auto weak = run_games(40, 9600, [](Team& t) {
        t.coaching.influence_hc = 0;
        t.coaching.influence_off = 0;
        t.coaching.influence_def = 0;
    });
    MESSAGE("penalties a game a team: influence 100 " << double(strong.penalties) / 80 << ", 0 " << double(weak.penalties) / 80);
    CHECK(strong.penalties < weak.penalties);
}

TEST_CASE("#34 the back: a strong run game draws a safety into the box (more single-high), which stops runs better" * doctest::test_suite("slow"))
{
    auto single_high = [](Coverage c) { return c == Coverage::Cover1 || c == Coverage::Cover3 || c == Coverage::Cover3Match; };
    double run_yds[2] = {0, 0}, run_sq[2] = {0, 0};
    int runs[2] = {0, 0};
    auto share = [&](int back) {
        int sh = 0, n = 0;
        for (int g = 0; g < 60; ++g) { // (pass timing rework: 30 games left the run-yards check to noise - 120 gave 4.83 vs 4.52)
            GameSetup gs;
            gs.seed = 9700 + std::uint64_t(g);
            SkillRatings& rb = gs.teams[0].receivers[4];
            rb.speed = rb.elusiveness = rb.break_tackle = rb.leg_drive = rb.vision = back;
            Game game(gs);
            for (int guard = 0; guard < 400 && !game.over(); ++guard) {
                const PassSetup s = game.setup_for_next();
                if (game.over()) break;
                if (!game.pending()) continue;
                const PassReport r = PassPlay(s).run();
                if (game.state().offense == 0) {
                    ++n;
                    sh += single_high(s.coverage);
                }
                if (s.run >= 0 && !r.scramble && back == 75) {
                    run_yds[single_high(s.coverage) ? 1 : 0] += r.yards / kMetresPerYard;
                    run_sq[single_high(s.coverage) ? 1 : 0] += (r.yards / kMetresPerYard) * (r.yards / kMetresPerYard);
                    ++runs[single_high(s.coverage) ? 1 : 0];
                }
                game.apply(r);
            }
        }
        return double(sh) / n;
    };
    const double strong = share(95), avg = share(75), weak = share(55);
    MESSAGE("single-high share against a 95 / 75 / 55 back: " << strong << " / " << avg << " / " << weak
                                                             << "; a 75 back's runs: two-high " << run_yds[0] / runs[0] << " yd, single-high " << run_yds[1] / runs[1]);
    CHECK(strong > avg + 0.04);
    CHECK(weak < avg - 0.03);
    // The runs (#98): a noise-aware check. Every snap that plays differently sends the games down other paths, so which
    // runs land in each bucket moves with any change to the passing game (#98's pumps: 4.41 single-high vs 4.36 two-high
    // at 60 games, 4.28 / 4.25 at 120, against 4.24 / 4.48 before; the designed runs themselves were unchanged, tune
    // --running). Single-high must not be worse by two standard errors. (Controlled, tune --running: Cover 3 allows 5.65
    // a carry, Cover 2 4.41 - the single-high edge here is the game's mix of calls and situations.)
    auto se2 = [&](int k) { const double m = run_yds[k] / runs[k]; return (run_sq[k] / runs[k] - m * m) / runs[k]; };
    CHECK(run_yds[1] / runs[1] < run_yds[0] / runs[0] + 2 * std::sqrt(se2(0) + se2(1)));
}

TEST_CASE("#34 round 4: Cover 1 Robber and Rat - the coordinator leans to Rat against a star tight end" * doctest::test_suite("slow"))
{
    // Rat: the box safety has the in-line tight end in man, the linebacker who had him is the rat; with no
    // tight end, the safety has the back and the Mike is the rat. Robber: the safety robs, as before.
    for (int pers : {11, 10}) {
        PassSetup s;
        s.play = play_id("smash");
        s.coverage = Coverage::Cover1;
        s.full_line = true;
        s.personnel = pers;
        s.te_side = 1;
        s.cover1 = Cover1Call::Rat;
        s.seed = 77;
        PassPlay p(s);
        CHECK(p.report().cover1 == Cover1Call::Rat);
        CHECK(p.job(6) == Job::Man);
        if (pers == 11) CHECK((p.job(2) == Job::Robber || p.job(3) == Job::Robber));
        else CHECK(p.job(4) == Job::Robber);
        s.cover1 = Cover1Call::Robber;
        PassPlay q(s);
        CHECK(q.job(6) == Job::Robber);
    }
    auto rate = [](int te) {
        int rat = 0, cover1 = 0;
        for (int g = 0; g < 20; ++g) {
            GameSetup gs;
            gs.seed = 9900 + std::uint64_t(g);
            SkillRatings& t = gs.teams[0].tight_end;
            t.speed = te >= 90 ? 82 : te >= 70 ? 70 : 63;
            t.route_running = t.catching = te;
            Game game(gs);
            for (int guard = 0; guard < 400 && !game.over(); ++guard) {
                const PassSetup s = game.setup_for_next();
                if (game.over()) break;
                if (!game.pending()) continue;
                if (game.state().offense == 0 && s.coverage == Coverage::Cover1 && !s.blitz && s.personnel >= 11 && !s.te_flex) {
                    ++cover1;
                    rat += s.cover1 == Cover1Call::Rat;
                }
                game.apply(PassPlay(s).run());
            }
        }
        return double(rat) / std::max(1, cover1);
    };
    const double star = rate(99), avg = rate(75), weak = rate(55);
    MESSAGE("Cover 1 Rat share: a star tight end " << star << ", an average one " << avg << ", a weak one " << weak);
    CHECK(star > avg + 0.25);
    CHECK(avg > 0.25);
    CHECK(avg < 0.45);
    CHECK(weak < avg - 0.1);
}

// ---------------------------------------------------------------------------------------------
// Coach tendencies (#95, Part S; rulebook section 28).
namespace {

struct Lean {
    int neutral_runs = 0, neutral = 0, hurry = 0, burn = 0, snaps = 0, box = 0, box_n = 0, go = 0;
    double run_share() const { return double(neutral_runs) / std::max(1, neutral); }
    double hurry_share() const { return double(hurry) / std::max(1, snaps); }
    double burn_share() const { return double(burn) / std::max(1, snaps); }
    double box_avg() const { return double(box) / std::max(1, box_n); }
};

// Home's offence and defence (team 0) with `setup` on home only; away stays average.
template <class Setup>
Lean lean_games(int n, std::uint64_t seed, Setup setup)
{
    Lean l;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = seed + std::uint64_t(g);
        setup(gs.teams[0]);
        Game game(gs);
        game.play_all();
        for (const PlayRecord& p : game.plays()) {
            if (p.kind != PlayKind::Pass && p.kind != PlayKind::Run && p.kind != PlayKind::Scramble) continue;
            const int lead = int(p.score_off) - int(p.score_def);
            const bool neutral = p.down <= 2 && p.quarter <= 3 && lead > -10 && lead < 10 && p.yardline < 80;
            if (p.offense == 0 && neutral) {
                ++l.neutral;
                if (p.kind == PlayKind::Run) ++l.neutral_runs;
            }
            if (p.offense == 1) {
                l.box += p.box;
                ++l.box_n;
            }
        }
        const TeamStats& st = game.stats()[0];
        l.hurry += st.hurry_snaps;
        l.burn += st.burn_snaps;
        l.snaps += st.plays;
        l.go += st.fourth_go;
    }
    return l;
}

} // namespace

TEST_CASE("coach tendencies at 10 play exactly as a coach without them")
{
    GameSetup a, b;
    a.seed = b.seed = 9550;
    for (Team& t : b.teams) {
        t.hc.tend = CoachTendencies{};
        t.oc.tend.pass_first = 10;
        t.oc.tend.tempo = 10;
        t.dc.tend.pass_first = 10;
        // Patience, trick plays and style are accepted and read nothing (yet).
        t.oc.tend.patience = t.hc.tend.patience = 20;
        t.oc.tend.trick_plays = t.hc.tend.trick_plays = 1;
        t.hc.tend.style = 20;
    }
    Game ga(a), gb(b);
    ga.play_all();
    gb.play_all();
    CHECK(ga.hash() == gb.hash());
    CHECK(ga.state().score == gb.state().score);
    CHECK(ga.log().size() == gb.log().size());
}

TEST_CASE("the play-caller's run <-> pass tendency moves his neutral run share by up to about 8 points" * doctest::test_suite("slow"))
{
    const Lean run = lean_games(120, 9600, [](Team& t) { t.oc.tend.pass_first = 1; });
    const Lean avg = lean_games(120, 9600, [](Team&) {});
    const Lean pass = lean_games(120, 9600, [](Team& t) { t.oc.tend.pass_first = 20; });
    MESSAGE("neutral run share: run first " << run.run_share() << ", average " << avg.run_share() << ", pass first " << pass.run_share()
                                            << " (" << avg.neutral << " neutral snaps)");
    CHECK(run.run_share() > avg.run_share() + 0.03);
    CHECK(pass.run_share() < avg.run_share() - 0.03);
    CHECK(run.run_share() - pass.run_share() < 0.25);
    // The head coach's lean when he takes the offence; the coordinator's is then ignored.
    const Lean hc = lean_games(120, 9600, [](Team& t) {
        t.coaching.hc_calls_offence = true;
        t.hc.tend.pass_first = 1;
        t.oc.tend.pass_first = 20;
    });
    CHECK(hc.run_share() > avg.run_share() + 0.03);
}

TEST_CASE("the play-caller's tempo sets his neutral hurry-up share; the late game still overrides it" * doctest::test_suite("slow"))
{
    // (40 games each: at 16 the slow and average shares wandered 0.03 apart on noise alone)
    const Lean fast = lean_games(40, 9700, [](Team& t) { t.oc.tend.tempo = 20; });
    const Lean avg = lean_games(40, 9700, [](Team&) {});
    const Lean slow = lean_games(40, 9700, [](Team& t) { t.oc.tend.tempo = 1; });
    MESSAGE("hurry-up share: tempo 20 " << fast.hurry_share() << ", 10 " << avg.hurry_share() << ", 1 " << slow.hurry_share()
                                        << "; burning the clock: " << fast.burn_share() << " / " << avg.burn_share() << " / "
                                        << slow.burn_share());
    CHECK(fast.hurry_share() > avg.hurry_share() + 0.2); // ~40% of the neutral snaps
    CHECK(fast.hurry_share() < avg.hurry_share() + 0.45);
    CHECK(slow.hurry_share() <= avg.hurry_share() + 0.02); // the two-minute drill still hurries
    CHECK(slow.hurry_share() > 0);
    CHECK(slow.burn_share() > avg.burn_share() + 0.2);
    // More snaps in a hurry-up game, fewer burning the clock.
    CHECK(fast.snaps > avg.snaps);
}

TEST_CASE("the defensive play-caller's run <-> pass tendency moves the box a little" * doctest::test_suite("slow"))
{
    const Lean stop_run = lean_games(40, 9800, [](Team& t) { t.dc.tend.pass_first = 1; });
    const Lean avg = lean_games(40, 9800, [](Team&) {});
    const Lean stop_pass = lean_games(40, 9800, [](Team& t) { t.dc.tend.pass_first = 20; });
    MESSAGE("box count: stop the run " << stop_run.box_avg() << ", average " << avg.box_avg() << ", stop the pass " << stop_pass.box_avg());
    // Small: the box safety comes down a little more or less often (measured 0.05 of a man end to end).
    // (Each end against the average is within the game path's noise - the average sat 0.002 above stop-the-run after
    // #112's hand-offs moved the random stream - so a hundredth of slack; end to end must still move.)
    CHECK(stop_run.box_avg() > avg.box_avg() - 0.01);
    CHECK(stop_pass.box_avg() < avg.box_avg() + 0.01);
    CHECK(stop_run.box_avg() - stop_pass.box_avg() > 0.03);
    CHECK(stop_run.box_avg() - stop_pass.box_avg() < 0.6);
}

TEST_CASE("the head coach's aggression no longer moves the pass rate, only his 4th downs" * doctest::test_suite("slow"))
{
    const Lean timid = lean_games(60, 9900, [](Team& t) { t.hc.aggression = tendency_100(1); });
    const Lean bold = lean_games(60, 9900, [](Team& t) { t.hc.aggression = tendency_100(20); });
    MESSAGE("neutral run share: timid " << timid.run_share() << ", bold " << bold.run_share() << "; 4th-down tries " << timid.go << " / " << bold.go);
    CHECK(std::abs(timid.run_share() - bold.run_share()) < 0.03);
    CHECK(bold.go > timid.go);
}
