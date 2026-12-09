// Runs and whole games: the handoff and run blocking, downs, scoring, the clock.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

TEST_CASE("a designed run: the back gets the handoff and it's reported as a run")
{
    for (int k = 0; k < static_cast<int>(run_book().size()); ++k) {
        PassSetup s;
        s.run = k;
        s.full_line = true;
        s.seed = 300 + std::uint64_t(k);
        PassPlay p(s);
        const PassReport r = p.run();
        CAPTURE(run_book()[std::size_t(k)].name);
        CHECK(r.outcome == PassOutcome::Run);
        CHECK(r.run);
        CHECK(r.target == 4);
        CHECK(r.time_to_throw < 1.0); // the handoff happens early
        CHECK(r.contact_yards > -20);
    }
}

TEST_CASE("runs gain yards on average and the line matters")
{
    auto ypc = [](int line_rating, int dl_rating) {
        double yards = 0;
        int n = 0;
        for (int i = 0; i < 200; ++i) {
            PassSetup s;
            s.run = i % static_cast<int>(run_book().size());
            s.coverage = static_cast<Coverage>((i / 5) % kCoverageCount);
            s.full_line = true;
            s.seed = 5100 + std::uint64_t(i);
            for (auto& l : s.line) {
                l.strength = line_rating;
                l.technique = line_rating;
            }
            for (auto& l : s.rush) {
                l.strength = dl_rating;
                l.technique = dl_rating;
            }
            yards += PassPlay(s).run().yards;
            ++n;
        }
        return yards / n;
    };
    const double even = ypc(75, 75);
    const double good_line = ypc(92, 60);
    const double bad_line = ypc(60, 92);
    MESSAGE("yards per carry: even " << even << ", good line " << good_line << ", bad line " << bad_line);
    CHECK(even > 1.5);
    CHECK(good_line > bad_line + 0.5);
}

TEST_CASE("runs have an NFL-like spread: stuffs, chunk runs, and a sane average")
{
    int n = 0, stuffs = 0, chunks = 0;
    double yards = 0;
    for (int i = 0; i < 400; ++i) {
        PassSetup s;
        s.run = i % static_cast<int>(run_book().size());
        s.coverage = static_cast<Coverage>((i / 5) % kCoverageCount);
        s.full_line = true;
        s.seed = 8800 + std::uint64_t(i);
        const PassReport r = PassPlay(s).run();
        ++n;
        yards += r.yards;
        if (r.yards <= 0) ++stuffs;
        if (r.yards >= 10) ++chunks;
    }
    MESSAGE("ypc " << yards / n << ", stuffed " << 100.0 * stuffs / n << "%, 10+ " << 100.0 * chunks / n << "%");
    CHECK(yards / n > 3.5);
    // Every call equally, no game situations: above the game's 4.2. Since falling forward (Rob
    // 2026-11-18) about 5.7.
    CHECK(yards / n < 6.2);
    CHECK(stuffs > n / 20); // more than 5%
    CHECK(chunks > n / 20);
}

TEST_CASE("play recognition and pursuit each matter against the run")
{
    auto ypc = [](int recognition, int pursuit) {
        double yards = 0;
        const int n = 1200;
        for (int i = 0; i < n; ++i) {
            PassSetup s;
            s.run = i % static_cast<int>(run_book().size());
            s.coverage = static_cast<Coverage>((i / 5) % kCoverageCount);
            s.full_line = true;
            s.seed = 9900 + std::uint64_t(i);
            for (auto& d : s.defenders) {
                d.play_recognition = recognition;
                d.pursuit = pursuit;
            }
            yards += PassPlay(s).run().yards;
        }
        return yards / n;
    };
    const double base = ypc(75, 75), slow_read = ypc(40, 75), quick_read = ypc(95, 75), bad_angles = ypc(75, 20), good_angles = ypc(75, 99);
    MESSAGE("ypc: even " << base << "; recognition 40 / 95: " << slow_read << " / " << quick_read << "; pursuit 20 / 99: " << bad_angles
                         << " / " << good_angles);
    CHECK(slow_read > quick_read + 0.3);
    // Pursuit 20 vs 99 is worth 0.3-0.7 a carry depending on the seeds (40 vs 95: 0.2-0.5, too
    // close to the noise of 1200 runs for a fixed bar).
    CHECK(bad_angles > good_angles + 0.2);
}

TEST_CASE("the QB doesn't throw to the same receiver every time against the same look")
{
    int most = 0, throws = 0;
    for (int play = 0; play < static_cast<int>(playbook().size()); ++play) {
        int tgt[5] = {}, n = 0;
        for (int i = 0; i < 80; ++i) {
            PassSetup s;
            s.play = play;
            s.coverage = Coverage::Cover1;
            s.full_line = true;
            s.seed = 12000 + std::uint64_t(i);
            const PassReport r = PassPlay(s).run();
            if (r.target >= 0 && r.outcome != PassOutcome::Sack && !r.thrown_away) {
                ++tgt[r.target];
                ++n;
            }
        }
        int top = 0;
        for (int k : tgt) top = std::max(top, k);
        most += top;
        throws += n;
    }
    MESSAGE("most-targeted receiver's share against cover 1: " << 100.0 * most / throws << "%");
    CHECK(double(most) / throws < 0.8);
}

TEST_CASE("a defender still in a block can reach out for an arm tackle, but not often")
{
    int tries = 0, carries = 0;
    for (int i = 0; i < 300; ++i) {
        PassSetup s;
        s.run = i % static_cast<int>(run_book().size());
        s.coverage = static_cast<Coverage>(i % kCoverageCount);
        s.full_line = true;
        s.seed = 7700 + std::uint64_t(i);
        const PassReport r = PassPlay(s).run();
        tries += r.tackling.from_block;
        ++carries;
    }
    MESSAGE("tries from a block per carry: " << double(tries) / carries);
    CHECK(tries > 0);
    CHECK(double(tries) / carries < 0.4);
}

TEST_CASE("a game plays to the end with a sane score, clock and stats")
{
    GameSetup gs;
    gs.seed = 4242;
    Game g(gs);
    g.play_all();
    REQUIRE(g.over());
    const GameState& st = g.state();
    CHECK((st.clock <= 0.001 || st.quarter >= 5)); // an overtime score ends it early
    CHECK(st.quarter >= 4);
    for (int t = 0; t < 2; ++t) {
        const TeamStats& ts = g.stats()[std::size_t(t)];
        CHECK(st.score[std::size_t(t)] >= 0);
        CHECK(st.score[std::size_t(t)] < 80);
        CHECK(ts.plays > 30);
        CHECK(ts.plays < 120);
        CHECK(ts.rush_att > 5);
        CHECK(ts.pass_att > 10);
    }
    // Both teams together hold the ball for the length of the game.
    const double top = g.stats()[0].possession_time + g.stats()[1].possession_time;
    CHECK(top > 3000);
    CHECK(top < 4300);
    CHECK(!g.log().empty());
}

TEST_CASE("a front end can call the offense's play, and the play-by-play shows it")
{
    GameSetup gs;
    gs.seed = 31;
    Game g(gs);
    for (int snap = 0; snap < 40 && !g.over(); ++snap) {
        PassSetup s = g.setup_for_next();
        if (g.over()) break;
        s = g.call_offense(play_id("mesh"), -1, EyesStart::Left); // always mesh, eyes left
        CHECK(s.run == -1);
        CHECK(s.play == play_id("mesh"));
        CHECK(s.eyes == EyesStart::Left);
        g.apply(PassPlay(s).run());
    }
    int mesh = 0, runs = 0;
    for (const PlayLog& l : g.log()) {
        if (l.text.find("Mesh") != std::string::npos) ++mesh;
        if (l.text.find("Inside zone") != std::string::npos || l.text.find("Outside zone") != std::string::npos || l.text.find("Dive for") != std::string::npos) ++runs;
    }
    CHECK(mesh > 10);
    CHECK(runs == 0);
}

TEST_CASE("the head coach's aggression drives 4th downs and 2-point tries; kicks follow modern numbers" * doctest::test_suite("slow"))
{
    struct Totals {
        int go = 0, two = 0, td = 0, kr = 0, kr_start = 0, punts = 0, punt_net = 0;
    };
    auto run = [](int aggression) {
        Totals t;
        for (int g = 0; g < 60; ++g) { // 60 games: 30 left the 1.3x ratio at the edge of sampling noise
            GameSetup gs;
            gs.seed = 7100 + std::uint64_t(g);
            for (Team& tm : gs.teams) tm.hc.aggression = aggression;
            Game game(gs);
            game.play_all();
            for (const TeamStats& st : game.stats()) {
                t.go += st.fourth_go;
                t.two += st.two_pt_att;
                t.td += st.touchdowns;
                t.kr += st.kick_returns;
                t.kr_start += st.kick_return_start_sum;
                t.punts += st.punts;
                t.punt_net += st.punt_net_sum;
            }
        }
        return t;
    };
    const Totals timid = run(5), bold = run(95), avg = run(50);
    MESSAGE("4th-down tries per game: timid " << timid.go / 120.0 << ", bold " << bold.go / 120.0 << "; 2-pt share of TDs: timid "
                                             << double(timid.two) / timid.td << ", bold " << double(bold.two) / bold.td);
    CHECK(bold.go > timid.go * 1.2); // late trailing tries are forced for both (measured 1.29-1.4x: 1.3 sat on the noise)
    CHECK(bold.two > timid.two);
    const double start = double(avg.kr_start) / avg.kr, net = double(avg.punt_net) / avg.punts;
    MESSAGE("kick returns start at " << start << ", punt net " << net);
    CHECK(start > 26);
    CHECK(start < 34);
    CHECK(net > 37);
    CHECK(net < 45);
}

TEST_CASE("games are deterministic from the seed")
{
    GameSetup gs;
    gs.seed = 99;
    Game a(gs), b(gs);
    a.play_all();
    b.play_all();
    CHECK(a.hash() == b.hash());
    CHECK(a.state().score == b.state().score);
    gs.seed = 100;
    Game c(gs);
    c.play_all();
    CHECK(c.hash() != a.hash());
}

TEST_CASE("rules are data: shorter quarters mean fewer plays")
{
    GameSetup full, short_q;
    full.seed = short_q.seed = 7;
    short_q.rules.quarter_seconds = 300;
    Game a(full), b(short_q);
    a.play_all();
    b.play_all();
    CHECK(b.stats()[0].plays + b.stats()[1].plays < a.stats()[0].plays + a.stats()[1].plays);
}

TEST_CASE("run fits: every box gap has an owner or is the call's designed bubble")
{
    auto owners = [](Coverage cov) {
        PassSetup s;
        s.run = run_id("inside_zone_right"); // inside zone right
        s.coverage = cov;
        s.full_line = true;
        s.seed = 4400;
        PassPlay p(s);
        int b_left = 0, b_right = 0, force = 0;
        for (int d = 0; d < 7; ++d) {
            if (p.run_fit(d) == 1 && std::abs(p.run_gap(d) - 2.3) < 0.01) ++b_left;
            if (p.run_fit(d) == 1 && std::abs(p.run_gap(d) + 2.3) < 0.01) ++b_right;
            if (p.run_fit(d) == 2) ++force;
        }
        return std::array<int, 3>{b_left, b_right, force};
    };
    const auto c3 = owners(Coverage::Cover3), c2 = owners(Coverage::Cover2), m2 = owners(Coverage::Man2);
    CHECK(c3[0] == 1); // Mike and the rotated safety take the B gaps
    CHECK(c3[1] == 1);
    CHECK(c3[2] == 2); // curl-flat players are the force
    CHECK(c2[0] + c2[1] == 2); // the Mike takes one B; the other is a bubble the hook-curl fills late
    CHECK(c2[2] == 2);         // hard-flat corners force
    CHECK(m2[0] + m2[1] == 1); // 2-Man: one B gap has no owner (its designed weakness)
}

TEST_CASE("the back's vision matters now that he reads a key")
{
    auto ypc = [](int vision) {
        double yards = 0;
        const int n = 3000;
        for (int i = 0; i < n; ++i) {
            PassSetup s;
            s.run = i % 4; // the zone runs (they have a key)
            s.coverage = static_cast<Coverage>((i / 4) % kCoverageCount);
            s.full_line = true;
            s.seed = 14000 + std::uint64_t(i);
            s.receivers[4].vision = vision;
            yards += PassPlay(s).run().yards;
        }
        return yards / n;
    };
    const double poor = ypc(30), elite = ypc(99);
    MESSAGE("zone runs, yards per carry: vision 30 " << poor << ", vision 99 " << elite);
    CHECK(elite > poor + 0.2);
}

TEST_CASE("run blocking: the line declares the Mike and picks up whoever comes through a free blocker's gaps")
{
    // Cover 1 robber blitz: the robber (defender 6) comes through a B gap from 6 yd. Nobody knows
    // he's blitzing. He's picked up most of the time, but not always (late reads), from either
    // side: inside zone backside by the cutoff tackle, play side by the guard (exchange with the
    // centre); power backside by the hinge tackle (the end goes free). Counter's backside is empty
    // (both backside linemen pull): he comes clean there.
    struct Rate {
        int walled = 0, n = 0;
    };
    auto rate = [](int run, bool backside) {
        Rate r;
        const Scalar aim = run_book()[std::size_t(run)].hole_y;
        for (int k = 0; k < 300 && r.n < 120; ++k) {
            PassSetup s;
            s.run = run;
            s.coverage = Coverage::Cover1;
            s.blitz = true;
            s.full_line = true;
            s.seed = 4400 + std::uint64_t(k);
            PassPlay p(s);
            if ((p.world().body(p.defender(6)).pos.y * aim > 0) == backside) continue;
            CHECK(p.declared_mike() >= 0); // the same callout as a pass
            bool w = false;
            while (!p.over()) {
                p.step();
                w = w || p.world().body(p.defender(6)).drive_scale < Scalar(0.45);
            }
            r.walled += w;
            ++r.n;
        }
        return r;
    };
    const Rate iz_back = rate(run_id("inside_zone_left"), true), iz_play = rate(run_id("inside_zone_left"), false), power_back = rate(run_id("power_left"), true),
               counter_back = rate(run_id("counter_left"), true);
    auto pct = [](const Rate& r) { return 100.0 * r.walled / r.n; };
    MESSAGE("robber blitz picked up: inside zone backside " << pct(iz_back) << "%, play side " << pct(iz_play) << "%; power backside "
                                                            << pct(power_back) << "%; counter backside " << pct(counter_back) << "%");
    for (const Rate* r : {&iz_back, &iz_play, &power_back}) {
        CHECK(pct(*r) > 40); // 50-75% measured: he beats the pickup 20-30% of the time
        CHECK(pct(*r) < 99.5); // not a sure thing: late reads, beaten pickups
    }
    CHECK(pct(counter_back) < 10);
}

TEST_CASE("a blitzer from depth times the snap: the robber reaches the line sooner")
{
    // Docs: rulebook section 10, *Timed blitz*. Anticipation sets how often he times it and how
    // fast he's moving at the snap.
    auto mean_arrival = [](int anticipation) {
        double t = 0;
        int n = 0;
        for (int k = 0; k < 200; ++k) {
            PassSetup s;
            s.run = k % 5;
            s.coverage = Coverage::Cover1;
            s.blitz = true;
            s.full_line = true;
            s.seed = 6100 + std::uint64_t(k);
            s.defenders[6].anticipation = anticipation;
            PassPlay p(s);
            while (!p.over() && p.world().body(p.defender(6)).pos.x > yards(1)) p.step();
            if (p.over()) continue;
            t += p.world().time();
            ++n;
        }
        return t / n;
    };
    const double avg = mean_arrival(75), sharp = mean_arrival(95), slow = mean_arrival(40);
    MESSAGE("robber reaches 1 yd off the line at " << avg << " s (anticipation 95: " << sharp << ", 40: " << slow << ")");
    CHECK(avg < 0.9); // 0.82 measured; standing still he took 1.0-1.1 s
    CHECK(sharp < slow);
}

// #184 item 11: speed rush stands in for speed (speed is out of the stand-ins).
TEST_CASE("a lineman's pickup is a contest: speed rush and block shedding against footwork and technique")
{
    // Docs: rulebook section 16, *The pickup contest*.
    auto walled = [](int speed, int shed, int ol = 70) {
        int w = 0, n = 0;
        for (int k = 0; k < 300; ++k) {
            PassSetup s;
            s.run = k % 5;
            s.coverage = Coverage::Cover1;
            s.blitz = true;
            s.full_line = true;
            s.seed = 8800 + std::uint64_t(k);
            s.defenders[6].card.set(Rating::SpeedRush, speed);
            s.defenders[6].block_shedding = shed;
            for (LinemanRatings& l : s.line) {
                l.footwork = ol;
                l.technique = ol;
            }
            PassPlay p(s);
            bool held = false;
            while (!p.over()) {
                p.step();
                held = held || p.world().body(p.defender(6)).drive_scale < Scalar(0.45);
            }
            w += held;
            ++n;
        }
        return 100.0 * w / n;
    };
    const double shooter = walled(95, 90), stay_home = walled(55, 50), good_line = walled(75, 75, 95), poor_line = walled(75, 75, 45);
    MESSAGE("robber picked up: fast, sheds blocks well " << shooter << "%, slow, poor shedder " << stay_home << "%; line footwork and technique 95 "
                                                         << good_line << "%, 45 " << poor_line << "%");
    CHECK(stay_home > shooter + 15);
    CHECK(good_line > poor_line + 15);
}

TEST_CASE("playoff overtime: a playoff game never ends tied; a regular-season game can" * doctest::test_suite("slow"))
{
    int playoff_ot = 0, playoff_ot2 = 0, regular_ties = 0, regular_ot = 0;
    for (std::uint64_t seed = 1; seed <= 400; ++seed) {
        GameSetup gs;
        gs.seed = 500000 + seed;
        gs.fast.on = true;
        gs.playoff = true;
        Game g(gs);
        g.play_all();
        REQUIRE(g.over());
        CHECK(g.state().score[0] != g.state().score[1]);
        playoff_ot += g.state().quarter >= 5;
        playoff_ot2 += g.state().quarter >= 6;
        gs.playoff = false;
        Game r(gs);
        r.play_all();
        CHECK(r.state().quarter <= 5);
        regular_ot += r.state().quarter == 5;
        regular_ties += r.state().score[0] == r.state().score[1];
    }
    MESSAGE("400 games: playoff overtime " << playoff_ot << " (a second period " << playoff_ot2 << "); regular season overtime " << regular_ot << ", ties "
                                           << regular_ties);
    CHECK(playoff_ot > 0);
}
