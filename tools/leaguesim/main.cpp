// League games through the sim (#74, mgmt queue item 13): builds a league from the data and a seed, then plays its
// first weeks' games through the team adapter (sim_team.h) in fast mode, twice: with the seeded tendencies and with
// every tendency at 10. Reports the league's scoring both ways (for the sim to re-centre) and the style stats by
// style label, the against-type share and how often the plan was followed.
//
//   leaguesim [--data DIR] [--seed N] [--weeks W] [--config NAME] [--out FILE]
//   leaguesim --booth W [--booth-why] [--out FILE] [--booth-golden FILE] [--booth-data DIR]: plays the first W weeks through the sim (full engine, box scores kept), then
//     calls week W+1's first game with the commentary booth (#110): real names, backgrounds, season memory (--booth-why: each line's rule).
//   leaguesim --booth-season W [--booth-after Y] [--booth-log FILE] [--booth-why-not RULE] [--booth-data DIR]: every game of the first W
//     weeks called by the booth (booth plan 2a-2c): its decisions as JSON lines, and why-not for one rule; --booth-after Y
//     plays Y whole league years first (the season stories, records and honours need a past).
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "footballcall/booth_log.h"
#include "footballcall/broadcast.h"
#include "footballmgmt/booth_feed.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/sim_team.h"
#include "footballmgmt/sim_tracker.h"
#include "footballmgmt/tendencies.h"

using namespace fmgmt;

namespace {

struct Totals {
    int games = 0, points = 0;
    std::map<std::string, StyleStats> byStyle; // "QB:Gunslinger" -> sums
    std::map<std::string, int> styleCount;
};

Totals play(World& w, int weeks, std::uint64_t seed, bool flat)
{
    std::vector<std::vector<int>> saved;
    if (flat)
        for (auto& p : w.st.players) { saved.push_back(p.tendencies); for (auto& t : p.tendencies) t = 10; }
    Totals tot;
    for (int wk = 1; wk <= weeks; ++wk) {
        build_all_depth_charts(w);
        for (const auto& g : w.season.schedule.games) {
            if (g.week != wk) continue;
            const double gh = chart_strength(w, g.home), ga = chart_strength(w, g.away);
            ai_game_plan_dials(w, g.home, g.away, ga - gh);
            ai_game_plan_dials(w, g.away, g.home, gh - ga);
            const LeagueGame lg = league_game_setup(w, g.home, g.away, seed ^ Rng::hash(g.id), false);
            fsim::Game game(lg.setup);
            game.play_all();
            tot.points += game.state().score[0] + game.state().score[1];
            tot.games += 1;
            if (flat) continue;
            for (int side = 0; side < 2; ++side)
                for (int i = 0; i < fsim::kPeople; ++i) {
                    const std::string& id = lg.roster[static_cast<std::size_t>(side)].person[static_cast<std::size_t>(i)];
                    const Player* p = id.empty() ? nullptr : w.player(id);
                    if (!p) continue;
                    const std::string key = p->group + ":" + style_of(w, *p);
                    const fsim::StyleLine& l = game.style(side, i);
                    StyleStats& s = tot.byStyle[key];
                    ++s.games;
                    s.dropbacks += l.dropbacks; s.throws += l.throws; s.scrambles += l.scrambles; s.throwaways += l.throwaways;
                    s.throwDepth += static_cast<double>(l.throw_depth); s.timeToThrow += static_cast<double>(l.time_to_throw);
                    s.missedTackles += l.missed_tackles; s.forcedFumbles += l.forced_fumbles; s.interceptions += l.interceptions;
                    s.bigPlaysAllowed += l.big_plays_allowed; s.targetsAllowed += l.targets_allowed;
                    s.carries += l.carries; s.outsideRuns += l.outside_runs; s.beforeContact += static_cast<double>(l.before_contact);
                    s.puntsFielded += l.punts_fielded; s.fairCatches += l.fair_catches;
                }
            record_style_lines(w, lg, game);
        }
    }
    if (flat) {
        std::size_t k = 0;
        for (auto& p : w.st.players) p.tendencies = saved[k++];
    }
    return tot;
}

double per(double a, double b) { return b > 0 ? a / b : 0.0; }

} // namespace

// --booth W: a league game called by the booth, after W weeks played through the sim.
int call_game(Franchise& f, int weeks, const std::string& out, bool why, const std::string& golden, const std::string& booth_data)
{
    World& w = f.w();
    SimEngine engine;
    engine.install(w);
    f.run_until(w.year.weekGames.at(std::size_t(weeks)) - 1);
    const Game* g = nullptr;
    for (const auto& sg : w.season.schedule.games)
        if (sg.week == weeks + 1) {
            g = &sg;
            break;
        }
    if (!g) return 1;
    const std::string gameId = g->id, homeId = g->home, awayId = g->away;
    const fcall::RuleSet rules = booth_data.empty() ? fcall::load_rules() : fcall::load_rules(booth_data);
    // the loader's checks (booth plan 1b): report them, and stop on an error as tune does
    for (const std::string& e : rules.errors()) std::fprintf(stderr, "line files: %s\n", e.c_str());
    for (const std::string& e : rules.warnings()) std::fprintf(stderr, "line files (warning): %s\n", e.c_str());
    if (!rules.errors().empty()) return 1;
    // Called from inside its game day (booth plan 2, Rob 2026-12-11), as the game you play is (Front::play_game): the
    // day runs the week's injury report, practice and plans first, and the day's other games are the scoreboard
    // (played once on a copy of the World, as in --booth-season).
    std::optional<fcall::Broadcast> called;
    fcall::BoothInfo info;
    engine.mine = [&](const GameRequest& r) { return r.id == gameId; };
    engine.human = [&](const SimMatch& m) {
        std::vector<GameRequest> day;
        for (const auto& sg : w.season.schedule.games)
            if (sg.week == m.request.week)
                day.push_back({sg.id, w.year.season, sg.week, sg.home, sg.away, sg.neutral, false, w.rules.overtime.tiesAllowedRegularSeason,
                               w.seed ^ Rng::hash("simgame/" + std::to_string(w.year.season) + "/" + sg.id)});
        SimEngine board;
        board.fast = false;
        World scratch = w;
        board.play(scratch, day);
        SimEngine view = engine; // the league's engine (season stats, past games) with the day's scoreboard
        view.mine = nullptr;
        view.human = nullptr;
        view.board = board.board;
        info = booth_snapshot(w, m, &view, std::make_shared<std::vector<std::string>>());
        std::unique_ptr<SimGameTracker> tracker;
        called.emplace(fcall::broadcast_game(m.setup, rules, info, false, [&](const fsim::Game& gm) {
            if (!tracker) tracker = std::make_unique<SimGameTracker>(gm);
            else tracker->observe(gm);
        }));
        return finish_sim_match(m, *called->game, *tracker);
    };
    f.run_until(w.year.weekGames.at(std::size_t(weeks)) + 1); // through game day
    engine.mine = nullptr;
    engine.human = nullptr;
    if (!called) return 1;
    const fcall::Broadcast& b = *called;
    std::ostringstream o;
    o << "Week " << weeks + 1 << ", " << w.L.team(awayId).fullName << " at " << w.L.team(homeId).fullName << " (after " << weeks
      << " weeks through the sim; called on game day; names, backgrounds and season memory from management)\n";
    int shown = -2, shown_q = -1; // a new heading for each snap, and when the quarter turns (the break, then the new quarter's first play)
    for (const fcall::Line& l : b.booth->lines()) {
        if (l.snap != shown || l.quarter != shown_q) {
            shown = l.snap;
            shown_q = l.quarter;
            const int c = static_cast<int>(l.clock);
            char head[32];
            std::snprintf(head, sizeof head, "Q%d %2d:%02d", l.quarter, c / 60, c % 60);
            o << "\n" << head << "\n";
        }
        o << "  " << fcall::speaker_name(info, l.speaker) << " (" << l.slot << "): " << l.text << (why ? "  [" + l.rule + "]" : std::string()) << "\n";
    }
    o << "\nFinal: " << info.team[0] << " " << b.game->state().score[0] << ", " << info.team[1] << " " << b.game->state().score[1] << "\n";
    std::printf("%s", o.str().c_str());
    if (!out.empty()) std::ofstream(out) << o.str();
    if (!golden.empty()) std::ofstream(golden, std::ios::binary) << fcall::golden_transcript(*b.booth, info);
    // Team names by form (review 2026-12-08, 4a): the whole game, then the first quarter (stdout only)
    for (int q : {0, 1}) {
        std::map<char, int> n[2];
        for (const auto& t : b.booth->team_names())
            if (q == 0 || b.booth->lines().at(std::min(t.line, b.booth->lines().size() - 1)).quarter == 1) ++n[t.team][t.kind];
        std::printf("team names%s:", q ? " (Q1)" : "");
        for (int t = 0; t < 2; ++t)
            std::printf("  %s nickname %d, city %d, pronoun %d, omitted %d", info.team[std::size_t(t)].c_str(), n[t]['n'], n[t]['c'], n[t]['p'], n[t]['d']);
        std::printf("\n");
    }
    return 0;
}

// --booth-season W (booth plan 2): every game of the first W weeks called by the booth, as management would call it (real
// names, backgrounds, the day's scoreboard, season memory written back after each game), for the decision log and
// why-not. The booth's games are its own broadcasts: the league's results come from the franchise's own run, so a week's
// game is played twice (once for the record, once for the booth) and the injury report is the one before game day.
int call_season(Franchise& f, int weeks, int after, const std::string& log_path, const std::string& why_not, const std::string& booth_data)
{
    World& w = f.w();
    SimEngine engine;
    engine.install(w);
    // --booth-after: whole league years first (playoffs, honours, the offseason), so the called season has a past
    for (int y = 0; y < after; ++y) {
        f.run_league_year();
        std::fprintf(stderr, "league year %d played\n", y + 1);
    }
    if (after > 0 && w.today >= w.year.nextStart) begin_league_year(w, w.year.season + 1); // (run_league_year opens it next time)
    const fcall::RuleSet rules = booth_data.empty() ? fcall::load_rules() : fcall::load_rules(booth_data);
    for (const std::string& e : rules.errors()) std::fprintf(stderr, "line files: %s\n", e.c_str());
    if (!rules.errors().empty()) return 1;
    fcall::DecisionLog dlog(rules, log_path, why_not);
    if (!dlog.ok()) {
        std::fprintf(stderr, "can't write %s\n", log_path.c_str());
        return 1;
    }
    if (!why_not.empty() && !dlog.why_not_known()) {
        std::fprintf(stderr, "--booth-why-not: no rule %s\n", why_not.c_str());
        return 1;
    }
    int games = 0;
    // Every game is called from inside its game day, as the game you play is (Front::play_game): the week's injury
    // report, practice and plans are made first, and the scoreboard fills as the day's games end. (Called the day
    // before, 2b's first report found who's-missing never heard: the week's report isn't out yet.)
    std::vector<std::string> daySaid;
    std::shared_ptr<Scoreboard> dayBoard; // the day's scores around the league (every game here is "yours")
    int boardWeek = -1;
    engine.mine = [](const GameRequest&) { return true; };
    engine.human = [&](const SimMatch& m) {
        if (m.request.week != boardWeek) { // the day's games, once, on a copy of the World (after the day's prep)
            std::vector<GameRequest> day;
            for (const auto& sg : w.season.schedule.games)
                if (sg.week == m.request.week)
                    day.push_back({sg.id, w.year.season, sg.week, sg.home, sg.away, sg.neutral, false, w.rules.overtime.tiesAllowedRegularSeason,
                                   w.seed ^ Rng::hash("simgame/" + std::to_string(w.year.season) + "/" + sg.id)});
            SimEngine board;
            board.fast = false;
            World scratch = w;
            board.play(scratch, day);
            dayBoard = board.board;
            boardWeek = m.request.week;
        }
        SimEngine view = engine; // the league's engine (season stats, past games) with the day's scoreboard
        view.mine = nullptr;
        view.human = nullptr;
        view.board = dayBoard;
        auto said = std::make_shared<std::vector<std::string>>();
        fcall::BoothInfo info = booth_snapshot(w, m, &view, said);
        dlog.attach(info, "w" + std::to_string(m.request.week) + "_" + m.request.id);
        std::unique_ptr<SimGameTracker> tracker;
        const fcall::Broadcast b = fcall::broadcast_game(m.setup, rules, info, false, [&](const fsim::Game& g) {
            if (!tracker) tracker = std::make_unique<SimGameTracker>(g);
            else tracker->observe(g);
        });
        dlog.end_game();
        daySaid.insert(daySaid.end(), said->begin(), said->end());
        ++games;
        return finish_sim_match(m, *b.game, *tracker);
    };
    for (int wk = 0; wk < weeks && wk < static_cast<int>(w.year.weekGames.size()); ++wk) {
        f.run_until(w.year.weekGames.at(std::size_t(wk)) + 1); // through game day
        apply_booth_said(w, daySaid); // the season memory, after the day (the other games ran on the pool)
        daySaid.clear();
        std::fprintf(stderr, "week %d: %d games called\n", wk + 1, games);
    }
    std::printf("booth season: %d games over %d weeks\n", games, weeks);
    if (!why_not.empty()) {
        std::printf("why not %s: its event raised %d times, every condition held %d times, one condition short %zu times\n", why_not.c_str(),
                    dlog.why_not_evals(), dlog.why_not_held(), dlog.why_not().size());
        std::map<std::string, int> by_key;
        for (const std::string& x : dlog.why_not()) ++by_key[x.substr(x.find(": ") + 2, x.find(" = ") - x.find(": ") - 2)];
        for (const auto& [k, n] : by_key) std::printf("  %s failed alone %d times\n", k.c_str(), n);
        for (std::size_t i = 0; i < std::min<std::size_t>(40, dlog.why_not().size()); ++i) std::printf("  %s\n", dlog.why_not()[i].c_str());
    }
    if (!log_path.empty()) std::printf("decision log: %s\n", log_path.c_str());
    return 0;
}

int main(int argc, char** argv)
{
    std::string data = "data", config = "default-32", out = "docs/tuning-tendencies-mgmt.txt";
    std::uint64_t seed = 2027;
    int weeks = 4, booth = 0, booth_season = 0, booth_after = 0;
    std::string booth_log, booth_why_not; // booth plan 2: the decision log, why-not
    bool booth_why = false;
    std::string booth_golden, booth_data; // the golden set (tools/commentary/golden; output only, off by default)
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        auto next = [&]() { return i + 1 < argc ? std::string(argv[++i]) : std::string(); };
        if (a == "--data") data = next();
        else if (a == "--seed") seed = std::strtoull(next().c_str(), nullptr, 10);
        else if (a == "--weeks") weeks = std::atoi(next().c_str());
        else if (a == "--config") config = next();
        else if (a == "--out") out = next();
        else if (a == "--booth") booth = std::atoi(next().c_str());
        else if (a == "--booth-why") booth_why = true; // each line's rule id
        else if (a == "--booth-golden") booth_golden = next(); // also write the game as a golden transcript (tsv)
        else if (a == "--booth-data") booth_data = next();     // the line files from another folder (the diff tool's self-test)
        else if (a == "--booth-season") booth_season = std::atoi(next().c_str());
        else if (a == "--booth-log") booth_log = next();
        else if (a == "--booth-after") booth_after = std::atoi(next().c_str());
        else if (a == "--booth-why-not") booth_why_not = next();
    }
    Franchise f(DataDir(data), {config, seed});
    if (booth_season > 0) return call_season(f, booth_season, booth_after, booth_log, booth_why_not, booth_data);
    if (booth > 0) return call_game(f, booth, out == "docs/tuning-tendencies-mgmt.txt" ? std::string("docs/sample-booth-league-game.txt") : out, booth_why, booth_golden, booth_data);
    World& w = f.w();
    f.run_until(w.year.weekGames.front() - 1);
    // the league's tendencies: the against-type share and each group's styles
    const Json& T = w.dir.cached("players/tendencies.json");
    int players = 0, against = 0;
    std::map<std::string, int> styles;
    for (const auto& p : w.st.players) {
        if (p.status != Status::Roster) continue;
        ++players;
        against += against_type(w.pd, T, p);
        ++styles[p.group + ":" + style_of(w, p)];
    }
    const Totals flat = play(w, weeks, seed, true);
    const Totals real = play(w, weeks, seed, false);
    std::ostringstream o;
    o << "League games through the sim (#74 management side): " << config << ", seed " << seed << ", the first " << weeks << " weeks, fast mode\n\n";
    o << "Scoring (points a team a game)\n";
    o << "  every tendency at 10:   " << per(flat.points, 2.0 * flat.games) << " (" << flat.games << " games)\n";
    o << "  seeded tendencies:      " << per(real.points, 2.0 * real.games) << " (" << real.games << " games)\n";
    o << "  the sim's own soak (random tendencies 21.3 against 22.1 at 10, sim-tendencies-review.md)\n\n";
    o << "Against type (A3): " << against << " of " << players << " rostered players (" << 100.0 * against / std::max(1, players) << " %; target about 25 %)\n\n";
    o << "Style labels on rosters\n";
    for (const auto& [k, n] : styles) o << "  " << k << ": " << n << "\n";
    o << "\nStyle stats by style (seeded run)\n";
    for (const auto& [k, s] : real.byStyle) {
        if (k.rfind("QB:", 0) == 0 && s.dropbacks > 0)
            o << "  " << k << ": dropbacks " << s.dropbacks << ", depth " << per(s.throwDepth, s.throws) << " yd, time to throw " << per(s.timeToThrow, s.throws)
              << " s, scrambles " << 100.0 * per(s.scrambles, s.dropbacks) << " %, throwaways " << 100.0 * per(s.throwaways, s.dropbacks) << " %\n";
        else if ((k.rfind("CB:", 0) == 0 || k.rfind("S:", 0) == 0 || k.rfind("LB:", 0) == 0) && s.games > 0)
            o << "  " << k << ": games " << s.games << ", INT a game " << per(s.interceptions, s.games) << ", big plays allowed a game " << per(s.bigPlaysAllowed, s.games)
              << ", missed tackles a game " << per(s.missedTackles, s.games) << ", forced fumbles a game " << per(s.forcedFumbles, s.games) << "\n";
        else if (k.rfind("RB:", 0) == 0 && s.carries > 0)
            o << "  " << k << ": carries " << s.carries << ", outside " << 100.0 * per(s.outsideRuns, s.carries) << " %, before contact " << per(s.beforeContact, s.carries) << " yd\n";
    }
    std::printf("%s", o.str().c_str());
    if (!out.empty()) std::ofstream(out) << o.str();
    return 0;
}
