// League games through the sim (#74, mgmt queue item 13): builds a league from the data and a seed, then plays its
// first weeks' games through the team adapter (sim_team.h) in fast mode, twice: with the seeded tendencies and with
// every tendency at 10. Reports the league's scoring both ways (for the sim to re-centre) and the style stats by
// style label, the against-type share and how often the plan was followed.
//
//   leaguesim [--data DIR] [--seed N] [--weeks W] [--config NAME] [--out FILE]
//   leaguesim --booth W [--booth-why] [--out FILE] [--booth-golden FILE] [--booth-data DIR]: plays the first W weeks through the sim (full engine, box scores kept), then
//     calls week W+1's first game with the commentary booth (#110): real names, backgrounds, season memory (--booth-why: each line's rule).
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "footballcall/broadcast.h"
#include "footballmgmt/booth_feed.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/sim_team.h"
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
    const int season = w.year.season;
    const Game* g = nullptr;
    for (const auto& sg : w.season.schedule.games)
        if (sg.week == weeks + 1) {
            g = &sg;
            break;
        }
    if (!g) return 1;
    // Game day's own steps for the two teams (the week's injury report, practice, the readiness roll), as the day would run
    // them before kickoff: the booth reads this week's report.
    for (const std::string& team : {g->home, g->away}) {
        health_week(w, team, weeks + 1);
        practice_week(w, team, weeks + 1);
        health_game_day(w, team, weeks + 1);
    }
    const GameRequest req{g->id, season, weeks + 1, g->home, g->away, g->neutral, false, false, w.seed ^ Rng::hash("booth/" + g->id)};
    // The day's other games first (they kick off together; the booth tells them in progress at its breaks, the finals
    // after): the engine's scoreboard, as on a game day in the front end.
    std::vector<GameRequest> others;
    for (const auto& sg : w.season.schedule.games)
        if (sg.week == weeks + 1 && sg.id != g->id)
            others.push_back({sg.id, season, weeks + 1, sg.home, sg.away, sg.neutral, false, false, w.seed ^ Rng::hash("booth/" + sg.id)});
    engine.play(w, others);
    const SimMatch m = prepare_sim_match(w, req, false);
    const fcall::RuleSet rules = booth_data.empty() ? fcall::load_rules() : fcall::load_rules(booth_data);
    const fcall::BoothInfo info = booth_snapshot(w, m, &engine, std::make_shared<std::vector<std::string>>());
    const fcall::Broadcast b = fcall::broadcast_game(m.setup, rules, info);
    std::ostringstream o;
    o << "Week " << weeks + 1 << ", " << w.L.team(g->away).fullName << " at " << w.L.team(g->home).fullName << " (after " << weeks
      << " weeks through the sim; names, backgrounds and season memory from management)\n";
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

int main(int argc, char** argv)
{
    std::string data = "data", config = "default-32", out = "docs/tuning-tendencies-mgmt.txt";
    std::uint64_t seed = 2027;
    int weeks = 4, booth = 0;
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
    }
    Franchise f(DataDir(data), {config, seed});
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
