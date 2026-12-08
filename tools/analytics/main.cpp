// #14 Part B's offline tool (docs/handoffs/analytics-hub-brief.md B2, B4, B11): plays franchise seasons with the real
// sim engine (fast mode, every game) and
//   --fit S      fits the models (expected points, win probability, expected completion, rush yards, YAC, field
//                goals, conversions, net punts, tries, points per win) from S seasons' play records and writes
//                data/analytics/models.json (with the sim commit it came from: --sim-commit)
//   --soak S     plays S seasons with the shipped models and writes the analytics soak (docs/reports/analytics-soak.md)
//                and the stabilization harness (docs/reports/analytics-stability.md: each metric's split-half and
//                year-to-year correlation, the measured band and the sample where it gets reliable). Exit 1 on a FAIL.
//
//   anfit [--data DIR] [--config NAME] [--seed N] (--fit S [--models-out FILE] [--sim-commit X] | --soak S [--out DIR])
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "footballmgmt/analytics.h"
#include "footballmgmt/analytics_ingest.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/world.h"

using namespace fmgmt;
using fsim::PlayKind;
using fsim::PlayRecord;

namespace {

struct GameRec {
    int season = 0;
    bool playoff = false;
    std::array<int, 2> score{};
    std::array<std::string, 2> team;
    std::vector<PlayRecord> plays;
};

bool snap_state(PlayKind k)
{
    return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack || k == PlayKind::Kneel || k == PlayKind::Spike ||
           k == PlayKind::Punt || k == PlayKind::FieldGoal || k == PlayKind::Fake;
}
bool scrimmage(PlayKind k) { return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack; }
int score_of(const PlayRecord& r, int team) { return team == r.offense ? r.score_off : r.score_def; }

// ---- small linear algebra: solve A x = b (Gaussian elimination, partial pivoting)
std::vector<double> solve(std::vector<std::vector<double>> A, std::vector<double> b)
{
    const std::size_t n = b.size();
    for (std::size_t c = 0; c < n; ++c) {
        std::size_t p = c;
        for (std::size_t r = c + 1; r < n; ++r)
            if (std::fabs(A[r][c]) > std::fabs(A[p][c])) p = r;
        std::swap(A[c], A[p]);
        std::swap(b[c], b[p]);
        const double d = A[c][c];
        if (std::fabs(d) < 1e-12) continue;
        for (std::size_t r = 0; r < n; ++r) {
            if (r == c) continue;
            const double f = A[r][c] / d;
            for (std::size_t k = c; k < n; ++k) A[r][k] -= f * A[c][k];
            b[r] -= f * b[c];
        }
    }
    std::vector<double> x(n, 0.0);
    for (std::size_t i = 0; i < n; ++i) x[i] = std::fabs(A[i][i]) < 1e-12 ? 0.0 : b[i] / A[i][i];
    return x;
}

// logistic regression by Newton's method (a little ridge for stability); y may be fractional (a tie: 0.5)
std::vector<double> logit_fit(const std::vector<std::vector<double>>& X, const std::vector<double>& y, std::vector<double> b0)
{
    const std::size_t k = b0.size();
    std::vector<double> b = b0;
    for (int it = 0; it < 30; ++it) {
        std::vector<std::vector<double>> H(k, std::vector<double>(k, 0.0));
        std::vector<double> g(k, 0.0);
        for (std::size_t i = 0; i < X.size(); ++i) {
            double z = 0;
            for (std::size_t j = 0; j < k; ++j) z += b[j] * X[i][j];
            const double p = 1.0 / (1.0 + std::exp(-z));
            const double wv = std::max(p * (1 - p), 1e-6);
            for (std::size_t j = 0; j < k; ++j) {
                g[j] += (y[i] - p) * X[i][j];
                for (std::size_t l = 0; l < k; ++l) H[j][l] += wv * X[i][j] * X[i][l];
            }
        }
        const double ridge = 1.0; // a little shrinkage: a feature that nearly separates can't run off
        for (std::size_t j = 0; j < k; ++j) {
            H[j][j] += ridge;
            g[j] -= ridge * b[j];
        }
        std::vector<double> step = solve(H, g);
        double mx = 0;
        for (std::size_t j = 0; j < k; ++j) mx = std::max(mx, std::fabs(step[j]));
        const double damp = mx > 1.0 ? 1.0 / mx : 1.0; // at most 1 a step
        for (std::size_t j = 0; j < k; ++j) b[j] += step[j] * damp;
        if (mx < 1e-7) break;
    }
    return b;
}

double pearson(const std::vector<double>& a, const std::vector<double>& b)
{
    const std::size_t n = a.size();
    if (n < 3) return 0;
    double ma = 0, mb = 0;
    for (std::size_t i = 0; i < n; ++i) { ma += a[i]; mb += b[i]; }
    ma /= static_cast<double>(n);
    mb /= static_cast<double>(n);
    double sab = 0, saa = 0, sbb = 0;
    for (std::size_t i = 0; i < n; ++i) {
        sab += (a[i] - ma) * (b[i] - mb);
        saa += (a[i] - ma) * (a[i] - ma);
        sbb += (b[i] - mb) * (b[i] - mb);
    }
    return saa > 0 && sbb > 0 ? sab / std::sqrt(saa * sbb) : 0.0;
}

std::string f2(double v, int d = 2)
{
    char b[64];
    std::snprintf(b, sizeof b, "%.*f", d, v);
    return b;
}

// ---- playing seasons
struct Run {
    std::unique_ptr<Franchise> f;
    SimEngine e;
    std::vector<GameRec> games;
    std::map<int, std::map<std::string, AnPlayerSeason>> players; // snapshots at each season's end (with halves)
    std::map<int, std::map<std::string, AnTeamSeason>> teams;
    std::vector<int> seasons;
    double seconds = 0;
};

void play_seasons(Run& R, const std::string& data, const std::string& config, std::uint64_t seed, int n, const std::function<void(Run&, int)>& atSeasonEnd)
{
    const auto t0 = std::chrono::steady_clock::now();
    R.f = std::make_unique<Franchise>(DataDir(data), LeagueGenOptions{config, seed});
    World& w = R.f->w();
    build_all_depth_charts(w);
    // the soak counts the writer's items from the news feed: keep every item (the game trims the feed to maxItems)
    w.storyData["news"]["maxItems"] = 100000000;
    R.e.install(w);
    std::set<std::string> taken;
    for (int y = 0; y < n;) {
        R.f->run_league_year();
        // the season this league year played (the first call may only reach the new league year: no games)
        int season = -1;
        // (game ids repeat each season: the engine's box map keeps the latest; taken is keyed by season too)
        for (const auto& [id, b] : R.e.boxes)
            if (!taken.count(std::to_string(b.season) + "|" + id)) season = std::max(season, b.season);
        if (season < 0) continue;
        ++y;
        for (auto& [id, b] : R.e.boxes) {
            const std::string key = std::to_string(b.season) + "|" + id;
            if (taken.count(key) || b.season != season || b.plays.empty()) continue;
            taken.insert(key);
            GameRec g;
            g.season = b.season;
            g.playoff = b.playoff;
            g.score = b.score;
            g.team = {b.home, b.away};
            g.plays = b.plays;
            R.games.push_back(std::move(g));
        }
        if (w.analytics.players.count(season)) R.players[season] = w.analytics.players.at(season);
        if (w.analytics.teams.count(season)) R.teams[season] = w.analytics.teams.at(season);
        R.seasons.push_back(season);
        if (atSeasonEnd) atSeasonEnd(R, season);
        std::fprintf(stderr, "  season %d done (%zu games so far, %.0f s)\n", season, R.games.size(),
                     std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
    }
    R.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
}

// ---- B2 the fit
OJson fit_models(World& w, const std::vector<GameRec>& games)
{
    OJson M = OJson::object();
    // expected points: the next score in the half (a touchdown 7), offence +, by down x distance x 5-yard bins,
    // shrunk toward a linear fit where a bin is thin
    const std::vector<int> distBins{1, 2, 3, 5, 7, 10, 15, 99};
    auto dbin = [&](int d) {
        std::size_t i = 0;
        while (i + 1 < distBins.size() && d > distBins[i]) ++i;
        return i;
    };
    const std::size_t nd = distBins.size(), ny = 20;
    std::vector<double> sum(4 * nd * ny, 0.0), cnt(4 * nd * ny, 0.0);
    std::vector<std::vector<double>> XtX(6, std::vector<double>(6, 0.0));
    std::vector<double> Xty(6, 0.0);
    auto feats = [](int down, int dist, int yard) { return std::vector<double>{1.0, yard / 100.0, down == 2 ? 1.0 : 0.0, down == 3 ? 1.0 : 0.0, down == 4 ? 1.0 : 0.0, std::min(dist, 20) / 10.0}; };
    for (const auto& g : games) {
        const auto& P = g.plays;
        int team = -1, pts = 0;
        for (std::size_t k = P.size(); k-- > 0;) {
            const PlayRecord& r = P[k];
            if (k + 1 < P.size()) {
                const PlayRecord& n = P[k + 1];
                if ((r.quarter <= 2 && n.quarter >= 3) || (r.quarter <= 4 && n.quarter >= 5)) team = -1;
                const int d0 = score_of(n, 0) - score_of(r, 0), d1 = score_of(n, 1) - score_of(r, 1);
                if (d0 > 0 || d1 > 0) {
                    const int p = d0 > 0 ? d0 : d1;
                    if (p != 1 && p != 2) {
                        team = d0 > 0 ? 0 : 1;
                        pts = p == 6 ? 7 : p;
                    }
                }
            } else if (r.touchdown) {
                team = r.turnover ? 1 - r.offense : r.offense;
                pts = 7;
            }
            if (!r.counted || !snap_state(r.kind) || r.down < 1 || r.down > 4) continue;
            const double v = team < 0 ? 0.0 : team == r.offense ? pts : -pts;
            const std::size_t i = (static_cast<std::size_t>(r.down - 1) * nd + dbin(std::max<int>(1, r.distance))) * ny + static_cast<std::size_t>(std::clamp((r.yardline - 1) / 5, 0, 19));
            sum[i] += v;
            cnt[i] += 1;
            const auto x = feats(r.down, r.distance, r.yardline);
            for (std::size_t a = 0; a < 6; ++a) {
                Xty[a] += x[a] * v;
                for (std::size_t b = 0; b < 6; ++b) XtX[a][b] += x[a] * x[b];
            }
        }
    }
    const std::vector<double> lin = solve(XtX, Xty);
    OJson table = OJson::array();
    for (int d = 1; d <= 4; ++d) {
        OJson byDist = OJson::array();
        for (std::size_t di = 0; di < nd; ++di) {
            OJson row = OJson::array();
            const int distMid = di == 0 ? 1 : std::min(20, (distBins[di - 1] + 1 + std::min(distBins[di], 20)) / 2);
            std::vector<double> val(ny), wt(ny);
            for (std::size_t yi = 0; yi < ny; ++yi) {
                const std::size_t i = (static_cast<std::size_t>(d - 1) * nd + di) * ny + yi;
                const auto x = feats(d, distMid, static_cast<int>(yi) * 5 + 3);
                double l = 0;
                for (std::size_t a = 0; a < 6; ++a) l += lin[a] * x[a];
                const double k = 25;
                val[yi] = (sum[i] + k * l) / (cnt[i] + k);
                wt[yi] = cnt[i] + k;
            }
            // expected points never fall toward their goal line: a weighted monotone fit (pool adjacent violators)
            // takes the sample noise out of thin bins
            std::vector<std::pair<double, double>> blocks; // mean, weight
            std::vector<std::size_t> len;
            for (std::size_t yi = 0; yi < ny; ++yi) {
                blocks.push_back({val[yi], wt[yi]});
                len.push_back(1);
                while (blocks.size() > 1 && blocks[blocks.size() - 2].first > blocks.back().first) {
                    auto [m1, w1] = blocks[blocks.size() - 2];
                    auto [m2, w2] = blocks.back();
                    const std::size_t n2 = len.back();
                    blocks.pop_back();
                    len.pop_back();
                    blocks.back() = {(m1 * w1 + m2 * w2) / (w1 + w2), w1 + w2};
                    len.back() += n2;
                }
            }
            for (std::size_t b = 0; b < blocks.size(); ++b)
                for (std::size_t j = 0; j < len[b]; ++j) row.push_back(std::round(blocks[b].first * 1000) / 1000);
            byDist.push_back(row);
        }
        table.push_back(byDist);
    }
    M["ep"] = OJson{{"dist", distBins}, {"yardStep", 5}, {"table", table}};
    w.analytics.models = Json::parse(M.dump());
    w.analytics.models["fitted"] = true;

    // win probability: logistic on an_wp's features (with the fitted EP)
    std::vector<std::vector<double>> X;
    std::vector<double> Y;
    std::size_t stride = 0;
    for (const auto& g : games) {
        for (const auto& r : g.plays) {
            if (!r.counted || !snap_state(r.kind) || r.down < 1) continue;
            if (++stride % 2) continue; // every other snap is plenty
            const int o = r.offense;
            const double y = g.score[static_cast<std::size_t>(o)] > g.score[static_cast<std::size_t>(1 - o)] ? 1.0 : g.score[0] == g.score[1] ? 0.5 : 0.0;
            const double d = r.score_off - r.score_def;
            const double T = r.quarter <= 4 ? (4 - r.quarter) * 900.0 + r.clock / 10.0 : r.clock / 10.0;
            const double ep = an_ep(w, r.down, r.distance, r.yardline);
            const double sc = std::sqrt(std::max(T, 1.0) / 3600.0 + 0.02);
            X.push_back({1.0, d / sc, ep / sc, (r.timeouts_off - r.timeouts_def) / sc * 0.1, o == 0 ? 1.0 : -1.0, d});
            Y.push_back(y);
        }
    }
    M["wp"] = OJson{{"b", logit_fit(X, Y, {0.0, 0.11, 0.11, 0.05, 0.05, 0.0})}, {"samples", X.size()}};
    // expected completion
    X.clear();
    Y.clear();
    for (const auto& g : games)
        for (const auto& r : g.plays) {
            if (!r.counted || r.kind != PlayKind::Pass || r.throwaway) continue;
            X.push_back({1.0, r.air_yards / 100.0, std::clamp(r.sep_throw >= 0 ? r.sep_throw / 10.0 : -1.0, -1.0, 6.0), r.pressured ? 1.0 : 0.0, r.blind ? 1.0 : 0.0,
                         r.read_step > 0 ? 1.0 : 0.0, r.time_to_throw >= 0 ? r.time_to_throw / 10.0 : 2.5});
            Y.push_back(r.completed ? 1.0 : 0.0);
        }
    {
        // the features' means by result (a check on the fit)
        std::array<std::array<double, 7>, 2> mean{};
        std::array<double, 2> n{};
        for (std::size_t i = 0; i < X.size(); ++i) {
            const std::size_t c = Y[i] > 0.5 ? 1 : 0;
            n[c] += 1;
            for (std::size_t j = 0; j < 7; ++j) mean[c][j] += X[i][j];
        }
        for (std::size_t c = 0; c < 2; ++c) {
            std::fprintf(stderr, "  xcomp %s (%.0f):", c ? "complete" : "incomplete", n[c]);
            for (std::size_t j = 0; j < 7; ++j) std::fprintf(stderr, " %.3f", n[c] > 0 ? mean[c][j] / n[c] : 0.0);
            std::fprintf(stderr, "\n");
        }
    }
    M["xcomp"] = OJson{{"b", logit_fit(X, Y, {1.2, -0.6, 0.5, -0.4, -0.6, -0.1, -0.1})}, {"samples", X.size()}};
    // field goals
    X.clear();
    Y.clear();
    for (const auto& g : games)
        for (const auto& r : g.plays)
            if (r.kind == PlayKind::FieldGoal && r.counted && r.kick_distance > 0) {
                X.push_back({1.0, r.kick_distance / 10.0});
                Y.push_back(r.made ? 1.0 : 0.0);
            }
    M["fg"] = OJson{{"b", logit_fit(X, Y, {6.0, -1.1})}, {"samples", X.size()}};
    // tables: rush yards by box x distance; YAC by air x separation at the catch; conversions; net punts
    auto shrink_table = [](std::vector<double> s, std::vector<double> c, double prior, double k) {
        for (std::size_t i = 0; i < s.size(); ++i) s[i] = std::round((s[i] + k * prior) / (c[i] + k) * 100) / 100;
        return s;
    };
    {
        std::vector<double> s(15, 0), c(15, 0);
        double all = 0, n = 0;
        for (const auto& g : games)
            for (const auto& r : g.plays)
                if (r.kind == PlayKind::Run && r.counted) {
                    const std::size_t i = static_cast<std::size_t>(std::clamp<int>(r.box - 5, 0, 4)) * 3 + (r.distance <= 2 ? 0 : r.distance <= 6 ? 1 : 2);
                    s[i] += r.yards;
                    c[i] += 1;
                    all += r.yards;
                    n += 1;
                }
        const auto t = shrink_table(s, c, n > 0 ? all / n : 4.2, 30);
        OJson tab = OJson::array();
        for (std::size_t b = 0; b < 5; ++b) tab.push_back(OJson::array({t[b * 3], t[b * 3 + 1], t[b * 3 + 2]}));
        M["xrush"] = OJson{{"table", tab}, {"samples", n}};
    }
    {
        std::vector<double> s(20, 0), c(20, 0);
        double all = 0, n = 0;
        for (const auto& g : games)
            for (const auto& r : g.plays)
                if (r.kind == PlayKind::Pass && r.counted && r.completed) {
                    const double air = r.air_yards / 10.0, sep = std::max(0.0, r.sep_catch / 10.0);
                    const std::size_t ab = air <= 0 ? 0 : air <= 5 ? 1 : air <= 10 ? 2 : air <= 15 ? 3 : 4, sb = sep < 1 ? 0 : sep < 2 ? 1 : sep < 3 ? 2 : 3;
                    s[ab * 4 + sb] += r.yac / 10.0;
                    c[ab * 4 + sb] += 1;
                    all += r.yac / 10.0;
                    n += 1;
                }
        const auto t = shrink_table(s, c, n > 0 ? all / n : 5.0, 30);
        OJson tab = OJson::array();
        for (std::size_t a = 0; a < 5; ++a) tab.push_back(OJson::array({t[a * 4], t[a * 4 + 1], t[a * 4 + 2], t[a * 4 + 3]}));
        M["xyac"] = OJson{{"table", tab}, {"samples", n}};
    }
    {
        std::vector<double> s(15, 0), c(15, 0);
        for (const auto& g : games)
            for (const auto& r : g.plays)
                if (scrimmage(r.kind) && r.counted && (r.down == 3 || r.down == 4)) {
                    const std::size_t i = static_cast<std::size_t>(std::clamp<int>(r.distance, 1, 15) - 1);
                    s[i] += (r.first_down || (r.touchdown && !r.turnover)) ? 1 : 0;
                    c[i] += 1;
                }
        OJson conv = OJson::array();
        double prev = 1.0;
        for (std::size_t i = 0; i < 15; ++i) {
            const double prior = std::clamp(0.68 - 0.04 * static_cast<double>(i), 0.1, 0.9);
            double v = (s[i] + 20 * prior) / (c[i] + 20);
            v = std::min(v, prev); // longer never converts more often
            prev = v;
            conv.push_back(std::round(v * 1000) / 1000);
        }
        M["convert"] = conv;
    }
    {
        std::vector<double> s(20, 0), c(20, 0);
        double all = 0, n = 0;
        for (const auto& g : games)
            for (const auto& r : g.plays)
                if (r.kind == PlayKind::Punt && r.counted && !r.blocked) {
                    const std::size_t i = static_cast<std::size_t>(std::clamp((r.yardline - 1) / 5, 0, 19));
                    s[i] += r.kick_net;
                    c[i] += 1;
                    all += r.kick_net;
                    n += 1;
                }
        M["puntNet"] = shrink_table(s, c, n > 0 ? all / n : 40.0, 15);
    }
    double xpN = 0, xpM = 0, twoN = 0, twoM = 0;
    for (const auto& g : games)
        for (const auto& r : g.plays) {
            if (r.kind == PlayKind::ExtraPoint) { xpN += 1; xpM += r.made; }
            if (r.kind == PlayKind::TwoPoint) { twoN += 1; twoM += r.made; }
        }
    M["xp"] = xpN > 0 ? std::round(xpM / xpN * 1000) / 1000 : 0.94;
    M["two"] = twoN > 5 ? std::round((twoM + 10 * 0.48) / (twoN + 10) * 1000) / 1000 : 0.48;
    // points per win: wins over .500 against point differential, team-seasons (regular season)
    std::map<std::pair<int, std::string>, std::array<double, 3>> ts; // wins, games, diff
    for (const auto& g : games) {
        if (g.playoff) continue;
        for (std::size_t s = 0; s < 2; ++s) {
            auto& x = ts[{g.season, g.team[s]}];
            x[0] += g.score[s] > g.score[1 - s] ? 1.0 : g.score[s] == g.score[1 - s] ? 0.5 : 0.0;
            x[1] += 1;
            x[2] += g.score[s] - g.score[1 - s];
        }
    }
    double sxy = 0, sxx = 0;
    for (const auto& [k, x] : ts) {
        sxy += x[2] * (x[0] - x[1] / 2);
        sxx += x[2] * x[2];
    }
    M["pointsPerWin"] = sxy > 0 ? std::round(sxx / sxy * 10) / 10 : 36.0;
    return M;
}

// ---- the soak's rows
struct Row {
    std::string area, name;
    double value = 0, lo = 0, hi = 0;
    bool check = true;
    std::string note;
    bool ok() const { return !check || (value >= lo && value <= hi); }
};

std::string fmt_row(const Row& r)
{
    std::ostringstream o;
    o << "| " << r.area << " | " << r.name << " | " << f2(r.value) << " | " << (r.check ? f2(r.lo) + "-" + f2(r.hi) : std::string("-")) << " | "
      << (r.check ? (r.ok() ? "ok" : "**FAIL**") : "report") << " |" << (r.note.empty() ? "" : " " + r.note) << "\n";
    return o.str();
}

// a metric's value on counts (player or team)
MetricValue value_on(const World& w, const MetricDef& m, const PCounts* pc, const TCounts* tc, const std::string& id, int season, int half)
{
    if (m.team) return an_team_metric(w, m, *tc, id, season, half);
    if (m.id == "war" || m.id == "surplus") { // per credited play (a half has no WAR or surplus of its own)
        MetricValue v;
        v.sample = at(*pc, PC::credit_plays);
        if (v.sample <= 0) return v;
        v.has = true;
        v.qualified = v.sample >= m.threshold;
        v.value = (at(*pc, PC::epa_credit) + at(*pc, PC::grade_sum)) / v.sample;
        return v;
    }
    return an_player_metric(w, m, *pc, id, season);
}

} // namespace

int main(int argc, char** argv)
{
    std::string data = FMGMT_DATA_DIR, config = "default-32", out = "docs/reports", modelsOut, simCommit = "unknown";
    std::uint64_t seed = 2027;
    int fit = 0, soak = 0;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        auto next = [&]() { return i + 1 < argc ? std::string(argv[++i]) : std::string(); };
        if (a == "--data") data = next();
        else if (a == "--config") config = next();
        else if (a == "--seed") seed = std::strtoull(next().c_str(), nullptr, 10);
        else if (a == "--fit") fit = std::atoi(next().c_str());
        else if (a == "--soak") soak = std::atoi(next().c_str());
        else if (a == "--out") out = next();
        else if (a == "--models-out") modelsOut = next();
        else if (a == "--sim-commit") simCommit = next();
        else {
            std::fprintf(stderr, "anfit: unknown option %s\n", a.c_str());
            return 2;
        }
    }
    if (modelsOut.empty()) modelsOut = data + "/analytics/models.json";
    if (fit > 0) {
        Run R;
        play_seasons(R, data, config, seed, fit, {});
        World& w = R.f->w();
        OJson M = fit_models(w, R.games);
        long long plays = 0;
        for (const auto& g : R.games) plays += static_cast<long long>(g.plays.size());
        OJson outJ = OJson::object();
        outJ["fitted"] = true;
        outJ["fittedFrom"] = "sim " + simCommit;
        outJ["note"] = "Fitted by tools/analytics (anfit --fit " + std::to_string(fit) + ") from the sim's play records: " + config + ", seed " + std::to_string(seed) +
                       ". Refit whenever the sim is retuned.";
        outJ["seasons"] = fit;
        outJ["games"] = R.games.size();
        outJ["plays"] = plays;
        for (auto it = M.begin(); it != M.end(); ++it) outJ[it.key()] = it.value();
        std::ofstream f(modelsOut);
        f << outJ.dump(1) << "\n";
        std::printf("fitted %zu games, %lld plays in %.0f s -> %s\n", R.games.size(), plays, R.seconds, modelsOut.c_str());
        std::printf("  EP 1st and 10 at own 25: %.2f, at their 20: %.2f; points per win %.1f; xp %.3f, two %.3f\n", an_ep(w, 1, 10, 25), an_ep(w, 1, 10, 80),
                    outJ["pointsPerWin"].get<double>(), outJ["xp"].get<double>(), outJ["two"].get<double>());
        return 0;
    }
    if (soak <= 0) {
        std::fprintf(stderr, "anfit: give --fit S or --soak S\n");
        return 2;
    }

    // ---- the soak
    std::vector<Row> rows;
    std::vector<std::pair<double, double>> reports;  // a report's director quality, its tidbit count
    std::vector<std::pair<double, double>> luckReads; // a Luck tidbit's director quality, 1 = read as skill
    std::array<double, 4> gap{}; // lucky: signal old - analytics, n; unlucky: same, n
    double newsAnalytics = 0, newsHot = 0, weeks = 0, hcRows = 0, agree = 0, fourth = 0;
    std::size_t news0 = 0;
    auto atEnd = [&](Run& R, int season) {
        World& w = R.f->w();
        // tidbits by the director's quality (this season's reports)
        std::map<std::string, std::pair<double, int>> per; // report key -> quality, count
        for (const auto& t : w.analytics.tidbits) {
            if (t.season != season || t.quality < 0) continue;
            auto& x = per[t.team + "|" + t.where + "|" + std::to_string(t.week)];
            x.first = t.quality;
            x.second++;
            const int mi = an_metric_index(w, t.metric);
            if (mi >= 0 && w.analytics.defs[static_cast<std::size_t>(mi)].band == "Luck") luckReads.push_back({t.quality, t.luckRead ? 1.0 : 0.0});
        }
        for (const auto& [k, x] : per) reports.push_back({x.first, static_cast<double>(x.second)});
        // the writer and the hot takes this season
        for (std::size_t i = news0; i < w.news.size(); ++i) {
            newsAnalytics += w.news[i].kind == "analytics";
            newsHot += w.news[i].kind == "hot_take";
        }
        news0 = w.news.size();
        weeks += static_cast<double>(w.year.weekGames.size());
        // the decision review
        if (const auto ts = R.teams.find(season); ts != R.teams.end())
            for (const auto& [id, t] : ts->second) {
                hcRows += !t.headCoach.empty();
                agree += at(t.c, TC::fourth_agree);
                fourth += at(t.c, TC::fourth_n);
            }
        // B9: lucky and unlucky seasons, the analytics GM's signal against the old-school GM's
        std::string an, old;
        double hi = -1, lo = 99;
        for (const auto& t : w.L.teams) {
            const double s = w.teams.at(t.id).philosophy.get("analytics");
            if (s > hi) { hi = s; an = t.id; }
            if (s < lo) { lo = s; old = t.id; }
        }
        const auto sp = R.players.find(season);
        if (sp == R.players.end()) return;
        for (const auto& [id, ps] : sp->second) {
            const Player* p = w.player(id);
            if (!p) continue;
            // the Luck metrics of his group, as percentiles (high = good) this season
            double luck = 0;
            int n = 0;
            const auto pc = w.analytics.now.season == season ? w.analytics.now.pct.find(id) : w.analytics.now.pct.end();
            if (pc == w.analytics.now.pct.end()) continue;
            for (std::size_t mi = 0; mi < w.analytics.defs.size(); ++mi)
                if (w.analytics.defs[mi].band == "Luck" && !w.analytics.defs[mi].team && pc->second[mi] >= 0) {
                    luck += pc->second[mi];
                    ++n;
                }
            if (n == 0) continue;
            luck /= n;
            double box = 0, skill = 0;
            if (!analytics_signals(w, *p, season, box, skill)) continue;
            const double aA = std::clamp((hi - 1) / 19.0, 0.0, 1.0), aO = std::clamp((lo - 1) / 19.0, 0.0, 1.0);
            const double sA = (1 - aA) * box + aA * skill, sO = (1 - aO) * box + aO * skill;
            if (luck >= 75) { gap[0] += sO - sA; gap[1] += 1; }
            if (luck <= 25) { gap[2] += sO - sA; gap[3] += 1; }
        }
    };
    Run R;
    play_seasons(R, data, config, seed, soak, atEnd);
    World& w = R.f->w();

    // plays per game, EPA, the models' calibration on the soak's own games
    double plays = 0, epaSum = 0, epaN = 0, comp = 0, xcomp = 0, passN = 0, ryoe = 0, runN = 0;
    std::vector<std::array<double, 2>> wpBins(10, {0.0, 0.0});
    std::vector<double> wpCount(10, 0.0);
    for (const auto& g : R.games) {
        plays += static_cast<double>(g.plays.size());
        const auto e = analytics_play_epa(w, g.plays);
        for (std::size_t i = 0; i < g.plays.size(); ++i) {
            const PlayRecord& r = g.plays[i];
            if (!r.counted) continue;
            if (scrimmage(r.kind)) { epaSum += e[i]; epaN += 1; }
            if (r.kind == PlayKind::Pass && !r.throwaway) {
                comp += r.completed;
                xcomp += an_xcomp(w, r.air_yards / 10.0, r.sep_throw >= 0 ? r.sep_throw / 10.0 : -1.0, r.pressured, r.blind, r.read_step, r.time_to_throw >= 0 ? r.time_to_throw / 10.0 : 2.5);
                passN += 1;
            }
            if (r.kind == PlayKind::Run) { ryoe += r.yards - an_xrush(w, r.box, r.distance, r.yardline); runN += 1; }
            if (snap_state(r.kind) && r.down >= 1 && r.quarter <= 4) {
                AnSituation s;
                s.quarter = r.quarter; s.clock = r.clock; s.down = r.down; s.distance = std::max<int>(1, r.distance); s.yardline = std::clamp<int>(r.yardline, 1, 99);
                s.scoreOff = r.score_off; s.scoreDef = r.score_def; s.toOff = r.timeouts_off; s.toDef = r.timeouts_def; s.offHome = r.offense == 0;
                const double p = an_wp(w, s);
                const std::size_t b = static_cast<std::size_t>(std::clamp(static_cast<int>(p * 10), 0, 9));
                const int o = r.offense;
                wpBins[b][0] += p;
                wpBins[b][1] += g.score[static_cast<std::size_t>(o)] > g.score[static_cast<std::size_t>(1 - o)] ? 1.0 : g.score[0] == g.score[1] ? 0.5 : 0.0;
                wpCount[b] += 1;
            }
        }
    }
    const double nGames = static_cast<double>(R.games.size());
    double wpErr = 0;
    for (std::size_t b = 0; b < 10; ++b)
        if (wpCount[b] > 200) wpErr = std::max(wpErr, std::fabs(wpBins[b][0] - wpBins[b][1]) / wpCount[b]);
    rows.push_back({"models", "Models fitted from the sim (1 = yes)", an_models_fitted(w) ? 1.0 : 0.0, 1, 1});
    rows.push_back({"plays", "Play records a game", plays / std::max(1.0, nGames), 140, 230});
    rows.push_back({"models", "Expected points, 1st and 10 at your own 25", an_ep(w, 1, 10, 25), 0.0, 1.6});
    rows.push_back({"models", "Expected points, 1st and 10 at their 20", an_ep(w, 1, 10, 80), 3.0, 5.5});
    rows.push_back({"models", "League EPA a scrimmage play", epaN > 0 ? epaSum / epaN : 0, -0.10, 0.10});
    rows.push_back({"models", "Win probability: worst decile's miss (predicted vs won)", wpErr, 0.0, 0.08});
    rows.push_back({"models", "Completion % over expected, the league (points)", passN > 0 ? (comp - xcomp) / passN * 100 : 0, -2.0, 2.0});
    rows.push_back({"models", "Rush yards over expected a carry, the league", runN > 0 ? ryoe / runN : 0, -0.4, 0.4});

    // percentiles, cards, WAR against wins (the last season)
    const int last = R.seasons.back();
    int qbs = 0, rostered = 0, carded = 0;
    const auto lp = R.players.find(last);
    if (lp != R.players.end()) {
        const int mi = an_metric_index(w, "epa_db");
        for (const auto& [id, ps] : lp->second) {
            if (at(ps.c, PC::snaps) > 0) {
                ++rostered;
                carded += w.analytics.now.val.count(id) > 0 || !analytics_player_card(w, id).empty();
            }
            if (mi >= 0 && an_group_of(w, id) == "QB" && at(ps.c, PC::dropbacks) >= w.analytics.defs[static_cast<std::size_t>(mi)].threshold) ++qbs;
        }
    }
    const double nTeams = static_cast<double>(w.L.teams.size());
    rows.push_back({"percentiles", "Qualified quarterbacks (dropbacks) a club, the last season", static_cast<double>(qbs) / nTeams, 0.8, 1.4});
    rows.push_back({"cards", "Players who played with an analytics card (%)", rostered ? 100.0 * carded / rostered : 0, 99.9, 100.1});
    // team WAR (summed over each club's players) against its wins, every season
    std::vector<double> warSum, wins;
    for (const int s : R.seasons) {
        analytics_war(w, s);
        const auto ps = R.players.find(s);
        const auto ts = R.teams.find(s);
        if (ps == R.players.end() || ts == R.teams.end()) continue;
        std::map<std::string, double> tw;
        // WAR from the snapshot (the live store may have pruned nothing: WAR reads counts only)
        for (const auto& [id, x] : ps->second) tw[x.team] += an_war(w, id, s);
        for (const auto& [id, t] : ts->second) {
            warSum.push_back(tw[id]);
            wins.push_back(at(t.c, TC::wins) + 0.5 * at(t.c, TC::ties));
        }
    }
    rows.push_back({"WAR", "Team WAR against wins (correlation)", pearson(warSum, wins), 0.5, 1.0});
    double topQb = 0;
    if (lp != R.players.end())
        for (const auto& [id, ps] : lp->second)
            if (an_group_of(w, id) == "QB") topQb = std::max(topQb, an_war(w, id, last));
    rows.push_back({"WAR", "The best quarterback's WAR, the last season", topQb, 1.5, 8.0});
    // D3 surplus value, the last season (the live contracts): the price of a win, team surplus against wins, and
    // productive rookie deals against the richest contracts
    {
        analytics_war(w, last);
        analytics_surplus(w, last);
        const double price = an_win_price(w, last);
        rows.push_back({"surplus", "Price of a win, the last season (% of that season's cap; placeholder band)", 100.0 * price / std::max(1.0, static_cast<double>(league_cap(w, last))), 6, 25, true, "$" + f2(price / 1e6) + "M"});
        std::vector<double> sur, tw;
        double league = 0;
        if (const auto ts = R.teams.find(last); ts != R.teams.end())
            for (const auto& [id, t] : ts->second) {
                const AnTeamSurplus x = an_team_surplus(w, id, last);
                sur.push_back(x.total);
                tw.push_back(at(t.c, TC::wins) + 0.5 * at(t.c, TC::ties));
                league += x.total;
            }
        rows.push_back({"surplus", "Team surplus against wins (correlation)", pearson(sur, tw), 0.3, 1.0});
        rows.push_back({"surplus", "League's total surplus, the last season ($M; the minimum-salary part of every cap hit, below zero)", league / 1e6, 0, 0, false});
        double rookie = 0, rich = 0;
        int nr = 0, nrich = 0;
        std::vector<std::pair<double, std::string>> hits;
        for (const auto& [id, c] : w.contracts) {
            const Player* p = w.player(id);
            if (!p || p->teamId != c.teamId || !w.analytics.surplus[last].count(id)) continue;
            hits.emplace_back(static_cast<double>(cap_hit(w, c, last)), id);
            if ((c.kind == "rookie" || c.kind == "udfa") && an_war(w, id, last) > 0.3) { rookie += an_surplus(w, id, last); ++nr; }
        }
        std::sort(hits.rbegin(), hits.rend());
        for (std::size_t i = 0; i < 40 && i < hits.size(); ++i) { rich += an_surplus(w, hits[i].second, last); ++nrich; }
        rows.push_back({"surplus", "Productive rookie deals' mean surplus less the 40 richest contracts' ($M)", nr && nrich ? (rookie / nr - rich / nrich) / 1e6 : 0.0, 0.0, 1e9});
    }
    // tidbits by the director's quality: the bottom and top thirds of the reports
    auto thirds = [](std::vector<std::pair<double, double>> v, double& lo, double& hi, double& qLo, double& qHi) {
        std::sort(v.begin(), v.end());
        lo = hi = qLo = qHi = 0;
        const std::size_t k = v.size() / 3;
        if (k == 0) return false;
        for (std::size_t i = 0; i < k; ++i) { lo += v[i].second; qLo += v[i].first; hi += v[v.size() - 1 - i].second; qHi += v[v.size() - 1 - i].first; }
        lo /= static_cast<double>(k); hi /= static_cast<double>(k); qLo /= static_cast<double>(k); qHi /= static_cast<double>(k);
        return true;
    };
    double lo = 0, hi = 0, qLo = 0, qHi = 0;
    if (thirds(reports, lo, hi, qLo, qHi)) {
        rows.push_back({"tidbits", "Tidbits a report, the weakest third of directors (quality " + f2(qLo) + ")", lo, 0, 0, false});
        rows.push_back({"tidbits", "Tidbits a report, the best third (quality " + f2(qHi) + ")", hi, 0, 0, false});
        rows.push_back({"tidbits", "Tidbits a report per unit of director quality (best third against weakest)", qHi > qLo ? (hi - lo) / (qHi - qLo) : 0, 1.5, 4.5});
    }
    if (thirds(luckReads, lo, hi, qLo, qHi)) {
        rows.push_back({"tidbits", "Luck tidbits read as skill (%), the weakest third (quality " + f2(qLo) + ")", lo * 100, 0, 0, false});
        rows.push_back({"tidbits", "Luck tidbits read as skill (%), the best third (quality " + f2(qHi) + ")", hi * 100, 0, 0, false});
        rows.push_back({"tidbits", "Luck misreads saved per unit of director quality (points)", qHi > qLo ? (lo - hi) * 100 / (qHi - qLo) : 0, 20.0, 100.0});
    }
    rows.push_back({"valuation", "Lucky seasons: old-school signal over the analytics GM's", gap[1] > 0 ? gap[0] / gap[1] : 0, 0.02, 2.0, true, "(" + f2(gap[1], 0) + " player-seasons)"});
    rows.push_back({"valuation", "Unlucky seasons: old-school signal over the analytics GM's", gap[3] > 0 ? gap[2] / gap[3] : 0, -2.0, -0.02, true, "(" + f2(gap[3], 0) + " player-seasons)"});
    rows.push_back({"decisions", "Clubs with a decision review (share of clubs), a season", hcRows / static_cast<double>(R.seasons.size()) / nTeams, 0.999, 1.001});
    rows.push_back({"decisions", "4th-down calls the model agrees with (%)", fourth > 0 ? agree / fourth * 100 : 0, 40, 95});
    rows.push_back({"writer", "Analytics writer's tidbits a week", weeks > 0 ? newsAnalytics / weeks : 0, 0.9, 2.1});
    rows.push_back({"writer", "Hot takes a week", weeks > 0 ? newsHot / weeks : 0, 0.5, 1.1});
    // the save cost: the store's size now (this and last season with logs and halves, older seasons without)
    double bytes = 0;
    for (const auto& [s, m] : w.analytics.players)
        for (const auto& [id, p] : m) bytes += sizeof(AnPlayerSeason) + id.size() + p.half.size() * sizeof(PCounts) + p.log.size() * sizeof(AnGameRow);
    for (const auto& [s, m] : w.analytics.teams)
        for (const auto& [id, t] : m) bytes += sizeof(AnTeamSeason) + t.half.size() * sizeof(TCounts) + t.log.size() * sizeof(AnTeamGame) + t.splits.size() * 48.0;
    rows.push_back({"save", "Analytics store in memory (MB, " + std::to_string(R.seasons.size()) + " seasons)", bytes / 1e6, 0, 0, false});
    rows.push_back({"save", "Play records kept (MB; the current and last season)", 2.0 * static_cast<double>(sizeof(PlayRecord)) * plays / std::max(1.0, static_cast<double>(R.seasons.size())) / 1e6, 0, 0, false});

    // ---- B4 the stabilization harness
    std::ostringstream st;
    st << "# Analytics: how stable each metric is (#14 B4)\n\n";
    st << "_Generated by `tools/analytics` (`anfit --soak " << soak << "`): " << config << ", seed " << seed << ", " << R.seasons.size()
       << " seasons, every game played by the sim (fast mode). Models: " << w.analytics.models.value("fittedFrom", "placeholder") << "._\n\n";
    st << "For each metric: the **split-half** correlation (a season's odd games against its even games, players at or above half the threshold "
          "in both halves), the **year-to-year** correlation (the same player qualified in back-to-back seasons, same position group), the "
          "band they point to (year-to-year 0.40+ Skill, 0.20-0.40 Production, under 0.20 Luck) and the **sample for reliability 0.5** "
          "(Spearman-Brown from the split half). The catalogue's band and threshold are placeholders until Rob has seen this table.\n\n";
    st << "| Metric | Group | Catalogue band | Split-half r (n) | Year-to-year r (n) | Measured band | Sample unit | Threshold now | Sample for 0.5 |\n|---|---|---|---|---|---|---|---|---|\n";
    OJson stab = OJson::array();
    for (const MetricDef& m : w.analytics.defs) {
        std::vector<double> a, b, y1, y2;
        double halfSample = 0;
        if (m.team) {
            for (const auto& [s, ts] : R.teams)
                for (const auto& [id, t] : ts) {
                    if (t.half.size() < 2) continue;
                    const MetricValue x0 = value_on(w, m, nullptr, &t.half[0], id, s, 0), x1 = value_on(w, m, nullptr, &t.half[1], id, s, 1);
                    if (x0.has && x1.has && x0.sample >= m.threshold / 2 && x1.sample >= m.threshold / 2) {
                        a.push_back(x0.value);
                        b.push_back(x1.value);
                        halfSample += (x0.sample + x1.sample) / 2;
                    }
                    const auto nx = R.teams.find(s + 1);
                    if (nx != R.teams.end() && nx->second.count(id)) {
                        const MetricValue v0 = value_on(w, m, nullptr, &t.c, id, s, -1), v1 = value_on(w, m, nullptr, &nx->second.at(id).c, id, s + 1, -1);
                        if (v0.qualified && v1.qualified) { y1.push_back(v0.value); y2.push_back(v1.value); }
                    }
                }
        } else {
            for (const auto& [s, ps] : R.players)
                for (const auto& [id, p] : ps) {
                    const std::string g = an_group_of(w, id);
                    if (g.empty() || std::find(m.who.begin(), m.who.end(), g) == m.who.end()) continue;
                    if (p.half.size() >= 2) {
                        const MetricValue x0 = value_on(w, m, &p.half[0], nullptr, id, s, 0), x1 = value_on(w, m, &p.half[1], nullptr, id, s, 1);
                        if (x0.has && x1.has && x0.sample >= m.threshold / 2 && x1.sample >= m.threshold / 2) {
                            a.push_back(x0.value);
                            b.push_back(x1.value);
                            halfSample += (x0.sample + x1.sample) / 2;
                        }
                    }
                    const auto nx = R.players.find(s + 1);
                    if (nx != R.players.end())
                        if (const auto q = nx->second.find(id); q != nx->second.end()) {
                            const MetricValue v0 = value_on(w, m, &p.c, nullptr, id, s, -1), v1 = value_on(w, m, &q->second.c, nullptr, id, s + 1, -1);
                            if (v0.qualified && v1.qualified) { y1.push_back(v0.value); y2.push_back(v1.value); }
                        }
                }
        }
        const double rh = pearson(a, b), ry = pearson(y1, y2);
        const double nh = a.empty() ? 0 : halfSample / static_cast<double>(a.size());
        const double need = rh > 0.01 ? nh * (1 - rh) / rh : -1;
        const std::string band = y1.size() < 10 ? "-" : ry >= 0.40 ? "Skill" : ry >= 0.20 ? "Production" : "Luck";
        st << "| " << m.name << " | " << m.group << " | " << m.band << " | " << f2(rh) << " (" << a.size() << ") | " << f2(ry) << " (" << y1.size() << ") | " << band
           << (band != "-" && band != m.band ? " (differs)" : "") << " | " << m.sample << " | " << f2(m.threshold, 0) << " | " << (need < 0 ? std::string("never") : f2(need, 0)) << " |\n";
        stab.push_back(OJson{{"metric", m.id}, {"band", m.band}, {"splitHalf", rh}, {"splitN", a.size()}, {"yearToYear", ry}, {"yearN", y1.size()}, {"measured", band}, {"sampleFor05", need}});
    }
    // WAR's range: the spread between the two halves' WAR (each half's credit over its own plays at the same
    // replacement level), as one season's error
    {
        std::vector<double> diff;
        const double ppw = std::max(1.0, an_points_per_win(w));
        for (const auto& [s, ps] : R.players) {
            std::map<std::string, std::vector<double>> perPlay;
            for (const auto& [id, p] : ps)
                if (at(p.c, PC::credit_plays) >= 200) perPlay[an_group_of(w, id)].push_back((at(p.c, PC::epa_credit) + at(p.c, PC::grade_sum)) / at(p.c, PC::credit_plays));
            std::map<std::string, double> rep;
            for (auto& [g, v] : perPlay) {
                std::sort(v.begin(), v.end());
                rep[g] = v[static_cast<std::size_t>(0.2 * static_cast<double>(v.size()))];
            }
            for (const auto& [id, p] : ps) {
                if (p.half.size() < 2 || at(p.c, PC::credit_plays) < 200) continue;
                const double r0 = rep[an_group_of(w, id)];
                auto war = [&](const PCounts& c) { return (at(c, PC::epa_credit) + at(c, PC::grade_sum) - r0 * at(c, PC::credit_plays)) / ppw; };
                diff.push_back(war(p.half[0]) - war(p.half[1]));
            }
        }
        double m = 0, v = 0;
        for (double d : diff) m += d;
        m /= std::max<std::size_t>(1, diff.size());
        for (double d : diff) v += (d - m) * (d - m);
        const double sd = diff.size() > 1 ? std::sqrt(v / static_cast<double>(diff.size() - 1)) : 0;
        st << "\n**WAR's range:** the halves' WAR differ by " << f2(sd) << " wins (sd, " << diff.size()
           << " player-seasons), so one season's WAR is good to about +-" << f2(sd) << " (shipped: +-" << f2(an_war_range(w)) << ", data/analytics/analytics.json war.range).\n";
        rows.push_back({"WAR", "WAR's measured range (+- wins; the shipped range is " + f2(an_war_range(w)) + ")", sd, 0, 0, false});
    }

    // ---- write
    std::ostringstream o;
    int fails = 0;
    o << "# Analytics soak (#14 Part B)\n\n_Generated by `tools/analytics` (`anfit --soak " << soak << "`): " << config << ", seed " << seed << ", "
      << R.seasons.size() << " seasons, " << R.games.size() << " games played by the sim in " << f2(R.seconds, 0) << " s. Models: "
      << w.analytics.models.value("fittedFrom", "placeholder") << "._\n\n| Area | Row | Value | Target | | |\n|---|---|---|---|---|---|\n";
    for (const auto& r : rows) {
        o << fmt_row(r);
        fails += !r.ok();
    }
    const OJson ex = export_analytics(w);
    o << "\n" << fails << " FAIL\n\n## The last season's decision review\n\n| Club | Head coach | 4th downs | Went for it | The model said go | Agreed | WP lost |\n|---|---|---|---|---|---|---|\n";
    for (const auto& d : ex["decisionReview"])
        o << "| " << d["team"].get<std::string>() << " | " << d["headCoach"].get<std::string>() << " | " << d["fourthDowns"].get<double>() << " | " << d["wentFor"].get<double>()
          << " | " << d["modelSaidGo"].get<double>() << " | " << d["agreed"].get<double>() << " | " << f2(d["wpLost"].get<double>()) << " |\n";
    o << "\n## A sample of the last tidbits\n\n";
    for (const auto& x : ex["recentTidbits"])
        o << "- week " << x[0].get<int>() << ", " << (x[1].get<std::string>().empty() ? std::string("the writer") : x[1].get<std::string>()) << " (" << x[2].get<std::string>() << ", "
          << x[3].get<std::string>() << "): " << x[4].get<std::string>() << "\n";
    o << "\nLeaders and the metric table: `analytics-export.json`.\n";
    std::filesystem::create_directories(out);
    {
        std::ofstream f(out + "/analytics-export.json");
        f << ex.dump(1) << "\n";
    }
    {
        std::ofstream f(out + "/analytics-soak.md");
        f << o.str();
        std::ofstream g(out + "/analytics-stability.md");
        g << st.str();
        std::ofstream h(out + "/analytics-stability.json");
        h << stab.dump(1) << "\n";
    }
    for (const auto& r : rows) std::printf("%s", fmt_row(r).c_str());
    std::printf("%d FAIL (%zu games, %.0f s) -> %s/analytics-soak.md, analytics-stability.md\n", fails, R.games.size(), R.seconds, out.c_str());
    return fails ? 1 : 0;
}
