// #116 The faster rating-effect test (docs/design/proposals/116-faster-rating-effect-test.md, approved 2026-12-01).
//
// Paired plays, not paired games. A library of game states - every scrimmage snap of ordinary even-team games, kept
// as the snap's setup (ratings, calls, field position and its seed) - is replayed one play at a time with one
// player's rating at 55, 75 and 95. The three runs of a state share their random numbers (the setup's seed), so
// they differ only where the rating mattered. Each row counts only the plays the rating can touch (his targets, his
// route or coverage snaps, his carries, the blocks and rushes he's in), in expected points added (a table built
// from the library's own games: the next score from each down, distance and field position), beside his own stat.
// A row runs until it's clear (|t| >= 3) or reaches the cap; one that never clears reports the smallest effect the
// run could have seen. The game-level check (tune --ratingeffect) stays as the league-level guard.
//
// Every number here is a placeholder to tune (the library's size, the cap, the expected-points buckets).

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

template <class F> void par_for_p(int n, F f)
{
    std::atomic<int> next{0};
    std::vector<std::thread> pool;
    const int nt = std::max(1, std::min(int(std::thread::hardware_concurrency()), n));
    for (int k = 0; k < nt; ++k)
        pool.emplace_back([&] {
            for (int i = next++; i < n; i = next++) f(i);
        });
    for (std::thread& t : pool) t.join();
}

// ---------------------------------------------------------------------------------------------
// Expected points: the offense's next score in the half (+ his, - theirs, 0 none), by down (1-4), distance bucket and
// yardline (5-yard bins from his own goal). Thin buckets fall back to down x yardline, then the yardline alone.
constexpr int kDistBuckets = 7, kYardBins = 20;
int dist_bucket(int d) { return d <= 1 ? 0 : d <= 3 ? 1 : d <= 6 ? 2 : d <= 9 ? 3 : d == 10 ? 4 : d <= 15 ? 5 : 6; }
int yard_bin(int yl) { return std::clamp((yl - 1) / 5, 0, kYardBins - 1); }

struct EpTable {
    std::array<double, 4 * kDistBuckets * kYardBins> s{}, n{};
    std::array<double, 4 * kYardBins> s2{}, n2{};
    std::array<double, kYardBins> s3{}, n3{};
    void add(int down, int dist, int yl, double v)
    {
        const int d = std::clamp(down, 1, 4) - 1, y = yard_bin(yl);
        const std::size_t i = std::size_t((d * kDistBuckets + dist_bucket(dist)) * kYardBins + y);
        s[i] += v;
        n[i] += 1;
        s2[std::size_t(d * kYardBins + y)] += v;
        n2[std::size_t(d * kYardBins + y)] += 1;
        s3[std::size_t(y)] += v;
        n3[std::size_t(y)] += 1;
    }
    double at(int down, int dist, int yl) const
    {
        const int d = std::clamp(down, 1, 4) - 1, y = yard_bin(std::clamp(yl, 1, 99));
        const std::size_t i = std::size_t((d * kDistBuckets + dist_bucket(dist)) * kYardBins + y);
        if (n[i] >= 30) return s[i] / n[i];
        if (n2[std::size_t(d * kYardBins + y)] >= 30) return s2[std::size_t(d * kYardBins + y)] / n2[std::size_t(d * kYardBins + y)];
        return n3[std::size_t(y)] > 0 ? s3[std::size_t(y)] / n3[std::size_t(y)] : 0;
    }
};

// One game's next-score values, from its play records (scores before each snap; the next change in the half).
void add_game(EpTable& ep, const std::vector<PlayRecord>& plays)
{
    auto scrimmage = [](PlayKind k) { return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack; };
    auto home = [](const PlayRecord& p) { return p.offense == 0 ? int(p.score_off) : int(p.score_def); };
    auto away = [](const PlayRecord& p) { return p.offense == 0 ? int(p.score_def) : int(p.score_off); };
    auto half = [](const PlayRecord& p) { return p.quarter <= 2 ? 0 : p.quarter <= 4 ? 1 : 2; };
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const PlayRecord& p = plays[i];
        if (!scrimmage(p.kind) || p.down < 1) continue;
        double v = 0;
        for (std::size_t j = i + 1; j < plays.size(); ++j) {
            const PlayRecord& q = plays[j];
            if (half(q) != half(p)) break;
            const int dh = home(q) - home(p), da = away(q) - away(p);
            if (dh == 0 && da == 0) continue;
            v = p.offense == 0 ? double(dh - da) : double(da - dh);
            break;
        }
        ep.add(p.down, p.distance, p.yardline, v);
    }
}

// A library state: the snap as the game set it up, and the situation before it.
struct State {
    PassSetup s;
    int down = 1, distance = 10, yardline = 25;
};

// The offense's expected points after the play (from its report), the situation before it given.
double ep_after(const EpTable& ep, const State& st, const PassReport& r)
{
    const double kTd = 7 - ep.at(1, 10, 25); // the score, less the kickoff that follows (roughly their 1st and 10 at the 25)
    const int g = int(std::lround(double(r.yards)));
    const int yl = st.yardline + g;
    if (r.outcome == PassOutcome::Interception) {
        const int at = std::clamp(st.yardline + int(std::lround(double(r.yards))), 1, 99);
        return -ep.at(1, 10, std::clamp(100 - at, 1, 99));
    }
    if (r.fumbled && r.defense_recovered) return -ep.at(1, 10, std::clamp(100 - std::clamp(yl, 1, 99), 1, 99));
    if (r.touchdown || yl >= 100) return kTd;
    if (yl <= 0) return -2 - ep.at(1, 10, 35); // a safety, then their ball off the free kick
    if (g >= st.distance) return ep.at(1, std::min(10, 100 - yl), yl);
    if (st.down >= 4) return -ep.at(1, 10, std::clamp(100 - yl, 1, 99)); // turned over on downs
    return ep.at(st.down + 1, st.distance - g, yl);
}

// ---------------------------------------------------------------------------------------------
// The rows. set(s, dose): the player's rating in this snap's setup at the dose. plays(s, ra, rb): the plays the
// rating can touch, from either run of the pair. stat(r): his own stat on a counted play. sign: +1 the offense's
// expected points should rise with the rating, -1 fall (a defender's).
enum class RowSide { Offense, Defense };
struct Row {
    const char* rating;
    const char* who;
    const char* stat_name;
    RowSide side;
    int sign;
    std::function<void(PassSetup&, int)> set;
    std::function<bool(const PassSetup&, const PassReport&, const PassReport&)> plays;
    std::function<double(const PassReport&)> stat;
};

int x_slot(const PassSetup& s) { return s.te_side > 0 ? 3 : 0; } // the outside receiver away from the tight end
int te_slot(const PassSetup& s) { return s.personnel >= 11 && !s.te_flex ? (s.te_side > 0 ? 1 : 2) : -1; }
bool dropback(const PassSetup& s) { return s.run < 0; }
bool designed_run(const PassSetup& s) { return s.run >= 0; }
bool passed(const PassReport& r) { return r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception; }

std::vector<Row> rows()
{
    using SF = int SkillRatings::*;
    using LF = int LinemanRatings::*;
    using QF = int QbRatings::*;
    std::vector<Row> v;
    // Who's counted.
    auto targeted = [](std::function<int(const PassSetup&)> slot) {
        return [slot](const PassSetup& s, const PassReport& a, const PassReport& b) {
            const int k = slot(s);
            return k >= 0 && ((passed(a) && a.target == k) || (passed(b) && b.target == k));
        };
    };
    auto drops = [](const PassSetup& s, const PassReport&, const PassReport&) { return dropback(s); };
    auto runs = [](const PassSetup& s, const PassReport&, const PassReport&) { return designed_run(s); };
    auto all = [](const PassSetup&, const PassReport&, const PassReport&) { return true; };
    // His stat.
    auto complete = [](const PassReport& r) { return r.outcome == PassOutcome::Complete ? 1.0 : 0.0; };
    auto yds = [](const PassReport& r) { return double(r.yards); };
    auto sack = [](const PassReport& r) { return r.outcome == PassOutcome::Sack ? 1.0 : 0.0; };
    auto pressure = [](const PassReport& r) { return r.pressured || r.outcome == PassOutcome::Sack ? 1.0 : 0.0; };
    auto turnover = [](const PassReport& r) { return r.outcome == PassOutcome::Interception || (r.fumbled && r.defense_recovered) ? 1.0 : 0.0; };
    // The setters.
    auto qb = [](QF f) { return [f](PassSetup& s, int d) { s.qb.*f = d; }; };
    auto xr = [](SF f) { return [f](PassSetup& s, int d) { s.receivers[std::size_t(x_slot(s))].*f = d; }; };
    auto te = [](SF f) { return [f](PassSetup& s, int d) { if (const int k = te_slot(s); k >= 0) s.receivers[std::size_t(k)].*f = d; }; };
    auto bk = [](SF f) { return [f](PassSetup& s, int d) { s.receivers[4].*f = d; }; };
    auto lg = [](LF f) { return [f](PassSetup& s, int d) { s.line[1].*f = d; }; };
    auto dt = [](LF f) { return [f](PassSetup& s, int d) { s.rush[1].*f = d; }; };
    auto le = [](LF f) { return [f](PassSetup& s, int d) { s.rush[0].*f = d; }; };
    auto cb = [](SF f) { return [f](PassSetup& s, int d) { s.defenders[0].*f = d; }; };
    auto mk = [](SF f) { return [f](PassSetup& s, int d) { s.defenders[4].*f = d; }; };
    auto sf = [](SF f) { return [f](PassSetup& s, int d) { s.defenders[5].*f = d; }; };
    auto add = [&](const char* r, const char* w, const char* st, RowSide sd, int sg, std::function<void(PassSetup&, int)> set,
                   std::function<bool(const PassSetup&, const PassReport&, const PassReport&)> pl, std::function<double(const PassReport&)> stat) {
        v.push_back({r, w, st, sd, sg, std::move(set), std::move(pl), std::move(stat)});
    };
    const auto O = RowSide::Offense, D = RowSide::Defense;
    // The quarterback: every dropback.
    add("arm strength", "QB", "yards", O, 1, qb(&QbRatings::arm), drops, yds);
    add("short accuracy", "QB", "completion", O, 1, qb(&QbRatings::acc_short), drops, complete);
    add("medium accuracy", "QB", "completion", O, 1, qb(&QbRatings::acc_medium), drops, complete);
    add("deep accuracy", "QB", "completion", O, 1, qb(&QbRatings::acc_deep), drops, complete);
    add("pocket presence", "QB", "sacked", O, 1, qb(&QbRatings::pocket), drops, sack);
    add("throw under pressure", "QB", "completion", O, 1, qb(&QbRatings::under_pressure), drops, complete);
    add("release speed", "QB", "sacked", O, 1, qb(&QbRatings::release_speed), drops, sack);
    add("throw on the run", "QB", "completion", O, 1, qb(&QbRatings::on_run), drops, complete);
    add("break sack", "QB", "sacked", O, 1, qb(&QbRatings::break_sack), drops, sack);
    add("play fake", "QB", "yards", O, 1, qb(&QbRatings::play_fake), drops, yds);
    // The QB's four mental ratings, as management sends them: each also moves decisions (their mean) a quarter of
    // its change. "Mental, all four" moves them together (decisions with them).
    auto qm = [](QF f) {
        return [f](PassSetup& s, int d) {
            const int old = s.qb.*f >= 0 ? s.qb.*f : s.qb.decisions;
            s.qb.*f = d;
            s.qb.decisions = std::clamp(s.qb.decisions + static_cast<int>(std::lround((d - old) / 4.0)), 1, 99);
        };
    };
    add("pre-snap (QB)", "QB", "yards", O, 1, qm(&QbRatings::presnap), drops, yds);
    add("coverage recognition (QB)", "QB", "yards", O, 1, qm(&QbRatings::recognition), drops, yds);
    add("progressions", "QB", "yards", O, 1, qm(&QbRatings::progressions), drops, yds);
    add("anticipation (QB)", "QB", "completion", O, 1, qm(&QbRatings::anticipation), drops, complete);
    add("mental, all four (QB)", "QB", "yards", O, 1,
        [](PassSetup& s, int d) { s.qb.presnap = s.qb.recognition = s.qb.progressions = s.qb.anticipation = s.qb.decisions = d; }, drops, yds);
    // The X receiver: ball-in-hand ratings on his targets (either run); the ones that decide whether he's thrown to,
    // every dropback (he runs a route on all of them).
    const auto xt = targeted([](const PassSetup& s) { return x_slot(s); });
    add("catching", "X receiver", "caught", O, 1, xr(&SkillRatings::hands), xt, complete);
    add("catch in traffic", "X receiver", "caught", O, 1, xr(&SkillRatings::catch_traffic), xt, complete);
    add("spectacular catch", "X receiver", "caught", O, 1, xr(&SkillRatings::ball_skills), xt, complete);
    add("ball tracking", "X receiver", "caught", O, 1, xr(&SkillRatings::ball_tracking), xt, complete);
    add("jumping reach", "X receiver", "caught", O, 1, xr(&SkillRatings::jumping_reach), xt, complete);
    add("hand fighting", "X receiver", "caught", O, 1, xr(&SkillRatings::hand_fighting), xt, complete);
    add("speed", "X receiver", "yards", O, 1, xr(&SkillRatings::speed), drops, yds);
    add("release", "X receiver", "yards", O, 1, xr(&SkillRatings::release), drops, yds);
    add("short routes", "X receiver", "yards", O, 1, xr(&SkillRatings::short_routes), drops, yds);
    add("medium routes", "X receiver", "yards", O, 1, xr(&SkillRatings::medium_routes), drops, yds);
    add("deep routes", "X receiver", "yards", O, 1, xr(&SkillRatings::deep_routes), drops, yds);
    add("blocking in space", "X receiver", "yards", O, 1, xr(&SkillRatings::blocking), runs, yds);
    // The tight end (11+ personnel, in-line).
    add("catching", "tight end", "caught", O, 1, te(&SkillRatings::hands), targeted(te_slot), complete);
    add("lead block (#89 T2-23)", "tight ends", "yards", O, 1, [](PassSetup& s, int d) { s.te_block.lead_block = d; }, runs, yds);
    add("lead block (#89 T2-23)", "fullback", "yards", O, 1, [](PassSetup& s, int d) { s.fb_block.lead_block = d; },
        [](const PassSetup& s, const PassReport&, const PassReport&) { return designed_run(s) && (s.personnel == 21 || s.personnel == 22); }, yds);
    // The back: his carries.
    add("speed", "back", "yards", O, 1, bk(&SkillRatings::speed), runs, yds);
    add("elusiveness (the jukes)", "back", "yards", O, 1, bk(&SkillRatings::elusiveness), runs, yds);
    add("break tackle", "back", "yards", O, 1, bk(&SkillRatings::break_tackle), runs, yds);
    add("vision", "back", "yards", O, 1, bk(&SkillRatings::vision), runs, yds);
    add("balance", "back", "yards", O, 1, bk(&SkillRatings::balance), runs, yds);
    add("ball security", "back", "turnovers", O, 1, bk(&SkillRatings::ball_security), runs, turnover);
    // The left guard: pass sets on dropbacks, the run set on runs.
    add("strength", "left guard", "sacked", O, 1, lg(&LinemanRatings::strength), drops, sack);
    // (As management sends them: a blocker's finesse is the mean of his pass block technique and footwork.)
    add("pass block footwork", "left guard", "sacked", O, 1, [](PassSetup& s, int d) { LinemanRatings& l = s.line[1]; l.footwork = d; l.finesse_moves = (l.technique + d) / 2; }, drops, sack);
    add("pass block technique", "left guard", "sacked", O, 1, [](PassSetup& s, int d) { LinemanRatings& l = s.line[1]; l.technique = d; l.finesse_moves = (l.footwork + d) / 2; }, drops, sack);
    add("anchor", "left guard", "sacked", O, 1, lg(&LinemanRatings::anchor), drops, sack);
    add("run block power", "left guard", "yards", O, 1, lg(&LinemanRatings::run_power), runs, yds);
    add("run block technique", "left guard", "yards", O, 1, lg(&LinemanRatings::run_technique), runs, yds);
    // The defensive tackle and the left end: their rushes (dropbacks), their run fits (runs).
    add("power rush", "tackle", "pressure", D, -1, dt(&LinemanRatings::power_moves), drops, pressure);
    // (Technique rush is two fields, as management sends it: technique and the moves, finesse.)
    add("technique rush", "tackle", "pressure", D, -1, [](PassSetup& s, int d) { s.rush[1].technique = s.rush[1].finesse_moves = d; }, drops, pressure);
    add("get-off", "tackle", "pressure", D, -1, dt(&LinemanRatings::footwork), drops, pressure);
    add("jumping reach (#89 T2-16: batted balls)", "tackle", "completion", D, -1, dt(&LinemanRatings::jumping_reach), drops, complete);
    add("strength", "tackle", "yards", D, -1, dt(&LinemanRatings::strength), runs, yds);
    add("anchor", "tackle", "yards", D, -1, dt(&LinemanRatings::anchor), runs, yds);
    add("speed rush", "left end", "pressure", D, -1, le(&LinemanRatings::speed_rush), drops, pressure);
    add("pursuit", "left end", "yards", D, -1, le(&LinemanRatings::pursuit), runs, yds);
    // A corner: every dropback (his coverage decides whether he's thrown at).
    add("man coverage", "corner", "completion", D, -1, cb(&SkillRatings::man_coverage), drops, complete);
    add("press", "corner", "completion", D, -1, cb(&SkillRatings::press), drops, complete);
    add("coverage footwork", "corner", "completion", D, -1, cb(&SkillRatings::coverage_footwork), drops, complete);
    add("flip hips", "corner", "completion", D, -1, cb(&SkillRatings::flip_hips), drops, complete);
    add("zone coverage", "corner", "completion", D, -1, cb(&SkillRatings::zone_coverage), drops, complete);
    add("route squeeze (#89 T3-28/29)", "corner", "completion", D, -1, cb(&SkillRatings::route_squeeze), drops, complete);
    add("pass breakups", "corner", "completion", D, -1, cb(&SkillRatings::pass_breakups), drops, complete);
    add("interceptions", "corner", "turnovers", D, -1, cb(&SkillRatings::interceptions), drops, turnover);
    add("jumping reach", "corner", "completion", D, -1, cb(&SkillRatings::jumping_reach), drops, complete);
    add("speed", "corner", "completion", D, -1, cb(&SkillRatings::speed), drops, complete);
    // The Mike: run fits on runs, his zone on dropbacks.
    add("tackling", "Mike", "yards", D, -1, mk(&SkillRatings::tackling), runs, yds);
    add("block shedding", "Mike", "yards", D, -1, mk(&SkillRatings::block_shedding), runs, yds);
    add("pursuit", "Mike", "yards", D, -1, mk(&SkillRatings::pursuit), runs, yds);
    add("play recognition", "Mike", "yards", D, -1, mk(&SkillRatings::play_recognition), runs, yds);
    add("zone coverage", "Mike", "completion", D, -1, mk(&SkillRatings::zone_coverage), drops, complete);
    // A safety.
    add("zone coverage", "safety", "completion", D, -1, sf(&SkillRatings::zone_coverage), drops, complete);
    add("tackling", "safety", "yards", D, -1, sf(&SkillRatings::tackling), all, yds);
    // The control (proposal soak check "no fake effects"): toughness is read after the play (#93), never on it - the
    // three runs must come out identical.
    add("toughness (control: not read on a play)", "back", "yards", O, 1, bk(&SkillRatings::toughness), runs, yds);
    return v;
}

// Running sums for one dose against 75.
struct Acc {
    double n = 0, s = 0, s2 = 0;  // expected points: the dose's minus 75's
    double st_d = 0, st_b = 0;   // his stat at the dose, at 75
    void add(double d) { n += 1; s += d; s2 += d * d; }
    double mean() const { return n > 0 ? s / n : 0; }
    double se() const { return n > 1 ? std::sqrt(std::max(0.0, (s2 - s * s / n) / (n - 1)) / n) : 0; }
};

} // namespace

std::string g_paired_only; // --pairedonly TEXT: only the rows whose rating holds TEXT
int g_paired_min = 2000;    // --pairedmin N: no row stops before N plays (stopping early on a lucky run inflates it)

// tune --paired GAMES [--cap PLAYS] [--pairedonly TEXT]: the library from GAMES even-team games (fast mode); each row
// replays it (and again with fresh random numbers, up to the cap) until |t| >= 3. Writes docs/tuning-paired.txt.
int run_paired(int games, int cap)
{
    using clock = std::chrono::steady_clock;
    const auto t0 = clock::now();
    // The library and the expected-points table.
    std::vector<std::vector<State>> per(static_cast<std::size_t>(games));
    std::vector<std::vector<PlayRecord>> recs(static_cast<std::size_t>(games));
    par_for_p(games, [&](int g) {
        GameSetup gs;
        gs.teams[0].name = "Home";
        gs.teams[1].name = "Away";
        for (Team& t : gs.teams) t.qb.arm = t.qb.accuracy = t.qb.decisions = t.qb.pocket = 75;
        gs.seed = 116000ULL + std::uint64_t(g) * 7919ULL;
        gs.fast.on = true;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const GameState before = game.state();
            const PassSetup s = game.setup_for_next();
            if (game.over() || !game.pending()) continue;
            const GameState& now = game.state();
            State st;
            st.s = s;
            st.down = now.down;
            st.distance = now.distance;
            st.yardline = now.yardline;
            (void)before;
            per[std::size_t(g)].push_back(st);
            game.apply(PassPlay(s).run());
        }
        recs[std::size_t(g)] = game.plays();
    });
    EpTable ep;
    std::vector<State> lib;
    for (int g = 0; g < games; ++g) {
        add_game(ep, recs[std::size_t(g)]);
        for (State& s : per[std::size_t(g)]) lib.push_back(std::move(s));
    }
    per.clear();
    recs.clear();
    const double team_games = 2.0 * games;
    std::string out;
    char buf[1024];
    std::snprintf(buf, sizeof buf,
                  "Paired-play rating-effect test (#116): %zu snaps from %d even-team games (fast mode); expected points from those\n"
                  "games (1st and 10 at the 25: %.2f, at midfield %.2f, at their 20: %.2f). Each row replays his plays with the rating\n"
                  "at 55, 75 and 95 (same random numbers), until |t| >= 3 or %d plays. effect = expected points a play, 95 against\n"
                  "75 (+ is the right way); t its t; pts/g = effect x his plays a game; slope = the 75-55 step against the 95-75 step\n"
                  "(1 straight, under 1 flattening at the top).\n\n"
                  "%-40s %-12s %7s %8s %6s %8s %7s %-11s %7s %7s  %s\n",
                  lib.size(), games, ep.at(1, 10, 25), ep.at(1, 10, 50), ep.at(1, 10, 80), cap, "rating", "player", "plays/g", "effect", "t",
                  "pts/g", "slope", "his stat", "at 75", "at 95", "verdict");
    out += buf;
    std::fputs(buf, stdout);
    std::vector<Row> rs = rows();
    if (!g_paired_only.empty())
        std::erase_if(rs, [](const Row& r) { return std::string(r.rating).find(g_paired_only) == std::string::npos; });
    int clear = 0, flat = 0, wrong = 0, unread = 0;
    const int batch = 4000;
    for (const Row& row : rs) {
        Acc hi, lo;
        double eligible = 0, seen = 0;
        for (int start = 0; start < cap; start += batch) {
            const int nb = std::min(batch, cap - start);
            std::vector<std::array<double, 7>> res(static_cast<std::size_t>(nb));
            par_for_p(nb, [&](int i) {
                const std::size_t idx = std::size_t(start + i);
                const State& st = lib[idx % lib.size()];
                const std::uint64_t pass = idx / lib.size(); // a second pass round the library: fresh random numbers
                PassSetup s[3] = {st.s, st.s, st.s};
                const int dose[3] = {55, 75, 95};
                PassReport r[3];
                for (int k = 0; k < 3; ++k) {
                    s[k].seed = st.s.seed ^ (pass * 0x9E3779B97F4A7C15ULL);
                    row.set(s[k], dose[k]);
                    r[k] = PassPlay(s[k]).run();
                }
                auto& o = res[std::size_t(i)];
                o.fill(-1e9);
                const bool cnt_hi = row.plays(st.s, r[1], r[2]), cnt_lo = row.plays(st.s, r[1], r[0]);
                const double e0 = ep_after(ep, st, r[0]), e1 = ep_after(ep, st, r[1]), e2 = ep_after(ep, st, r[2]);
                if (cnt_hi) {
                    o[0] = (e2 - e1) * (row.side == RowSide::Offense ? 1 : -1); // + = good for his side
                    o[1] = row.stat(r[2]);
                    o[2] = row.stat(r[1]);
                }
                if (cnt_lo) o[3] = (e1 - e0) * (row.side == RowSide::Offense ? 1 : -1);
                o[4] = cnt_hi ? 1 : 0;
                o[5] = 1;
            });
            for (const auto& o : res) {
                seen += o[5];
                if (o[4] > 0) {
                    eligible += 1;
                    hi.add(o[0]);
                    hi.st_d += o[1];
                    hi.st_b += o[2];
                }
                if (o[3] > -1e8) lo.add(o[3]);
            }
            const double se = hi.se();
            if (hi.n >= g_paired_min && se > 0 && std::abs(hi.mean() / se) >= 3) break;
        }
        // His plays a game: the counted share of the library's snaps x the snaps a team-game.
        const double per_game = seen > 0 ? eligible / seen * double(lib.size()) / team_games : 0;
        const double eff = hi.mean(), se = hi.se(), t = se > 0 ? eff / se : 0;
        const double slope = std::abs(lo.mean()) > 1e-9 ? eff / lo.mean() : 0;
        const bool identical = hi.s2 == 0 && lo.s2 == 0;
        char verdict[160];
        if (identical) std::snprintf(verdict, sizeof verdict, "not read (identical runs)");
        else if (t >= 3) std::snprintf(verdict, sizeof verdict, "moves");
        else if (t <= -3) std::snprintf(verdict, sizeof verdict, "WRONG WAY");
        else std::snprintf(verdict, sizeof verdict, "unclear: under %.3f pts a game", 3 * se * per_game);
        clear += t >= 3;
        wrong += t <= -3;
        flat += !(t >= 3) && !(t <= -3) && !identical;
        unread += identical;
        std::snprintf(buf, sizeof buf, "%-40s %-12s %7.1f %+8.4f %6.1f %+8.3f %7.2f %-11s %7.3f %7.3f  %s (%.0f plays)\n", row.rating, row.who, per_game, eff, t, eff * per_game,
                      slope, row.stat_name, hi.n ? hi.st_b / hi.n : 0, hi.n ? hi.st_d / hi.n : 0, verdict, hi.n);
        out += buf;
        std::fputs(buf, stdout);
        std::fflush(stdout);
    }
    std::snprintf(buf, sizeof buf, "\n%zu rows: %d move, %d unclear, %d the wrong way, %d not read on a play. (%.0f s)\n", rs.size(), clear, flat, wrong, unread,
                  std::chrono::duration<double>(clock::now() - t0).count());
    out += buf;
    std::fputs(buf, stdout);
    if (g_paired_only.empty())
        if (FILE* f = std::fopen("docs/tuning-paired.txt", "w")) {
            std::fputs(out.c_str(), f);
            std::fclose(f);
        }
    return 0;
}
