// Coaching on game day (Rob 2026-11-20; docs/handoffs/sim-integration-notes.md 3.7; rulebook
// section 28): play-callers, the game plan, the situational plan, workload, scheme knowledge and
// influence.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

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
                if (s.run < 0 && s.play <= 7) {
                    ++passes;
                    if (s.play == 1 || s.play == 5 || s.play == 6) ++man_beaters;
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
    CHECK(double(good.lapses) / good.plays < 0.85 * double(poor.lapses) / poor.plays);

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
            s.play = 3;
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

TEST_CASE("influence: a strong head coach and position coaches mean fewer penalties")
{
    auto strong = run_games(12, 9600, [](Team& t) {
        t.coaching.influence_hc = 100;
        t.coaching.influence_off = 100;
        t.coaching.influence_def = 100;
    });
    auto weak = run_games(12, 9600, [](Team& t) {
        t.coaching.influence_hc = 0;
        t.coaching.influence_off = 0;
        t.coaching.influence_def = 0;
    });
    MESSAGE("penalties a game a team: influence 100 " << double(strong.penalties) / 24 << ", 0 " << double(weak.penalties) / 24);
    CHECK(strong.penalties < weak.penalties);
}

TEST_CASE("#34 the back: a strong run game draws a safety into the box (more single-high), which stops runs better")
{
    auto single_high = [](Coverage c) { return c == Coverage::Cover1 || c == Coverage::Cover3 || c == Coverage::Cover3Match; };
    double run_yds[2] = {0, 0};
    int runs[2] = {0, 0};
    auto share = [&](int back) {
        int sh = 0, n = 0;
        for (int g = 0; g < 60; ++g) { // (pass timing rework: 30 games left the run-yards check to noise - 120 gave 4.83 vs 4.52)
            GameSetup gs;
            gs.seed = 9700 + std::uint64_t(g);
            SkillRatings& rb = gs.teams[0].receivers[4];
            rb.speed = rb.elusiveness = rb.break_tackle = rb.trucking = rb.vision = back;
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
    CHECK(run_yds[1] / runs[1] < run_yds[0] / runs[0]);
}

TEST_CASE("#34 round 4: Cover 1 Robber and Rat - the coordinator leans to Rat against a star tight end")
{
    // Rat: the box safety has the in-line tight end in man, the linebacker who had him is the rat; with no
    // tight end, the safety has the back and the Mike is the rat. Robber: the safety robs, as before.
    for (int pers : {11, 10}) {
        PassSetup s;
        s.play = 2;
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
            t.route_running = t.hands = te;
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
