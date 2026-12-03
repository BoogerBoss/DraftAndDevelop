// proto_cli: the UI prototype's headless runs (docs/handoffs/ui-prototype.md milestone 2).
//   proto_cli --soak N [--config default-32] [--seed S] [--placeholder] [--fast] [--out file]   (--fast: fast mode; the
//   default is the full engine, #46)
//   proto_cli --walk N [--config default-32]   (N league years through Continue: the stops and how long each takes)
// plays N seasons through a game session (your team's decisions all delegated to staff: fast-forward), the sim playing
// every game, and reports scoring, the standings spread and the time a season takes.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {

struct SeasonRow {
    int season = 0, games = 0, ties = 0, broken = 0, overtime = 0, shutouts = 0; // overtime: games with overtime points
    double ppg = 0, ppgSd = 0, tdPerGame = 0, margin = 0, homeWin = 0;
    double winSd = 0;   // standard deviation of the teams' win %
    int bestW = 0, worstW = 99;
    double seconds = 0, simSeconds = 0;
    std::string champion;
    int illegal = 0;
};

double sd(const std::vector<double>& v)
{
    if (v.size() < 2) return 0;
    double m = 0;
    for (double x : v) m += x;
    m /= static_cast<double>(v.size());
    double s = 0;
    for (double x : v) s += (x - m) * (x - m);
    return std::sqrt(s / static_cast<double>(v.size() - 1));
}

} // namespace

int main(int argc, char** argv)
{
    int seasons = 0, walk = 0;
    SessionOptions o;
    std::string out;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        auto val = [&]() { return i + 1 < argc ? std::string(argv[++i]) : std::string(); };
        if (a == "--soak") seasons = std::atoi(val().c_str());
        else if (a == "--config") o.config = val();
        else if (a == "--seed") o.seed = std::strtoull(val().c_str(), nullptr, 10);
        else if (a == "--placeholder") o.simGames = false;
        else if (a == "--full") o.fast = false; // the default since #46 (kept for old command lines)
        else if (a == "--fast") o.fast = true;  // fast mode (rulebook 29): tools only
        else if (a == "--out") out = val();
        else if (a == "--threads") o.threads = std::atoi(val().c_str());
        else if (a == "--walk") walk = std::atoi(val().c_str());
        else {
            std::printf("usage: proto_cli --soak N [--config default-32] [--seed S] [--placeholder] [--fast] [--threads T] [--out file]\n");
            return 1;
        }
    }
    if (walk > 0) {
        // A season through Continue, as the window plays it: every stop, the staff's word on every to-do
        GameSession s(o);
        std::map<std::string, int> kinds;
        std::map<std::string, double> secs;
        int stops = 0, decisions = 0, fyis = 0;
        const int season = s.w().year.season;
        std::map<std::string, double> gameSecs;
        double total = 0, totalGames = 0;
        while (s.w().year.season < season + walk) {
            const auto a = std::chrono::steady_clock::now();
            const double gamesBefore = s.engine().seconds;
            const Stop st = s.advance();
            const double t = std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count();
            const double tg = s.engine().seconds - gamesBefore; // of it, wall time in the sim's games (#46)
            total += t;
            totalGames += tg;
            ++stops;
            kinds[to_string(st.kind)]++;
            secs[to_string(st.kind)] += t;
            gameSecs[to_string(st.kind)] += tg;
            for (const auto& item : s.todos())
                if (item.open) {
                    (item.decision ? decisions : fyis)++;
                    s.todo_accept(item.id);
                }
            std::printf("%-44s %5.1f s (games %4.1f s)  %s\n", st.label.c_str(), t, tg, s.next_stop_line().c_str());
        }
        std::printf("\n%d league year(s) through Continue: %d stops, %.0f s in all (games %.0f s; %.1f s a Continue on average); %d decisions and %d FYIs on the to-do list\n",
                    walk, stops, total, totalGames, total / std::max(1, stops), decisions, fyis);
        for (const auto& [k, n] : kinds)
            std::printf("  %-18s %3d stops, %.1f s a Continue to reach it (games %.1f s)\n", k.c_str(), n, secs[k] / n, gameSecs[k] / n);
        return 0;
    }
    if (seasons <= 0) {
        std::printf("usage: proto_cli --soak N [--config default-32] [--seed S] [--placeholder] [--fast] [--threads T] [--out file]\n");
        return 1;
    }
    const auto t0 = std::chrono::steady_clock::now();
    GameSession s(o);
    const double setup = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::vector<SeasonRow> rows;
    int fails = 0;
    for (int k = 0; k < seasons; ++k) {
        SeasonRow r;
        r.season = s.w().year.season;
        const double simBefore = s.engine().seconds;
        const auto a = std::chrono::steady_clock::now();
        s.fast_forward(s.w().year.nextStart);
        r.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count();
        r.simSeconds = s.engine().seconds - simBefore;
        const SeasonResult& sr = s.w().history.back();
        std::vector<double> pts;
        int td = 0, homeWins = 0, decided = 0;
        double margin = 0;
        for (const auto& g : sr.results) {
            pts.push_back(g.homeScore);
            pts.push_back(g.awayScore);
            td += g.homeTd + g.awayTd;
            r.ties += g.homeScore == g.awayScore;
            r.shutouts += (g.homeScore == 0) + (g.awayScore == 0);
            margin += std::abs(g.homeScore - g.awayScore);
            if (g.homeScore != g.awayScore) { ++decided; homeWins += g.homeScore > g.awayScore; }
            if (const SimBoxScore* b = s.engine().box(g.gameId)) r.overtime += b->quarters[0][4] + b->quarters[1][4] > 0;
        }
        r.games = static_cast<int>(sr.results.size());
        double sum = 0;
        for (double p : pts) sum += p;
        r.ppg = pts.empty() ? 0 : sum / static_cast<double>(pts.size());
        r.ppgSd = sd(pts);
        r.tdPerGame = r.games ? static_cast<double>(td) / r.games : 0;
        r.margin = r.games ? margin / r.games : 0;
        r.homeWin = decided ? static_cast<double>(homeWins) / decided : 0;
        std::vector<double> pct;
        for (const auto& t : sr.standings.teams) {
            pct.push_back(t.pct());
            r.bestW = std::max(r.bestW, t.w);
            r.worstW = std::min(r.worstW, t.w);
        }
        r.winSd = sd(pct);
        r.champion = sr.bracket.champion;
        // playoff games the bridge had to settle
        for (const auto& [id, b] : s.engine().boxes)
            if (b.playoff && b.season == r.season) r.broken += b.tieBroken;
        r.illegal = static_cast<int>(check_rosters(s.w()).size());
        fails += r.illegal > 0;
        rows.push_back(r);
        std::printf("season %d: %d games, %.1f pts/team-game (sd %.1f), %.2f TD/game, ties %d, broken %d, win%% sd %.3f (%d-%d best/worst wins), "
                    "home %.3f, %.1f s (sim %.1f s), champion %s%s\n",
                    r.season, r.games, r.ppg, r.ppgSd, r.tdPerGame, r.ties, r.broken, r.winSd, r.bestW, r.worstW, r.homeWin, r.seconds, r.simSeconds,
                    r.champion.c_str(), r.illegal ? " ROSTER RULES BROKEN" : "");
        std::fflush(stdout);
    }
    // summary
    SeasonRow m;
    for (const auto& r : rows) {
        m.ppg += r.ppg / rows.size();
        m.ppgSd += r.ppgSd / rows.size();
        m.tdPerGame += r.tdPerGame / rows.size();
        m.margin += r.margin / rows.size();
        m.homeWin += r.homeWin / rows.size();
        m.winSd += r.winSd / rows.size();
        m.seconds += r.seconds / rows.size();
        m.simSeconds += r.simSeconds / rows.size();
        m.ties += r.ties;
        m.broken += r.broken;
        m.bestW = std::max(m.bestW, r.bestW);
        m.worstW = std::min(m.worstW, r.worstW);
    }
    const auto sanity = franchise_sanity(s.w());
    int sanityFails = 0;
    for (const auto& c : sanity) sanityFails += c.verdict == "FAIL";
    char buf[2048];
    std::snprintf(buf, sizeof buf,
                  "UI prototype soak: %d seasons, %s, seed %llu, games: %s\n"
                  "  league setup %.1f s; a season %.1f s on average (games %.1f s of it; %d sim games in all)\n"
                  "  points per team-game %.1f (sd %.1f; NFL ~22-23, sd ~10), TD per game %.2f (NFL ~4.8), margin %.1f (NFL ~11-12)\n"
                  "  home win rate %.3f (NFL ~0.53-0.56), ties %d, games the bridge settled (tied playoff games) %d\n"
                  "  standings spread: win%% sd %.3f (NFL ~0.19-0.20), best %d wins, worst %d wins\n"
                  "  roster-rule failures at season ends: %d; franchise sanity checks failing: %d of %zu\n",
                  seasons, o.config.c_str(), static_cast<unsigned long long>(o.seed), o.simGames ? (o.fast ? "the sim, fast mode" : "the sim, full engine") : "placeholder",
                  setup, m.seconds, m.simSeconds, s.engine().gamesPlayed, m.ppg, m.ppgSd, m.tdPerGame, m.margin, m.homeWin, m.ties, m.broken, m.winSd, m.bestW,
                  m.worstW, fails, sanityFails, sanity.size());
    std::printf("\n%s", buf);
    for (const auto& c : sanity)
        if (c.verdict == "FAIL") std::printf("  FAIL %s / %s: %.2f (target %s)\n", c.group.c_str(), c.check.c_str(), c.value, c.target.c_str());
    if (!out.empty()) {
        if (FILE* f = std::fopen(out.c_str(), "w")) {
            std::fprintf(f, "%s\nSeason by season:\n", buf);
            for (const auto& r : rows)
                std::fprintf(f, "  %d: %d games, %.1f pts (sd %.1f), %.2f TD/g, margin %.1f, home %.3f, ties %d, settled %d, win%% sd %.3f, wins %d-%d, %.1f s (games %.1f s), champion %s\n",
                             r.season, r.games, r.ppg, r.ppgSd, r.tdPerGame, r.margin, r.homeWin, r.ties, r.broken, r.winSd, r.bestW, r.worstW, r.seconds, r.simSeconds,
                             r.champion.c_str());
            for (const auto& c : sanity)
                if (c.verdict != "ok") std::fprintf(f, "  sanity %s: %s / %s = %.2f (target %s)\n", c.verdict.c_str(), c.group.c_str(), c.check.c_str(), c.value, c.target.c_str());
            std::fclose(f);
        }
    }
    return fails ? 3 : 0;
}
