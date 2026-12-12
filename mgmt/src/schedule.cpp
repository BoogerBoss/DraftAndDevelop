#include "footballmgmt/schedule.h"

#include <algorithm>
#include <climits>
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

bool europe(const std::string& region) { return region == "europe"; }
bool crosses_region(const std::string& a, const std::string& b) { return a != b && (europe(a) || europe(b)); }
int year_mod(const League& L, int season) { return (((season - L.firstSeason) % 12) + 12) % 12; }

int part_value(const League& L, const char* type, const char* key, int def)
{
    for (const auto& q : L.schedule.formula.value("parts", Json::array()))
        if (q.value("type", std::string()) == type) return q.value(key, def);
    return def;
}

// ------------------------------------------------------------------ pairings: rotation formula
std::vector<Pairing> rotation_pairings(const League& L, int season, const std::map<std::string, int>& lastFinish, Rng& rng)
{
    const int ym = year_mod(L, season);
    const int G = L.rules.leagueAndCap.seasonGames;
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
    const int interCycle = part_value(L, "interconference_rotation", "cycleYears", 4);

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
            const int k = ym % part_value(L, "conference_rotation", "cycleYears", 3);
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
        } else if (type == "interconference_same_place" || type == "extra_games") {
            // #132 Q1: the 17th game, a same-place game against the other conference's division this team plays in
            // full `yearsAhead` years on; the first conference hosts it in even league years (9 / 8 alternating).
            // Games 18-20 (judgement call, M10): same-place games against the other conference's divisions still
            // unplayed (1 and 3 years ahead), then the opposite-finish team of the 17th game's division.
            const bool seventeenth = type == "interconference_same_place";
            const int from = part.value("fromGames", seventeenth ? 17 : 18);
            if (G < from) continue;
            const int ahead17 = part_value(L, "interconference_same_place", "yearsAhead", 2);
            std::vector<std::pair<int, bool>> games; // (years ahead, opposite finish)
            if (seventeenth) games.push_back({part.value("yearsAhead", 2), false});
            else {
                const std::pair<int, bool> order[3] = {{1, false}, {3, false}, {ahead17, true}};
                for (int n = from; n <= G && n - from < 3; ++n) games.push_back(order[n - from]);
            }
            for (std::size_t x = 0; x < games.size(); ++x) {
                const int gameNo = seventeenth ? 17 : from + static_cast<int>(x);
                const bool c0Home = (ym + gameNo - 17) % 2 == 0;
                for (int d = 0; d < 4; ++d) {
                    const int e = (d + (ym + games[x].first) % interCycle) % 4;
                    for (const auto& ta : divTeams(c0, d))
                        for (const auto& tb : divTeams(c1, e)) {
                            const int want = games[x].second ? 5 - rank[ta] : rank[ta];
                            if (rank[tb] != want) continue;
                            out.push_back({c0Home ? idx(ta) : idx(tb), c0Home ? idx(tb) : idx(ta), seventeenth ? "interconference_same_place" : "extra"});
                        }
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
// Cost levels: 0 = every rule (soft ones too), 1 = the hard rules, 2 = the base rules (no clashes, byes in the window,
// at most N byes a week) - a schedule that meets the base rules is playable; the rest is the #132 shortfall.
class WeekSolver {
public:
    WeekSolver(const League& L, const std::vector<Pairing>& games, int weeks, bool rotation)
        : L_(L), G_(games), n_(L.team_count()), W_(weeks), rotation_(rotation)
    {
        const auto& s = L.schedule;
        wf_ = s.byeWindowFirst - 1;
        wl_ = s.byeWindowLast - 1;
        maxByes_ = s.maxByesPerWeek;
        naTrip_ = std::max(1, s.northAmericaTrip);
        swingMin_ = std::max(1, s.europeSwingMin);
        swingMax_ = std::max(swingMin_, s.europeSwingMax);
        byeAfterTrip_ = s.byeAfterTrip;
        maxAway_ = s.maxConsecutiveAway;
        avoidRematch_ = s.avoidBackToBackRematch;
        ta_.resize(G_.size());
        div_.resize(G_.size());
        teamGames_.assign(static_cast<std::size_t>(n_), {});
        euro_.assign(static_cast<std::size_t>(n_), 0);
        far_.assign(static_cast<std::size_t>(n_), 0);
        mates_.assign(static_cast<std::size_t>(n_), {});
        for (int t = 0; t < n_; ++t) {
            const auto& team = L.teams[static_cast<std::size_t>(t)];
            euro_[static_cast<std::size_t>(t)] = europe(L.city_of(team.id).region) ? 1 : 0;
            for (const auto& m : L.division(team.divisionId).teams)
                if (m != team.id) mates_[static_cast<std::size_t>(t)].push_back(L.team_index(m));
        }
        for (std::size_t g = 0; g < G_.size(); ++g) {
            const std::string& h = L.teams[static_cast<std::size_t>(G_[g].home)].id;
            const std::string& a = L.teams[static_cast<std::size_t>(G_[g].away)].id;
            ta_[g] = L.transatlantic(h, a);
            div_[g] = L.same_division(h, a) ? 1 : 0;
            if (ta_[g]) far_[static_cast<std::size_t>(G_[g].away)]++;
            teamGames_[static_cast<std::size_t>(G_[g].home)].push_back(static_cast<int>(g));
            teamGames_[static_cast<std::size_t>(G_[g].away)].push_back(static_cast<int>(g));
        }
        // #132 Q3: division games open and close the season
        edge_.assign(static_cast<std::size_t>(W_), 0);
        const int open = std::max(0, s.divisionOpenWeeks), close = std::max(0, s.divisionCloseWeeks);
        if (open + close <= W_) {
            for (int w = 0; w < open; ++w) edge_[static_cast<std::size_t>(w)] = 1;
            for (int w = W_ - close; w < W_; ++w) edge_[static_cast<std::size_t>(w)] = 1;
        }
        // #132 Q2: the holiday hosts are home in the holiday week (soft; the slots then give them the holiday game)
        holidayWeek_ = -1;
        if (s.slots.contains("holiday")) {
            const Json& H = s.slots.at("holiday");
            holidayWeek_ = H.value("week", 0) - 1;
            if (holidayWeek_ < 0 || holidayWeek_ >= W_) holidayWeek_ = -1;
            for (const auto& h : H.value("hosts", Json::array())) {
                const int t = L.team_index(h.get<std::string>());
                if (t >= 0) holidayHosts_.insert(t);
            }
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

    void reset_counts()
    {
        cnt_.assign(static_cast<std::size_t>(n_ * W_), 0);
        away_.assign(static_cast<std::size_t>(n_ * W_), 0);
        taAway_.assign(static_cast<std::size_t>(n_ * W_), 0);
        divCnt_.assign(static_cast<std::size_t>(n_ * W_), 0);
        empty_.assign(static_cast<std::size_t>(W_), n_);
    }

    // Returns true when every hard rule is met; `week` then holds each game's 0-based week.
    bool solve(Rng& rng, int iterations, long long& itersUsed, const std::vector<int>* init = nullptr)
    {
        const int ng = static_cast<int>(G_.size());
        week_.assign(static_cast<std::size_t>(ng), 0);
        reset_counts();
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
            reset_counts();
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
            lastHard_ = total_cost(1);
            lastBase_ = total_cost(2);
            return lastHard_ == 0;
        }
        for (int it = 1; it <= iterations && total > 0; ++it) {
            itersUsed++;
            if (it % 256 == 0 && total_cost(1) == 0) break; // every hard rule met; soft ones are a bonus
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
        lastHard_ = total_cost(1);
        lastBase_ = total_cost(2);
        return lastHard_ == 0;
    }
    long long last_hard() const { return lastHard_; }
    long long last_base() const { return lastBase_; }

    // Clash-free local search: Kempe-chain swaps and whole-week swaps, accepted when the total cost does
    // not rise (sideways moves let it drift across plateaus).
    void repair(Rng& rng, int iterations, long long& itersUsed)
    {
        long long cur = total_cost(), curHard = total_cost(1);
        int softBudget = iterations / 4; // extra effort on soft rules once every hard rule is met
        for (int it = 0; it < iterations && cur > 0; ++it) {
            if (curHard == 0 && --softBudget < 0) break;
            itersUsed++;
            const int x = rng.below(W_);
            int y = rng.below(W_ - 1);
            if (y >= x) ++y;
            auto accept = [&] {
                const long long now = total_cost(), nowHard = total_cost(1);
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

    const std::vector<int>& weeks() const { return week_; }
    int c(int t, int w) const { return cnt_[static_cast<std::size_t>(t * W_ + w)]; }

private:
    bool outside(int w) const { return w < wf_ || w > wl_; }
    int at(const std::vector<int>& v, int t, int w) const { return v[static_cast<std::size_t>(t * W_ + w)]; }

    void place(int g, int w, int sign)
    {
        const auto& p = G_[static_cast<std::size_t>(g)];
        for (int t : {p.home, p.away}) {
            int& v = cnt_[static_cast<std::size_t>(t * W_ + w)];
            if (sign > 0 && v == 0) empty_[static_cast<std::size_t>(w)]--;
            v += sign;
            if (sign < 0 && v == 0) empty_[static_cast<std::size_t>(w)]++;
            if (div_[static_cast<std::size_t>(g)]) divCnt_[static_cast<std::size_t>(t * W_ + w)] += sign;
        }
        away_[static_cast<std::size_t>(p.away * W_ + w)] += sign;
        if (ta_[static_cast<std::size_t>(g)]) taAway_[static_cast<std::size_t>(p.away * W_ + w)] += sign;
        if (sign > 0) week_[static_cast<std::size_t>(g)] = w;
    }

    long long team_cost(int t, int level = 0) const
    {
        long long cost = 0, tripCost = 0, blockCost = 0; // tripCost: too long (hard); blockCost: not grouped (hard for the formula)
        const std::size_t ts = static_cast<std::size_t>(t);
        const int F = far_[ts];
        const bool eu = euro_[ts] != 0;
        int awayRun = 0, run = 0, singles = 0;
        bool hadTrip = false, byeAfter = false;
        auto endRun = [&](int len) {
            if (len <= 0) return;
            hadTrip = true;
            if (eu) {
                if (len > swingMax_) tripCost += 6LL * (len - swingMax_);
                if (F >= swingMin_ && len < swingMin_) blockCost += 4LL * (swingMin_ - len);
            } else {
                if (len > naTrip_) tripCost += 6LL * (len - naTrip_);
                if (len < naTrip_) ++singles;
            }
        };
        for (int w = 0; w < W_; ++w) {
            const int k = c(t, w);
            if (k > 1) cost += 20LL * (k - 1);
            if (k == 0) {
                if (outside(w)) cost += 4;
                if (run > 0) { endRun(run); byeAfter = true; run = 0; } // a bye ends a trip: the team flies home
                continue; // a bye breaks no away streak (that rule is about consecutive games)
            }
            // #132 Q3: division games in the first and last weeks (hard for the formula; the balanced generator tries)
            if (level != 2 && edge_[static_cast<std::size_t>(w)] && at(divCnt_, t, w) == 0) cost += rotation_ ? 6 : (level == 0 ? 1 : 0);
            // #132 Q7 road blocks: far-side away games in a row are one trip
            if (at(taAway_, t, w) > 0) ++run;
            else { endRun(run); run = 0; }
            if (at(away_, t, w) == k) {
                if (++awayRun > maxAway_ && level == 0) cost += 1;
            } else {
                awayRun = 0;
            }
        }
        endRun(run);
        if (level != 2) {
            if (!eu && singles > (F % naTrip_ != 0 ? 1 : 0)) blockCost += 4LL * (singles - (F % naTrip_ != 0 ? 1 : 0));
            cost += tripCost;
            if (rotation_ || level == 0) cost += blockCost; // the balanced generator (custom leagues) only tries to group trips
        }
        if (level != 0) return cost;
        if (avoidRematch_) {
            // soft: the same opponent two weeks running (division rematches) is avoided where possible
            std::vector<int> opp(static_cast<std::size_t>(W_), -1);
            for (int g : teamGames_[ts]) {
                const int w = week_[static_cast<std::size_t>(g)];
                if (w < 0) continue;
                const auto& p = G_[static_cast<std::size_t>(g)];
                opp[static_cast<std::size_t>(w)] = p.home == t ? p.away : p.home;
            }
            for (int w = 0; w + 1 < W_; ++w)
                if (opp[static_cast<std::size_t>(w)] >= 0 && opp[static_cast<std::size_t>(w)] == opp[static_cast<std::size_t>(w + 1)]) cost += 2;
        }
        // soft: a team on a road block takes its bye right after a trip; the others rest with their division
        if (byeAfterTrip_ && hadTrip && !byeAfter) cost += 1;
        if (rotation_ && F == 0)
            for (int m : mates_[ts]) {
                if (far_[static_cast<std::size_t>(m)] > 0) continue;
                for (int w = 0; w < W_; ++w)
                    if ((c(t, w) == 0) != (c(m, w) == 0)) { cost += 1; break; }
            }
        // soft: the holiday hosts are at home in the holiday week
        if (holidayWeek_ >= 0 && holidayHosts_.count(t) && !(c(t, holidayWeek_) == 1 && at(away_, t, holidayWeek_) == 0)) cost += 2;
        return cost;
    }

    long long week_cost(int w) const
    {
        const int e = empty_[static_cast<std::size_t>(w)];
        return e > maxByes_ ? 3LL * (e - maxByes_) : 0;
    }

    long long total_cost(int level = 0) const
    {
        long long s = 0;
        for (int t = 0; t < n_; ++t) s += team_cost(t, level);
        for (int w = 0; w < W_; ++w) s += week_cost(w);
        return s;
    }

    // The teams whose cost a move of game g can change: its two teams (and, for the formula's soft division-bye rule,
    // their division mates).
    std::vector<int> affected(int g) const
    {
        const auto& p = G_[static_cast<std::size_t>(g)];
        std::vector<int> v{p.home, p.away};
        if (rotation_)
            for (int t : {p.home, p.away})
                for (int m : mates_[static_cast<std::size_t>(t)])
                    if (std::find(v.begin(), v.end(), m) == v.end()) v.push_back(m);
        return v;
    }

    long long move_delta(int g, int x, int y)
    {
        const std::vector<int> ts = affected(g);
        long long before = week_cost(x) + week_cost(y);
        for (int t : ts) before += teamCost_[static_cast<std::size_t>(t)];
        place(g, x, -1);
        place(g, y, +1);
        long long after = week_cost(x) + week_cost(y);
        for (int t : ts) after += team_cost(t);
        place(g, y, -1);
        place(g, x, +1);
        return after - before;
    }

    void apply_move(int g, int x, int y)
    {
        place(g, x, -1);
        place(g, y, +1);
        for (int t : affected(g)) teamCost_[static_cast<std::size_t>(t)] = team_cost(t);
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
        // teams whose cost can change: the chain's teams and (for the soft division-bye rule) their division mates
        std::set<int> teams;
        for (int g : chain) {
            for (int t : {G_[static_cast<std::size_t>(g)].home, G_[static_cast<std::size_t>(g)].away}) {
                teams.insert(t);
                if (rotation_)
                    for (int m : mates_[static_cast<std::size_t>(t)]) teams.insert(m);
            }
        }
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
    bool rotation_ = false;
    int wf_ = 0, wl_ = 0, maxByes_ = 0, maxAway_ = 3;
    int naTrip_ = 2, swingMin_ = 2, swingMax_ = 3;
    bool byeAfterTrip_ = true, avoidRematch_ = true;
    int holidayWeek_ = -1;
    std::set<int> holidayHosts_;
    std::vector<char> ta_, div_, edge_, euro_;
    std::vector<int> far_;
    std::vector<std::vector<int>> teamGames_, mates_;
    std::vector<int> week_, cnt_, away_, taAway_, divCnt_, empty_, tabu_;
    std::vector<long long> teamCost_;
    long long lastHard_ = 0, lastBase_ = 0;
    std::vector<int> clashing_;
};

// ------------------------------------------------------------------ constructive plan (rotation formula)
// Plans the season at division level first: every week each division does one thing - a division round
// (its 4 teams play each other), a round against its conference-rotation partner, a round against its
// other-conference partner, a same-place round (all 4 divisions of the conference), a league-wide round (the 17th
// game and the ones after it), or its bye (the whole division rests; one division per week). Rounds inside a block
// are Latin-square matchings, so the result has no clashes and valid byes by construction.
// #132: the first and last weeks are division rounds; a block between a European and a North American division takes
// 4 weeks in a row with the home rounds together and the away rounds together (each side's two road games are one
// road block); the crossing road games of the same-place and league-wide rounds go where they extend a European
// swing (never past its length) and never lengthen a North American trip past 2; a division back from a road block
// takes its bye right after it where it can. The solver then only repairs what is left.
bool rotation_initial(const League& L, const std::vector<Pairing>& P, int season, int W, Rng& rng, std::vector<int>& out)
{
    const int ym = year_mod(L, season);
    const int k = ym % part_value(L, "conference_rotation", "cycleYears", 3);
    const int interCycle = part_value(L, "interconference_rotation", "cycleYears", 4);
    auto partner = [&](int d) { return k == 0 ? (d ^ 1) : k == 1 ? (d ^ 2) : 3 - d; };
    const int interOff = ym % interCycle;
    const auto& S = L.schedule;
    const int G = L.rules.leagueAndCap.seasonGames;
    const int globals = std::max(0, G - 16);
    const int byes = S.byesPerTeam;
    const int half = std::max(1, L.team_count() / 2);
    const int naTrip = std::max(1, S.northAmericaTrip), swingMin = std::max(1, S.europeSwingMin), swingMax = std::max(swingMin, S.europeSwingMax);
    std::vector<std::vector<int>> teamsOf(8); // division D = conf * 4 + d -> team indices
    std::vector<int> divIdx(static_cast<std::size_t>(L.team_count()), -1), confIdx(static_cast<std::size_t>(L.team_count()), -1);
    for (int c = 0; c < 2; ++c)
        for (int d = 0; d < 4; ++d)
            for (const auto& id : L.division(L.conferences[static_cast<std::size_t>(c)].divisions[static_cast<std::size_t>(d)]).teams) {
                const int t = L.team_index(id);
                teamsOf[static_cast<std::size_t>(c * 4 + d)].push_back(t);
                divIdx[static_cast<std::size_t>(t)] = c * 4 + d;
                confIdx[static_cast<std::size_t>(t)] = c;
            }
    // each division's side of the Atlantic: 1 Europe, 0 North America, -1 mixed
    std::vector<int> divEu(8, 0);
    for (int D = 0; D < 8; ++D) {
        int e = 0;
        for (int t : teamsOf[static_cast<std::size_t>(D)]) e += europe(L.city_of(L.teams[static_cast<std::size_t>(t)].id).region) ? 1 : 0;
        divEu[static_cast<std::size_t>(D)] = e == 0 ? 0 : e == static_cast<int>(teamsOf[static_cast<std::size_t>(D)].size()) ? 1 : -1;
    }
    auto eu = [&](int D) { return divEu[static_cast<std::size_t>(D)]; };
    auto crossDiv = [&](int A, int B) { return eu(A) >= 0 && eu(B) >= 0 && eu(A) != eu(B); };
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
    // same-place games form 4-cycles per conference; colour each cycle's edges alternately (the two same-place rounds)
    std::vector<int> spColour(P.size(), -1);
    for (int c = 0; c < 2; ++c) {
        std::map<int, std::vector<int>> adj;
        for (int g = 0; g < static_cast<int>(P.size()); ++g) {
            const auto& p = P[static_cast<std::size_t>(g)];
            if (p.kind != "same_place" || confIdx[static_cast<std::size_t>(p.home)] != c) continue;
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
                spColour[static_cast<std::size_t>(next)] = colour;
                colour ^= 1;
                const auto& p = P[static_cast<std::size_t>(next)];
                cur = p.home == cur ? p.away : p.home;
            }
        }
    }
    // league-wide rounds: the 17th game (0) and games 18-20 (1...)
    std::vector<int> globalIdx(P.size(), -1);
    {
        int extra = 0;
        for (std::size_t g = 0; g < P.size(); ++g) {
            if (P[g].kind == "interconference_same_place") globalIdx[g] = 0;
            else if (P[g].kind == "extra") globalIdx[g] = 1 + extra++ / half;
        }
    }
    // per division: the colour of its crossing same-place road game (-1 none), and its crossing league-wide road games
    std::vector<int> spFar(8, -1);
    std::vector<std::vector<char>> glFar(8, std::vector<char>(static_cast<std::size_t>(globals), 0));
    for (std::size_t g = 0; g < P.size(); ++g) {
        const auto& p = P[g];
        if (!L.transatlantic(L.teams[static_cast<std::size_t>(p.home)].id, L.teams[static_cast<std::size_t>(p.away)].id)) continue;
        const int D = divIdx[static_cast<std::size_t>(p.away)];
        if (D < 0) continue;
        if (p.kind == "same_place") spFar[static_cast<std::size_t>(D)] = spColour[g];
        if (globalIdx[g] >= 0 && globalIdx[g] < globals) glFar[static_cast<std::size_t>(D)][static_cast<std::size_t>(globalIdx[g])] = 1;
    }
    // #132 Q3: the division rounds that open and close the season
    std::vector<int> edges;
    {
        const int open = std::max(0, S.divisionOpenWeeks), close = std::max(0, S.divisionCloseWeeks);
        if (open + close <= 6 && open + close <= W) {
            for (int w = 0; w < open; ++w) edges.push_back(w);
            for (int w = W - close; w < W; ++w) edges.push_back(w);
        }
    }
    const int wf = S.byeWindowFirst - 1, wl = S.byeWindowLast - 1;
    const int teamsPerDiv = 4;
    const int divByesPerWeek = std::max(1, S.maxByesPerWeek / teamsPerDiv);

    std::vector<int> fallback; // a clash-free plan with valid byes that misses a road block (the solver repairs it)
    for (int attempt = 0; attempt < 500; ++attempt) {
        // act: -1 free, 0 division, 1 conference block, 2 other-conference block, 3 same-place, 4 bye, 5 league-wide
        std::vector<std::vector<int>> act(8, std::vector<int>(static_cast<std::size_t>(W), -1));
        std::vector<std::set<int>> farW(8); // weeks a division's teams play a road game across the Atlantic
        auto A_ = [&](int D, int w) -> int& { return act[static_cast<std::size_t>(D)][static_cast<std::size_t>(w)]; };
        auto freeAll = [&](const std::vector<int>& Ds, int w) {
            for (int D : Ds)
                if (A_(D, w) >= 0) return false;
            return true;
        };
        auto runWith = [&](int D, int w) {
            const auto& f = farW[static_cast<std::size_t>(D)];
            int a = 0, b = 0;
            while (f.count(w - 1 - a)) ++a;
            while (f.count(w + 1 + b)) ++b;
            return a + 1 + b;
        };
        // a week's fit for the crossing road games it adds: < 0 breaks a road block; higher extends a European swing
        auto fit = [&](const std::vector<int>& farDs, int w) {
            int score = 0;
            for (int D : farDs) {
                const int len = runWith(D, w);
                if (eu(D) == 1) {
                    if (len > swingMax) return -1;
                    if (len > 1) score += 2;
                } else if (eu(D) == 0 && len > naTrip) {
                    return -1;
                }
            }
            return score;
        };
        auto pickWeek = [&](const std::vector<int>& Ds, const std::vector<int>& farDs) {
            std::vector<int> best;
            int bestScore = -1;
            for (int w = 0; w < W; ++w) {
                if (!freeAll(Ds, w)) continue;
                const int f = fit(farDs, w);
                if (f < 0) continue;
                if (f > bestScore) { bestScore = f; best.assign(1, w); }
                else if (f == bestScore) best.push_back(w);
            }
            return best.empty() ? -1 : rng.pick(best);
        };
        bool ok = true;
        for (int D = 0; D < 8; ++D)
            for (int e : edges) A_(D, e) = 0;
        struct Block { int A, B; std::string kind; std::vector<int> weeks; std::vector<int> homeR; };
        std::vector<Block> blocks;
        for (int c = 0; c < 2; ++c)
            for (int d = 0; d < 4; ++d) {
                const int e = partner(d);
                if (e > d) blocks.push_back({c * 4 + d, c * 4 + e, "conference_rotation", {}, {}});
            }
        for (int d = 0; d < 4; ++d) blocks.push_back({d, 4 + (d + interOff) % 4, "interconference_rotation", {}, {}});
        auto placeBlock = [&](Block& b, bool consecutive) {
            const auto& TA = teamsOf[static_cast<std::size_t>(b.A)];
            const auto& TB = teamsOf[static_cast<std::size_t>(b.B)];
            std::vector<int> awayR;
            b.homeR.clear();
            for (int r = 0; r < 4; ++r) {
                bool aHome = false;
                for (const auto& p : P)
                    if (p.kind == b.kind && p.home == TA[0] && p.away == TB[static_cast<std::size_t>(r)]) aHome = true;
                (aHome ? b.homeR : awayR).push_back(r);
            }
            b.weeks.assign(4, -1);
            if (consecutive && b.homeR.size() == 2) {
                std::vector<int> starts;
                for (int s0 = 0; s0 + 3 < W; ++s0) {
                    bool f = true;
                    for (int i = 0; i < 4; ++i) f = f && A_(b.A, s0 + i) < 0 && A_(b.B, s0 + i) < 0;
                    if (f) starts.push_back(s0);
                }
                if (starts.empty()) return false;
                const int s0 = rng.pick(starts);
                std::vector<int> order = rng.chance(0.5) ? b.homeR : awayR;
                const std::vector<int>& second = order == b.homeR ? awayR : b.homeR;
                order.insert(order.end(), second.begin(), second.end());
                for (int i = 0; i < 4; ++i) b.weeks[static_cast<std::size_t>(order[static_cast<std::size_t>(i)])] = s0 + i;
            } else {
                std::vector<int> f;
                for (int w = 0; w < W; ++w)
                    if (A_(b.A, w) < 0 && A_(b.B, w) < 0) f.push_back(w);
                if (f.size() < 4) return false;
                rng.shuffle(f);
                for (int r = 0; r < 4; ++r) b.weeks[static_cast<std::size_t>(r)] = f[static_cast<std::size_t>(r)];
            }
            const int code = b.kind == "conference_rotation" ? 1 : 2;
            for (int r = 0; r < 4; ++r) {
                const int w = b.weeks[static_cast<std::size_t>(r)];
                A_(b.A, w) = code;
                A_(b.B, w) = code;
                if (crossDiv(b.A, b.B)) {
                    const bool aHome = std::find(b.homeR.begin(), b.homeR.end(), r) != b.homeR.end();
                    farW[static_cast<std::size_t>(aHome ? b.B : b.A)].insert(w);
                }
            }
            return true;
        };
        // 1. the blocks across the Atlantic, four weeks in a row
        for (auto& b : blocks)
            if (ok && crossDiv(b.A, b.B)) ok = placeBlock(b, true);
        if (!ok) continue;
        // 2. the same-place rounds (conference-wide) and 3. the league-wide rounds, placed to keep road blocks whole
        std::vector<std::vector<int>> placeWeeks(2, std::vector<int>(2, -1));
        for (int c = 0; c < 2 && ok; ++c) {
            const std::vector<int> Ds{c * 4, c * 4 + 1, c * 4 + 2, c * 4 + 3};
            for (int col = 0; col < 2 && ok; ++col) {
                std::vector<int> farDs;
                for (int D : Ds)
                    if (spFar[static_cast<std::size_t>(D)] == col) farDs.push_back(D);
                const int w = pickWeek(Ds, farDs);
                if (w < 0) { ok = false; break; }
                placeWeeks[static_cast<std::size_t>(c)][static_cast<std::size_t>(col)] = w;
                for (int D : Ds) A_(D, w) = 3;
                for (int D : farDs) farW[static_cast<std::size_t>(D)].insert(w);
            }
        }
        std::vector<int> globalWeek(static_cast<std::size_t>(globals), -1);
        const std::vector<int> all8{0, 1, 2, 3, 4, 5, 6, 7};
        for (int j = 0; j < globals && ok; ++j) {
            std::vector<int> farDs;
            for (int D = 0; D < 8; ++D)
                if (glFar[static_cast<std::size_t>(D)][static_cast<std::size_t>(j)]) farDs.push_back(D);
            const int w = pickWeek(all8, farDs);
            if (w < 0) { ok = false; break; }
            globalWeek[static_cast<std::size_t>(j)] = w;
            for (int D : all8) A_(D, w) = 5;
            for (int D : farDs) farW[static_cast<std::size_t>(D)].insert(w);
        }
        // 4. the other blocks, anywhere both divisions are free
        for (auto& b : blocks)
            if (ok && !crossDiv(b.A, b.B)) ok = placeBlock(b, false);
        if (!ok) continue;
        // 5. byes: inside the window, few divisions a week; a division back from a road block rests right after it
        std::vector<int> byeCount(static_cast<std::size_t>(W), 0);
        std::vector<int> divOrder{0, 1, 2, 3, 4, 5, 6, 7};
        rng.shuffle(divOrder);
        std::stable_partition(divOrder.begin(), divOrder.end(), [&](int D) { return !farW[static_cast<std::size_t>(D)].empty(); });
        for (int D : divOrder) {
            for (int b = 0; b < byes && ok; ++b) {
                std::vector<int> cands, after;
                for (int w = std::max(0, wf); w <= wl && w < W; ++w) {
                    if (A_(D, w) >= 0 || byeCount[static_cast<std::size_t>(w)] >= divByesPerWeek) continue;
                    cands.push_back(w);
                    if (S.byeAfterTrip && b == 0 && farW[static_cast<std::size_t>(D)].count(w - 1)) after.push_back(w);
                }
                if (cands.empty()) { ok = false; break; }
                const int w = rng.pick(after.empty() ? cands : after);
                A_(D, w) = 4;
                byeCount[static_cast<std::size_t>(w)]++;
            }
            if (!ok) break;
        }
        if (!ok) continue;
        // the road blocks, division by division (a bye or a game at home ends a trip)
        bool tripsOk = true;
        for (int D = 0; D < 8 && tripsOk; ++D) {
            const auto& f = farW[static_cast<std::size_t>(D)];
            const int F = static_cast<int>(f.size());
            if (eu(D) < 0 || F == 0) continue;
            int run = 0, singles = 0;
            auto endRun = [&](int len) {
                if (len == 0) return;
                if (eu(D) == 1) {
                    if (len > swingMax || (F >= swingMin && len < swingMin)) tripsOk = false;
                } else {
                    if (len > naTrip) tripsOk = false;
                    if (len < naTrip) ++singles;
                }
            };
            for (int w = 0; w < W; ++w) {
                if (f.count(w)) ++run;
                else { endRun(run); run = 0; }
            }
            endRun(run);
            if (eu(D) == 0 && singles > (F % naTrip != 0 ? 1 : 0)) tripsOk = false;
        }

        // Concrete games.
        out.assign(P.size(), -1);
        auto lk = lookup; // restore after a failed attempt
        bool games = true;
        auto put = [&](int a, int b, const std::string& kind, int w) {
            const int g = take(a, b, kind);
            if (g < 0) { games = false; return; }
            out[static_cast<std::size_t>(g)] = w;
        };
        for (int D = 0; D < 8 && games; ++D) {
            std::vector<int> mid;
            for (int w = 0; w < W; ++w)
                if (A_(D, w) < 0) mid.push_back(w);
            rng.shuffle(mid);
            std::vector<int> rounds = edges; // the opening weeks, then the closing ones, then the middle
            rounds.insert(rounds.end(), mid.begin(), mid.end());
            if (rounds.size() != 6) { games = false; break; }
            const auto& T = teamsOf[static_cast<std::size_t>(D)];
            static const int M[3][4] = {{0, 1, 2, 3}, {0, 2, 1, 3}, {0, 3, 1, 2}};
            for (int r = 0; r < 6; ++r) {
                const int* m = M[r % 3];
                put(T[static_cast<std::size_t>(m[0])], T[static_cast<std::size_t>(m[1])], "division", rounds[static_cast<std::size_t>(r)]);
                put(T[static_cast<std::size_t>(m[2])], T[static_cast<std::size_t>(m[3])], "division", rounds[static_cast<std::size_t>(r)]);
            }
        }
        for (const auto& b : blocks) {
            const auto& A = teamsOf[static_cast<std::size_t>(b.A)];
            const auto& B = teamsOf[static_cast<std::size_t>(b.B)];
            for (int r = 0; r < 4; ++r)
                for (int i = 0; i < 4; ++i) put(A[static_cast<std::size_t>(i)], B[static_cast<std::size_t>((i + r) % 4)], b.kind, b.weeks[static_cast<std::size_t>(r)]);
        }
        for (std::size_t g = 0; g < P.size(); ++g) {
            if (P[g].kind == "same_place" && spColour[g] >= 0)
                out[g] = placeWeeks[static_cast<std::size_t>(confIdx[static_cast<std::size_t>(P[g].home)])][static_cast<std::size_t>(spColour[g])];
            else if (globalIdx[g] >= 0 && globalIdx[g] < globals)
                out[g] = globalWeek[static_cast<std::size_t>(globalIdx[g])];
        }
        for (int w : out) games = games && w >= 0;
        lookup = lk;
        if (!games) continue;
        if (tripsOk) return true;
        if (fallback.empty()) fallback = out;
    }
    if (fallback.empty()) return false;
    out = fallback;
    return true;
}

double mean_of(const std::vector<double>& v)
{
    double s = 0;
    for (double x : v) s += x;
    return v.empty() ? 0.0 : s / static_cast<double>(v.size());
}

double sd_of(const std::vector<double>& v)
{
    if (v.size() < 2) return 0.0;
    const double m = mean_of(v);
    double s = 0;
    for (double x : v) s += (x - m) * (x - m);
    return std::sqrt(s / static_cast<double>(v.size()));
}

struct Venue {
    double lat = 0, lon = 0;
    int utc = 0;
    std::string region;
};

Venue venue_of(const League& L, const Game& g)
{
    if (!g.site.empty()) return {g.siteLat, g.siteLon, g.siteUtc, g.siteRegion};
    const City& c = L.city_of(g.home);
    return {c.lat, c.lon, c.utcOffset, c.region};
}

const Game* prev_game(const Schedule& s, const Game& g, const std::string& team)
{
    const Game* p = nullptr;
    for (const Game* x : s.games_of(team)) {
        if (x->id == g.id) return p;
        p = x;
    }
    return nullptr;
}
} // namespace

bool rotation_formula_applies(const League& L)
{
    const Json& req = L.schedule.formula.value("requires", Json::object());
    if (!L.schedule.formula.contains("parts")) return false;
    if (static_cast<int>(L.conferences.size()) != req.value("conferences", 2)) return false;
    const int G = L.rules.leagueAndCap.seasonGames;
    const int lo = req.value("minGames", req.value("games", 16)), hi = req.value("maxGames", req.value("games", 16));
    if (G < lo || G > hi) return false;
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

// ------------------------------------------------------------------ #132 travel
bool on_road(const Game& g, const std::string& team) { return g.away == team || (!g.site.empty() && g.home == team); }

bool far_side(const League& L, const Game& g, const std::string& team)
{
    return on_road(g, team) && crosses_region(L.city_of(team).region, venue_of(L, g).region);
}

std::vector<Trip> team_trips(const League& L, const Schedule& s, const std::string& team)
{
    std::vector<Trip> out;
    Trip cur;
    for (const Game* g : s.games_of(team)) {
        if (!far_side(L, *g, team)) {
            if (cur.games) out.push_back(cur);
            cur = Trip{};
            continue;
        }
        if (cur.games && g->week == cur.lastWeek + 1) {
            cur.lastWeek = g->week;
        } else {
            if (cur.games) out.push_back(cur);
            cur = Trip{};
            cur.firstWeek = cur.lastWeek = g->week;
        }
        cur.games++;
        cur.clubGames += g->site.empty() ? 1 : 0;
    }
    if (cur.games) out.push_back(cur);
    return out;
}

std::vector<std::string> check_road_blocks(const League& L, const Schedule& s, const std::string& team)
{
    std::vector<std::string> out;
    const auto& S = L.schedule;
    const bool eu = europe(L.city_of(team).region);
    const auto trips = team_trips(L, s, team);
    int F = 0, singles = 0;
    for (const auto& tr : trips) F += tr.clubGames;
    const int naTrip = std::max(1, S.northAmericaTrip);
    const bool grouped = s.method == "rotation"; // the balanced generator (custom leagues) is held only to the length caps
    for (const auto& tr : trips) {
        const std::string wk = "weeks " + std::to_string(tr.firstWeek) + "-" + std::to_string(tr.lastWeek);
        if (tr.games > S.maxTripGames)
            out.push_back(team + "'s road block in " + wk + " is " + std::to_string(tr.games) + " games (max " + std::to_string(S.maxTripGames) + ")");
        if (tr.clubGames == 0) continue;
        if (eu) {
            if (tr.clubGames > S.europeSwingMax)
                out.push_back(team + "'s road block in " + wk + " has " + std::to_string(tr.clubGames) + " club games (max " + std::to_string(S.europeSwingMax) + ")");
            if (grouped && F >= S.europeSwingMin && tr.games < S.europeSwingMin)
                out.push_back(team + " makes a " + std::to_string(tr.games) + "-game road block to North America in " + wk + " (swings of " +
                              std::to_string(S.europeSwingMin) + "-" + std::to_string(S.europeSwingMax) + ")");
        } else {
            if (tr.clubGames > naTrip)
                out.push_back(team + "'s road block in " + wk + " has " + std::to_string(tr.clubGames) + " European club games (max " + std::to_string(naTrip) + ")");
            if (tr.clubGames < naTrip) ++singles;
        }
    }
    if (grouped && !eu && singles > (F % naTrip != 0 ? 1 : 0))
        out.push_back(team + "'s European away games are not in road blocks of " + std::to_string(naTrip) + " (" + std::to_string(singles) + " short trips)");
    return out;
}

TripLeg trip_leg(const League& L, const Schedule& s, const Game& g, const std::string& team)
{
    TripLeg leg;
    if (!on_road(g, team)) return leg;
    leg.travels = true;
    const City& home = L.city_of(team);
    const Venue to = venue_of(L, g);
    double fromLat = home.lat, fromLon = home.lon;
    int fromUtc = home.utcOffset;
    std::string fromRegion = home.region;
    if (far_side(L, g, team)) {
        // "where he flew from": straight on from the last game of the trip, when the trip carries on
        const Game* p = prev_game(s, g, team);
        if (p && p->week == g.week - 1 && far_side(L, *p, team)) {
            const Venue v = venue_of(L, *p);
            fromLat = v.lat;
            fromLon = v.lon;
            fromUtc = v.utc;
            fromRegion = v.region;
            leg.fromAbroad = true;
        }
    }
    leg.km = haversine_km(fromLat, fromLon, to.lat, to.lon);
    leg.crosses = crosses_region(fromRegion, to.region);
    leg.fromUtc = fromUtc;
    leg.toUtc = to.utc;
    leg.toLat = to.lat;
    leg.toLon = to.lon;
    return leg;
}

// ------------------------------------------------------------------ #132 slots and rest
bool is_primetime(const std::string& slot) { return slot == "thursday" || slot == "holiday" || slot == "sunday_night" || slot == "monday"; } // Rob 2026-12-11: holiday games count
bool is_thursday(const std::string& slot) { return slot == "thursday" || slot == "holiday"; }

int slot_day_offset(const League& L, const std::string& slot)
{
    const Json& SL = L.schedule.slots;
    if (SL.contains("dayOffset") && SL.at("dayOffset").contains(slot)) return SL.at("dayOffset").at(slot).get<int>();
    return is_thursday(slot) ? -3 : slot == "saturday" ? -1 : slot == "monday" ? 1 : 0;
}

int rest_days(const League& L, const Schedule& s, const Game& g, const std::string& team)
{
    const Game* p = prev_game(s, g, team);
    if (!p) return -1;
    return 7 * (g.week - p->week) + slot_day_offset(L, g.slot) - slot_day_offset(L, p->slot);
}

bool short_week(const League& L, const Schedule& s, const Game& g, const std::string& team)
{
    (void)L;
    if (!is_thursday(g.slot)) return false;
    const Game* p = prev_game(s, g, team);
    return p && p->week == g.week - 1;
}

void assign_slots(const League& L, Schedule& s, const std::map<std::string, int>& lastFinish, Rng& rng)
{
    for (auto& g : s.games) {
        g.slot = "sunday_early";
        g.flexed = false;
    }
    const Json& SL = L.schedule.slots;
    if (!SL.is_object() || SL.empty()) return;
    const Json pop = SL.value("popularity", Json::object());
    const int thuPerWeek = SL.value("thursdayPerWeek", 1), snfPerWeek = SL.value("sundayNightPerWeek", 1), mnfPerWeek = SL.value("mondayPerWeek", 1);
    std::set<int> mnfDouble;
    for (const auto& x : SL.value("mondayDoubleWeeks", Json::array())) mnfDouble.insert(x.get<int>());
    const int satLast = SL.value("saturdayLastWeeks", 0), satPer = SL.value("saturdayPerWeek", 0);
    const int maxThu = SL.value("maxThursdayPerTeam", 1), cap = SL.value("primetimeCap", 5);
    const double lateShare = SL.value("sundayLateShare", 0.35);
    const std::string euroSlot = SL.value("europeanVenueSlot", std::string("sunday_early"));
    const int lateEast = SL.value("lateEastHours", 2);
    int holidayWeek = 0;
    std::vector<std::string> hosts;
    if (SL.contains("holiday")) {
        holidayWeek = SL.at("holiday").value("week", 0);
        for (const auto& h : SL.at("holiday").value("hosts", Json::array())) hosts.push_back(h.get<std::string>());
    }
    // a team's appeal for the primetime draw: its market and last season's finish (rivals and division games add)
    std::map<std::string, double> appeal;
    for (const auto& t : L.teams) {
        const auto it = lastFinish.find(t.id);
        const double finish = it == lastFinish.end() ? 2.5 : static_cast<double>(it->second);
        appeal[t.id] = pop.value("market", 1.0) * L.city_of(t.id).marketIndex + pop.value("finish", 1.0) * (4.0 - finish);
    }
    struct State {
        int thu = 0, prime = 0, lastWeek = -10;
        bool lastRoad = false, lastFar = false;
        std::string lastSlot;
    };
    std::map<std::string, State> st;
    std::vector<std::vector<std::size_t>> byWeek(static_cast<std::size_t>(s.weeks + 1));
    for (std::size_t i = 0; i < s.games.size(); ++i)
        if (s.games[i].week >= 1 && s.games[i].week <= s.weeks) byWeek[static_cast<std::size_t>(s.games[i].week)].push_back(i);
    for (int w = 1; w <= s.weeks; ++w) {
        const auto& wk = byWeek[static_cast<std::size_t>(w)];
        std::vector<double> draw(wk.size());
        for (std::size_t j = 0; j < wk.size(); ++j) {
            const Game& g = s.games[wk[j]];
            double d = appeal[g.home] + appeal[g.away] + pop.value("jitter", 3.0) * rng.unit();
            if (L.team(g.home).rivalId == g.away || L.team(g.away).rivalId == g.home) d += pop.value("rival", 2.0);
            if (L.same_division(g.home, g.away)) d += pop.value("division", 1.0);
            draw[j] = d;
        }
        std::vector<char> taken(wk.size(), 0);
        auto europeVenue = [&](const Game& g) { return europe(venue_of(L, g).region); };
        auto crossing = [&](const Game& g) { return far_side(L, g, g.home) || far_side(L, g, g.away); };
        auto played = [&](const std::string& t) { return st[t].lastWeek == w - 1; };
        auto thursdayOk = [&](const Game& g) {
            for (const std::string* t : {&g.home, &g.away}) {
                const State& x = st[*t];
                if (x.thu >= maxThu) return false;
                if (x.lastWeek == w - 1 && (x.lastSlot == "monday" || x.lastFar)) return false; // never straight after Monday night or a trip abroad
            }
            const State& a = st[g.away];
            if (a.lastWeek == w - 1 && a.lastRoad) return false; // never a road Thursday straight after a road game
            return !europeVenue(g) && !crossing(g);
        };
        auto primeOk = [&](const Game& g) { return st[g.home].prime < cap && st[g.away].prime < cap && !europeVenue(g); };
        // the best-drawn eligible game; restMatch: a team off a bye isn't paired with one on a short week where avoidable
        auto pickBest = [&](auto ok, bool restMatch) {
            int best = -1;
            double bestD = -1e18;
            for (std::size_t j = 0; j < wk.size(); ++j) {
                if (taken[j]) continue;
                const Game& g = s.games[wk[j]];
                if (!ok(g)) continue;
                double d = draw[j];
                if (restMatch && w > 1 && played(g.home) != played(g.away)) d -= 1000;
                if (d > bestD) { bestD = d; best = static_cast<int>(j); }
            }
            return best;
        };
        auto setSlot = [&](int j, const char* slot) {
            taken[static_cast<std::size_t>(j)] = 1;
            s.games[wk[static_cast<std::size_t>(j)]].slot = slot;
        };
        if (w == holidayWeek)
            for (const auto& h : hosts)
                for (std::size_t j = 0; j < wk.size(); ++j) {
                    const Game& g = s.games[wk[j]];
                    if (!taken[j] && g.home == h && g.site.empty() && thursdayOk(g)) setSlot(static_cast<int>(j), "holiday");
                }
        if (w < s.weeks)
            for (int n = 0; n < thuPerWeek; ++n) {
                const int j = pickBest([&](const Game& g) { return thursdayOk(g) && primeOk(g); }, true);
                if (j >= 0) setSlot(j, "thursday");
            }
        for (int n = 0; n < snfPerWeek; ++n) {
            const int j = pickBest(primeOk, false);
            if (j >= 0) setSlot(j, "sunday_night");
        }
        const int mnf = mnfDouble.count(w) ? 2 : mnfPerWeek;
        for (int n = 0; n < mnf; ++n) {
            const int j = pickBest(primeOk, false);
            if (j >= 0) setSlot(j, "monday");
        }
        if (w > s.weeks - satLast)
            for (int n = 0; n < satPer; ++n) {
                const int j = pickBest([&](const Game& g) { return !europeVenue(g); }, false);
                if (j >= 0) setSlot(j, "saturday");
            }
        for (std::size_t j = 0; j < wk.size(); ++j) {
            if (taken[j]) continue;
            Game& g = s.games[wk[j]];
            const int west = L.city_of(g.away).utcOffset - venue_of(L, g).utc; // hours the venue lies west of the visitor
            if (europeVenue(g)) g.slot = euroSlot;
            else if (west >= lateEast) g.slot = "sunday_late";
            else g.slot = rng.chance(lateShare) ? "sunday_late" : "sunday_early";
        }
        for (std::size_t j = 0; j < wk.size(); ++j) {
            const Game& g = s.games[wk[j]];
            for (const std::string* t : {&g.home, &g.away}) {
                State& x = st[*t];
                x.thu += is_thursday(g.slot) ? 1 : 0;
                x.prime += is_primetime(g.slot) ? 1 : 0;
                x.lastWeek = w;
                x.lastSlot = g.slot;
                x.lastRoad = on_road(g, *t);
                x.lastFar = far_side(L, g, *t);
            }
        }
    }
}

std::string flex_week(const League& L, Schedule& s, int week, const std::map<std::string, double>& winShare)
{
    const Json& FX = L.schedule.flex;
    const Json& SL = L.schedule.slots;
    if (!FX.is_object() || !SL.is_object() || FX.empty() || SL.empty()) return "";
    const int cap = SL.value("primetimeCap", 5);
    const double margin = FX.value("margin", 0.15);
    std::map<std::string, int> prime;
    for (const auto& g : s.games)
        if (is_primetime(g.slot)) { prime[g.home]++; prime[g.away]++; }
    auto share = [&](const std::string& t) {
        const auto it = winShare.find(t);
        return it == winShare.end() ? 0.5 : it->second;
    };
    Game* snf = nullptr;
    Game* best = nullptr;
    double bestD = -1;
    for (auto& g : s.games) {
        if (g.week != week) continue;
        if (g.slot == "sunday_night") { snf = &g; continue; }
        if (g.slot != "sunday_early" && g.slot != "sunday_late") continue;
        if (europe(venue_of(L, g).region) || prime[g.home] >= cap || prime[g.away] >= cap) continue;
        const double d = share(g.home) + share(g.away);
        if (d > bestD) { bestD = d; best = &g; }
    }
    if (!snf || !best || snf->flexed) return "";
    if (bestD <= share(snf->home) + share(snf->away) + margin) return "";
    std::swap(snf->slot, best->slot);
    best->flexed = true;
    return best->id;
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

    WeekSolver solver(L, pairs, s.weeks, s.method == "rotation");
    bool solved = false;
    std::vector<int> best;
    long long bestHard = LLONG_MAX;
    for (int attempt = 0; attempt < L.schedule.searchRestarts && !solved; ++attempt) {
        Rng ar = rng.fork("attempt" + std::to_string(attempt));
        s.solverAttempts = attempt + 1;
        std::vector<int> init;
        const bool planned = s.method == "rotation" && rotation_initial(L, pairs, season, s.weeks, ar, init);
        solved = solver.solve(ar, L.schedule.searchIterations, s.solverIterations, planned ? &init : nullptr);
        // #132: a schedule that meets the base rules is kept even when a road block or division week is missed
        // (check_schedule reports it; the soak counts it); the best one wins
        if (solver.last_base() == 0 && solver.last_hard() < bestHard) {
            bestHard = solver.last_hard();
            best = solver.weeks();
        }
    }
    if (best.empty()) throw DataError("schedule solver found no schedule that meets every rule (season " + std::to_string(season) + "); relax data/league/schedule.json");
    s.ruleShortfall = bestHard;

    // Games, sorted by week then home team order; ids in that order.
    struct Tmp { int week, home, away; std::string kind; };
    std::vector<Tmp> tmp;
    for (std::size_t g = 0; g < pairs.size(); ++g) tmp.push_back({best[g] + 1, pairs[g].home, pairs[g].away, pairs[g].kind});
    std::stable_sort(tmp.begin(), tmp.end(), [](const Tmp& a, const Tmp& b) { return a.week != b.week ? a.week < b.week : a.home < b.home; });
    int id = 1;
    std::vector<std::set<int>> playing(static_cast<std::size_t>(n));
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
        playing[static_cast<std::size_t>(t.home)].insert(t.week);
        playing[static_cast<std::size_t>(t.away)].insert(t.week);
    }
    for (int t = 0; t < n; ++t)
        for (int w = 1; w <= s.weeks; ++w)
            if (!playing[static_cast<std::size_t>(t)].count(w)) s.byes[L.teams[static_cast<std::size_t>(t)].id].push_back(w);
    // #132 Q2: game days and slots
    Rng sr = rng.fork("slots");
    assign_slots(L, s, lastFinish, sr);
    return s;
}

std::vector<std::string> check_schedule(const League& L, const Schedule& s)
{
    std::vector<std::string> out;
    const int G = L.rules.leagueAndCap.seasonGames;
    const auto& S = L.schedule;
    const Json slots = S.slots.is_object() ? S.slots : Json::object();
    std::map<int, int> byesPerWeek;
    const int open = std::max(0, S.divisionOpenWeeks), close = std::max(0, S.divisionCloseWeeks);
    const int maxThu = slots.value("maxThursdayPerTeam", 1), cap = slots.value("primetimeCap", 5);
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
        // #132 Q3 (Rob: always): the rotation formula's season opens and closes with division games
        if (s.method == "rotation" && open + close <= s.weeks)
            for (int w = 1; w <= s.weeks; ++w) {
                if (w > open && w <= s.weeks - close) continue;
                bool hasDiv = false;
                for (const Game* g : games) hasDiv = hasDiv || (g->week == w && L.same_division(g->home, g->away));
                if (!hasDiv) out.push_back(t.id + " has no division game in week " + std::to_string(w));
            }
        // #132 Q7: European road blocks (replaces the old no-back-to-back-transatlantic rule)
        for (auto& p : check_road_blocks(L, s, t.id)) out.push_back(p);
        // #132 Q2: one Thursday at most, never a road Thursday straight after a road game, primetime capped
        if (!slots.empty()) {
            int thu = 0, prime = 0;
            for (std::size_t i = 0; i < games.size(); ++i) {
                const Game* g = games[i];
                thu += is_thursday(g->slot) ? 1 : 0;
                prime += is_primetime(g->slot) ? 1 : 0;
                if (is_thursday(g->slot) && i > 0 && on_road(*g, t.id) && games[i - 1]->week == g->week - 1 && on_road(*games[i - 1], t.id))
                    out.push_back(t.id + " plays a road Thursday in week " + std::to_string(g->week) + " straight after a road game");
            }
            if (thu > maxThu) out.push_back(t.id + " plays " + std::to_string(thu) + " Thursday games (max " + std::to_string(maxThu) + ")");
            if (prime > cap) out.push_back(t.id + " plays " + std::to_string(prime) + " primetime games (cap " + std::to_string(cap) + ")");
        }
    }
    for (const auto& [w, k] : byesPerWeek)
        if (k > S.maxByesPerWeek) out.push_back("week " + std::to_string(w) + " has " + std::to_string(k) + " teams on a bye (max " + std::to_string(S.maxByesPerWeek) + ")");
    return out;
}

// ------------------------------------------------------------------ #132 Q5 the fairness report
ScheduleFairness schedule_fairness(const League& L, const Schedule& s, const std::map<std::string, double>& lastWinShare)
{
    ScheduleFairness f;
    const Json FJ = L.schedule.fairness.is_object() ? L.schedule.fairness : Json::object();
    auto share = [&](const std::string& t) {
        const auto it = lastWinShare.find(t);
        return it == lastWinShare.end() ? 0.5 : it->second;
    };
    const int stretch = std::max(1, FJ.value("toughStretchGames", 4));
    std::vector<double> sos, miles;
    for (const auto& t : L.teams) {
        FairnessRow r;
        r.team = t.id;
        const auto games = s.games_of(t.id);
        const City& home = L.city_of(t.id);
        double km = 0;
        std::vector<double> opp;
        for (std::size_t i = 0; i < games.size(); ++i) {
            const Game& g = *games[i];
            const std::string& o = g.home == t.id ? g.away : g.home;
            opp.push_back(share(o));
            r.primetime += is_primetime(g.slot) ? 1 : 0;
            r.thursday += is_thursday(g.slot) ? 1 : 0;
            const int mine = rest_days(L, s, g, t.id), theirs = rest_days(L, s, g, o);
            if (mine >= 0 && theirs >= 0) r.restDiff += mine - theirs;
            if (mine >= 0 && mine <= 5) ++r.shortWeeks;
            const TripLeg leg = trip_leg(L, s, g, t.id);
            if (leg.travels) {
                km += leg.km;
                const bool carries = i + 1 < games.size() && trip_leg(L, s, *games[i + 1], t.id).fromAbroad;
                if (!carries) km += haversine_km(leg.toLat, leg.toLon, home.lat, home.lon); // the flight home
            }
        }
        r.trips = static_cast<int>(team_trips(L, s, t.id).size());
        r.miles = roundi(km * 0.621371);
        r.sos = mean_of(opp);
        if (!opp.empty()) {
            const std::size_t len = std::min<std::size_t>(static_cast<std::size_t>(stretch), opp.size());
            double bestM = -1;
            for (std::size_t i = 0; i + len <= opp.size(); ++i) {
                const double m = mean_of(std::vector<double>(opp.begin() + static_cast<std::ptrdiff_t>(i), opp.begin() + static_cast<std::ptrdiff_t>(i + len)));
                if (m > bestM + 1e-12) {
                    bestM = m;
                    r.toughFrom = games[i]->week;
                    r.toughTo = games[i + len - 1]->week;
                }
            }
            r.toughSos = bestM;
        }
        sos.push_back(r.sos);
        miles.push_back(r.miles);
        f.rows.push_back(r);
    }
    f.sosMean = mean_of(sos);
    f.sosSd = sd_of(sos);
    f.milesMean = mean_of(miles);
    f.milesSd = sd_of(miles);
    bool first = true;
    for (auto& r : f.rows) {
        f.restDiffMin = first ? r.restDiff : std::min(f.restDiffMin, r.restDiff);
        f.restDiffMax = first ? r.restDiff : std::max(f.restDiffMax, r.restDiff);
        f.primetimeMin = first ? r.primetime : std::min(f.primetimeMin, r.primetime);
        f.primetimeMax = std::max(f.primetimeMax, r.primetime);
        f.shortWeeksMax = std::max(f.shortWeeksMax, r.shortWeeks);
        f.thursdayMax = std::max(f.thursdayMax, r.thursday);
        first = false;
        if (std::abs(r.restDiff) >= FJ.value("restDiffFlagDays", 6)) r.flags.push_back("rest differential " + std::to_string(r.restDiff) + " days");
        if (r.shortWeeks >= FJ.value("shortWeeksFlag", 3)) r.flags.push_back(std::to_string(r.shortWeeks) + " short weeks");
        if (r.primetime > FJ.value("primetimeFlagAbove", 5)) r.flags.push_back(std::to_string(r.primetime) + " primetime games");
        if (f.sosSd > 0 && std::abs(r.sos - f.sosMean) / f.sosSd > FJ.value("sosFlagSd", 2.0)) r.flags.push_back("strength of schedule far out of line");
        if (f.milesSd > 0 && (r.miles - f.milesMean) / f.milesSd > FJ.value("milesFlagSd", 2.0)) r.flags.push_back("travel miles far above the league");
        f.flagged += r.flags.empty() ? 0 : 1;
    }
    return f;
}

Json fairness_json(const ScheduleFairness& f)
{
    Json j;
    j["sosMean"] = f.sosMean;
    j["sosSd"] = f.sosSd;
    j["milesMean"] = f.milesMean;
    j["milesSd"] = f.milesSd;
    j["restDiffMin"] = f.restDiffMin;
    j["restDiffMax"] = f.restDiffMax;
    j["shortWeeksMax"] = f.shortWeeksMax;
    j["primetimeMin"] = f.primetimeMin;
    j["primetimeMax"] = f.primetimeMax;
    j["thursdayMax"] = f.thursdayMax;
    j["flagged"] = f.flagged;
    Json rows = Json::array();
    for (const auto& r : f.rows)
        rows.push_back({{"team", r.team}, {"sos", r.sos}, {"restDiff", r.restDiff}, {"shortWeeks", r.shortWeeks}, {"primetime", r.primetime},
                        {"thursday", r.thursday}, {"miles", r.miles}, {"trips", r.trips}, {"toughFrom", r.toughFrom}, {"toughTo", r.toughTo},
                        {"toughSos", r.toughSos}, {"flags", r.flags}});
    j["teams"] = rows;
    return j;
}

} // namespace fmgmt
