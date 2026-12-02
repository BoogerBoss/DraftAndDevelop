#include "footballmgmt/schedule.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <set>
#include <tuple>

namespace fmgmt {

namespace {

struct Pairing {
    int home, away;
    std::string kind;
};

// ------------------------------------------------------------------ pairings: rotation formula
std::vector<Pairing> rotation_pairings(const League& L, int season, const std::map<std::string, int>& lastFinish, Rng& rng)
{
    const int y = season - L.firstSeason;
    const int ym = ((y % 12) + 12) % 12;
    std::vector<Pairing> out;
    auto idx = [&](const std::string& id) { return L.team_index(id); };
    // division teams by conference / division position
    const auto& c0 = L.conferences[0];
    const auto& c1 = L.conferences[1];
    auto divTeams = [&](const Conference& c, int d) -> const std::vector<std::string>& { return L.division(c.divisions[static_cast<std::size_t>(d)]).teams; };

    // finish rank per team (1..4): last season, or a seeded random order
    std::map<std::string, int> rank = lastFinish;
    for (const auto& div : L.divisions) {
        bool have = true;
        for (const auto& t : div.teams) have = have && rank.count(t);
        if (!have) {
            std::vector<std::string> order = div.teams;
            rng.shuffle(order);
            for (int i = 0; i < static_cast<int>(order.size()); ++i) rank[order[static_cast<std::size_t>(i)]] = i + 1;
        }
    }

    for (const auto& part : L.schedule.formula.at("parts")) {
        const std::string type = part.at("type").get<std::string>();
        if (type == "division") {
            const int times = part.value("times", 2);
            for (const auto& div : L.divisions)
                for (std::size_t i = 0; i < div.teams.size(); ++i)
                    for (std::size_t j = i + 1; j < div.teams.size(); ++j)
                        for (int k = 0; k < times; ++k) {
                            const bool iHome = (k % 2 == 0) == ((i + j + static_cast<std::size_t>(ym)) % 2 == 0);
                            out.push_back({iHome ? idx(div.teams[i]) : idx(div.teams[j]), iHome ? idx(div.teams[j]) : idx(div.teams[i]), "division"});
                        }
        } else if (type == "conference_rotation") {
            const int k = ym % part.value("cycleYears", 3);
            for (const Conference* c : {&c0, &c1}) {
                for (int d = 0; d < 4; ++d) {
                    const int partner = k == 0 ? (d ^ 1) : k == 1 ? (d ^ 2) : 3 - d;
                    if (partner < d) continue;
                    const auto& A = divTeams(*c, d);
                    const auto& B = divTeams(*c, partner);
                    for (std::size_t i = 0; i < A.size(); ++i)
                        for (std::size_t j = 0; j < B.size(); ++j) {
                            const bool aHome = (i + j + static_cast<std::size_t>(ym)) % 2 == 0;
                            out.push_back({aHome ? idx(A[i]) : idx(B[j]), aHome ? idx(B[j]) : idx(A[i]), "conference_rotation"});
                        }
                }
            }
        } else if (type == "interconference_rotation") {
            const int cyc = part.value("cycleYears", 4);
            for (int d = 0; d < 4; ++d) {
                const int e = (d + ym % cyc) % 4;
                const auto& A = divTeams(c0, d);
                const auto& B = divTeams(c1, e);
                for (std::size_t i = 0; i < A.size(); ++i)
                    for (std::size_t j = 0; j < B.size(); ++j) {
                        const bool aHome = (i + j + static_cast<std::size_t>(ym) + 1) % 2 == 0;
                        out.push_back({aHome ? idx(A[i]) : idx(B[j]), aHome ? idx(B[j]) : idx(A[i]), "interconference_rotation"});
                    }
            }
        } else if (type == "same_place") {
            // The conference rotation pairs divisions (0 with p0, a with b); the remaining division pairs
            // form a 4-cycle 0 - a - p0 - b - 0. Each team plays the same-rank team of both neighbours,
            // hosting one and visiting the other; direction flips every year.
            int k = 0;
            for (const auto& q : L.schedule.formula.at("parts"))
                if (q.at("type") == "conference_rotation") k = ym % q.value("cycleYears", 3);
            const int p0 = k == 0 ? 1 : k == 1 ? 2 : 3;
            std::vector<int> others;
            for (int d = 1; d < 4; ++d)
                if (d != p0) others.push_back(d);
            const int cycle[4] = {0, others[0], p0, others[1]};
            for (const Conference* c : {&c0, &c1}) {
                for (int i = 0; i < 4; ++i) {
                    int from = cycle[i], to = cycle[(i + 1) % 4];
                    if (ym % 2 == 1) std::swap(from, to);
                    for (const auto& th : divTeams(*c, from))
                        for (const auto& ta : divTeams(*c, to))
                            if (rank[th] == rank[ta]) out.push_back({idx(th), idx(ta), "same_place"});
                }
            }
        } else {
            throw DataError("schedule formula: unknown part type '" + type + "'");
        }
    }
    return out;
}

// ------------------------------------------------------------------ pairings: balanced fallback
std::vector<Pairing> balanced_pairings(const League& L, Rng& rng)
{
    const int n = L.team_count();
    const int G = L.rules.leagueAndCap.seasonGames;
    std::vector<int> need(static_cast<std::size_t>(n), G);
    std::vector<std::vector<int>> cnt(static_cast<std::size_t>(n), std::vector<int>(static_cast<std::size_t>(n), 0));
    auto at = [](auto& v, int i) -> auto& { return v[static_cast<std::size_t>(i)]; };

    // Division opponents twice (or as many as the season allows).
    for (const auto& div : L.divisions) {
        const int mates = static_cast<int>(div.teams.size()) - 1;
        const int times = mates * 2 <= G ? 2 : 1;
        for (std::size_t i = 0; i < div.teams.size(); ++i)
            for (std::size_t j = i + 1; j < div.teams.size(); ++j) {
                const int a = L.team_index(div.teams[i]), b = L.team_index(div.teams[j]);
                at(at(cnt, a), b) += times;
                at(at(cnt, b), a) += times;
                at(need, a) -= times;
                at(need, b) -= times;
            }
    }
    int total = 0;
    for (int x : need) total += x;
    if (total % 2 != 0) throw DataError("balanced schedule: the league's total games is odd (teams x games must be even)");

    // Fill the rest: the team with the most games left picks the opponent it has played least.
    for (int attempt = 0; attempt < 400; ++attempt) {
        auto c = cnt;
        auto nd = need;
        bool ok = true;
        for (;;) {
            int best = -1;
            for (int i = 0; i < n; ++i)
                if (at(nd, i) > 0 && (best < 0 || at(nd, i) > at(nd, best) || (at(nd, i) == at(nd, best) && rng.chance(0.5)))) best = i;
            if (best < 0) break;
            std::vector<int> cands;
            int bestCount = 1 << 30;
            for (int pass = 0; pass < 2 && cands.empty(); ++pass) {
                for (int j = 0; j < n; ++j) {
                    if (j == best || at(nd, j) <= 0) continue;
                    if (pass == 0 && L.same_division(L.teams[static_cast<std::size_t>(best)].id, L.teams[static_cast<std::size_t>(j)].id)) continue;
                    const int v = at(at(c, best), j) * 100 - at(nd, j);
                    if (v < bestCount) { bestCount = v; cands.assign(1, j); }
                    else if (v == bestCount) cands.push_back(j);
                }
            }
            if (cands.empty()) { ok = false; break; }
            const int j = rng.pick(cands);
            at(at(c, best), j)++;
            at(at(c, j), best)++;
            at(nd, best)--;
            at(nd, j)--;
        }
        if (!ok) continue;
        // Turn counts into home / away games.
        std::vector<int> homeCount(static_cast<std::size_t>(n), 0);
        std::vector<std::pair<int, int>> pairs;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (at(at(c, i), j) > 0) pairs.push_back({i, j});
        rng.shuffle(pairs);
        std::vector<Pairing> out;
        for (const auto& [i, j] : pairs) {
            const int k = at(at(c, i), j);
            const std::string kind = L.same_division(L.teams[static_cast<std::size_t>(i)].id, L.teams[static_cast<std::size_t>(j)].id) ? "division" : "balanced";
            for (int g = 0; g < k / 2; ++g) {
                out.push_back({i, j, kind});
                out.push_back({j, i, kind});
                at(homeCount, i)++;
                at(homeCount, j)++;
            }
            if (k % 2) {
                const bool iHome = at(homeCount, i) < at(homeCount, j) || (at(homeCount, i) == at(homeCount, j) && rng.chance(0.5));
                out.push_back({iHome ? i : j, iHome ? j : i, kind});
                at(homeCount, iHome ? i : j)++;
            }
        }
        return out;
    }
    throw DataError("balanced schedule: could not spread the games evenly (try a different season length)");
}

// ------------------------------------------------------------------ week solver
class WeekSolver {
public:
    WeekSolver(const League& L, const std::vector<Pairing>& games, int weeks)
        : L_(L), G_(games), n_(L.team_count()), W_(weeks)
    {
        const auto& s = L.schedule;
        wf_ = s.byeWindowFirst - 1;
        wl_ = s.byeWindowLast - 1;
        maxByes_ = s.maxByesPerWeek;
        noB2B_ = s.noBackToBackTransatlantic;
        byeAfterTA_ = s.byeAfterTransatlantic;
        maxAway_ = s.maxConsecutiveAway;
        avoidRematch_ = s.avoidBackToBackRematch;
        ta_.resize(G_.size());
        teamGames_.assign(static_cast<std::size_t>(n_), {});
        for (std::size_t g = 0; g < G_.size(); ++g) {
            ta_[g] = L.transatlantic(L.teams[static_cast<std::size_t>(G_[g].home)].id, L.teams[static_cast<std::size_t>(G_[g].away)].id);
            teamGames_[static_cast<std::size_t>(G_[g].home)].push_back(static_cast<int>(g));
            teamGames_[static_cast<std::size_t>(G_[g].away)].push_back(static_cast<int>(g));
        }
    }

    // Clash-free colouring of the games with the weeks, Vizing style: place each game in a week where
    // both teams are free; if there is none, flip an alternating chain of two weeks so one opens up.
    // Returns false if it gives up (the caller then falls back to plain local search).
    bool kempe_initial(Rng& rng, int iterations, long long& itersUsed)
    {
        const int ng = static_cast<int>(G_.size());
        week_.assign(static_cast<std::size_t>(ng), -1);
        std::vector<int> todo(static_cast<std::size_t>(ng));
        for (int g = 0; g < ng; ++g) todo[static_cast<std::size_t>(g)] = g;
        rng.shuffle(todo);
        auto unplace = [&](int g) {
            const int w = week_[static_cast<std::size_t>(g)];
            place(g, w, -1);
            week_[static_cast<std::size_t>(g)] = -1;
        };
        for (int it = 0; it < iterations && !todo.empty(); ++it) {
            itersUsed++;
            const std::size_t pick = static_cast<std::size_t>(rng.below(static_cast<int>(todo.size())));
            const int g = todo[pick];
            todo[pick] = todo.back();
            todo.pop_back();
            const int a = G_[static_cast<std::size_t>(g)].home, b = G_[static_cast<std::size_t>(g)].away;
            std::vector<int> both, fa, fb;
            for (int w = 0; w < W_; ++w) {
                const bool af = c(a, w) == 0, bf = c(b, w) == 0;
                if (af && bf) both.push_back(w);
                else if (af) fa.push_back(w);
                else if (bf) fb.push_back(w);
            }
            if (!both.empty()) { place(g, rng.pick(both), +1); continue; }
            bool done = false;
            for (int tries = 0; tries < 12 && !done && !fa.empty() && !fb.empty(); ++tries) {
                const int x = rng.pick(fa), y = rng.pick(fb);
                // b plays in week x (x is not free for b): flip the x/y chain through that game
                int start = -1;
                for (int h : teamGames_[static_cast<std::size_t>(b)])
                    if (week_[static_cast<std::size_t>(h)] == x) { start = h; break; }
                if (start < 0) continue;
                const std::vector<int> chain = kempe_chain(start, x, y);
                bool touchesA = false;
                for (int h : chain) touchesA = touchesA || G_[static_cast<std::size_t>(h)].home == a || G_[static_cast<std::size_t>(h)].away == a;
                if (touchesA) continue;
                swap_chain(chain, x, y);
                place(g, x, +1);
                done = true;
            }
            if (done) continue;
            // Stuck: evict whatever blocks a random week and take it (random walk).
            const int w = rng.below(W_);
            for (int t : {a, b})
                for (int h : teamGames_[static_cast<std::size_t>(t)])
                    if (h != g && week_[static_cast<std::size_t>(h)] == w) { unplace(h); todo.push_back(h); }
            place(g, w, +1);
        }
        return todo.empty();
    }

    // Returns true when every rule is met; `week` then holds each game's 0-based week.
    bool solve(Rng& rng, int iterations, long long& itersUsed, const std::vector<int>* init = nullptr)
    {
        const int ng = static_cast<int>(G_.size());
        week_.assign(static_cast<std::size_t>(ng), 0);
        cnt_.assign(static_cast<std::size_t>(n_ * W_), 0);
        away_.assign(static_cast<std::size_t>(n_ * W_), 0);
        taAway_.assign(static_cast<std::size_t>(n_ * W_), 0);
        empty_.assign(static_cast<std::size_t>(W_), n_);
        tabu_.assign(static_cast<std::size_t>(ng * W_), 0);

        // Greedy start: each game (random order) into the week with the fewest clashes.
        std::vector<int> order(static_cast<std::size_t>(ng));
        for (int g = 0; g < ng; ++g) order[static_cast<std::size_t>(g)] = g;
        rng.shuffle(order);
        bool clean = false;
        if (init) {
            for (int g = 0; g < ng; ++g) place(g, (*init)[static_cast<std::size_t>(g)], +1);
            order.clear();
            clean = true;
        } else if (kempe_initial(rng, iterations, itersUsed)) {
            order.clear();
            clean = true;
        } else {
            // fall back to the greedy start + min-conflicts search below
            week_.assign(static_cast<std::size_t>(ng), 0);
            cnt_.assign(static_cast<std::size_t>(n_ * W_), 0);
            away_.assign(static_cast<std::size_t>(n_ * W_), 0);
            taAway_.assign(static_cast<std::size_t>(n_ * W_), 0);
            empty_.assign(static_cast<std::size_t>(W_), n_);
        }
        for (int g : order) {
            const auto& p = G_[static_cast<std::size_t>(g)];
            int best = 0, bestV = 1 << 30;
            for (int w = 0; w < W_; ++w) {
                const int v = (c(p.home, w) + c(p.away, w)) * 8 + rng.below(4) + (outside(w) ? 1 : 0);
                if (v < bestV) { bestV = v; best = w; }
            }
            place(g, best, +1);
        }
        teamCost_.assign(static_cast<std::size_t>(n_), 0);
        for (int t = 0; t < n_; ++t) teamCost_[static_cast<std::size_t>(t)] = team_cost(t);
        long long total = total_cost();
        if (clean) {
            // A clean plan: repair the remaining rules with moves that never create a clash.
            repair(rng, iterations, itersUsed);
            lastHard_ = total_cost(true);
            return lastHard_ == 0;
        }
        for (int it = 1; it <= iterations && total > 0; ++it) {
            itersUsed++;
            if (it % 256 == 0 && total_cost(true) == 0) break; // every hard rule met; soft ones are a bonus
            // Pick a game to move: preferably one that clashes (a team playing twice that week);
            // otherwise any game of a team that breaks another rule.
            int g = -1;
            clashing_.clear();
            for (int q = 0; q < static_cast<int>(G_.size()); ++q) {
                const auto& p = G_[static_cast<std::size_t>(q)];
                const int w = week_[static_cast<std::size_t>(q)];
                if (c(p.home, w) > 1 || c(p.away, w) > 1) clashing_.push_back(q);
            }
            if (!clashing_.empty() && rng.chance(0.85)) {
                g = rng.pick(clashing_);
            } else {
                std::vector<int> bad;
                for (int t = 0; t < n_; ++t)
                    if (teamCost_[static_cast<std::size_t>(t)] > 0) bad.push_back(t);
                for (int w = 0; w < W_; ++w)
                    if (week_cost(w) > 0)
                        for (int t = 0; t < n_; ++t)
                            if (c(t, w) == 0) bad.push_back(t);
                if (bad.empty()) break;
                const int t = rng.pick(bad);
                const auto& tg = teamGames_[static_cast<std::size_t>(t)];
                g = tg[static_cast<std::size_t>(rng.below(static_cast<int>(tg.size())))];
            }
            const int x = week_[static_cast<std::size_t>(g)];

            if (rng.chance(0.3)) {
                // Kempe-chain swap between week x and a random week y: keeps the chain clash-free.
                int y = rng.below(W_ - 1);
                if (y >= x) ++y;
                total += kempe(g, x, y, rng);
                continue;
            }
            int bestY = -1;
            long long bestD = 0;
            int ties = 0;
            if (rng.chance(0.04)) {
                bestY = rng.below(W_ - 1);
                if (bestY >= x) ++bestY;
                bestD = move_delta(g, x, bestY);
            } else {
                for (int y = 0; y < W_; ++y) {
                    if (y == x) continue;
                    if (tabu_[static_cast<std::size_t>(g * W_ + y)] > it) continue;
                    const long long d = move_delta(g, x, y);
                    if (bestY < 0 || d < bestD) { bestY = y; bestD = d; ties = 1; }
                    else if (d == bestD && rng.below(++ties) == 0) bestY = y;
                }
            }
            if (bestY < 0) continue;
            apply_move(g, x, bestY);
            tabu_[static_cast<std::size_t>(g * W_ + x)] = it + 6 + rng.below(4);
            total += bestD;
        }
        lastHard_ = total_cost(true);
        return lastHard_ == 0;
    }
    long long last_hard() const { return lastHard_; }

    // Clash-free local search: Kempe-chain swaps and whole-week swaps, accepted when the total cost does
    // not rise (sideways moves let it drift across plateaus).
    void repair(Rng& rng, int iterations, long long& itersUsed)
    {
        long long cur = total_cost(), curHard = total_cost(true);
        int softBudget = iterations / 4; // extra effort on soft rules once every hard rule is met
        for (int it = 0; it < iterations && cur > 0; ++it) {
            if (curHard == 0 && --softBudget < 0) break;
            itersUsed++;
            const int x = rng.below(W_);
            int y = rng.below(W_ - 1);
            if (y >= x) ++y;
            auto accept = [&] {
                const long long now = total_cost(), nowHard = total_cost(true);
                if (now <= cur && nowHard <= curHard) { cur = now; curHard = nowHard; return true; }
                return false;
            };
            if (rng.chance(0.35)) {
                swap_weeks(x, y);
                if (!accept()) swap_weeks(x, y);
            } else {
                // a game in week x, preferably of a team with a problem
                std::vector<int> cand;
                for (int g = 0; g < static_cast<int>(G_.size()); ++g)
                    if (week_[static_cast<std::size_t>(g)] == x) cand.push_back(g);
                if (cand.empty()) continue;
                const int g = rng.pick(cand);
                const std::vector<int> chain = kempe_chain(g, x, y);
                swap_chain(chain, x, y);
                if (!accept()) swap_chain(chain, x, y);
            }
        }
        for (int t = 0; t < n_; ++t) teamCost_[static_cast<std::size_t>(t)] = team_cost(t);
    }

    std::vector<int> kempe_chain(int g0, int x, int y) const
    {
        std::vector<int> chain{g0};
        std::set<int> in{g0};
        for (std::size_t i = 0; i < chain.size(); ++i) {
            const auto& p = G_[static_cast<std::size_t>(chain[i])];
            for (int t : {p.home, p.away})
                for (int h : teamGames_[static_cast<std::size_t>(t)]) {
                    const int w = week_[static_cast<std::size_t>(h)];
                    if ((w == x || w == y) && in.insert(h).second) chain.push_back(h);
                }
        }
        return chain;
    }

    void swap_chain(const std::vector<int>& chain, int x, int y)
    {
        for (int g : chain) {
            const int w = week_[static_cast<std::size_t>(g)];
            place(g, w, -1);
            place(g, w == x ? y : x, +1);
        }
    }

    void swap_weeks(int x, int y)
    {
        std::vector<int> gx, gy;
        for (int g = 0; g < static_cast<int>(G_.size()); ++g) {
            if (week_[static_cast<std::size_t>(g)] == x) gx.push_back(g);
            else if (week_[static_cast<std::size_t>(g)] == y) gy.push_back(g);
        }
        for (int g : gx) { place(g, x, -1); place(g, y, +1); }
        for (int g : gy) { place(g, y, -1); place(g, x, +1); }
    }

    const std::vector<int>& weeks() const { return week_; }    int c(int t, int w) const { return cnt_[static_cast<std::size_t>(t * W_ + w)]; }

private:
    bool outside(int w) const { return w < wf_ || w > wl_; }

    void place(int g, int w, int sign)
    {
        const auto& p = G_[static_cast<std::size_t>(g)];
        for (int t : {p.home, p.away}) {
            int& v = cnt_[static_cast<std::size_t>(t * W_ + w)];
            if (sign > 0 && v == 0) empty_[static_cast<std::size_t>(w)]--;
            v += sign;
            if (sign < 0 && v == 0) empty_[static_cast<std::size_t>(w)]++;
        }
        away_[static_cast<std::size_t>(p.away * W_ + w)] += sign;
        if (ta_[static_cast<std::size_t>(g)]) taAway_[static_cast<std::size_t>(p.away * W_ + w)] += sign;
        if (sign > 0) week_[static_cast<std::size_t>(g)] = w;
    }

    long long team_cost(int t, bool hardOnly = false) const
    {
        long long cost = 0;
        bool lastTA = false;
        int awayRun = 0;
        for (int w = 0; w < W_; ++w) {
            const int k = c(t, w);
            if (k > 1) cost += 20LL * (k - 1);
            if (k == 0) {
                if (outside(w)) cost += 4;
                continue; // a bye breaks neither streak (rule is about consecutive games)
            }
            const bool isTA = taAway_[static_cast<std::size_t>(t * W_ + w)] > 0;
            if (noB2B_ && isTA && lastTA) cost += 6;
            lastTA = isTA;
            if (away_[static_cast<std::size_t>(t * W_ + w)] == k) {
                if (++awayRun > maxAway_ && !hardOnly) cost += 1;
            } else {
                awayRun = 0;
            }
        }
        if (!hardOnly && avoidRematch_) {
            // soft: the same opponent two weeks running (division rematches) is avoided where possible
            std::vector<int> opp(static_cast<std::size_t>(W_), -1);
            for (int g : teamGames_[static_cast<std::size_t>(t)]) {
                const int w = week_[static_cast<std::size_t>(g)];
                if (w < 0) continue;
                const auto& p = G_[static_cast<std::size_t>(g)];
                opp[static_cast<std::size_t>(w)] = p.home == t ? p.away : p.home;
            }
            for (int w = 0; w + 1 < W_; ++w)
                if (opp[static_cast<std::size_t>(w)] >= 0 && opp[static_cast<std::size_t>(w)] == opp[static_cast<std::size_t>(w + 1)]) cost += 2;
        }
        if (byeAfterTA_) {
            // Optional rule: a team that makes transatlantic trips gets its bye right after one of them.
            bool trips = false, byeAfter = false;
            for (int w = 0; w < W_; ++w) {
                if (taAway_[static_cast<std::size_t>(t * W_ + w)] > 0) {
                    trips = true;
                    if (w + 1 < W_ && c(t, w + 1) == 0) byeAfter = true;
                }
            }
            if (trips && !byeAfter) cost += 2;
        }
        return cost;
    }

    long long week_cost(int w) const
    {
        const int e = empty_[static_cast<std::size_t>(w)];
        return e > maxByes_ ? 3LL * (e - maxByes_) : 0;
    }

    long long total_cost(bool hardOnly = false) const
    {
        long long s = 0;
        for (int t = 0; t < n_; ++t) s += team_cost(t, hardOnly);
        for (int w = 0; w < W_; ++w) s += week_cost(w);
        return s;
    }

    long long move_delta(int g, int x, int y)
    {
        const auto& p = G_[static_cast<std::size_t>(g)];
        const long long before = teamCost_[static_cast<std::size_t>(p.home)] + teamCost_[static_cast<std::size_t>(p.away)] + week_cost(x) + week_cost(y);
        place(g, x, -1);
        place(g, y, +1);
        const long long after = team_cost(p.home) + team_cost(p.away) + week_cost(x) + week_cost(y);
        place(g, y, -1);
        place(g, x, +1);
        return after - before;
    }

    void apply_move(int g, int x, int y)
    {
        const auto& p = G_[static_cast<std::size_t>(g)];
        place(g, x, -1);
        place(g, y, +1);
        teamCost_[static_cast<std::size_t>(p.home)] = team_cost(p.home);
        teamCost_[static_cast<std::size_t>(p.away)] = team_cost(p.away);
    }

    long long kempe(int g0, int x, int y, Rng& rng)
    {
        std::vector<int> chain{g0};
        std::set<int> in{g0};
        std::deque<int> q{g0};
        while (!q.empty()) {
            const int g = q.front();
            q.pop_front();
            const auto& p = G_[static_cast<std::size_t>(g)];
            for (int t : {p.home, p.away})
                for (int h : teamGames_[static_cast<std::size_t>(t)]) {
                    const int w = week_[static_cast<std::size_t>(h)];
                    if ((w == x || w == y) && in.insert(h).second) { chain.push_back(h); q.push_back(h); }
                }
        }
        std::set<int> teams;
        for (int g : chain) { teams.insert(G_[static_cast<std::size_t>(g)].home); teams.insert(G_[static_cast<std::size_t>(g)].away); }
        long long before = week_cost(x) + week_cost(y);
        for (int t : teams) before += teamCost_[static_cast<std::size_t>(t)];
        auto swapAll = [&] {
            for (int g : chain) {
                const int w = week_[static_cast<std::size_t>(g)];
                place(g, w, -1);
                place(g, w == x ? y : x, +1);
            }
        };
        swapAll();
        long long after = week_cost(x) + week_cost(y);
        std::vector<long long> fresh;
        for (int t : teams) { fresh.push_back(team_cost(t)); after += fresh.back(); }
        const long long d = after - before;
        if (d <= 0 || rng.chance(0.02)) {
            std::size_t i = 0;
            for (int t : teams) teamCost_[static_cast<std::size_t>(t)] = fresh[i++];
            return d;
        }
        swapAll(); // undo
        return 0;
    }

    const League& L_;
    const std::vector<Pairing>& G_;
    int n_, W_;
    int wf_ = 0, wl_ = 0, maxByes_ = 0, maxAway_ = 3;
    bool noB2B_ = true, byeAfterTA_ = false, avoidRematch_ = true;
    std::vector<char> ta_;
    std::vector<std::vector<int>> teamGames_;
    std::vector<int> week_, cnt_, away_, taAway_, empty_, tabu_;
    std::vector<long long> teamCost_;
    long long lastHard_ = 0;
    std::vector<int> clashing_;
};

// ------------------------------------------------------------------ constructive plan (rotation formula)
// Plans the season at division level first: every week each division does one thing - a division round
// (its 4 teams play each other), a round against its conference-rotation partner, a round against its
// other-conference partner, a same-place round (all 4 divisions of the conference), or its bye (the
// whole division rests; one division per week). Rounds inside a block are Latin-square matchings, so
// the result has no clashes and valid byes by construction; the solver then only repairs travel rules.
bool rotation_initial(const League& L, const std::vector<Pairing>& P, int season, int W, Rng& rng, std::vector<int>& out)
{
    const int ym = (((season - L.firstSeason) % 12) + 12) % 12;
    int k = 0, interCycle = 4;
    for (const auto& q : L.schedule.formula.at("parts")) {
        if (q.at("type") == "conference_rotation") k = ym % q.value("cycleYears", 3);
        if (q.at("type") == "interconference_rotation") interCycle = q.value("cycleYears", 4);
    }
    auto partner = [&](int d) { return k == 0 ? (d ^ 1) : k == 1 ? (d ^ 2) : 3 - d; };
    const int interOff = ym % interCycle;
    std::vector<std::vector<int>> teamsOf(8); // division D = conf * 4 + d -> team indices
    for (int c = 0; c < 2; ++c)
        for (int d = 0; d < 4; ++d)
            for (const auto& id : L.division(L.conferences[static_cast<std::size_t>(c)].divisions[static_cast<std::size_t>(d)]).teams)
                teamsOf[static_cast<std::size_t>(c * 4 + d)].push_back(L.team_index(id));
    std::map<std::tuple<int, int, std::string>, std::vector<int>> lookup;
    for (int g = 0; g < static_cast<int>(P.size()); ++g) {
        const auto& p = P[static_cast<std::size_t>(g)];
        lookup[{std::min(p.home, p.away), std::max(p.home, p.away), p.kind}].push_back(g);
    }
    auto take = [&](int a, int b, const std::string& kind) {
        auto& v = lookup[{std::min(a, b), std::max(a, b), kind}];
        if (v.empty()) return -1;
        const int g = v.front();
        v.erase(v.begin());
        return g;
    };
    const int wf = L.schedule.byeWindowFirst - 1, wl = L.schedule.byeWindowLast - 1;
    const int teamsPerDiv = 4;
    const int divByesPerWeek = std::max(1, L.schedule.maxByesPerWeek / teamsPerDiv);

    for (int attempt = 0; attempt < 500; ++attempt) {
        std::vector<std::vector<int>> act(8, std::vector<int>(static_cast<std::size_t>(W), -1)); // -1 free
        auto freeBoth = [&](int A, int B) {
            std::vector<int> f;
            for (int w = 0; w < W; ++w)
                if (act[static_cast<std::size_t>(A)][static_cast<std::size_t>(w)] < 0 && act[static_cast<std::size_t>(B)][static_cast<std::size_t>(w)] < 0) f.push_back(w);
            return f;
        };
        bool ok = true;
        std::vector<std::vector<int>> placeWeeks(2), blockWeeks; // block = {A, B, kind, weeks...}
        struct Block { int A, B; std::string kind; std::vector<int> weeks; };
        std::vector<Block> blocks;
        for (int c = 0; c < 2 && ok; ++c) {
            std::vector<int> all(static_cast<std::size_t>(W));
            for (int w = 0; w < W; ++w) all[static_cast<std::size_t>(w)] = w;
            rng.shuffle(all);
            placeWeeks[static_cast<std::size_t>(c)] = {all[0], all[1]};
            for (int d = 0; d < 4; ++d)
                for (int w : placeWeeks[static_cast<std::size_t>(c)]) act[static_cast<std::size_t>(c * 4 + d)][static_cast<std::size_t>(w)] = 3;
            for (int d = 0; d < 4 && ok; ++d) {
                const int e = partner(d);
                if (e < d) continue;
                auto f = freeBoth(c * 4 + d, c * 4 + e);
                if (f.size() < 4) { ok = false; break; }
                rng.shuffle(f);
                f.resize(4);
                for (int w : f) { act[static_cast<std::size_t>(c * 4 + d)][static_cast<std::size_t>(w)] = 1; act[static_cast<std::size_t>(c * 4 + e)][static_cast<std::size_t>(w)] = 1; }
                blocks.push_back({c * 4 + d, c * 4 + e, "conference_rotation", f});
            }
        }
        for (int d = 0; d < 4 && ok; ++d) {
            const int A = d, B = 4 + (d + interOff) % 4;
            auto f = freeBoth(A, B);
            if (f.size() < 4) { ok = false; break; }
            rng.shuffle(f);
            f.resize(4);
            for (int w : f) { act[static_cast<std::size_t>(A)][static_cast<std::size_t>(w)] = 2; act[static_cast<std::size_t>(B)][static_cast<std::size_t>(w)] = 2; }
            blocks.push_back({A, B, "interconference_rotation", f});
        }
        if (!ok) continue;
        // byes: one week inside the window per division, few divisions per week
        std::vector<int> byeCount(static_cast<std::size_t>(W), 0);
        std::vector<int> divOrder{0, 1, 2, 3, 4, 5, 6, 7};
        rng.shuffle(divOrder);
        for (int D : divOrder) {
            std::vector<int> cands;
            for (int w = wf; w <= wl; ++w)
                if (act[static_cast<std::size_t>(D)][static_cast<std::size_t>(w)] < 0 && byeCount[static_cast<std::size_t>(w)] < divByesPerWeek) cands.push_back(w);
            if (cands.empty()) { ok = false; break; }
            const int w = rng.pick(cands);
            act[static_cast<std::size_t>(D)][static_cast<std::size_t>(w)] = 4;
            byeCount[static_cast<std::size_t>(w)]++;
        }
        if (!ok) continue;

        // Concrete games.
        out.assign(P.size(), -1);
        auto lk = lookup; // restore after a failed attempt
        bool games = true;
        auto put = [&](int a, int b, const std::string& kind, int w) {
            const int g = take(a, b, kind);
            if (g < 0) { games = false; return; }
            out[static_cast<std::size_t>(g)] = w;
        };
        for (int D = 0; D < 8; ++D) {
            std::vector<int> free;
            for (int w = 0; w < W; ++w)
                if (act[static_cast<std::size_t>(D)][static_cast<std::size_t>(w)] < 0) free.push_back(w);
            if (free.size() != 6) { games = false; break; }
            rng.shuffle(free);
            const auto& T = teamsOf[static_cast<std::size_t>(D)];
            static const int M[3][4] = {{0, 1, 2, 3}, {0, 2, 1, 3}, {0, 3, 1, 2}};
            for (int r = 0; r < 6; ++r) {
                const int* m = M[r % 3];
                put(T[static_cast<std::size_t>(m[0])], T[static_cast<std::size_t>(m[1])], "division", free[static_cast<std::size_t>(r)]);
                put(T[static_cast<std::size_t>(m[2])], T[static_cast<std::size_t>(m[3])], "division", free[static_cast<std::size_t>(r)]);
            }
        }
        for (const auto& b : blocks) {
            const auto& A = teamsOf[static_cast<std::size_t>(b.A)];
            const auto& B = teamsOf[static_cast<std::size_t>(b.B)];
            for (int r = 0; r < 4; ++r)
                for (int i = 0; i < 4; ++i) put(A[static_cast<std::size_t>(i)], B[static_cast<std::size_t>((i + r) % 4)], b.kind, b.weeks[static_cast<std::size_t>(r)]);
        }
        // same-place games form 4-cycles per conference; colour each cycle's edges alternately
        for (int c = 0; c < 2; ++c) {
            std::map<int, std::vector<int>> adj;
            for (int g = 0; g < static_cast<int>(P.size()); ++g) {
                const auto& p = P[static_cast<std::size_t>(g)];
                if (p.kind != "same_place" || L.teams[static_cast<std::size_t>(p.home)].conferenceId != L.conferences[static_cast<std::size_t>(c)].id) continue;
                adj[p.home].push_back(g);
                adj[p.away].push_back(g);
            }
            std::set<int> done;
            for (const auto& [start, _] : adj) {
                int cur = start, colour = 0;
                for (int guard = 0; guard < 8; ++guard) {
                    int next = -1;
                    for (int g : adj[cur])
                        if (!done.count(g)) { next = g; break; }
                    if (next < 0) break;
                    done.insert(next);
                    out[static_cast<std::size_t>(next)] = placeWeeks[static_cast<std::size_t>(c)][static_cast<std::size_t>(colour)];
                    colour ^= 1;
                    const auto& p = P[static_cast<std::size_t>(next)];
                    cur = p.home == cur ? p.away : p.home;
                }
            }
        }
        for (int w : out) games = games && w >= 0;
        if (games) return true;
        lookup = lk;
    }
    return false;
}
} // namespace

bool rotation_formula_applies(const League& L)
{
    const Json& req = L.schedule.formula.value("requires", Json::object());
    if (!L.schedule.formula.contains("parts")) return false;
    if (static_cast<int>(L.conferences.size()) != req.value("conferences", 2)) return false;
    if (L.rules.leagueAndCap.seasonGames != req.value("games", 16)) return false;
    for (const auto& c : L.conferences) {
        if (static_cast<int>(c.divisions.size()) != req.value("divisionsPerConference", 4)) return false;
        for (const auto& d : c.divisions)
            if (static_cast<int>(L.division(d).teams.size()) != req.value("teamsPerDivision", 4)) return false;
    }
    return true;
}

std::vector<const Game*> Schedule::games_of(const std::string& team) const
{
    std::vector<const Game*> out;
    for (const auto& g : games)
        if (g.home == team || g.away == team) out.push_back(&g);
    std::stable_sort(out.begin(), out.end(), [](const Game* a, const Game* b) { return a->week < b->week; });
    return out;
}

Schedule make_schedule(const League& L, int season, const std::map<std::string, int>& lastFinish, Rng& rngIn)
{
    Rng rng = rngIn.fork("schedule/" + std::to_string(season));
    Schedule s;
    s.season = season;
    const int n = L.team_count();
    const int G = L.rules.leagueAndCap.seasonGames;
    s.weeks = G + L.schedule.byesPerTeam;
    if (n % 2 == 1 && L.schedule.byesPerTeam == 0) throw DataError("an odd number of teams needs at least one bye per team");
    if (static_cast<long long>(s.weeks) * (n / 2) < static_cast<long long>(n) * G / 2)
        throw DataError("not enough weeks: " + std::to_string(s.weeks) + " weeks cannot hold " + std::to_string(n * G / 2) + " games");

    std::vector<Pairing> pairs;
    if (rotation_formula_applies(L)) {
        s.method = "rotation";
        pairs = rotation_pairings(L, season, lastFinish, rng);
    } else {
        s.method = "balanced";
        pairs = balanced_pairings(L, rng);
    }

    WeekSolver solver(L, pairs, s.weeks);
    bool solved = false;
    for (int attempt = 0; attempt < L.schedule.searchRestarts && !solved; ++attempt) {
        Rng ar = rng.fork("attempt" + std::to_string(attempt));
        s.solverAttempts = attempt + 1;
        std::vector<int> init;
        const bool planned = s.method == "rotation" && rotation_initial(L, pairs, season, s.weeks, ar, init);
        solved = solver.solve(ar, L.schedule.searchIterations, s.solverIterations, planned ? &init : nullptr);
    }
    if (!solved) throw DataError("schedule solver found no schedule that meets every rule (season " + std::to_string(season) + "); relax data/league/schedule.json");

    // Games, sorted by week then home team order; ids in that order.
    struct Tmp { int week, home, away; std::string kind; };
    std::vector<Tmp> tmp;
    for (std::size_t g = 0; g < pairs.size(); ++g) tmp.push_back({solver.weeks()[g] + 1, pairs[g].home, pairs[g].away, pairs[g].kind});
    std::stable_sort(tmp.begin(), tmp.end(), [](const Tmp& a, const Tmp& b) { return a.week != b.week ? a.week < b.week : a.home < b.home; });
    int id = 1;
    for (const auto& t : tmp) {
        Game g;
        char buf[16];
        std::snprintf(buf, sizeof buf, "G%03d", id++);
        g.id = buf;
        g.week = t.week;
        g.home = L.teams[static_cast<std::size_t>(t.home)].id;
        g.away = L.teams[static_cast<std::size_t>(t.away)].id;
        const double km = L.distance_km(g.home, g.away);
        g.travelKm = roundi(km);
        g.travelTier = L.tier_for(km).id;
        g.transatlantic = L.transatlantic(g.home, g.away);
        g.kind = t.kind;
        s.games.push_back(g);
    }
    for (int t = 0; t < n; ++t)
        for (int w = 0; w < s.weeks; ++w)
            if (solver.c(t, w) == 0) s.byes[L.teams[static_cast<std::size_t>(t)].id].push_back(w + 1);
    return s;
}

std::vector<std::string> check_schedule(const League& L, const Schedule& s)
{
    std::vector<std::string> out;
    const int G = L.rules.leagueAndCap.seasonGames;
    const auto& S = L.schedule;
    std::map<int, int> byesPerWeek;
    for (const auto& t : L.teams) {
        const auto games = s.games_of(t.id);
        if (static_cast<int>(games.size()) != G) out.push_back(t.id + " plays " + std::to_string(games.size()) + " games, not " + std::to_string(G));
        std::set<int> weeks;
        for (const Game* g : games)
            if (!weeks.insert(g->week).second) out.push_back(t.id + " plays twice in week " + std::to_string(g->week));
        // division opponents twice (when the season is long enough)
        const auto& div = L.division(t.divisionId);
        const bool twice = (static_cast<int>(div.teams.size()) - 1) * 2 <= G;
        for (const auto& m : div.teams) {
            if (m == t.id) continue;
            int k = 0;
            for (const Game* g : games) k += (g->home == m || g->away == m) ? 1 : 0;
            if (k != (twice ? 2 : 1)) out.push_back(t.id + " plays division rival " + m + " " + std::to_string(k) + " times");
        }
        // byes
        int byes = 0;
        for (int w = 1; w <= s.weeks; ++w) {
            if (weeks.count(w)) continue;
            ++byes;
            byesPerWeek[w]++;
            if (w < S.byeWindowFirst || w > S.byeWindowLast) out.push_back(t.id + " has a bye in week " + std::to_string(w) + ", outside the bye window");
        }
        if (byes != s.weeks - G) out.push_back(t.id + " has " + std::to_string(byes) + " byes");
        // no back-to-back transatlantic away trips (an international game is a trip for both teams, #18)
        if (S.noBackToBackTransatlantic) {
            const std::string& reg = L.city_of(t.id).region;
            auto trip = [&](const Game* g) {
                if (!g->site.empty()) return reg != g->siteRegion && (reg == "europe" || g->siteRegion == "europe");
                return g->away == t.id && g->transatlantic;
            };
            for (std::size_t i = 1; i < games.size(); ++i) {
                const Game* a = games[i - 1];
                const Game* b = games[i];
                if (trip(a) && trip(b))
                    out.push_back(t.id + " makes back-to-back transatlantic trips in weeks " + std::to_string(a->week) + " and " + std::to_string(b->week));
            }
        }
    }
    for (const auto& [w, k] : byesPerWeek)
        if (k > S.maxByesPerWeek) out.push_back("week " + std::to_string(w) + " has " + std::to_string(k) + " teams on a bye (max " + std::to_string(S.maxByesPerWeek) + ")");
    return out;
}

} // namespace fmgmt
