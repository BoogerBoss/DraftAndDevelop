#include "footballmgmt/standings.h"

#include <algorithm>
#include <cmath>
#include <optional>
#include <set>

#include "footballmgmt/rng.h"

namespace fmgmt {

std::string Tiebreakers::label(const std::string& step) const
{
    auto it = labels.find(step);
    return it == labels.end() ? step : it->second;
}

Tiebreakers load_tiebreakers(const DataDir& dir)
{
    const Json j = dir.load("league/tiebreakers.json");
    Problems p("league/tiebreakers.json");
    Tiebreakers tb;
    static const std::set<std::string> known = {"head_to_head", "head_to_head_sweep", "division_record", "common_games", "conference_record",
                                                "strength_of_victory", "strength_of_schedule", "combined_rank_conference", "combined_rank_all", "net_points_conference", "net_points_common", "net_touchdowns",
                                                "net_points_all", "coin_toss"};
    const Json steps = j.contains("steps") ? j["steps"] : Json::object();
    for (auto it = steps.begin(); it != steps.end(); ++it) {
        if (!known.count(it.key())) p.add("unknown step '" + it.key() + "' (the code knows: head_to_head, head_to_head_sweep, division_record, common_games, conference_record, strength_of_victory, strength_of_schedule, combined_rank_conference, combined_rank_all, net_points_conference, net_points_common, net_points_all, net_touchdowns, coin_toss)");
        tb.labels[it.key()] = it.value().value("label", it.key());
    }
    for (const char* chain : {"division", "wildcard"}) {
        auto& out = std::string(chain) == "division" ? tb.division : tb.wildcard;
        for (const auto& s : j.value(chain, Json::array())) {
            const std::string id = s.get<std::string>();
            if (!tb.labels.count(id)) p.add(std::string(chain) + ": step '" + id + "' is not defined in steps");
            out.push_back(id);
        }
        if (out.empty() || out.back() != "coin_toss") p.add(std::string(chain) + ": the chain must end with coin_toss so every tie is broken");
    }
    const Json cm = j.value("commonGamesMinimum", Json::object());
    tb.commonMinDivision = cm.value("division", 1);
    tb.commonMinWildcard = cm.value("wildcard", 4);
    tb.restartWhenReduced = j.value("restartWhenReduced", true);
    p.throw_if_any();
    return tb;
}

std::string TeamRecord::record() const
{
    return std::to_string(w) + "-" + std::to_string(l) + (t ? "-" + std::to_string(t) : "");
}

std::string TeamRecord::div_record() const
{
    return std::to_string(divW) + "-" + std::to_string(divL) + (divT ? "-" + std::to_string(divT) : "");
}

const TeamRecord& Standings::of(const std::string& id) const
{
    for (const auto& r : teams)
        if (r.teamId == id) return r;
    throw DataError("standings: unknown team " + id);
}

TeamRecord& Standings::of(const std::string& id)
{
    for (auto& r : teams)
        if (r.teamId == id) return r;
    throw DataError("standings: unknown team " + id);
}

std::map<std::string, int> Standings::division_finish() const
{
    std::map<std::string, int> out;
    for (const auto& r : teams) out[r.teamId] = r.divRank;
    return out;
}

namespace {

struct G {
    std::string opp;
    int pf, pa;
    bool div, conf;
    int tdf = 0, tda = 0; // touchdowns for / against
    int res() const { return pf > pa ? 1 : pf < pa ? -1 : 0; }
};

double pct_of(int w, int l, int t) { return (w + l + t) ? (w + 0.5 * t) / (w + l + t) : 0.0; }

class Engine {
public:
    Engine(const League& L, const Tiebreakers& tb, std::uint64_t coinSeed, std::map<std::string, std::vector<G>>& games, std::map<std::string, TeamRecord*>& rec)
        : L_(L), tb_(tb), coin_{coinSeed}, games_(games), rec_(rec) {}

    struct Pick {
        std::string team;
        std::string step; // step that separated it ("" = no tie)
    };

    // Ranks a group of teams with equal records, best first.
    std::vector<Pick> rank(std::vector<std::string> group, const std::vector<std::string>& chain, int commonMin)
    {
        std::vector<Pick> out;
        while (group.size() > 1) {
            Pick p = best(group, chain, commonMin);
            out.push_back(p);
            group.erase(std::find(group.begin(), group.end(), p.team));
        }
        if (!group.empty()) out.push_back({group.front(), out.empty() ? "" : out.back().step});
        return out;
    }

    Pick best(std::vector<std::string> group, const std::vector<std::string>& chain, int commonMin)
    {
        std::string lastStep;
    restart:
        for (const auto& step : chain) {
            auto vals = metric(step, group, commonMin);
            if (!vals) continue;
            double top = -1e300;
            for (const auto& t : group) top = std::max(top, (*vals)[t]);
            std::vector<std::string> keep;
            for (const auto& t : group)
                if (std::fabs((*vals)[t] - top) < 1e-9) keep.push_back(t);
            if (keep.size() < group.size()) {
                lastStep = step;
                if (keep.size() == 1) return {keep.front(), step};
                group = keep;
                if (tb_.restartWhenReduced) goto restart;
            }
        }
        return {group.front(), lastStep.empty() ? "coin_toss" : lastStep};
    }

private:
    std::optional<std::map<std::string, double>> metric(const std::string& step, const std::vector<std::string>& group, int commonMin)
    {
        std::map<std::string, double> v;
        std::set<std::string> in(group.begin(), group.end());
        if (step == "head_to_head" || (step == "head_to_head_sweep" && group.size() == 2)) {
            std::map<std::pair<std::string, std::string>, int> meet;
            for (const auto& t : group) {
                int w = 0, l = 0, ti = 0;
                for (const auto& g : games_[t]) {
                    if (!in.count(g.opp)) continue;
                    meet[{std::min(t, g.opp), std::max(t, g.opp)}]++;
                    (g.res() > 0 ? w : g.res() < 0 ? l : ti)++;
                }
                v[t] = pct_of(w, l, ti);
            }
            // applies only when every pair met the same number of times (and at least once)
            int k = -1;
            for (std::size_t i = 0; i < group.size(); ++i)
                for (std::size_t j = i + 1; j < group.size(); ++j) {
                    const int m = meet[{std::min(group[i], group[j]), std::max(group[i], group[j])}] / 2; // each game counted from both sides
                    if (m == 0 || (k >= 0 && m != k)) return std::nullopt;
                    k = m;
                }
            return v;
        }
        if (step == "head_to_head_sweep") {
            // Only when one team beat every other tied team, or one lost to every other.
            for (const auto& t : group) {
                bool beatAll = true, lostAll = true;
                for (const auto& o : group) {
                    if (o == t) continue;
                    int w = 0, l = 0, n = 0;
                    for (const auto& g : games_[t])
                        if (g.opp == o) { ++n; w += g.res() > 0; l += g.res() < 0; }
                    beatAll = beatAll && n > 0 && w > 0 && l == 0;
                    lostAll = lostAll && n > 0 && l > 0 && w == 0;
                }
                if (beatAll) { for (const auto& x : group) v[x] = x == t ? 1.0 : 0.0; return v; }
                if (lostAll) { for (const auto& x : group) v[x] = x == t ? -1.0 : 0.0; return v; }
            }
            return std::nullopt;
        }
        if (step == "division_record" || step == "conference_record") {
            for (const auto& t : group) {
                const auto* r = rec_[t];
                v[t] = step == "division_record" ? pct_of(r->divW, r->divL, r->divT) : pct_of(r->confW, r->confL, r->confT);
            }
            return v;
        }
        if (step == "common_games" || step == "net_points_common") {
            std::set<std::string> common;
            bool first = true;
            for (const auto& t : group) {
                std::set<std::string> opps;
                for (const auto& g : games_[t])
                    if (!in.count(g.opp)) opps.insert(g.opp);
                if (first) { common = opps; first = false; }
                else {
                    std::set<std::string> x;
                    std::set_intersection(common.begin(), common.end(), opps.begin(), opps.end(), std::inserter(x, x.begin()));
                    common = x;
                }
            }
            for (const auto& t : group) {
                int w = 0, l = 0, ti = 0, n = 0, net = 0;
                for (const auto& g : games_[t])
                    if (common.count(g.opp)) { ++n; (g.res() > 0 ? w : g.res() < 0 ? l : ti)++; net += g.pf - g.pa; }
                if (n < commonMin) return std::nullopt;
                v[t] = step == "common_games" ? pct_of(w, l, ti) : net;
            }
            return v;
        }
        if (step == "strength_of_victory" || step == "strength_of_schedule") {
            for (const auto& t : group) {
                double num = 0, den = 0;
                for (const auto& g : games_[t]) {
                    if (step == "strength_of_victory" && g.res() <= 0) continue;
                    const auto* o = rec_[g.opp];
                    num += o->w + 0.5 * o->t;
                    den += o->w + o->l + o->t;
                }
                v[t] = den > 0 ? num / den : 0.0;
            }
            return v;
        }
        if (step == "net_points_conference" || step == "net_points_all") {
            for (const auto& t : group) {
                int net = 0;
                for (const auto& g : games_[t])
                    if (step == "net_points_all" || g.conf) net += g.pf - g.pa;
                v[t] = net;
            }
            return v;
        }
        if (step == "combined_rank_conference" || step == "combined_rank_all") {
            // rank in points scored + rank in points allowed among the conference (or league); lower is better
            std::vector<std::string> pool;
            for (const auto& [id, r] : rec_)
                if (step == "combined_rank_all" || L_.same_conference(id, group.front())) pool.push_back(id);
            auto rank_of = [&](const std::string& t, bool scored) {
                const int mine = scored ? rec_[t]->pf : rec_[t]->pa;
                int better = 0;
                for (const auto& o : pool) {
                    const int x = scored ? rec_[o]->pf : rec_[o]->pa;
                    if (scored ? x > mine : x < mine) ++better;
                }
                return better + 1;
            };
            for (const auto& t : group) v[t] = -static_cast<double>(rank_of(t, true) + rank_of(t, false));
            return v;
        }
        if (step == "net_touchdowns") {
            for (const auto& t : group) {
                int net = 0;
                for (const auto& g : games_[t]) net += g.tdf - g.tda;
                v[t] = net;
            }
            return v;
        }
        if (step == "coin_toss") {
            for (const auto& t : group) v[t] = coin_.unit("coin/" + t);
            return v;
        }
        return std::nullopt;
    }

    const League& L_;
    const Tiebreakers& tb_;
    KeyedNoise coin_;
    std::map<std::string, std::vector<G>>& games_;
    std::map<std::string, TeamRecord*>& rec_;
};

std::string join_names(const League& L, const std::vector<std::string>& ids)
{
    std::string s;
    for (std::size_t i = 0; i < ids.size(); ++i) s += (i ? (i + 1 == ids.size() ? " and " : ", ") : "") + L.team(ids[i]).fullName;
    return s;
}

// Sorts teams by win percentage (best first) and breaks every tie with the given chain.
std::vector<Engine::Pick> order_teams(Engine& E, std::vector<std::string> teams, std::map<std::string, TeamRecord*>& rec,
                                      const std::vector<std::string>& chain, int commonMin, std::map<std::string, std::vector<std::string>>* tiedWith)
{
    std::stable_sort(teams.begin(), teams.end(), [&](const std::string& a, const std::string& b) { return rec[a]->pct() > rec[b]->pct(); });
    std::vector<Engine::Pick> out;
    for (std::size_t i = 0; i < teams.size();) {
        std::size_t j = i + 1;
        while (j < teams.size() && std::fabs(rec[teams[j]]->pct() - rec[teams[i]]->pct()) < 1e-12) ++j;
        std::vector<std::string> group(teams.begin() + static_cast<long>(i), teams.begin() + static_cast<long>(j));
        if (group.size() == 1) out.push_back({group[0], ""});
        else {
            auto ranked = E.rank(group, chain, commonMin);
            for (const auto& p : ranked) {
                out.push_back(p);
                if (tiedWith) for (const auto& g : group) if (g != p.team) (*tiedWith)[p.team].push_back(g);
            }
        }
        i = j;
    }
    return out;
}

} // namespace

Standings compute_standings(const League& L, const std::vector<GameResult>& results, const Tiebreakers& tb, std::uint64_t coinSeed)
{
    Standings S;
    for (const auto& t : L.teams) {
        TeamRecord r;
        r.teamId = t.id;
        S.teams.push_back(r);
    }
    std::map<std::string, TeamRecord*> rec;
    for (auto& r : S.teams) rec[r.teamId] = &r;
    std::map<std::string, std::vector<G>> games;
    for (const auto& g : results) {
        if (!rec.count(g.home) || !rec.count(g.away)) throw DataError("result " + g.gameId + " names a team outside the league");
        const bool div = L.same_division(g.home, g.away), conf = L.same_conference(g.home, g.away);
        games[g.home].push_back({g.away, g.homeScore, g.awayScore, div, conf, g.homeTd, g.awayTd});
        games[g.away].push_back({g.home, g.awayScore, g.homeScore, div, conf, g.awayTd, g.homeTd});
        for (const auto& [me, pf, pa] : {std::tuple{g.home, g.homeScore, g.awayScore}, std::tuple{g.away, g.awayScore, g.homeScore}}) {
            TeamRecord& r = *rec[me];
            r.pf += pf;
            r.pa += pa;
            const int res = pf > pa ? 1 : pf < pa ? -1 : 0;
            (res > 0 ? r.w : res < 0 ? r.l : r.t)++;
            if (div) (res > 0 ? r.divW : res < 0 ? r.divL : r.divT)++;
            if (conf) (res > 0 ? r.confW : res < 0 ? r.confL : r.confT)++;
        }
    }
    Engine E(L, tb, coinSeed, games, rec);

    // Division ranks
    for (const auto& d : L.divisions) {
        std::map<std::string, std::vector<std::string>> tied;
        const auto order = order_teams(E, d.teams, rec, tb.division, tb.commonMinDivision, &tied);
        for (std::size_t i = 0; i < order.size(); ++i) {
            TeamRecord& r = *rec[order[i].team];
            r.divRank = static_cast<int>(i) + 1;
            if (!order[i].step.empty() && tied.count(r.teamId) && i + 1 < order.size()) {
                // name the teams it finished ahead of in its tie
                std::vector<std::string> behind;
                for (std::size_t j = i + 1; j < order.size(); ++j)
                    if (std::find(tied[r.teamId].begin(), tied[r.teamId].end(), order[j].team) != tied[r.teamId].end()) behind.push_back(order[j].team);
                if (!behind.empty()) {
                    r.divRankReason = "finished ahead of " + join_names(L, behind) + " (same record) on " + tb.label(order[i].step);
                    r.divRankStep = order[i].step;
                }
            }
        }
    }

    // Seeds per conference
    const int seeds = L.seeds_per_conference();
    for (const auto& c : L.conferences) {
        std::vector<std::string> winners, rest;
        for (const auto& did : c.divisions)
            for (const auto& t : L.division(did).teams) (rec[t]->divRank == 1 ? winners : rest).push_back(t);
        std::vector<std::string>& out = S.seeds[c.id];
        std::map<std::string, std::vector<std::string>> tied;
        const auto wo = order_teams(E, winners, rec, tb.wildcard, tb.commonMinWildcard, &tied);
        for (std::size_t i = 0; i < wo.size() && static_cast<int>(out.size()) < seeds; ++i) {
            TeamRecord& r = *rec[wo[i].team];
            out.push_back(r.teamId);
            r.seed = static_cast<int>(out.size());
            r.seedReason = "Won the " + L.division(L.team(r.teamId).divisionId).name + " division (" + r.record() + ")";
            if (!r.divRankReason.empty()) r.seedReason += "; " + r.divRankReason;
            if (!wo[i].step.empty() && i + 1 < wo.size() && tied.count(r.teamId)) {
                std::vector<std::string> behind;
                for (std::size_t j = i + 1; j < wo.size(); ++j)
                    if (std::find(tied[r.teamId].begin(), tied[r.teamId].end(), wo[j].team) != tied[r.teamId].end()) behind.push_back(wo[j].team);
                if (!behind.empty()) {
                    r.seedReason += " · seeded ahead of " + join_names(L, behind) + " (same record) on " + tb.label(wo[i].step);
                    r.seedStep = wo[i].step;
                }
            }
        }
        // Wild cards
        while (static_cast<int>(out.size()) < seeds && !rest.empty()) {
            double top = -1;
            for (const auto& t : rest) top = std::max(top, rec[t]->pct());
            std::vector<std::string> tiedTeams;
            for (const auto& t : rest)
                if (std::fabs(rec[t]->pct() - top) < 1e-12) tiedTeams.push_back(t);
            // only the best-ranked team of each division stays in a wild-card tie
            std::map<std::string, std::string> bestOfDiv;
            for (const auto& t : tiedTeams) {
                const auto& d = L.team(t).divisionId;
                if (!bestOfDiv.count(d) || rec[t]->divRank < rec[bestOfDiv[d]]->divRank) bestOfDiv[d] = t;
            }
            std::vector<std::string> reduced;
            for (const auto& t : tiedTeams)
                if (bestOfDiv[L.team(t).divisionId] == t) reduced.push_back(t);
            Engine::Pick pick{reduced.front(), ""};
            if (reduced.size() > 1) pick = E.best(reduced, tb.wildcard, tb.commonMinWildcard);
            TeamRecord& r = *rec[pick.team];
            out.push_back(r.teamId);
            r.seed = static_cast<int>(out.size());
            r.seedReason = "Wild card (" + r.record() + ")";
            std::vector<std::string> others;
            for (const auto& t : tiedTeams)
                if (t != pick.team) others.push_back(t);
            if (!others.empty()) {
                std::vector<std::string> sameDiv, otherDiv;
                for (const auto& o : others) (L.same_division(o, pick.team) ? sameDiv : otherDiv).push_back(o);
                if (!otherDiv.empty()) {
                    std::vector<std::string> cut;
                    for (const auto& o : otherDiv)
                        if (std::find(reduced.begin(), reduced.end(), o) == reduced.end()) cut.push_back(o);
                    r.seedReason += " · won a tie with " + join_names(L, otherDiv) + " on " + tb.label(pick.step.empty() ? "coin_toss" : pick.step);
                    r.seedStep = pick.step.empty() ? "coin_toss" : pick.step;
                    if (!cut.empty()) r.seedReason += " (" + join_names(L, cut) + " dropped out as lower in their own division)";
                }
                if (!sameDiv.empty()) r.seedReason += " · finished above " + join_names(L, sameDiv) + " in the division";
            }
            rest.erase(std::find(rest.begin(), rest.end(), pick.team));
        }
        if (!L.rules.leagueAndCap.divisionWinnersGuaranteedTopSeeds) {
            // rule setting: the qualifiers are seeded purely by record (wild-card procedure for ties)
            std::map<std::string, std::vector<std::string>> tiedAll;
            const auto all = order_teams(E, out, rec, tb.wildcard, tb.commonMinWildcard, &tiedAll);
            out.clear();
            for (const auto& pk : all) {
                out.push_back(pk.team);
                TeamRecord& r = *rec[pk.team];
                r.seed = static_cast<int>(out.size());
                r.seedReason += " · seeded by record (division winners are not guaranteed the top seeds)";
            }
        }
    }
    return S;
}

Bracket run_playoffs(const League& L, const Standings& S, int season, const PlayFn& play)
{
    Bracket B;
    const int byes = L.rules.leagueAndCap.playoffByes;
    std::map<std::string, std::vector<std::string>> alive; // conference -> teams (seed order)
    std::map<std::string, int> seedOf;
    for (const auto& [conf, list] : S.seeds) {
        alive[conf] = list;
        for (std::size_t i = 0; i < list.size(); ++i) seedOf[list[i]] = static_cast<int>(i) + 1;
    }
    // number of conference rounds
    const int seeds = L.seeds_per_conference();
    int survivors = byes + (seeds - byes) / 2, rounds = 1;
    while (survivors > 1) { survivors /= 2; ++rounds; }
    auto roundName = [&](int r) {
        const int back = rounds - 1 - r; // 0 = conference final
        const auto& names = L.playoffRoundNames;
        if (back < static_cast<int>(names.size())) return names[names.size() - 1 - static_cast<std::size_t>(back)];
        return "Round " + std::to_string(r + 1);
    };
    auto game = [&](const std::string& round, const std::string& conf, const std::string& home, const std::string& away, bool neutral) {
        PlayoffGame g;
        g.round = round;
        g.conference = conf;
        g.home = home;
        g.away = away;
        g.neutral = neutral;
        const auto [hs, as] = play(home, away, neutral);
        if (hs == as) throw DataError("playoff game " + home + " v " + away + " ended in a tie; play() must decide a winner");
        g.homeScore = hs;
        g.awayScore = as;
        g.winner = hs > as ? home : away;
        if (neutral) g.site = L.championshipSite;
        return g;
    };
    for (int r = 0; r < rounds; ++r) {
        for (const auto& c : L.conferences) {
            auto& list = alive[c.id];
            // reseed: best remaining seed hosts the worst. Fixed bracket: keep the bracket order built by the
            // previous round (byes first, then winners in pairing order), so 1 meets the 4/5 winner.
            if (r == 0 || L.rules.leagueAndCap.playoffReseed)
                std::sort(list.begin(), list.end(), [&](const std::string& a, const std::string& b) { return seedOf[a] < seedOf[b]; });
            PlayoffRound pr;
            pr.name = roundName(r);
            pr.conference = c.id;
            std::vector<std::string> playing(list.begin() + (r == 0 ? byes : 0), list.end());
            std::vector<std::string> next(list.begin(), list.begin() + (r == 0 ? byes : 0));
            for (std::size_t i = 0; i < playing.size() / 2; ++i) {
                std::string home = playing[i], away = playing[playing.size() - 1 - i];
                if (seedOf[away] < seedOf[home]) std::swap(home, away); // the better seed always hosts
                const PlayoffGame g = game(pr.name, c.id, home, away, false);
                pr.games.push_back(g);
                next.push_back(g.winner);
            }
            list = next;
            B.rounds.push_back(pr);
        }
    }
    if (L.conferences.size() == 1) {
        B.champion = alive[L.conferences[0].id].front();
        return B;
    }
    // Championship: conference champions at a neutral site. The listed "home" side alternates by season
    // between the conferences unless one champion has the better seed.
    const std::string a = alive[L.conferences[0].id].front(), b = alive[L.conferences[1].id].front();
    std::string home = season % 2 == 0 ? a : b, away = home == a ? b : a;
    if (seedOf[a] != seedOf[b]) { home = seedOf[a] < seedOf[b] ? a : b; away = home == a ? b : a; }
    PlayoffRound fin;
    fin.name = L.championship;
    fin.games.push_back(game(L.championship, "", home, away, true));
    B.champion = fin.games[0].winner;
    B.rounds.push_back(fin);
    return B;
}

} // namespace fmgmt
