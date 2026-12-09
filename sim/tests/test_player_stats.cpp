// Per-player stats (the UI review's box score and player pages, #14's data hub): each game's StatLine per person,
// credited where the team's stats are, so a team's lines add up to its totals.
#include <doctest/doctest.h>

#include "footballsim/game.h"

using namespace fsim;

namespace {
StatLine team_sum(const Game& g, int t)
{
    StatLine s;
    for (int p = 0; p < kPeople; ++p) {
        const StatLine& l = g.player_line(t, p);
        s.pass_att += l.pass_att;
        s.completions += l.completions;
        s.pass_yards += l.pass_yards;
        s.pass_td += l.pass_td;
        s.ints_thrown += l.ints_thrown;
        s.sacked += l.sacked;
        s.sack_yards += l.sack_yards;
        s.rush_att += l.rush_att;
        s.rush_yards += l.rush_yards;
        s.rush_td += l.rush_td;
        s.targets += l.targets;
        s.receptions += l.receptions;
        s.rec_yards += l.rec_yards;
        s.rec_td += l.rec_td;
        s.fumbles_lost += l.fumbles_lost;
        s.tackles += l.tackles;
        s.assists += l.assists;
        s.sacks += l.sacks;
        s.pressures += l.pressures;
        s.pass_breakups += l.pass_breakups;
        s.interceptions += l.interceptions;
        s.missed_tackles += l.missed_tackles;
        s.snaps += l.snaps;
    }
    return s;
}
} // namespace

TEST_CASE("per-player stats: each team's lines add up to its totals, full and fast mode")
{
    for (bool fast : {false, true})
        for (std::uint64_t seed : {11ull, 4242ull, 90210ull, 31337ull}) {
            GameSetup gs;
            gs.seed = seed;
            gs.fast.on = fast;
            Game g(gs);
            g.play_all();
            REQUIRE(g.over());
            for (int t = 0; t < 2; ++t) {
                const TeamStats& ts = g.stats()[std::size_t(t)];
                const TeamStats& opp = g.stats()[std::size_t(1 - t)];
                const StatLine s = team_sum(g, t);
                CHECK(s.pass_att == ts.pass_att);
                CHECK(s.completions == ts.completions);
                CHECK(s.pass_yards == ts.pass_yards);
                CHECK(s.ints_thrown == ts.interceptions);
                CHECK(s.sacked == ts.sacks);
                CHECK(s.sack_yards == ts.sack_yards);
                CHECK(s.rush_att == ts.rush_att);
                CHECK(s.rush_yards == ts.rush_yards);
                // receiving is passing seen from the catcher
                CHECK(s.receptions == s.completions);
                CHECK(s.rec_yards == s.pass_yards);
                CHECK(s.rec_td == s.pass_td);
                CHECK(s.targets <= s.pass_att);
                // offensive touchdowns are at most the team's (returns and defensive scores aren't in the lines)
                CHECK(s.pass_td + s.rush_td <= ts.touchdowns);
                // the defence: sacks and picks match the other team's totals
                CHECK(s.sacks <= opp.sacks); // (a sack with no rusher credited, e.g. a QB falling, isn't anyone's)
                CHECK(s.sacks >= opp.sacks - 2);
                CHECK(s.interceptions <= opp.interceptions);
                // a tackle on most plays that end in the field of play
                const int ended = opp.rush_att + opp.completions;
                CHECK(s.tackles > ended / 2);
                CHECK(s.tackles <= ended);
                CHECK(s.snaps > 0);
            }
        }
}

TEST_CASE("per-player stats: the same game gives the same lines")
{
    GameSetup gs;
    gs.seed = 777;
    Game a(gs), b(gs);
    a.play_all();
    b.play_all();
    for (int t = 0; t < 2; ++t)
        for (int p = 0; p < kPeople; ++p) {
            CHECK(a.player_line(t, p).tackles == b.player_line(t, p).tackles);
            CHECK(a.player_line(t, p).rec_yards == b.player_line(t, p).rec_yards);
            CHECK(a.player_line(t, p).pressures == b.player_line(t, p).pressures);
        }
}

TEST_CASE("per-player stats: who gets them - the QB passes, the back runs, receivers catch, the defence tackles")
{
    GameSetup gs;
    gs.seed = 4242;
    Game g(gs);
    g.play_all();
    int pressures_both = 0;
    for (int t = 0; t < 2; ++t) {
        const StatLine& qb = g.player_line(t, kPersonQB);
        CHECK(qb.pass_att > 10);
        CHECK(qb.tackles == 0);
        int rec = 0, def_tackles = 0, def_pbu = 0, def_pressures = 0;
        for (int i = 0; i < 5; ++i) rec += g.player_line(t, kPersonReceiver + i).receptions;
        CHECK(rec > 0);
        for (int p = 0; p < kPeople; ++p) {
            def_tackles += g.player_line(t, p).tackles;
            def_pbu += g.player_line(t, p).pass_breakups;
            def_pressures += g.player_line(t, p).pressures;
        }
        MESSAGE("team " << t << ": tackles " << def_tackles << ", breakups " << def_pbu << ", pressures " << def_pressures << "; QB " << qb.completions << "/"
                        << qb.pass_att << " " << qb.pass_yards << " yd, " << qb.pass_td << " TD, " << qb.ints_thrown << " INT");
        CHECK(def_tackles > 20);
        pressures_both += def_pressures;
    }
    // pressures reach the defenders' lines (a defence can have none in one game: seed 4242's away defence since the
    // drawn-only routes, audit F6, 2026-12-09; 2-13 a game over seeds 4240-4251)
    CHECK(pressures_both > 0);
}

TEST_CASE("per-player stats: kicks and returns add up to the team's totals")
{
    int fg = 0, punts = 0, kr = 0, pr = 0, xp = 0, in20 = 0;
    for (bool fast : {false, true})
        for (std::uint64_t seed : {11ull, 4242ull, 90210ull, 31337ull, 5ull, 606ull}) {
            GameSetup gs;
            gs.seed = seed;
            gs.fast.on = fast;
            Game g(gs);
            g.play_all();
            for (int t = 0; t < 2; ++t) {
                const TeamStats& ts = g.stats()[std::size_t(t)];
                const StatLine& k = g.kicker_line(t);
                const StatLine& p = g.punter_line(t);
                CHECK(k.fg_att == ts.fg_att);
                CHECK(k.fg_made == ts.fg_made);
                int ba = 0, bm = 0;
                for (int b = 0; b < kFgBands; ++b) {
                    ba += k.fg_att_by[std::size_t(b)];
                    bm += k.fg_made_by[std::size_t(b)];
                    CHECK(k.fg_made_by[std::size_t(b)] <= k.fg_att_by[std::size_t(b)]);
                }
                CHECK(ba == k.fg_att);
                CHECK(bm == k.fg_made);
                CHECK(k.xp_made <= k.xp_att);
                CHECK(k.xp_att <= ts.touchdowns);
                CHECK(p.punts == ts.punts);
                CHECK(p.punt_net == ts.punt_net_sum);
                CHECK(p.punts_in20 + p.punt_touchbacks <= p.punts);
                CHECK(p.punt_long * p.punts >= p.punt_yards);
                if (p.punts > p.punts_blocked) CHECK(p.punt_yards > 0);
                // the kicker and punter aren't on the people's lines; the returns are (the returner's)
                int krs = 0, prs = 0;
                for (int q = 0; q < kPeople; ++q) {
                    const StatLine& l = g.player_line(t, q);
                    CHECK(l.fg_att == 0);
                    CHECK(l.punts == 0);
                    krs += l.kick_ret;
                    prs += l.punt_ret;
                }
                CHECK(krs == ts.kick_returns);
                fg += k.fg_att;
                punts += p.punts;
                kr += krs;
                pr += prs;
                xp += k.xp_att;
                in20 += p.punts_in20;
            }
        }
    MESSAGE("over the games: field goals " << fg << ", extra points " << xp << ", punts " << punts << " (" << in20 << " inside the 20), kick returns " << kr
                                         << ", punt returns " << pr);
    CHECK(fg > 0);
    CHECK(punts > 0);
    CHECK(kr > 0);
    CHECK(pr > 0);
    CHECK(in20 > 0);
}
