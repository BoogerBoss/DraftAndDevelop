// The play record (#14 Part A1, docs/handoffs/analytics-hub-brief.md): one PlayRecord per snap on Game::plays(),
// filled where the StatLines are credited. For every game, the records add up to the StatLines and TeamStats.
#include <doctest/doctest.h>

#include <map>

#include "footballsim/game.h"

using namespace fsim;

namespace {
struct Sums {
    int pass_att = 0, completions = 0, pass_yards = 0, ints = 0, sacks = 0, sack_yards = 0, rush_att = 0, rush_yards = 0;
    int fg_att = 0, fg_made = 0, xp_att = 0, xp_made = 0, punts = 0, punt_net = 0, first_downs = 0;
};

void check_game(const Game& g)
{
    const auto& plays = g.plays();
    REQUIRE(!plays.empty());
    std::array<Sums, 2> s{};
    // Per person: [team][person].
    std::array<std::map<int, int>, 2> rush_yards, rush_att, receptions, rec_yards, targets, tackles, assists, sacks, pressures, picks, pbus;
    std::array<int, 2> missed{}, kick_returns{};
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const PlayRecord& p = plays[i];
        // The next situation is the following record's.
        if (i + 1 < plays.size()) {
            CHECK(p.next_offense == plays[i + 1].offense);
            CHECK(p.next_yardline == plays[i + 1].yardline);
        }
        const int o = p.offense, d = 1 - o;
        Sums& so = s[std::size_t(o)];
        switch (p.kind) {
        case PlayKind::FieldGoal:
            ++so.fg_att;
            so.fg_made += p.made;
            CHECK(p.kicker == kKickerPerson);
            continue;
        case PlayKind::ExtraPoint:
            ++so.xp_att;
            so.xp_made += p.made;
            continue;
        case PlayKind::Punt:
            ++so.punts;
            so.punt_net += p.kick_net;
            CHECK(p.kicker == kPunterPerson);
            continue;
        case PlayKind::Kickoff: {
            const KickResult r = static_cast<KickResult>(p.kick_result);
            if (r == KickResult::Returned || r == KickResult::ReturnTD) {
                ++kick_returns[std::size_t(d)];
                CHECK(p.returner >= 0);
            }
            continue;
        }
        case PlayKind::Fake:
            so.first_downs += p.first_down;
            continue;
        default: break;
        }
        if (!p.counted) continue; // a flag wiped it out, a pre-snap flag, a two-point try
        so.first_downs += p.first_down;
        switch (p.kind) {
        case PlayKind::Pass:
            ++so.pass_att;
            CHECK(p.passer >= 0);
            if (p.completed) {
                ++so.completions;
                so.pass_yards += p.yards;
                CHECK(p.target >= 0);
                ++receptions[std::size_t(o)][p.target];
                rec_yards[std::size_t(o)][p.target] += p.yards;
            }
            if (p.target >= 0) ++targets[std::size_t(o)][p.target];
            if (p.turnover && !p.completed) ++so.ints;
            if (p.interceptor >= 0) ++picks[std::size_t(d)][p.interceptor];
            break;
        case PlayKind::Sack:
            ++so.sacks;
            so.sack_yards -= p.yards;
            if (p.sacker >= 0) ++sacks[std::size_t(d)][p.sacker];
            break;
        case PlayKind::Run:
        case PlayKind::Scramble:
        case PlayKind::Kneel:
            ++so.rush_att;
            so.rush_yards += p.yards;
            CHECK(p.carrier >= 0);
            ++rush_att[std::size_t(o)][p.carrier];
            rush_yards[std::size_t(o)][p.carrier] += p.yards;
            if (p.kind != PlayKind::Kneel) CHECK(p.stuffed == (p.yards <= 0));
            break;
        default: break;
        }
        if (p.tackler >= 0) ++tackles[std::size_t(d)][p.tackler];
        if (p.assist >= 0) ++assists[std::size_t(d)][p.assist];
        if (p.pressurer >= 0) ++pressures[std::size_t(d)][p.pressurer];
        if (p.breakup >= 0) ++pbus[std::size_t(d)][p.breakup];
        missed[std::size_t(d)] += p.missed;
    }
    for (int t = 0; t < 2; ++t) {
        const TeamStats& ts = g.stats()[std::size_t(t)];
        const Sums& x = s[std::size_t(t)];
        CHECK(x.pass_att == ts.pass_att);
        CHECK(x.completions == ts.completions);
        CHECK(x.pass_yards == ts.pass_yards);
        CHECK(x.ints == ts.interceptions);
        CHECK(x.sacks == ts.sacks);
        CHECK(x.sack_yards == ts.sack_yards);
        CHECK(x.rush_att == ts.rush_att);
        CHECK(x.rush_yards == ts.rush_yards);
        CHECK(x.fg_att == ts.fg_att);
        CHECK(x.fg_made == ts.fg_made);
        CHECK(x.punts == ts.punts);
        CHECK(x.punt_net == ts.punt_net_sum);
        CHECK(x.first_downs + ts.penalty_first_downs == ts.first_downs);
        CHECK(kick_returns[std::size_t(t)] == ts.kick_returns);
        CHECK(x.xp_att == g.kicker_line(t).xp_att);
        CHECK(x.xp_made == g.kicker_line(t).xp_made);
        int line_missed = 0;
        for (int p = 0; p < kPeople; ++p) {
            const StatLine& l = g.player_line(t, p);
            auto at = [](const std::map<int, int>& m, int k) {
                const auto it = m.find(k);
                return it == m.end() ? 0 : it->second;
            };
            CHECK(at(rush_att[std::size_t(t)], p) == l.rush_att);
            CHECK(at(rush_yards[std::size_t(t)], p) == l.rush_yards);
            CHECK(at(receptions[std::size_t(t)], p) == l.receptions);
            CHECK(at(rec_yards[std::size_t(t)], p) == l.rec_yards);
            CHECK(at(targets[std::size_t(t)], p) == l.targets);
            CHECK(at(tackles[std::size_t(t)], p) == l.tackles);
            CHECK(at(assists[std::size_t(t)], p) == l.assists);
            CHECK(at(sacks[std::size_t(t)], p) == l.sacks);
            CHECK(at(pressures[std::size_t(t)], p) == l.pressures);
            CHECK(at(picks[std::size_t(t)], p) == l.interceptions);
            CHECK(at(pbus[std::size_t(t)], p) == l.pass_breakups);
            line_missed += l.missed_tackles;
        }
        CHECK(missed[std::size_t(t)] == line_missed);
    }
}
} // namespace

TEST_CASE("play record: every game's records add up to its stat lines and team totals, full and fast mode")
{
    for (bool fast : {false, true})
        for (std::uint64_t seed : {11ull, 4242ull, 90210ull, 31337ull, 5ull, 606ull}) {
            GameSetup gs;
            gs.seed = seed;
            gs.fast.on = fast;
            Game g(gs);
            g.play_all();
            REQUIRE(g.over());
            check_game(g);
        }
}

TEST_CASE("play record: compact, and the detail is filled")
{
    MESSAGE("PlayRecord: " << sizeof(PlayRecord) << " bytes a snap");
    CHECK(sizeof(PlayRecord) <= 128);
    GameSetup gs;
    gs.seed = 4242;
    Game g(gs);
    g.play_all();
    int kinds[kPlayKindCount] = {};
    int line25 = 0, routes = 0, sep = 0, ybc = 0, flags = 0;
    for (const PlayRecord& p : g.plays()) {
        ++kinds[int(p.kind)];
        line25 += p.line_25;
        routes += p.routes != 0;
        sep += p.sep_catch >= 0;
        ybc += p.kind == PlayKind::Run && p.before_contact != 0;
        flags += p.foul != 0;
    }
    MESSAGE(g.plays().size() << " records: pass " << kinds[int(PlayKind::Pass)] << ", run " << kinds[int(PlayKind::Run)] << ", sack "
                             << kinds[int(PlayKind::Sack)] << ", punt " << kinds[int(PlayKind::Punt)] << ", kickoff " << kinds[int(PlayKind::Kickoff)]
                             << "; line at 2.5 s " << line25 << ", routes " << routes << ", flags " << flags);
    CHECK(kinds[int(PlayKind::Pass)] > 20);
    CHECK(kinds[int(PlayKind::Run)] > 10);
    CHECK(kinds[int(PlayKind::Kickoff)] > 2);
    CHECK(line25 > 5);
    CHECK(routes > 20);
    CHECK(sep > 10);
    CHECK(ybc > 5);
}

TEST_CASE("play record: the same game gives the same records")
{
    GameSetup gs;
    gs.seed = 777;
    Game a(gs), b(gs);
    a.play_all();
    b.play_all();
    REQUIRE(a.plays().size() == b.plays().size());
    for (std::size_t i = 0; i < a.plays().size(); ++i) {
        CHECK(a.plays()[i].yards == b.plays()[i].yards);
        CHECK(a.plays()[i].carrier == b.plays()[i].carrier);
        CHECK(a.plays()[i].kind == b.plays()[i].kind);
    }
    CHECK(a.hash() == b.hash());
}
