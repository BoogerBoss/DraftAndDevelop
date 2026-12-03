// In-game play-calling intelligence (#97; rulebook section 28, *The notebook*): each team's play-callers keep a
// notebook of what the other side does and what works for them, and act on it.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "footballsim/playbook.h"

#include <algorithm>
#include <cmath>
#include <functional>

using namespace fsim;

namespace {

bool scrimmage(const PlayRecord& p)
{
    return p.kind == PlayKind::Pass || p.kind == PlayKind::Run || p.kind == PlayKind::Scramble || p.kind == PlayKind::Sack;
}

struct Sum {
    int reads = 0, breaks = 0, hot = 0, games = 0;
    double box = 0, box_n = 0;
};

// n games, home and away set up by `set`; sums the home team's notebook stats and the box the away defence showed
// the home offence on early downs in the second half.
Sum games(int n, std::uint64_t seed, bool on, const std::function<void(GameSetup&)>& set)
{
    Sum s;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = seed + std::uint64_t(g) * 7;
        gs.rules.notebook.on = on;
        set(gs);
        Game game(gs);
        game.play_all();
        const TeamStats& st = game.stats()[0];
        s.reads += st.read_calls;
        s.breaks += st.breaks;
        s.hot += st.hot_reads;
        ++s.games;
        for (const PlayRecord& p : game.plays())
            if (scrimmage(p) && p.offense == 0 && p.quarter >= 3 && p.down <= 2) s.box += p.box, s.box_n += 1;
    }
    return s;
}

} // namespace

TEST_CASE("#97 the notebook: off, it reads nothing and acts on nothing; patience reads nothing either")
{
    GameSetup a, b;
    a.seed = b.seed = 9701;
    a.rules.notebook.on = b.rules.notebook.on = false;
    for (Team& t : b.teams) t.oc.tend.patience = t.dc.tend.patience = t.hc.tend.patience = 1, t.oc.tend.innovator = true;
    Game ga(a), gb(b);
    ga.play_all();
    gb.play_all();
    CHECK(ga.hash() == gb.hash());
    for (int t = 0; t < 2; ++t) {
        CHECK(ga.notebook(t).def_all == 0);
        CHECK(ga.stats()[std::size_t(t)].read_calls == 0);
        CHECK(ga.stats()[std::size_t(t)].breaks == 0);
        CHECK(ga.stats()[std::size_t(t)].hot_reads == 0);
    }
}

TEST_CASE("#97 the notebook keeps what the film shows: every scrimmage snap, its run or pass, the defence's call")
{
    GameSetup gs;
    gs.seed = 9702;
    Game g(gs);
    g.play_all();
    // (the notebook is read before each snap: the game's last snap isn't in it)
    std::array<int, 2> snaps{}, passes{}, man{};
    const auto& plays = g.plays();
    for (std::size_t i = 0; i + 1 < plays.size(); ++i) {
        const PlayRecord& p = plays[i];
        if (!scrimmage(p)) continue;
        ++snaps[p.offense];
        passes[p.offense] += p.kind != PlayKind::Run;
        man[p.offense] += p.man;
    }
    for (int o = 0; o < 2; ++o) {
        const Notebook& d = g.notebook(1 - o); // the defence's notebook of this offence
        const Notebook& mine = g.notebook(o);  // the offence's of the defence
        int s = 0, ps = 0, ds = 0, dm = 0;
        for (int b = 0; b < 5; ++b) s += d.off_snaps[std::size_t(b)], ps += d.off_passes[std::size_t(b)];
        for (int b = 0; b < 5; ++b) ds += mine.def_snaps[std::size_t(b)], dm += mine.def_man[std::size_t(b)];
        CHECK(s >= snaps[std::size_t(o)] - 1);
        CHECK(s <= snaps[std::size_t(o)] + 1);
        CHECK(ps >= passes[std::size_t(o)] - 1);
        CHECK(ps <= passes[std::size_t(o)] + 1);
        CHECK(ds == s);
        CHECK(dm >= man[std::size_t(o)] - 1);
        CHECK(mine.runs + mine.passes <= s);
        CHECK(mine.runs + mine.passes >= s - 6); // (flagged snaps don't count for success)
        int cov = 0;
        for (int c = 0; c < kCoverageCount; ++c) cov += d.cov_snaps[std::size_t(c)];
        CHECK(cov == mine.runs + mine.passes);
    }
    // Deterministic.
    Game g2(gs);
    g2.play_all();
    CHECK(g.hash() == g2.hash());
}

// A game where the home offence is called by hand: the inside zone every snap (a human who always runs).
static Game always_run(std::uint64_t seed, bool on, int def_caller)
{
    GameSetup gs;
    gs.seed = seed;
    gs.rules.notebook.on = on;
    gs.teams[1].dc.play_calling = def_caller;
    Game g(gs);
    for (int guard = 0; guard < 400 && !g.over(); ++guard) {
        PassSetup s = g.setup_for_next();
        if (g.over() || !g.pending()) continue;
        if (g.state().offense == 0) s = g.call_offense(0, 0, EyesStart::Auto);
        g.apply(PassPlay(s).run());
    }
    return g;
}

TEST_CASE("#97 a human's own calls go in the other side's notebook: a defence reads a team that always runs")
{
    const Game g = always_run(9703, true, 50);
    const Notebook& away = g.notebook(1);
    int s = 0, ps = 0;
    for (int b = 0; b < 5; ++b) s += away.off_snaps[std::size_t(b)], ps += away.off_passes[std::size_t(b)];
    CHECK(s > 20);
    CHECK(ps <= s / 10); // (scrambles and checks aside: all runs)
    // The away defence's read: run, near the top of the scale on 1st and 10 from 11 personnel.
    CHECK(g.read_run_lean(1, 1, 10, 11) > Scalar(0.5));
    // ... and nothing like it the other way (the away offence called by the sim).
    CHECK(std::abs(g.read_run_lean(0, 1, 10, 11)) < Scalar(0.5));
}

TEST_CASE("#97 halftime: with average callers only the halftime update acts, sized by the game plan")
{
    auto plan = [](int p) {
        return [p](GameSetup& gs) { gs.teams[0].coaching.plan_off = gs.teams[0].coaching.plan_def = p; };
    };
    const Sum lo = games(4, 97040, true, plan(0)), hi = games(4, 97040, true, plan(100));
    CHECK(lo.reads == 0);   // plan 0: half_act x (0.5 + 0.5 x -1) = 0, and no good calls at 50
    CHECK(hi.reads > 0);
    // The analytics report adds to it.
    const Sum an = games(4, 97040, true, [](GameSetup& gs) {
        gs.teams[0].coaching.plan_off = gs.teams[0].coaching.plan_def = 0;
        gs.teams[0].coaching.analytics = 100;
    });
    CHECK(an.reads > 0);
}

TEST_CASE("#97 breaking tendencies: a sharp caller (or an Innovator) breaks a lopsided run <-> pass lean, an average one doesn't")
{
    auto caller = [](int pc, bool innovator) {
        return [pc, innovator](GameSetup& gs) {
            Team& h = gs.teams[0];
            h.oc.play_calling = h.dc.play_calling = pc;
            h.oc.tend.pass_first = 1; // run first: readable on early downs
            h.oc.tend.innovator = innovator;
        };
    };
    const Sum avg = games(4, 97050, true, caller(50, false)), sharp = games(4, 97050, true, caller(100, false)),
              inno = games(4, 97050, true, caller(50, true));
    CHECK(avg.breaks == 0);
    CHECK(sharp.breaks > 0);
    CHECK(inno.breaks > 0);
}

TEST_CASE("#97 an offence that has seen the blitz goes in with the QB alert to the hot side")
{
    auto def = [](int aggression) { return [aggression](GameSetup& gs) { gs.teams[1].dc.aggression = aggression; }; };
    const Sum calm = games(4, 97060, true, def(0)), hot = games(4, 97060, true, def(100));
    CHECK(hot.hot > calm.hot);
    CHECK(hot.hot > 0);
}

TEST_CASE("#97 a defence reads an offence that always runs: more men in the box against it" * doctest::test_suite("slow"))
{
    double on_box = 0, on_n = 0, off_box = 0, off_n = 0;
    int reads = 0;
    for (int k = 0; k < 10; ++k) {
        const Game on = always_run(97070 + std::uint64_t(k) * 7, true, 100), off = always_run(97070 + std::uint64_t(k) * 7, false, 100);
        reads += on.stats()[1].read_calls;
        for (const PlayRecord& p : on.plays())
            if (scrimmage(p) && p.offense == 0 && p.down <= 2) on_box += p.box, on_n += 1;
        for (const PlayRecord& p : off.plays())
            if (scrimmage(p) && p.offense == 0 && p.down <= 2) off_box += p.box, off_n += 1;
    }
    MESSAGE("box on early downs against a team that always runs: notebook on " << on_box / on_n << ", off " << off_box / off_n << "; the defence's reads " << reads);
    CHECK(reads > 0);
    CHECK(on_box / on_n > off_box / off_n);
}

TEST_CASE("#97 patience: an impatient caller drops a failing run game sooner than a patient one" * doctest::test_suite("slow"))
{
    // A home run game that fails: a slow back behind a weak line.
    auto set = [](int pat) {
        return [pat](GameSetup& gs) {
            Team& h = gs.teams[0];
            h.oc.tend.patience = pat;
            SkillRatings& rb = h.receivers[4];
            rb.speed = rb.elusiveness = rb.break_tackle = rb.vision = rb.trucking = 45;
            for (LinemanRatings& l : h.line) l.strength = l.footwork = l.technique = l.run_footwork = l.run_technique = l.run_power = 45;
        };
    };
    auto run_share_2h = [](int pat, const std::function<void(GameSetup&)>& f) {
        double n = 0, runs = 0;
        for (int g = 0; g < 60; ++g) {
            GameSetup gs;
            gs.seed = 97080 + std::uint64_t(g) * 7;
            f(gs);
            Game game(gs);
            game.play_all();
            for (const PlayRecord& p : game.plays())
                if (scrimmage(p) && p.offense == 0 && p.quarter >= 3 && p.quarter <= 4 && p.down <= 2) {
                    const int lead = int(p.score_off) - int(p.score_def);
                    if (lead <= -10 || lead >= 10 || p.yardline >= 80) continue;
                    n += 1;
                    runs += p.kind == PlayKind::Run;
                }
        }
        (void)pat;
        return runs / std::max(1.0, n);
    };
    const double impatient = run_share_2h(1, set(1)), patient = run_share_2h(20, set(20));
    MESSAGE("2nd-half neutral run share with a failing run game: patience 1 " << impatient << ", 20 " << patient);
    CHECK(impatient < patient);
}

TEST_CASE("#97 tuning: the coverage mix an offence expects follows the scouting, and the film moves it")
{
    auto man_share = [](const std::array<Scalar, 11>& m) {
        return m[std::size_t(Coverage::Cover1)] + m[std::size_t(Coverage::Man2)] + m[std::size_t(Coverage::Cover0)];
    };
    GameSetup a, b;
    a.seed = b.seed = 9709;
    a.teams[1].dc.man_lean = 90;
    b.teams[1].dc.man_lean = 10;
    const Game ga(a), gb(b);
    Scalar sum = 0;
    for (Scalar v : ga.read_coverage(0, 1, 10)) sum += v;
    CHECK(std::abs(sum - 1) < Scalar(1e-9));
    CHECK(man_share(ga.read_coverage(0, 1, 10)) > man_share(gb.read_coverage(0, 1, 10)) + Scalar(0.1));
    // After a game the film has its say: the home offence's expectation of a man-heavy defence, beside the scouting's.
    Game g(a);
    g.play_all();
    const Notebook& n = g.notebook(0);
    int seen = 0;
    for (int v : n.def_cov) seen += v;
    CHECK(seen == n.def_all);
    CHECK(man_share(g.read_coverage(0, 1, 10)) != man_share(ga.read_coverage(0, 1, 10)));
}

TEST_CASE("#97 tuning: a good caller's concepts go at the coverage he expects (the concept value table)")
{
    // A sharp home caller; smash is the table's worst against Cover 1 on long yardage and among its best against
    // Cover 3 / Cover 2: he calls it less against a man defence than against a zone one.
    auto smash_share = [](int man_lean, bool value) {
        double n = 0, smash = 0;
        const int id = play_library().pass_index("smash");
        for (int k = 0; k < 6; ++k) {
            GameSetup gs;
            gs.seed = 97090 + std::uint64_t(k) * 7;
            gs.rules.good_call_value = value;
            gs.teams[0].oc.play_calling = gs.teams[0].hc.play_calling = 100;
            gs.teams[1].dc.man_lean = man_lean;
            Game g(gs);
            g.play_all();
            for (const PlayRecord& p : g.plays())
                if (scrimmage(p) && p.offense == 0 && p.kind != PlayKind::Run && p.play_id >= 0 && p.distance >= 7)
                    n += 1, smash += p.play_id == id;
        }
        return smash / std::max(1.0, n);
    };
    const double vs_man = smash_share(90, true), vs_zone = smash_share(10, true);
    MESSAGE("smash share of long-yardage dropbacks, a caller at 100: against man 90 " << vs_man << ", against man 10 " << vs_zone);
    CHECK(vs_man < vs_zone);
}
