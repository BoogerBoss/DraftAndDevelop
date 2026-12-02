// #89 13-15: what the movement ratings do to a league's numbers. Skipped in the normal run (it plays hundreds of
// games); run it on its own:
//   footballmgmt_tests -tc="*movement ratings league check*" --no-skip     (MOVE_GAMES=N sets the games, default 128)
// The same league games twice on the same seeds: as the bridge sends them, and with the three movement ratings taken
// out (the rushers' speed averaged with acceleration again: the bridge before the step).
#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <array>
#include <map>
#include <string>

#include "footballmgmt/franchise.h"
#include "footballmgmt/sim_team.h"
#include "footballmgmt/depth.h"
#include "footballsim/game.h"

using namespace fmgmt;

namespace {

// What to take out (bits): 1 acceleration, 2 agility, 4 change of direction, 8 the rushers' speed back to the average.
int g_mask = 15;
template <class R> void strip(R& r)
{
    if (g_mask & 1) r.acceleration = -1;
    if (g_mask & 2) r.agility = -1;
    if (g_mask & 4) r.change_of_direction = -1;
}
// A rusher as the bridge sent him before the step: his card speed averaged with his card acceleration.
void strip_rusher(fsim::LinemanRatings& r, const World& w, const std::string& id)
{
    if (const Player* p = (g_mask & 8) && !id.empty() ? w.player(id) : nullptr)
        r.speed = static_cast<int>(std::lround((p->rating_i(w.pd.rating("speed")) + p->rating_i(w.pd.rating("acceleration"))) / 2.0));
    strip(r);
}
void strip(fsim::Team& t, const World& w, const SimRoster& ro)
{
    strip(t.qb);
    for (auto& r : t.receivers) strip(r);
    strip(t.tight_end);
    strip(t.te_block);
    strip(t.fb_block);
    for (auto& r : t.backers) strip(r);
    for (auto& r : t.defenders) strip(r);
    for (auto& r : t.line) strip(r);
    for (int i = 0; i < 4; ++i) strip_rusher(t.rush[std::size_t(i)], w, ro.person[std::size_t(fsim::kPersonRush + i)]);
    strip(t.returner);
    for (auto& r : t.st_core) strip(r);
    strip(t.bench.ol);
    strip(t.bench.rb);
    strip(t.bench.wr);
    strip_rusher(t.bench.edge, w, ro.person[fsim::kPersonBenchEdge]);
    strip_rusher(t.bench.tackle, w, ro.person[fsim::kPersonBenchDT]);
    strip(t.bench.db);
    strip(t.bench.lb);
}

struct Totals {
    double games = 0, points = 0, rush_att = 0, rush_yards = 0, sacks = 0, dropbacks = 0, att = 0, comp = 0, pass_yards = 0;
    double sep = 0, sep_n = 0, long_runs = 0;
    void add(const fsim::Game& g)
    {
        games += 1;
        points += g.state().score[0] + g.state().score[1];
        for (const fsim::TeamStats& s : g.stats()) {
            rush_att += s.rush_att;
            rush_yards += s.rush_yards;
            sacks += s.sacks;
            att += s.pass_att;
            comp += s.completions;
            pass_yards += s.pass_yards;
            dropbacks += s.pass_att + s.sacks;
        }
        for (const fsim::PlayRecord& p : g.plays()) {
            if (p.sep_throw >= 0) {
                sep += p.sep_throw / 10.0;
                sep_n += 1;
            }
        }
    }
    void print(const char* name) const
    {
        std::printf("  %-28s points %5.2f a team-game | yards a carry %4.2f | sacks %4.2f a team-game (%4.1f%% of dropbacks) | "
                    "completion %4.1f%% | yards an attempt %4.2f | separation at the throw %4.2f yd\n",
                    name, points / games / 2, rush_yards / rush_att, sacks / games / 2, 100 * sacks / dropbacks, 100 * comp / att,
                    pass_yards / att, sep / sep_n);
    }
};

} // namespace

TEST_CASE("movement ratings league check (#89 13-15)" * doctest::skip())
{
#pragma warning(suppress : 4996)
    const char* env = std::getenv("MOVE_GAMES");
    const int games = env ? std::atoi(env) : 128;
    Franchise f{DataDir(), {"default-32", 2027}};
    World& w = f.w();
    build_all_depth_charts(w);
    const auto& teams = w.L.teams;
    // The sent (position-relative) ratings, averaged over each group's rostered players: about 75 if the means fit.
    {
        std::map<std::string, std::array<double, 4>> m; // group -> sums of the three, count
        for (const auto& t : teams)
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const sim_team_detail::Reader x{w, *p};
                auto& a = m[p->group];
                a[0] += x.move("acceleration");
                a[1] += x.move("agility");
                a[2] += x.move("change_of_direction");
                a[3] += 1;
            }
        for (const auto& [g, a] : m)
            std::printf("  %-5s sent: acceleration %5.1f  agility %5.1f  change of direction %5.1f  (%d players)\n", g.c_str(), a[0] / a[3], a[1] / a[3], a[2] / a[3], int(a[3]));
    }
    Totals with, without;
#pragma warning(suppress : 4996)
    const char* m = std::getenv("MOVE_MASK"); // (one change at a time: e.g. 14 keeps only acceleration)
    g_mask = m ? std::atoi(m) : 15;
    for (int i = 0; i < games; ++i) {
        const std::string& home = teams[std::size_t(i) % teams.size()].id;
        const std::string& away = teams[(std::size_t(i) * 7 + 3) % teams.size()].id;
        if (home == away) continue;
        LeagueGame lg = league_game_setup(w, home, away, 9000 + std::uint64_t(i), false);
        fsim::Game a(lg.setup);
        a.play_all();
        with.add(a);
        strip(lg.setup.teams[0], w, lg.roster[0]);
        strip(lg.setup.teams[1], w, lg.roster[1]);
        fsim::Game b(lg.setup);
        b.play_all();
        without.add(b);
    }
    std::printf("Movement ratings league check: default-32, %d games each way, fast mode, the same seeds\n", int(with.games));
    without.print("without (the step before)");
    with.print("with (as the bridge sends)");
    CHECK(with.games > 0);
}

// #112: what zone coverage at the catch point does to a league. The same league games twice on the same seeds: as the
// bridge sends them, and with every defender's zone coverage set to his man coverage (the contest as it read before
// #112, when a zone defender at the catch played it by his man coverage). Skipped in the normal run:
//   footballmgmt_tests -tc="*zone coverage league check*" --no-skip     (MOVE_GAMES=N sets the games, default 128)
namespace {
void zone_as_man(fsim::SkillRatings& r) { r.zone_coverage = r.man_coverage; }
void zone_as_man(fsim::Team& t)
{
    for (auto& r : t.defenders) zone_as_man(r);
    for (auto& r : t.backers) zone_as_man(r);
    for (auto& r : t.st_core) zone_as_man(r);
    zone_as_man(t.bench.db);
    zone_as_man(t.bench.lb);
}
} // namespace

TEST_CASE("zone coverage league check (#112)" * doctest::skip())
{
#pragma warning(suppress : 4996)
    const char* env = std::getenv("MOVE_GAMES");
    const int games = env ? std::atoi(env) : 128;
    Franchise f{DataDir(), {"default-32", 2027}};
    World& w = f.w();
    build_all_depth_charts(w);
    const auto& teams = w.L.teams;
    {
        std::map<std::string, std::array<double, 3>> m; // group -> zone, man, count (as sent)
        for (const auto& t : teams)
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const sim_team_detail::Reader x{w, *p};
                auto& a = m[p->group];
                a[0] += x.r("zone_coverage");
                a[1] += x.r("man_coverage");
                a[2] += 1;
            }
        for (const auto& [g, a] : m)
            std::printf("  %-5s sent: zone coverage %5.1f  man coverage %5.1f  (%d players)\n", g.c_str(), a[0] / a[2], a[1] / a[2], int(a[2]));
    }
    Totals with, without;
    for (int i = 0; i < games; ++i) {
        const std::string& home = teams[std::size_t(i) % teams.size()].id;
        const std::string& away = teams[(std::size_t(i) * 7 + 3) % teams.size()].id;
        if (home == away) continue;
        LeagueGame lg = league_game_setup(w, home, away, 9000 + std::uint64_t(i), false);
        fsim::Game a(lg.setup);
        a.play_all();
        with.add(a);
        zone_as_man(lg.setup.teams[0]);
        zone_as_man(lg.setup.teams[1]);
        fsim::Game b(lg.setup);
        b.play_all();
        without.add(b);
    }
    std::printf("Zone coverage league check: default-32, %d games each way, the same seeds\n", int(with.games));
    without.print("zone as man (before #112)");
    with.print("with (as the bridge sends)");
    CHECK(with.games > 0);
}
