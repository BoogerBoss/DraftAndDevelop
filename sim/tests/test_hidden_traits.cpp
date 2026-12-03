// #91 the hidden traits review (docs/design/proposals/91-hidden-traits-review.md; rulebook 23): the position coach's
// "looked off today", what raises lapses in a game (low energy, the road crowd), the long snapper's lapse, and the
// wider big moment (a 4th down late, the kicker's go-ahead or tying kick).
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

template <class F>
void every_player(Team& t, F f)
{
    f(t.qb);
    for (auto& r : t.receivers) f(r);
    f(t.te_block);
    f(t.fb_block);
    for (auto& r : t.line) f(r);
    for (auto& r : t.defenders) f(r);
    for (auto& r : t.backers) f(r);
    for (auto& r : t.rush) f(r);
    f(t.tight_end);
    f(t.returner);
    for (auto& r : t.st_core) f(r);
}

} // namespace

TEST_CASE("#91: the position coach notices an off day by his coaching, and never calls out a man who was fine")
{
    for (int coaching : {0, 50, 100}) {
        double off = 0, seen = 0;
        int counted = 0;
        for (int g = 0; g < 60; ++g) {
            GameSetup gs;
            gs.seed = 31000 + std::uint64_t(g);
            for (Team& t : gs.teams) {
                every_player(t, [](auto& r) { r.consistency = 1; });
                t.coaching.position_coach.fill(coaching);
            }
            Game game(gs);
            for (const OffDay& o : game.off_days()) {
                off += 1;
                seen += o.noticed ? 1 : 0;
                CHECK(o.drop > 0); // a callout is only ever on an off day
                CHECK(o.group >= kCoachQB);
                CHECK(o.group <= kCoachST);
            }
            counted += game.stats()[0].off_days_noticed + game.stats()[1].off_days_noticed;
        }
        MESSAGE("position coach " << coaching << ": noticed " << seen / off << " of " << off << " off days");
        CHECK(counted == int(seen));
        const double want = coaching == 0 ? 0.15 : coaching == 50 ? 0.50 : 0.85;
        CHECK(seen / off > want - 0.06);
        CHECK(seen / off < want + 0.06);
    }
    // Who it is: the person and the group management reads.
    GameSetup gs;
    gs.seed = 31500;
    for (Team& t : gs.teams) every_player(t, [](auto& r) { r.consistency = 1; });
    Game game(gs);
    bool qb = false, mike = false, corner = false;
    for (const OffDay& o : game.off_days()) {
        if (o.who == "qb") { CHECK(o.person == kPersonQB); CHECK(o.group == kCoachQB); qb = true; }
        if (o.who == "defender 4") { CHECK(o.person == kPersonDefender + 4); CHECK(o.group == kCoachLB); mike = true; }
        if (o.who == "defender 0") { CHECK(o.person == kPersonDefender); CHECK(o.group == kCoachDB); corner = true; }
        if (o.who == "receiver 4") CHECK(o.group == kCoachRB);
        if (o.who == "line 2") CHECK(o.person == kPersonLine + 2);
        if (o.who == "special teams 3") { CHECK(o.person == kPersonST0 + 3); CHECK(o.group == kCoachST); }
    }
    MESSAGE("seen: qb " << qb << ", mike " << mike << ", corner " << corner);
}

TEST_CASE("#91: off days and clutch never move physical ratings (the physical splits included)")
{
    GameSetup gs;
    gs.seed = 31600;
    gs.playoff = true; // many big moments: clutch on top of the off days
    gs.rules.energy.on = false; // (a tired man's physical ratings drop: see clutch and off days alone)
    for (Team& t : gs.teams)
        every_player(t, [](auto& r) {
            r.consistency = 1;
            r.clutch = 1;
        });
    for (Team& t : gs.teams)
        for (auto& r : t.defenders) {
            r.stiff_arm = 70;
            r.leg_drive = 70;
        }
    Game game(gs);
    REQUIRE(!game.off_days().empty());
    for (int t = 0; t < 2; ++t)
        for (int i = 0; i < 7; ++i) {
            CHECK(game.game_day(t).defenders[std::size_t(i)].stiff_arm == 70);
            CHECK(game.game_day(t).defenders[std::size_t(i)].leg_drive == 70);
        }
    for (int guard = 0; guard < 60 && !game.over(); ++guard) {
        const PassSetup s = game.setup_for_next();
        if (game.over()) break;
        for (const SkillRatings& d : s.defenders) {
            if (d.stiff_arm >= 0) CHECK(d.stiff_arm == 70); // clutch and off days never move it
        }
        game.apply(PassPlay(s).run());
    }
}

namespace {

// Lapses a game (both sides) over n games, with the rules changed by f.
template <class F>
double lapses_a_game(int n, std::uint64_t seed, F f)
{
    double lapses = 0;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = seed + std::uint64_t(g);
        gs.rules.momentum.on = false; // (#90 raises lapses too: see this rule alone)
        for (Team& t : gs.teams) every_player(t, [](auto& r) { r.concentration = 1; });
        f(gs);
        Game game(gs);
        game.play_all();
        lapses += game.stats()[0].lapses + game.stats()[1].lapses;
    }
    return lapses / n;
}

} // namespace

TEST_CASE("#91: tired men lapse more")
{
    // A normal game feels it a little (since the 2026-12-03 energy retune about one man in eight at a snap is under 80);
    // with recovery and the rotation switched off men run down and feel it more.
    auto worn = [](GameSetup& gs) {
        EnergyRules& e = gs.rules.energy;
        e.field_recovery = e.hurry_recovery = e.bench_recovery = e.timeout_recovery = e.quarter_recovery = 0;
        e.halftime_back = 0;
        e.out_at = e.ol_out_at = -1;
    };
    const double base = lapses_a_game(12, 32000, [&](GameSetup& gs) { worn(gs); gs.rules.lapse_tired = 0; });
    const double tired = lapses_a_game(12, 32000, [&](GameSetup& gs) { worn(gs); });
    const double very = lapses_a_game(12, 32000, [&](GameSetup& gs) { worn(gs); gs.rules.lapse_tired = 4; });
    const double fresh0 = lapses_a_game(12, 32000, [](GameSetup& gs) { gs.rules.lapse_tired = 0; });
    const double fresh = lapses_a_game(12, 32000, [](GameSetup&) {});
    MESSAGE("lapses a game (concentration 1), no recovery: no energy raiser " << base << ", as built (x1.5 gassed) " << tired << ", x5 "
                                                                               << very << "; a normal game " << fresh0 << " -> " << fresh);
    CHECK(tired > base * 1.05);
    CHECK(very > tired);
    CHECK(fresh > fresh0);         // a normal game feels it ...
    CHECK(fresh < fresh0 * 1.15);  // ... a little (about 5%)
    // Energy off: nobody tires, nothing changes.
    const double off0 = lapses_a_game(6, 32100, [](GameSetup& gs) { gs.rules.energy.on = false; gs.rules.lapse_tired = 0; });
    const double off4 = lapses_a_game(6, 32100, [](GameSetup& gs) { gs.rules.energy.on = false; gs.rules.lapse_tired = 4; });
    CHECK(off0 == off4);
}

TEST_CASE("#91: the road crowd raises the visiting offence's lapses; a neutral site none")
{
    const double none = lapses_a_game(10, 32200, [](GameSetup& gs) { gs.rules.lapse_road = 0; });
    const double loud = lapses_a_game(10, 32200, [](GameSetup& gs) { gs.rules.lapse_road = 3; });
    const double neutral = lapses_a_game(10, 32200, [](GameSetup& gs) {
        gs.rules.lapse_road = 3;
        gs.neutral = true;
    });
    const double quiet = lapses_a_game(10, 32200, [](GameSetup& gs) {
        gs.rules.lapse_road = 3;
        gs.crowd = 0;
    });
    MESSAGE("lapses a game: no road effect " << none << ", road x4 " << loud << ", neutral " << neutral << ", empty stadium " << quiet);
    CHECK(loud > none * 1.2);
    CHECK(neutral == none);
    CHECK(quiet == none);
}

TEST_CASE("#91: the long snapper lapses on kicks by his concentration; kickers never lapse")
{
    int snaps = 0, lapses = 0, kicks = 0;
    for (int g = 0; g < 4; ++g) {
        GameSetup gs;
        gs.seed = 32300 + std::uint64_t(g);
        gs.rules.lapse_rate = {Scalar(1), Scalar(1), Scalar(1)}; // every snap a lapse: count the kicks
        Game game(gs);
        game.play_all();
        for (const KickRecord& k : game.kicks())
            if (k.field_goal || k.setup.type == KickType::Punt) ++kicks;
        for (const TeamStats& st : game.stats()) snaps += st.snap_lapses;
    }
    MESSAGE("lapse rate 1: " << snaps << " snapper lapses on " << kicks << " field goals, extra points and punts");
    CHECK(snaps == kicks);
    for (int g = 0; g < 4; ++g) {
        GameSetup gs;
        gs.seed = 32300 + std::uint64_t(g);
        gs.rules.lapse_rate = {Scalar(0), Scalar(0), Scalar(0)};
        Game game(gs);
        game.play_all();
        for (const TeamStats& st : game.stats()) lapses += st.snap_lapses + st.lapses;
    }
    CHECK(lapses == 0);
}

TEST_CASE("#91: a 4th down in the second half within 8 is a big moment; in the first half it isn't")
{
    int late = 0, early = 0;
    for (int g = 0; g < 60 && (late < 2 || early < 2); ++g) {
        GameSetup gs;
        gs.seed = 32400 + std::uint64_t(g);
        gs.rules.momentum.on = false;
        gs.rules.injuries.on = false;
        for (Team& t : gs.teams) {
            every_player(t, [](auto& r) { r.concentration = 20; });
            t.qb.clutch = 1;
            t.qb.resilience = 20;
            t.hc.aggression = 100; // goes for it on 4th downs
        }
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup s = game.setup_for_next();
            if (game.over()) break;
            const GameState& st = game.state();
            const int lead = st.score[std::size_t(st.offense)] - st.score[std::size_t(1 - st.offense)];
            if (st.down == 4 && s.lapses == 0 && std::abs(lead) <= 8) {
                const Team& day = game.game_day(st.offense);
                if (st.quarter >= 3) {
                    CHECK(s.big_moment);
                    CHECK(s.qb.accuracy == day.qb.accuracy - 5);
                    ++late;
                } else if (st.quarter <= 2) {
                    CHECK(!s.big_moment);
                    ++early;
                }
            }
            game.apply(PassPlay(s).run());
        }
    }
    MESSAGE("4th downs played: late and close " << late << ", first half " << early);
    CHECK(late > 0);
    CHECK(early > 0);
}

TEST_CASE("#91: in a playoff game a big moment is the last 5 minutes, overtime, any 4th down, a 3rd down after halftime")
{
    // Rob 2026-12-03 (was every playoff snap): no score margin in a playoff game.
    int seen = 0, big = 0, fourth_early = 0, third_early = 0, third_late = 0, first_down_early = 0;
    for (int g = 0; g < 6; ++g) {
        GameSetup gs;
        gs.seed = 32600 + std::uint64_t(g);
        gs.playoff = true;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup s = game.setup_for_next();
            if (game.over()) break;
            const GameState& st = game.state();
            const bool want = (st.quarter == 4 && st.clock < 300) || st.quarter >= 5 || st.down == 4 || (st.down == 3 && st.quarter >= 3);
            CHECK(s.big_moment == want);
            ++seen;
            big += s.big_moment;
            if (st.quarter <= 2) {
                if (st.down == 4) fourth_early += s.big_moment;
                if (st.down == 3) third_early += s.big_moment;
                if (st.down == 1) first_down_early += s.big_moment;
            } else if (st.down == 3 && st.quarter <= 4) {
                third_late += s.big_moment;
            }
            game.apply(PassPlay(s).run());
        }
    }
    MESSAGE("playoff snaps " << seen << ", big moments " << big << " (4th downs in the first half " << fourth_early << ", 3rd downs after halftime "
                             << third_late << ")");
    CHECK(big < seen / 2);
    CHECK(third_late > 0);
    CHECK(third_early == 0);
    CHECK(first_down_early == 0);
}

TEST_CASE("#91: the kicker's moment - a go-ahead or tying kick late; in a playoff game any field goal and any late kick")
{
    int moments = 0, want = 0, playoff_moments = 0, playoff_want = 0, playoff_kicks = 0;
    for (int g = 0; g < 40; ++g) {
        GameSetup gs;
        gs.seed = 32500 + std::uint64_t(g);
        Game game(gs);
        game.play_all();
        for (const KickRecord& k : game.kicks()) {
            if (!k.field_goal) continue;
            const int lead = k.before.score[std::size_t(k.kicking)] - k.before.score[std::size_t(1 - k.kicking)];
            const int pts = k.extra_point ? gs.rules.extra_point_points : gs.rules.field_goal_points;
            const bool late = k.before.quarter >= 5 || (k.before.quarter == 4 && k.before.clock <= gs.rules.clutch_kick_clock);
            if (late && lead <= 0 && lead + pts >= 0) ++want;
        }
        moments += game.stats()[0].kick_moments + game.stats()[1].kick_moments;
        gs.playoff = true;
        Game po(gs);
        po.play_all();
        for (const KickRecord& k : po.kicks()) {
            if (!k.field_goal) continue;
            ++playoff_kicks;
            const bool last5 = k.before.quarter >= 5 || (k.before.quarter == 4 && k.before.clock < 300);
            if (!k.extra_point || last5) ++playoff_want;
        }
        playoff_moments += po.stats()[0].kick_moments + po.stats()[1].kick_moments;
    }
    MESSAGE("kicker's moments: " << moments << " in 40 games (" << want << " go-ahead or tying kicks late); playoff "
                                 << playoff_moments << " of " << playoff_kicks << " kicks (" << playoff_want << " field goals or late kicks)");
    CHECK(moments == want);
    CHECK(moments > 0);
    CHECK(playoff_moments == playoff_want);
    CHECK(playoff_moments < playoff_kicks); // an early extra point isn't one
}

TEST_CASE("#91: a clutch kicker makes more of his big kicks than a poor one" * doctest::test_suite("slow"))
{
    double made[2] = {}, tried[2] = {};
    const int clutch[2] = {1, 20};
    for (int k = 0; k < 2; ++k)
        for (int g = 0; g < 150; ++g) {
            GameSetup gs;
            gs.seed = 32700 + std::uint64_t(g);
            gs.playoff = true;
            for (Team& t : gs.teams) t.kicker.clutch = clutch[k];
            Game game(gs);
            game.play_all();
            for (const KickRecord& r : game.kicks())
                if (r.field_goal && !r.extra_point && r.fg_distance >= 40) {
                    tried[k] += 1;
                    made[k] += r.fg.good ? 1 : 0;
                }
        }
    MESSAGE("field goals of 40+ in playoff games: clutch 1 " << made[0] / tried[0] << " (" << tried[0] << "), clutch 20 "
                                                            << made[1] / tried[1] << " (" << tried[1] << ")");
    CHECK(made[1] / tried[1] > made[0] / tried[0]);
}

