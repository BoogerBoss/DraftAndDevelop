// tune --stability [SEASONS] - how much a player's ratings decide his stats (#14 B4 sim issues, 2026-12-02).
//
// A 32-team league whose players have fixed, varied ratings (each man a quality ~ N(0, 8) on every rating, plus his
// own N(0, 4) per rating) plays two 17-game seasons on different seeds; each stat is measured per player in each
// season and the two seasons correlated (Pearson r over the players past the stat's sample floor). Ratings never
// change between the seasons, so r is how much of the stat the man decides - the ceiling a real league's year-to-year
// r sits under (players age, move and change roles). The metrics are the analytics hub's (management's
// analytics_ingest.cpp definitions), the real r from the B4 write-up (docs/handoffs/analytics-bands-b4.md: sacks per
// pressure and contested catches about 0, coverage about 8% of next year explained - r 0.28 - rushing EPA negligible,
// EPA a dropback 0.45-0.60); "est." marks my estimate of a stable style's r.
//
// Every number here is a placeholder to tune (the league's spread, the floors).

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

#include "ep.h"
#include "footballsim/game.h"
#include "footballsim/rng.h"

using namespace fsim;
using namespace tunetools;

namespace {

constexpr int kTeams = 32, kWeeks = 17;

struct Rand {
    Pcg32 r;
    explicit Rand(std::uint64_t s) : r(s) {}
    double normal()
    {
        const double u1 = std::max(1e-9, double(r.next_unit())), u2 = double(r.next_unit());
        return std::sqrt(-2 * std::log(u1)) * std::cos(6.283185307179586 * u2);
    }
};

int shift(int v, double d) { return v < 0 ? v : std::clamp(int(std::lround(v + d)), 1, 99); }

void vary(SkillRatings& s, Rand& g)
{
    const double q = 8 * g.normal();
    for (int* v : {&s.speed, &s.hit_power, &s.trucking, &s.break_tackle, &s.balance, &s.route_running, &s.hands, &s.man_coverage, &s.press,
                   &s.release, &s.tackling, &s.block_shedding, &s.elusiveness, &s.ball_skills, &s.ball_tracking, &s.blocking, &s.ball_security,
                   &s.anticipation, &s.play_recognition, &s.vision, &s.pursuit})
        *v = shift(*v, q + 4 * g.normal());
}
void vary(LinemanRatings& l, Rand& g)
{
    const double q = 8 * g.normal();
    for (int* v : {&l.strength, &l.speed, &l.balance, &l.footwork, &l.technique, &l.power_moves, &l.finesse_moves, &l.anchor, &l.anticipation,
                   &l.pursuit})
        *v = shift(*v, q + 4 * g.normal());
}
void vary(QbRatings& b, Rand& g)
{
    const double q = 8 * g.normal();
    for (int* v : {&b.arm, &b.accuracy, &b.decisions, &b.pocket}) *v = shift(*v, q + 4 * g.normal());
    // His style (#74 tendencies), as a management league's QBs carry: anywhere from 10 to 90.
    for (int* v : {&b.aggression, &b.throws_deep, &b.scramble, &b.throw_away}) *v = 10 + int(g.r.next_u32() % 81u);
}

Team make_team(int id)
{
    Team t;
    Rand g(0x5747ULL * 1000003ULL + std::uint64_t(id) * 7919ULL);
    t.name = "T" + std::to_string(id);
    vary(t.qb, g);
    for (SkillRatings& s : t.receivers) vary(s, g);
    for (SkillRatings& s : t.defenders) vary(s, g);
    for (SkillRatings& s : t.backers) vary(s, g);
    for (LinemanRatings& l : t.line) vary(l, g);
    for (LinemanRatings& l : t.rush) vary(l, g);
    return t;
}

// One season's counts for a player (team, person).
struct Counts {
    double aimed = 0, great = 0, deep = 0, third_att = 0, third_short = 0, db = 0, db_epa = 0, pressured = 0, pr_sacked = 0;
    double rush_pressures = 0, rush_sacks = 0;
    double cov_snaps = 0, cov_yards = 0;
    double carries = 0, carry_epa = 0;
    double contested_t = 0, contested_c = 0;
};
using Key = std::pair<int, int>;
using Season = std::map<Key, Counts>;

struct GameOut {
    int home = 0, away = 0;
    std::vector<PlayRecord> plays;
    std::array<std::array<int, kPeople>, 2> snaps{};
    int margin = 0;
};

using Owner = std::array<std::array<int, kPeople>, kTeams>; // [team this season][person] -> the player's own team

void ingest(Season& S, const GameOut& g, const EpTable& ep, const Owner& own)
{
    const int team[2] = {g.home, g.away};
    std::array<double, 2> d_plays{}, d_drop{}; // by the defending side
    for (const PlayRecord& r : g.plays) {
        if (!scrimmage(r.kind) || !r.counted) continue;
        const int o = r.offense, d = 1 - o;
        d_plays[std::size_t(d)] += 1;
        const bool dropback = r.kind == PlayKind::Pass || r.kind == PlayKind::Sack || r.kind == PlayKind::Scramble;
        d_drop[std::size_t(d)] += dropback;
        const double e = epa_of(ep, r);
        auto at = [&](int side, int person) -> Counts& { return S[{own[std::size_t(team[side])][std::size_t(person)], person}]; };
        if (dropback && r.passer >= 0) {
            Counts& q = at(o, r.passer);
            q.db += 1;
            q.db_epa += e;
            if (r.pressured || r.kind == PlayKind::Sack) {
                q.pressured += 1;
                q.pr_sacked += r.kind == PlayKind::Sack;
            }
        }
        if (dropback) {
            if (r.pressurer >= 0) at(d, r.pressurer).rush_pressures += 1;
            if (r.sacker >= 0) {
                at(d, r.sacker).rush_sacks += 1;
                if (r.pressurer < 0) at(d, r.sacker).rush_pressures += 1;
            }
        }
        if (r.kind == PlayKind::Pass && !r.throwaway && r.passer >= 0) {
            Counts& q = at(o, r.passer);
            const double air = r.air_yards / 10.0, sepT = r.sep_throw >= 0 ? r.sep_throw / 10.0 : -1.0;
            q.aimed += 1;
            q.deep += air >= 20;
            if (r.down == 3) {
                q.third_att += 1;
                q.third_short += air < r.distance;
            }
            q.great += r.completed && (r.contested || (sepT >= 0 && sepT < 1.0));
            const int tg = r.target >= 0 ? r.target : r.intended;
            if (tg >= 0) {
                at(o, tg).contested_t += r.contested;
                at(o, tg).contested_c += r.contested && r.completed;
            }
            if (r.covered_by >= 0) at(d, r.covered_by).cov_yards += r.completed ? r.yards : 0;
        }
        if (r.kind == PlayKind::Run && r.carrier >= 0 && r.carrier != kPersonQB) {
            at(o, r.carrier).carries += 1;
            at(o, r.carrier).carry_epa += e;
        }
    }
    for (int side = 0; side < 2; ++side) {
        const double share = d_plays[std::size_t(side)] > 0 ? d_drop[std::size_t(side)] / d_plays[std::size_t(side)] : 0;
        for (int p = kPersonDefender; p < kPersonDefender + 7; ++p) S[{own[std::size_t(team[side])][std::size_t(p)], p}].cov_snaps += g.snaps[std::size_t(side)][std::size_t(p)] * share;
        for (int p = kPersonBacker; p < kPersonBacker + 2; ++p) S[{own[std::size_t(team[side])][std::size_t(p)], p}].cov_snaps += g.snaps[std::size_t(side)][std::size_t(p)] * share;
    }
}

struct Metric {
    const char* name;
    double real; // real football's year-to-year r (the B4 write-up / research), -1 not given
    double (*num)(const Counts&);
    double (*den)(const Counts&);
    double floor;
};

double pearson(const std::vector<double>& a, const std::vector<double>& b)
{
    const std::size_t n = a.size();
    if (n < 3) return 0;
    double ma = 0, mb = 0;
    for (std::size_t i = 0; i < n; ++i) ma += a[i], mb += b[i];
    ma /= double(n), mb /= double(n);
    double sab = 0, saa = 0, sbb = 0;
    for (std::size_t i = 0; i < n; ++i) sab += (a[i] - ma) * (b[i] - mb), saa += (a[i] - ma) * (a[i] - ma), sbb += (b[i] - mb) * (b[i] - mb);
    return saa > 0 && sbb > 0 ? sab / std::sqrt(saa * sbb) : 0;
}

} // namespace

// Every season's games: 17 weeks, each a random pairing of the 32 teams (home first), on its own seeds.
bool g_stab_no_momentum = false, g_stab_no_injuries = false; // --stab-nomomentum, --stab-noinjuries
bool g_stab_shuffle = false; // --stab-shuffle: each season deals every starter to another team (his identity follows him)

int run_stability(int seasons)
{
    seasons = std::max(2, seasons);
    std::vector<Team> teams;
    for (int i = 0; i < kTeams; ++i) teams.push_back(make_team(i));
    std::vector<Season> S(static_cast<std::size_t>(seasons));
    EpTable ep;
    std::vector<std::vector<GameOut>> all(static_cast<std::size_t>(seasons));
    double margin_sum = 0, wins = 0, margin_n = 0;
    std::vector<Owner> owners(static_cast<std::size_t>(seasons));
    std::vector<std::vector<Team>> rosters(static_cast<std::size_t>(seasons));
    for (int s = 0; s < seasons; ++s) {
        Owner& own = owners[std::size_t(s)];
        for (int t = 0; t < kTeams; ++t)
            for (int p = 0; p < kPeople; ++p) own[std::size_t(t)][std::size_t(p)] = t;
        std::vector<Team>& ro = rosters[std::size_t(s)];
        ro = teams;
        if (g_stab_shuffle && s > 0) {
            Rand sh(0x5F0FFULL + std::uint64_t(s) * 31337ULL);
            // A person slot's players dealt round the league: slot p on team t is team perm[t]'s man.
            auto deal = [&](int person, auto get) {
                std::vector<int> perm(kTeams);
                for (int i = 0; i < kTeams; ++i) perm[std::size_t(i)] = i;
                for (int i = kTeams - 1; i > 0; --i) std::swap(perm[std::size_t(i)], perm[std::size_t(sh.r.next_u32() % std::uint32_t(i + 1))]);
                for (int t = 0; t < kTeams; ++t) {
                    get(ro[std::size_t(t)]) = get(teams[std::size_t(perm[std::size_t(t)])]);
                    own[std::size_t(t)][std::size_t(person)] = perm[std::size_t(t)];
                }
            };
            deal(kPersonQB, [](Team& t) -> QbRatings& { return t.qb; });
            for (int k = 0; k < 5; ++k) deal(kPersonReceiver + k, [k](Team& t) -> SkillRatings& { return t.receivers[std::size_t(k)]; });
            for (int k = 0; k < 5; ++k) deal(kPersonLine + k, [k](Team& t) -> LinemanRatings& { return t.line[std::size_t(k)]; });
            for (int k = 0; k < 4; ++k) deal(kPersonRush + k, [k](Team& t) -> LinemanRatings& { return t.rush[std::size_t(k)]; });
            for (int k = 0; k < 7; ++k) deal(kPersonDefender + k, [k](Team& t) -> SkillRatings& { return t.defenders[std::size_t(k)]; });
            for (int k = 0; k < 2; ++k) deal(kPersonBacker + k, [k](Team& t) -> SkillRatings& { return t.backers[std::size_t(k)]; });
        }
        std::vector<std::pair<int, int>> games;
        Rand g(0xA11CEULL + std::uint64_t(s) * 104729ULL);
        for (int w = 0; w < kWeeks; ++w) {
            std::vector<int> order(kTeams);
            for (int i = 0; i < kTeams; ++i) order[std::size_t(i)] = i;
            for (int i = kTeams - 1; i > 0; --i) std::swap(order[std::size_t(i)], order[std::size_t(g.r.next_u32() % std::uint32_t(i + 1))]);
            for (int i = 0; i < kTeams; i += 2) games.push_back({order[std::size_t(i)], order[std::size_t(i + 1)]});
        }
        std::vector<GameOut>& out = all[std::size_t(s)];
        out.resize(games.size());
        par_for_p(int(games.size()), [&](int i) {
            GameSetup gs;
            gs.teams[0] = ro[std::size_t(games[std::size_t(i)].first)];
            gs.teams[1] = ro[std::size_t(games[std::size_t(i)].second)];
            gs.rules.momentum.on = !g_stab_no_momentum;
            gs.rules.injuries.on = !g_stab_no_injuries;
            gs.seed = 0x57AB1EULL + std::uint64_t(s) * 1000003ULL + std::uint64_t(i) * 7919ULL;
            Game game(gs);
            game.play_all();
            GameOut& o = out[std::size_t(i)];
            o.home = games[std::size_t(i)].first;
            o.away = games[std::size_t(i)].second;
            o.plays = game.plays();
            for (int t = 0; t < 2; ++t)
                for (int p = 0; p < kPeople; ++p) o.snaps[std::size_t(t)][std::size_t(p)] = game.load(t, p).snaps;
            o.margin = game.state().score[0] - game.state().score[1];
        });
        for (const GameOut& o : out) add_game(ep, o.plays);
    }
    // Each team's season margin and wins: points of margin per win (the season's margin against its wins over .500).
    std::vector<double> tm, tw;
    for (int s = 0; s < seasons; ++s) {
        std::vector<double> m(kTeams, 0), w(kTeams, 0);
        for (const GameOut& o : all[std::size_t(s)]) {
            ingest(S[std::size_t(s)], o, ep, owners[std::size_t(s)]);
            m[std::size_t(o.home)] += o.margin, m[std::size_t(o.away)] -= o.margin;
            w[std::size_t(o.home)] += o.margin > 0 ? 1 : o.margin == 0 ? 0.5 : 0;
            w[std::size_t(o.away)] += o.margin < 0 ? 1 : o.margin == 0 ? 0.5 : 0;
        }
        for (int t = 0; t < kTeams; ++t) tm.push_back(m[std::size_t(t)]), tw.push_back(w[std::size_t(t)] - kWeeks / 2.0);
    }
    {
        double sxy = 0, sxx = 0;
        for (std::size_t i = 0; i < tm.size(); ++i) sxy += tm[i] * tw[i], sxx += tw[i] * tw[i];
        margin_sum = sxx > 0 ? sxy / sxx : 0; // points of margin per win over .500 (least squares through the origin)
        (void)wins, (void)margin_n;
    }

    const Metric metrics[] = {
        {"pass rusher: sacks per pressure", 0.0, [](const Counts& c) { return c.rush_sacks; }, [](const Counts& c) { return c.rush_pressures; }, 15},
        {"coverage: yards per coverage snap", 0.28, [](const Counts& c) { return c.cov_yards; }, [](const Counts& c) { return c.cov_snaps; }, 150},
        {"back: EPA per carry", 0.05, [](const Counts& c) { return c.carry_epa; }, [](const Counts& c) { return c.carries; }, 60},
        {"receiver: contested-catch rate", 0.0, [](const Counts& c) { return c.contested_c; }, [](const Counts& c) { return c.contested_t; }, 12},
        {"QB: great throws (Rob: skill)", 0.40, [](const Counts& c) { return c.great; }, [](const Counts& c) { return c.aimed; }, 120},
        {"QB: deep-throw rate (real est.)", 0.65, [](const Counts& c) { return c.deep; }, [](const Counts& c) { return c.aimed; }, 120},
        {"QB: 3rd-down short of the sticks (real est.)", 0.50, [](const Counts& c) { return c.third_short; }, [](const Counts& c) { return c.third_att; }, 30},
        {"QB: EPA per dropback (control)", 0.50, [](const Counts& c) { return c.db_epa; }, [](const Counts& c) { return c.db; }, 120},
        {"QB: sacks per pressure faced (real est.)", 0.60, [](const Counts& c) { return c.pr_sacked; }, [](const Counts& c) { return c.pressured; }, 40},
    };
    std::string text;
    char line[512];
    std::snprintf(line, sizeof line,
                  "Stability (tune --stability %d%s%s%s): a 32-team league, fixed varied ratings, %d 17-game seasons; r = season against season\n"
                  "(mean over consecutive pairs), players past the floor. Ratings never change, so r is the share of the stat the\n"
                  "man decides: a real league's year-to-year r sits under it. Points of margin per win over .500: %.1f (real mid-to-high 30s).\n\n"
                  "%-44s %7s %9s %7s %6s\n",
                  seasons, g_stab_no_momentum ? " --stab-nomomentum" : "", g_stab_no_injuries ? " --stab-noinjuries" : "", g_stab_shuffle ? " --stab-shuffle" : "", seasons, margin_sum, "stat", "sim r", "in role", "real r", "n");
    text += line;
    // "In role": the same r after each role's (person slot's) mean is taken out of each season - what the man's ratings
    // decide beyond where he lines up (an edge against a tackle, a slot corner against a safety).
    for (const Metric& m : metrics) {
        double rsum = 0, rrole = 0;
        int pairs = 0, n = 0;
        for (int s = 0; s + 1 < seasons; ++s) {
            std::vector<double> a, b;
            for (const auto& [k, c] : S[std::size_t(s)]) {
                const auto it = S[std::size_t(s + 1)].find(k);
                if (it == S[std::size_t(s + 1)].end()) continue;
                if (m.den(c) < m.floor || m.den(it->second) < m.floor) continue;
                a.push_back(m.num(c) / m.den(c));
                b.push_back(m.num(it->second) / m.den(it->second));
            }
            rsum += pearson(a, b);
            {
                std::vector<int> role;
                for (const auto& [k, c] : S[std::size_t(s)]) {
                    const auto it = S[std::size_t(s + 1)].find(k);
                    if (it == S[std::size_t(s + 1)].end() || m.den(c) < m.floor || m.den(it->second) < m.floor) continue;
                    role.push_back(k.second);
                }
                std::map<int, double> ma, mb;
                std::map<int, int> mn;
                for (std::size_t i = 0; i < a.size(); ++i) {
                    ma[role[i]] += a[i];
                    mb[role[i]] += b[i];
                    mn[role[i]] += 1;
                }
                std::vector<double> ra, rb;
                for (std::size_t i = 0; i < a.size(); ++i) {
                    if (mn[role[i]] < 3) continue;
                    ra.push_back(a[i] - ma[role[i]] / mn[role[i]]);
                    rb.push_back(b[i] - mb[role[i]] / mn[role[i]]);
                }
                rrole += pearson(ra, rb);
            }
            ++pairs;
            n = std::max(n, int(a.size()));
        }
        std::snprintf(line, sizeof line, "%-44s %7.2f %9.2f %7.2f %6d\n", m.name, pairs ? rsum / pairs : 0, pairs ? rrole / pairs : 0, m.real, n);
        text += line;
    }
    // By role (person slot), every season pooled: the rate and its sample, for the first four (the role-driven ones).
    text += "\nBy role (all seasons pooled; rate / sample):\n";
    for (int mi = 0; mi < 4; ++mi) {
        const Metric& m = metrics[mi];
        std::map<int, std::pair<double, double>> by;
        for (const Season& se : S)
            for (const auto& [k, c] : se) by[k.second].first += m.num(c), by[k.second].second += m.den(c);
        std::snprintf(line, sizeof line, "  %s:", m.name);
        text += line;
        for (const auto& [role, v] : by) {
            if (v.second < m.floor) continue;
            std::snprintf(line, sizeof line, " %s %.2f/%.0f;", person_name(role).c_str(), v.first / v.second, v.second);
            text += line;
        }
        text += "\n";
    }
    std::fputs(text.c_str(), stdout);
    if (FILE* f = std::fopen("docs/tuning-stability.txt", "w")) {
        std::fputs(text.c_str(), f);
        std::fclose(f);
    }
    return 0;
}
