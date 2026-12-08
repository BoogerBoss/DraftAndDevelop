// #14 Part B: management's analytics (analytics.h; docs/handoffs/analytics-hub-brief.md).
#include "footballmgmt/analytics.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <cstdio>
#include <numeric>
#include <set>
#include <stdexcept>
#include <tuple>
#include <unordered_map>

#include "footballmgmt/contracts.h"
#include "footballmgmt/health.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/staff.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

#define FMGMT_NAME_ITEM(x) #x,
const char* const kPNames[] = {FMGMT_PLAYER_COUNTS(FMGMT_NAME_ITEM)};
const char* const kTNames[] = {FMGMT_TEAM_COUNTS(FMGMT_NAME_ITEM)};
#undef FMGMT_NAME_ITEM

const Json& S(const World& w) { return w.analytics.settings; }
const Json& M(const World& w) { return w.analytics.models; }
double sv(const Json& j, const char* k, double d) { return j.is_object() && j.contains(k) ? j.at(k).get<double>() : d; }
double logistic(double x) { return 1.0 / (1.0 + std::exp(-x)); }
const double kNaN = std::numeric_limits<double>::quiet_NaN();

int pcount_index(const std::string& n)
{
    for (int i = 0; i < kPlayerCounts; ++i)
        if (n == kPNames[i]) return i;
    return -1;
}
int tcount_index(const std::string& n)
{
    for (int i = 0; i < kTeamCounts; ++i)
        if (n == kTNames[i]) return i;
    return -1;
}

// The formulas (B3): one per catalogue id.
enum F : int {
    f_adot, f_ttt, f_deep_rate, f_short_rate, f_short_of_sticks, f_first_read, f_cpoe, f_sack_rate, f_sacks_per_pressure,
    f_risky_rate, f_int_per_risky, f_great_rate, f_epa_db, f_success_db, f_scramble_rate,
    f_ybc, f_yaco, f_mtf, f_ryoe, f_stuff_rate, f_explosive_rate, f_bounce_rate, f_light_ypc, f_heavy_ypc, f_rush_epa,
    f_target_share, f_yprr, f_sep_catch, f_radot, f_yacoe, f_contested_rate, f_drop_rate,
    f_pbwr, f_beat_rate, f_sacks_allowed, f_stuff_behind, f_prwr, f_pressure_rate, f_sacks_per_pressure_d,
    f_run_stop_rate, f_missed_tackle_rate, f_tgt_per_cov, f_yds_per_cov, f_sep_allowed, f_rating_allowed,
    f_fg_poe, f_net_punt, f_in20_rate, f_war, f_surplus,
    f_adj_off, f_adj_def, f_pass_epa, f_run_epa, f_def_pass_epa, f_def_run_epa, f_st_epa, f_success_d1, f_success_d3,
    f_rz_td, f_early_pass_rate, f_pace, f_blitz_rate, f_box_avg, f_pers_11, f_pers_12, f_play_action_rate, f_exp_wins,
    f_one_score, f_luck, f_fourth_go_rate, f_fourth_agree, f_decision_wp,
    f_count
};
const std::unordered_map<std::string, int>& formula_ids()
{
    static const std::unordered_map<std::string, int> m = {
        {"adot", f_adot}, {"ttt", f_ttt}, {"deep_rate", f_deep_rate}, {"short_rate", f_short_rate}, {"short_of_sticks", f_short_of_sticks},
        {"first_read", f_first_read}, {"cpoe", f_cpoe}, {"sack_rate", f_sack_rate}, {"sacks_per_pressure", f_sacks_per_pressure},
        {"risky_rate", f_risky_rate}, {"int_per_risky", f_int_per_risky}, {"great_rate", f_great_rate}, {"epa_db", f_epa_db},
        {"success_db", f_success_db}, {"scramble_rate", f_scramble_rate}, {"ybc", f_ybc}, {"yaco", f_yaco}, {"mtf", f_mtf},
        {"ryoe", f_ryoe}, {"stuff_rate", f_stuff_rate}, {"explosive_rate", f_explosive_rate}, {"bounce_rate", f_bounce_rate},
        {"light_ypc", f_light_ypc}, {"heavy_ypc", f_heavy_ypc}, {"rush_epa", f_rush_epa}, {"target_share", f_target_share},
        {"yprr", f_yprr}, {"sep_catch", f_sep_catch}, {"radot", f_radot}, {"yacoe", f_yacoe}, {"contested_rate", f_contested_rate},
        {"drop_rate", f_drop_rate}, {"pbwr", f_pbwr}, {"beat_rate", f_beat_rate}, {"sacks_allowed", f_sacks_allowed},
        {"stuff_behind", f_stuff_behind}, {"prwr", f_prwr}, {"pressure_rate", f_pressure_rate},
        {"sacks_per_pressure_d", f_sacks_per_pressure_d}, {"run_stop_rate", f_run_stop_rate},
        {"missed_tackle_rate", f_missed_tackle_rate}, {"tgt_per_cov", f_tgt_per_cov}, {"yds_per_cov", f_yds_per_cov},
        {"sep_allowed", f_sep_allowed}, {"rating_allowed", f_rating_allowed}, {"fg_poe", f_fg_poe}, {"net_punt", f_net_punt},
        {"in20_rate", f_in20_rate}, {"war", f_war}, {"surplus", f_surplus}, {"adj_off", f_adj_off}, {"adj_def", f_adj_def}, {"pass_epa", f_pass_epa},
        {"run_epa", f_run_epa}, {"def_pass_epa", f_def_pass_epa}, {"def_run_epa", f_def_run_epa}, {"st_epa", f_st_epa},
        {"success_d1", f_success_d1}, {"success_d3", f_success_d3}, {"rz_td", f_rz_td}, {"early_pass_rate", f_early_pass_rate},
        {"pace", f_pace}, {"blitz_rate", f_blitz_rate}, {"box_avg", f_box_avg}, {"pers_11", f_pers_11}, {"pers_12", f_pers_12},
        {"play_action_rate", f_play_action_rate}, {"exp_wins", f_exp_wins}, {"one_score", f_one_score}, {"luck", f_luck},
        {"fourth_go_rate", f_fourth_go_rate}, {"fourth_agree", f_fourth_agree}, {"decision_wp", f_decision_wp}};
    return m;
}

MetricValue ratio(double num, double den, double threshold, double scale = 1.0)
{
    MetricValue v;
    v.sample = den;
    if (den <= 0) return v;
    v.has = true;
    v.value = num / den * scale;
    v.qualified = den >= threshold;
    return v;
}

double pythag(double pf, double pa)
{
    if (pf + pa <= 0) return 0.5;
    const double x = 2.37;
    return std::pow(pf, x) / (std::pow(pf, x) + std::pow(pa, x));
}

// table lookups with a fallback
double table1(const Json& t, std::size_t i, double fallback)
{
    if (!t.is_array() || t.empty()) return fallback;
    return t.at(std::min(i, t.size() - 1)).get<double>();
}

} // namespace

const char* player_count_name(int i) { return i >= 0 && i < kPlayerCounts ? kPNames[i] : ""; }
const char* team_count_name(int i) { return i >= 0 && i < kTeamCounts ? kTNames[i] : ""; }

void analytics_load(World& w)
{
    AnalyticsStore& A = w.analytics;
    if (w.dir.exists("analytics/analytics.json")) A.settings = w.dir.load("analytics/analytics.json");
    if (w.dir.exists("analytics/catalogue.json")) A.catalogue = w.dir.load("analytics/catalogue.json");
    if (w.dir.exists("analytics/models.json")) A.models = w.dir.load("analytics/models.json");
    A.defs.clear();
    if (!A.catalogue.contains("metrics")) return;
    for (const auto& j : A.catalogue.at("metrics")) {
        MetricDef m;
        m.id = j.at("id").get<std::string>();
        m.name = j.value("name", m.id);
        m.group = j.value("group", "");
        m.band = j.value("band", "Production");
        m.better = j.value("better", "high");
        m.sample = j.value("sample", "");
        m.fmt = j.value("fmt", "n2");
        m.high = j.value("high", "");
        m.low = j.value("low", "");
        m.threshold = j.value("threshold", 0.0);
        for (const auto& x : j.at("who")) m.who.push_back(x.get<std::string>());
        m.team = !m.who.empty() && m.who.front() == "team";
        const auto it = formula_ids().find(m.id);
        if (it == formula_ids().end()) throw std::runtime_error("analytics/catalogue.json: no formula for metric " + m.id);
        m.formula = it->second;
        if (!m.sample.empty() && (m.team ? tcount_index(m.sample) : pcount_index(m.sample)) < 0)
            throw std::runtime_error("analytics/catalogue.json: metric " + m.id + " has an unknown sample " + m.sample);
        A.defs.push_back(m);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// B2 the models

bool an_models_fitted(const World& w) { return M(w).value("fitted", false); }

double an_ep(const World& w, int down, int distance, int yardline)
{
    down = std::clamp(down, 1, 4);
    distance = std::max(1, distance);
    yardline = std::clamp(yardline, 1, 99);
    const Json& m = M(w);
    if (m.contains("ep")) {
        const Json& E = m.at("ep");
        const Json& bins = E.at("dist");
        std::size_t di = 0;
        while (di + 1 < bins.size() && distance > bins[di].get<int>()) ++di;
        const Json& row = E.at("table").at(static_cast<std::size_t>(down - 1)).at(di);
        const double step = E.value("yardStep", 5.0);
        // linear between bin centres
        const double x = (yardline - 0.5) / step - 0.5;
        const int n = static_cast<int>(row.size());
        const int i0 = std::clamp(static_cast<int>(std::floor(x)), 0, n - 1), i1 = std::min(n - 1, i0 + 1);
        const double f = std::clamp(x - i0, 0.0, 1.0);
        return row[static_cast<std::size_t>(i0)].get<double>() * (1 - f) + row[static_cast<std::size_t>(i1)].get<double>() * f;
    }
    return std::clamp(-1.5 + 0.075 * yardline - 0.45 * (down - 1) - 0.06 * std::max(0, distance - 10), -2.5, 6.5);
}

double an_wp(const World& w, const AnSituation& s)
{
    const double d = s.scoreOff - s.scoreDef;
    const double T = s.quarter <= 4 ? (4 - s.quarter) * 900.0 + s.clock / 10.0 : s.clock / 10.0;
    if (T <= 0 && s.quarter <= 4) return d > 0 ? 1.0 : d < 0 ? 0.0 : 0.5;
    const double ep = an_ep(w, s.down, s.distance, s.yardline);
    const double sc = std::sqrt(std::max(T, 1.0) / 3600.0 + 0.02);
    const double x[6] = {1.0, d / sc, ep / sc, (s.toOff - s.toDef) / sc * 0.1, s.offHome ? 1.0 : -1.0, d};
    double b[6] = {0.0, 0.11, 0.11, 0.05, 0.05, 0.0};
    if (M(w).contains("wp"))
        for (std::size_t i = 0; i < 6; ++i) b[i] = M(w).at("wp").at("b").at(i).get<double>();
    double z = 0;
    for (int i = 0; i < 6; ++i) z += b[i] * x[i];
    return std::clamp(logistic(z), 0.001, 0.999);
}

double an_xcomp(const World& w, double air, double sepThrow, bool pressured, bool blind, int readStep, double ttt)
{
    const double x[7] = {1.0, air / 10.0, std::clamp(sepThrow, -1.0, 6.0), pressured ? 1.0 : 0.0, blind ? 1.0 : 0.0, readStep > 0 ? 1.0 : 0.0, ttt};
    double b[7] = {1.2, -0.6, 0.5, -0.4, -0.6, -0.1, -0.1};
    if (M(w).contains("xcomp"))
        for (std::size_t i = 0; i < 7; ++i) b[i] = M(w).at("xcomp").at("b").at(i).get<double>();
    double z = 0;
    for (int i = 0; i < 7; ++i) z += b[i] * x[i];
    return logistic(z);
}

namespace {
std::size_t box_bin(int box) { return static_cast<std::size_t>(std::clamp(box - 5, 0, 4)); }
std::size_t dist_bin(int d) { return d <= 2 ? 0 : d <= 6 ? 1 : 2; }
std::size_t air_bin(double a) { return a <= 0 ? 0 : a <= 5 ? 1 : a <= 10 ? 2 : a <= 15 ? 3 : 4; }
std::size_t sep_bin(double s) { return s < 1 ? 0 : s < 2 ? 1 : s < 3 ? 2 : 3; }
} // namespace

double an_xrush(const World& w, int box, int distance, int yardline)
{
    double v = 4.3 - 0.4 * (box - 7);
    if (M(w).contains("xrush")) v = M(w).at("xrush").at("table").at(box_bin(box)).at(dist_bin(distance)).get<double>();
    return std::min(v, static_cast<double>(100 - yardline));
}

double an_xyac(const World& w, double air, double sepCatch)
{
    if (M(w).contains("xyac")) return M(w).at("xyac").at("table").at(air_bin(air)).at(sep_bin(sepCatch)).get<double>();
    return std::max(0.0, 5.0 - 0.15 * air + 0.8 * sepCatch);
}

double an_fg(const World& w, int distance)
{
    double b0 = 6.0, b1 = -1.1;
    if (M(w).contains("fg")) {
        b0 = M(w).at("fg").at("b").at(0).get<double>();
        b1 = M(w).at("fg").at("b").at(1).get<double>();
    }
    return logistic(b0 + b1 * distance / 10.0);
}

double an_convert(const World& w, int distance)
{
    const std::size_t i = static_cast<std::size_t>(std::clamp(distance, 1, 15) - 1);
    if (M(w).contains("convert")) return M(w).at("convert").at(i).get<double>();
    return std::clamp(0.68 - 0.04 * (distance - 1), 0.1, 0.9);
}

double an_punt_net(const World& w, int yardline)
{
    if (M(w).contains("puntNet")) return table1(M(w).at("puntNet"), static_cast<std::size_t>(std::clamp((yardline - 1) / 5, 0, 19)), 40.0);
    return 41.0 - std::max(0, yardline - 60) * 0.6;
}
double an_xp(const World& w) { return M(w).value("xp", 0.94); }
double an_two(const World& w) { return M(w).value("two", 0.48); }
double an_points_per_win(const World& w) { return M(w).value("pointsPerWin", 36.0); }

// ---------------------------------------------------------------------------------------------------------------
// B3 the catalogue

const std::vector<MetricDef>& an_metrics(const World& w) { return w.analytics.defs; }

int an_metric_index(const World& w, const std::string& id)
{
    const auto& d = w.analytics.defs;
    for (std::size_t i = 0; i < d.size(); ++i)
        if (d[i].id == id) return static_cast<int>(i);
    return -1;
}

double passer_rating(double att, double comp, double yards, double td, double ints)
{
    if (att <= 0) return 0;
    auto c = [](double x) { return std::clamp(x, 0.0, 2.375); };
    const double a = c((comp / att - 0.3) * 5), b = c((yards / att - 3) * 0.25), t = c(td / att * 20), i = c(2.375 - ints / att * 25);
    return (a + b + t + i) / 6 * 100;
}

MetricValue an_player_metric(const World& w, const MetricDef& m, const PCounts& c, const std::string& id, int season)
{
    auto C = [&](PC k) { return static_cast<double>(at(c, k)); };
    const double th = m.threshold;
    switch (m.formula) {
    case f_adot: return ratio(C(PC::air_sum), C(PC::aimed), th);
    case f_ttt: return ratio(C(PC::ttt_sum), C(PC::ttt_n), th, 0.1);
    case f_deep_rate: return ratio(C(PC::deep_n), C(PC::aimed), th);
    case f_short_rate: return ratio(C(PC::short_n), C(PC::aimed), th);
    case f_short_of_sticks: return ratio(C(PC::third_short), C(PC::third_att), th);
    case f_first_read: return ratio(C(PC::first_read), C(PC::read_n), th);
    case f_cpoe: return ratio(C(PC::aimed_comp) - C(PC::xcomp_sum), C(PC::aimed), th, 100.0);
    case f_sack_rate: return ratio(C(PC::sacked), C(PC::dropbacks), th);
    case f_sacks_per_pressure: return ratio(C(PC::sacks_pressured), C(PC::pressured_db), th);
    case f_risky_rate: return ratio(C(PC::risky), C(PC::aimed), th);
    case f_int_per_risky: return ratio(C(PC::risky_int), C(PC::risky), th);
    case f_great_rate: return ratio(C(PC::great), C(PC::aimed), th);
    case f_epa_db: return ratio(C(PC::db_epa), C(PC::dropbacks), th);
    case f_success_db: return ratio(C(PC::db_success), C(PC::dropbacks), th);
    case f_scramble_rate: return ratio(C(PC::scrambles), C(PC::dropbacks), th);
    case f_ybc: return ratio(C(PC::before_sum), C(PC::carries), th, 0.1);
    case f_yaco: return ratio(C(PC::after_sum), C(PC::carries), th, 0.1);
    case f_mtf: return ratio(C(PC::missed_forced), C(PC::carries), th);
    case f_ryoe: return ratio(C(PC::run_yards) - C(PC::xrush_sum), C(PC::carries), th);
    case f_stuff_rate: return ratio(C(PC::stuffs), C(PC::carries), th);
    case f_explosive_rate: return ratio(C(PC::explosive), C(PC::carries), th);
    case f_bounce_rate: return ratio(C(PC::bounces), C(PC::carries), th);
    case f_light_ypc: return ratio(C(PC::light_yds), C(PC::light_n), th);
    case f_heavy_ypc: return ratio(C(PC::heavy_yds), C(PC::heavy_n), th);
    case f_rush_epa: return ratio(C(PC::rush_epa), C(PC::carries), th);
    case f_target_share: return ratio(C(PC::targets), C(PC::team_att), th);
    case f_yprr: return ratio(C(PC::rec_yards), C(PC::routes), th);
    case f_sep_catch: return ratio(C(PC::sepc_sum), C(PC::sepc_n), th, 0.1);
    case f_radot: return ratio(C(PC::tgt_air_sum), C(PC::targets), th);
    case f_yacoe: return ratio(C(PC::yac_sum) - C(PC::xyac_sum), C(PC::xyac_n), th);
    case f_contested_rate: return ratio(C(PC::contested_c), C(PC::contested_t), th);
    case f_drop_rate: return ratio(C(PC::drops), C(PC::catchable), th);
    case f_pbwr: return ratio(C(PC::pb_held), C(PC::pb_25), th);
    case f_beat_rate: return ratio(C(PC::pb_beat), C(PC::pb_25), th);
    case f_sacks_allowed: return ratio(C(PC::sacks_allowed), C(PC::pb_25), th, 100.0);
    case f_stuff_behind: return ratio(C(PC::run_stuffs), C(PC::run_snaps), th);
    case f_prwr: return ratio(C(PC::pr_wins), C(PC::pr_25), th);
    case f_pressure_rate: return ratio(C(PC::rush_pressures), C(PC::pr_25), th);
    case f_sacks_per_pressure_d: return ratio(C(PC::rush_sacks), C(PC::rush_pressures), th);
    case f_run_stop_rate: return ratio(C(PC::run_stops), C(PC::snaps), th);
    case f_missed_tackle_rate: return ratio(C(PC::missed_tackles), C(PC::tackle_att), th);
    case f_tgt_per_cov: return ratio(C(PC::cov_targets), C(PC::cov_snaps), th);
    case f_yds_per_cov: return ratio(C(PC::cov_yards), C(PC::cov_snaps), th);
    case f_sep_allowed: return ratio(C(PC::cov_sep_sum), C(PC::cov_sep_n), th, 0.1);
    case f_rating_allowed: {
        MetricValue v = ratio(1, C(PC::cov_targets), th);
        if (v.has) v.value = passer_rating(C(PC::cov_targets), C(PC::cov_comp), C(PC::cov_yards), C(PC::cov_td), C(PC::cov_int));
        return v;
    }
    case f_fg_poe: {
        MetricValue v;
        v.sample = C(PC::fg_att);
        if (v.sample <= 0) return v;
        v.has = true;
        v.qualified = v.sample >= th;
        v.value = (C(PC::fg_made) - C(PC::fg_xmade)) * 3;
        return v;
    }
    case f_net_punt: return ratio(C(PC::punt_net), C(PC::punts), th);
    case f_in20_rate: return ratio(C(PC::punts_in20), C(PC::punts), th);
    case f_war: {
        // over the plays he was credited on (kickers and punters: their kicks; a lower bar)
        MetricValue v;
        v.sample = C(PC::credit_plays);
        if (v.sample <= 0 || id.empty()) return v;
        v.has = true;
        const std::string g = an_group_of(w, id);
        v.qualified = v.sample >= (g == "K" || g == "P" ? sv(S(w).value("war", Json::object()), "minKicks", 20) : th);
        v.value = an_war(w, id, season);
        return v;
    }
    case f_surplus: {
        // D3: his surplus value so far, $M (a season's, measured: WAR in dollars less his cap hit); WAR's sample
        MetricValue v;
        v.sample = C(PC::credit_plays);
        if (v.sample <= 0 || id.empty() || an_win_price(w, season) <= 0) return v;
        v.has = true;
        const std::string g = an_group_of(w, id);
        v.qualified = v.sample >= (g == "K" || g == "P" ? sv(S(w).value("war", Json::object()), "minKicks", 20) : th);
        v.value = an_surplus(w, id, season) / 1e6;
        return v;
    }
    default: return {};
    }
}

namespace {
// a team's season EPA a play allowed (defence) and gained (offence), and the league's
double season_rate(const AnTeamSeason& t, TC num, TC den)
{
    const double d = at(t.c, den);
    return d > 0 ? at(t.c, num) / d : 0.0;
}
} // namespace

MetricValue an_team_metric(const World& w, const MetricDef& m, const TCounts& c, const std::string& team, int season, int half)
{
    auto C = [&](TC k) { return static_cast<double>(at(c, k)); };
    const double th = m.threshold;
    auto adjusted = [&](bool offence) -> MetricValue {
        MetricValue v = offence ? ratio(C(TC::off_epa), C(TC::off_plays), th) : ratio(C(TC::def_epa), C(TC::def_plays), th);
        if (!v.has || team.empty() || half >= 0) return v;
        const auto ss = w.analytics.teams.find(season);
        if (ss == w.analytics.teams.end()) return v;
        const auto me = ss->second.find(team);
        if (me == ss->second.end() || me->second.log.empty()) return v;
        // the league's rate, and each opponent's (their defence when we have the ball, and so on)
        double lp = 0, le = 0;
        for (const auto& [id, t] : ss->second) {
            lp += at(t.c, offence ? TC::def_plays : TC::off_plays);
            le += at(t.c, offence ? TC::def_epa : TC::off_epa);
        }
        const double league = lp > 0 ? le / lp : 0.0;
        double adj = 0;
        int n = 0;
        for (const auto& g : me->second.log) {
            const auto o = ss->second.find(g.opp);
            if (o == ss->second.end()) continue;
            adj += (offence ? season_rate(o->second, TC::def_epa, TC::def_plays) : season_rate(o->second, TC::off_epa, TC::off_plays)) - league;
            ++n;
        }
        if (n > 0) v.value -= adj / n;
        return v;
    };
    switch (m.formula) {
    case f_adj_off: return adjusted(true);
    case f_adj_def: return adjusted(false);
    case f_pass_epa: return ratio(C(TC::off_pass_epa), C(TC::off_pass), th);
    case f_run_epa: return ratio(C(TC::off_run_epa), C(TC::off_run), th);
    case f_def_pass_epa: return ratio(C(TC::def_pass_epa), C(TC::def_pass), th);
    case f_def_run_epa: return ratio(C(TC::def_run_epa), C(TC::def_run), th);
    case f_st_epa: return ratio(C(TC::st_epa), C(TC::games), th);
    case f_success_d1: return ratio(C(TC::d1_s), C(TC::d1_n), th);
    case f_success_d3: return ratio(C(TC::d3_s), C(TC::d3_n), th);
    case f_rz_td: return ratio(C(TC::rz_td), C(TC::rz_trips), th);
    case f_early_pass_rate: return ratio(C(TC::early_pass), C(TC::early), th);
    case f_pace: return ratio(C(TC::off_plays), C(TC::games), th);
    case f_blitz_rate: return ratio(C(TC::def_blitz), C(TC::def_dropbacks), th);
    case f_box_avg: return ratio(C(TC::box_sum), C(TC::box_n), th);
    case f_pers_11: return ratio(C(TC::pers_11), C(TC::off_plays), th);
    case f_pers_12: return ratio(C(TC::pers_12), C(TC::off_plays), th);
    case f_play_action_rate: return ratio(C(TC::play_action), C(TC::off_pass), th);
    case f_exp_wins: {
        MetricValue v = ratio(1, C(TC::games), th);
        if (v.has) v.value = C(TC::games) * pythag(C(TC::points_for), C(TC::points_against));
        return v;
    }
    case f_one_score: {
        MetricValue v = ratio(C(TC::one_score_w), C(TC::one_score_w) + C(TC::one_score_l), 1);
        v.sample = C(TC::games);
        v.qualified = v.has && v.sample >= th;
        return v;
    }
    case f_luck: {
        MetricValue v = ratio(1, C(TC::games), th);
        if (v.has) v.value = C(TC::wins) + 0.5 * C(TC::ties) - C(TC::games) * pythag(C(TC::points_for), C(TC::points_against));
        return v;
    }
    case f_fourth_go_rate: return ratio(C(TC::fourth_go), C(TC::fourth_n), th);
    case f_fourth_agree: return ratio(C(TC::fourth_agree), C(TC::fourth_n), th);
    case f_decision_wp: return ratio(C(TC::fourth_wp_lost) + C(TC::two_wp_lost), C(TC::fourth_n) + C(TC::two_n), th);
    default: return {};
    }
}

std::string an_format(const MetricDef& m, double v)
{
    char b[48];
    if (m.fmt == "pct") std::snprintf(b, sizeof b, "%.0f %%", v * 100);
    else if (m.fmt == "yd1") std::snprintf(b, sizeof b, "%.1f yd", v);
    else if (m.fmt == "s2") std::snprintf(b, sizeof b, "%.2f s", v);
    else if (m.fmt == "n1") std::snprintf(b, sizeof b, "%.1f", v);
    else if (m.fmt == "n0") std::snprintf(b, sizeof b, "%.0f", v);
    else if (m.fmt == "m1") std::snprintf(b, sizeof b, v < 0 ? "-$%.1fM" : "$%.1fM", std::fabs(v));
    else std::snprintf(b, sizeof b, "%.2f", v);
    return b;
}

std::string an_group(const Player& p)
{
    if (p.group == "ST") return p.position == "K" || p.position == "Kickoff specialist" ? "K" : p.position == "P" ? "P" : "";
    if (p.group == "FB") return "";
    return p.group;
}

std::string an_group_of(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    return p ? an_group(*p) : "";
}

// ---------------------------------------------------------------------------------------------------------------
// B6 WAR

double an_war(const World& w, const std::string& id, int season)
{
    const auto s = w.analytics.war.find(season);
    if (s == w.analytics.war.end()) return 0;
    const auto it = s->second.find(id);
    return it == s->second.end() ? 0.0 : it->second;
}

double an_war_range(const World& w) { return sv(S(w).value("war", Json::object()), "range", 0.6); }

void analytics_war(World& w, int season)
{
    auto& out = w.analytics.war[season];
    out.clear();
    const auto ss = w.analytics.players.find(season);
    if (ss == w.analytics.players.end()) return;
    const Json W = S(w).value("war", Json::object());
    const double minSnaps = sv(W, "minSnaps", 200), repPct = sv(W, "repPct", 20), ppw = std::max(1.0, an_points_per_win(w));
    std::map<std::string, std::vector<double>> perSnap;
    const double minKicks = sv(W, "minKicks", 20);
    for (const auto& [id, ps] : ss->second) {
        const double sn = at(ps.c, PC::credit_plays);
        const std::string g = an_group_of(w, id);
        if (sn < (g == "K" || g == "P" ? minKicks : minSnaps)) continue;
        perSnap[g].push_back((at(ps.c, PC::epa_credit) + at(ps.c, PC::grade_sum)) / sn);
    }
    std::map<std::string, double> rep;
    for (auto& [g, v] : perSnap) {
        std::sort(v.begin(), v.end());
        rep[g] = v[std::min(v.size() - 1, static_cast<std::size_t>(repPct / 100.0 * static_cast<double>(v.size())))];
    }
    for (const auto& [id, ps] : ss->second) {
        const double sn = at(ps.c, PC::credit_plays);
        if (sn <= 0) continue;
        const auto r = rep.find(an_group_of(w, id));
        const double level = r == rep.end() ? 0.0 : r->second;
        out[id] = static_cast<float>((at(ps.c, PC::epa_credit) + at(ps.c, PC::grade_sum) - level * sn) / ppw);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// D3 surplus value

namespace {
// the share of the regular season a team has played (analytics.json surplus.regularGames), capped at 1
double season_share(const World& w, int season, const std::string& team)
{
    const auto ts = w.analytics.teams.find(season);
    if (ts == w.analytics.teams.end()) return 0;
    const auto t = ts->second.find(team);
    if (t == ts->second.end()) return 0;
    const double games = sv(S(w).value("surplus", Json::object()), "regularGames", 17);
    return std::min(1.0, static_cast<double>(at(t->second.c, TC::games)) / std::max(1.0, games));
}
int team_games(const World& w, int season, const std::string& team)
{
    const auto ts = w.analytics.teams.find(season);
    if (ts == w.analytics.teams.end()) return 0;
    const auto t = ts->second.find(team);
    return t == ts->second.end() ? 0 : static_cast<int>(at(t->second.c, TC::games));
}
} // namespace

void analytics_surplus(World& w, int season)
{
    auto& out = w.analytics.surplus[season];
    out.clear();
    w.analytics.winPrice[season] = 0;
    const auto ws = w.analytics.war.find(season);
    if (ws == w.analytics.war.end() || ws->second.empty()) return;
    // the league's pay above the minimum salary (every player under contract, his cap hit), by the share played
    double aboveMin = 0, share = 0;
    int teams = 0;
    for (const auto& t : w.L.teams) {
        share += season_share(w, season, t.id);
        ++teams;
    }
    share = teams ? share / teams : 0.0;
    std::vector<std::pair<std::string, double>> hits; // id, cap hit (sorted by id: w.contracts is a map)
    for (const auto& [id, c] : w.contracts) {
        const Player* p = w.player(id);
        if (!p || c.teamId.empty() || p->teamId != c.teamId) continue;
        if (p->status != Status::Roster && p->status != Status::Reserve && p->status != Status::PracticeSquad) continue;
        const double hit = static_cast<double>(cap_hit(w, c, season));
        const int cred = w.files.count(id) ? w.files.at(id).credited : 0;
        aboveMin += std::max(0.0, hit - static_cast<double>(minimum_salary(w, cred, season)));
        hits.emplace_back(id, hit);
    }
    double war = 0;
    for (const auto& [id, v] : ws->second) war += v;
    if (share <= 0 || war <= 0) return;
    const double price = aboveMin * share / war;
    w.analytics.winPrice[season] = price;
    for (const auto& [id, hit] : hits) {
        const std::string& team = w.player(id)->teamId;
        const auto wv = ws->second.find(id);
        const double value = (wv == ws->second.end() ? 0.0 : wv->second) * price;
        out[id] = {value - hit * season_share(w, season, team), team_games(w, season, team)};
    }
}

double an_win_price(const World& w, int season)
{
    const auto it = w.analytics.winPrice.find(season);
    return it == w.analytics.winPrice.end() ? 0.0 : it->second;
}

double an_surplus(const World& w, const std::string& id, int season)
{
    const auto s = w.analytics.surplus.find(season);
    if (s == w.analytics.surplus.end()) return 0;
    const auto it = s->second.find(id);
    return it == s->second.end() ? 0.0 : it->second.first;
}

double an_surplus_per_game(const World& w, const std::string& id, int season)
{
    const auto s = w.analytics.surplus.find(season);
    if (s == w.analytics.surplus.end()) return 0;
    const auto it = s->second.find(id);
    return it == s->second.end() || it->second.second <= 0 ? 0.0 : it->second.first / it->second.second;
}

AnTeamSurplus an_team_surplus(const World& w, const std::string& team, int season)
{
    AnTeamSurplus t;
    const auto s = w.analytics.surplus.find(season);
    if (s == w.analytics.surplus.end()) return t;
    for (const auto& [id, v] : s->second) {
        const Player* p = w.player(id);
        if (!p || p->teamId != team) continue;
        t.total += v.first;
        if (t.players == 0 || v.first > t.bestValue) { t.best = id; t.bestValue = v.first; }
        if (t.players == 0 || v.first < t.worstValue) { t.worst = id; t.worstValue = v.first; }
        ++t.players;
    }
    return t;
}

// ---------------------------------------------------------------------------------------------------------------
// B5 percentiles

namespace {

// percentile of each value among the group (ties share), flipped for "low", ranks 1 = best
void rank_group(std::vector<std::pair<std::string, double>>& v, const MetricDef& m, std::size_t mi, AnPercentiles& P)
{
    const double n = static_cast<double>(v.size());
    if (v.empty()) return;
    std::vector<double> sorted;
    for (const auto& x : v) sorted.push_back(x.second);
    std::sort(sorted.begin(), sorted.end());
    for (const auto& [id, val] : v) {
        const double below = static_cast<double>(std::lower_bound(sorted.begin(), sorted.end(), val) - sorted.begin());
        const double equal = static_cast<double>(std::upper_bound(sorted.begin(), sorted.end(), val) - sorted.begin()) - below;
        double pct = (below + 0.5 * equal) / n * 100.0;
        // rank 1 = the best (high-is-better and style: the highest; low-is-better: the lowest)
        const double above = n - below - equal;
        int rank = static_cast<int>(above) + 1;
        if (m.better == "low") {
            pct = 100.0 - pct;
            rank = static_cast<int>(below) + 1;
        }
        P.pct[id][mi] = static_cast<float>(pct);
        P.rank[id][mi] = static_cast<short>(rank);
        P.of[id][mi] = static_cast<short>(v.size());
    }
}

void ensure(AnPercentiles& P, const std::string& id, std::size_t n)
{
    auto& a = P.pct[id];
    if (a.size() == n) return;
    a.assign(n, -1.0f);
    P.val[id].assign(n, std::numeric_limits<float>::quiet_NaN());
    P.rank[id].assign(n, 0);
    P.of[id].assign(n, 0);
}

} // namespace

AnPercentiles analytics_percentiles_of(const World& w, int season, int week)
{
    AnPercentiles P;
    P.season = season;
    P.week = week;
    const auto& defs = w.analytics.defs;
    const std::size_t nd = defs.size();
    const auto ps = w.analytics.players.find(season);
    const auto ts = w.analytics.teams.find(season);
    for (std::size_t mi = 0; mi < nd; ++mi) {
        const MetricDef& m = defs[mi];
        if (m.team) {
            if (ts == w.analytics.teams.end()) continue;
            std::vector<std::pair<std::string, double>> v;
            for (const auto& [id, t] : ts->second) {
                const MetricValue x = an_team_metric(w, m, t.c, id, season);
                const std::string key = "team:" + id;
                ensure(P, key, nd);
                if (x.has) P.val[key][mi] = static_cast<float>(x.value);
                if (x.qualified) v.push_back({key, x.value});
            }
            rank_group(v, m, mi, P);
            continue;
        }
        if (ps == w.analytics.players.end()) continue;
        std::map<std::string, std::vector<std::pair<std::string, double>>> byGroup;
        for (const auto& [id, s] : ps->second) {
            const std::string g = an_group_of(w, id);
            if (g.empty() || std::find(m.who.begin(), m.who.end(), g) == m.who.end()) continue;
            const MetricValue x = an_player_metric(w, m, s.c, id, season);
            if (!x.has) continue;
            ensure(P, id, nd);
            P.val[id][mi] = static_cast<float>(x.value);
            if (x.qualified) byGroup[g].push_back({id, x.value});
        }
        for (auto& [g, v] : byGroup) rank_group(v, m, mi, P);
    }
    return P;
}

void analytics_percentiles(World& w, int season, int week) { w.analytics.now = analytics_percentiles_of(w, season, week); }

double an_pct(const World& w, const std::string& id, const std::string& metric)
{
    const int mi = an_metric_index(w, metric);
    const auto it = w.analytics.now.pct.find(id);
    if (mi < 0 || it == w.analytics.now.pct.end()) return -1;
    return it->second[static_cast<std::size_t>(mi)];
}

double an_value(const World& w, const std::string& id, const std::string& metric, bool* has)
{
    const int mi = an_metric_index(w, metric);
    const auto it = w.analytics.now.val.find(id);
    if (has) *has = false;
    if (mi < 0 || it == w.analytics.now.val.end()) return 0;
    const float v = it->second[static_cast<std::size_t>(mi)];
    if (std::isnan(v)) return 0;
    if (has) *has = true;
    return v;
}

// ---------------------------------------------------------------------------------------------------------------
// B9 the valuation signals

namespace {

// box-score production per group (traditional stats), as (num, den) pairs: higher is better
std::vector<double> box_rates(const std::string& g, const PCounts& c)
{
    auto C = [&](PC k) { return static_cast<double>(at(c, k)); };
    const double gm = std::max(1.0, C(PC::games));
    if (g == "QB") return {C(PC::pass_yards) / gm, C(PC::pass_att) > 0 ? C(PC::pass_td) / C(PC::pass_att) : 0, passer_rating(C(PC::pass_att), C(PC::completions), C(PC::pass_yards), C(PC::pass_td), C(PC::ints_thrown))};
    if (g == "RB") return {C(PC::rush_yards) / gm, C(PC::rush_att) > 0 ? C(PC::rush_yards) / C(PC::rush_att) : 0, C(PC::rush_td) / gm};
    if (g == "WR" || g == "TE") return {C(PC::rec_yards) / gm, C(PC::receptions) / gm, C(PC::rec_td) / gm};
    if (g == "OL") return {C(PC::pb_25) > 0 ? -C(PC::sacks_allowed) / C(PC::pb_25) : 0};
    if (g == "DL" || g == "Edge") return {C(PC::sacks) / gm, (C(PC::tackles) + 0.5 * C(PC::assists)) / gm};
    if (g == "LB") return {(C(PC::tackles) + 0.5 * C(PC::assists)) / gm, C(PC::sacks) / gm};
    if (g == "CB" || g == "S") return {C(PC::interceptions) / gm, C(PC::pass_breakups) / gm, (C(PC::tackles) + 0.5 * C(PC::assists)) / gm};
    if (g == "K") return {C(PC::fg_att) > 0 ? C(PC::fg_made) / C(PC::fg_att) : 0};
    if (g == "P") return {C(PC::punts) > 0 ? C(PC::punt_yards) / C(PC::punts) : 0};
    return {};
}

double pct_in(const std::vector<double>& sorted, double v)
{
    if (sorted.empty()) return 50;
    const double below = static_cast<double>(std::lower_bound(sorted.begin(), sorted.end(), v) - sorted.begin());
    const double eq = static_cast<double>(std::upper_bound(sorted.begin(), sorted.end(), v) - sorted.begin()) - below;
    return (below + 0.5 * eq) / static_cast<double>(sorted.size()) * 100.0;
}

void compute_signals(World& w, int season)
{
    auto& out = w.analytics.signals[season];
    out.clear();
    const auto ss = w.analytics.players.find(season);
    if (ss == w.analytics.players.end()) return;
    const double minSnaps = sv(S(w).value("valuation", Json::object()), "minSnaps", 200);
    // qualified player-seasons by group
    std::map<std::string, std::vector<std::string>> groups;
    for (const auto& [id, ps] : ss->second)
        if (at(ps.c, PC::snaps) >= minSnaps) {
            const std::string g = an_group_of(w, id);
            if (!g.empty()) groups[g].push_back(id);
        }
    const auto& defs = w.analytics.defs;
    for (const auto& [g, ids] : groups) {
        // box rates' distributions, overalls
        const std::size_t nb = box_rates(g, PCounts{}).size();
        std::vector<std::vector<double>> dist(nb);
        std::vector<double> ov;
        for (const auto& id : ids) {
            const auto r = box_rates(g, ss->second.at(id).c);
            for (std::size_t k = 0; k < nb; ++k) dist[k].push_back(r[k]);
            ov.push_back(w.player(id) ? w.player(id)->overall : 50);
        }
        for (auto& d : dist) std::sort(d.begin(), d.end());
        std::sort(ov.begin(), ov.end());
        for (const auto& id : ids) {
            const auto r = box_rates(g, ss->second.at(id).c);
            double box = 0;
            for (std::size_t k = 0; k < nb; ++k) box += pct_in(dist[k], r[k]);
            box = nb ? box / static_cast<double>(nb) : 50;
            // Skill metrics (not style) and WAR (double weight), from this season's percentiles
            double skill = 0, wsum = 0;
            const auto pc = w.analytics.now.season == season ? w.analytics.now.pct.find(id) : w.analytics.now.pct.end();
            if (pc != w.analytics.now.pct.end())
                for (std::size_t mi = 0; mi < defs.size(); ++mi) {
                    const MetricDef& m = defs[mi];
                    const double p = pc->second[mi];
                    if (p < 0 || m.team || m.better == "style") continue;
                    const double wt = m.id == "war" ? 2.0 : m.band == "Skill" ? 1.0 : 0.0;
                    if (wt <= 0) continue;
                    skill += wt * p;
                    wsum += wt;
                }
            skill = wsum > 0 ? skill / wsum : box;
            // the analytics view knows luck: a Luck-band season's share is taken out (luckDiscount x its distance
            // from the middle; high = good luck)
            if (pc != w.analytics.now.pct.end()) {
                double luck = 0;
                int nl = 0;
                for (std::size_t mi = 0; mi < defs.size(); ++mi)
                    if (defs[mi].band == "Luck" && !defs[mi].team && pc->second[mi] >= 0) {
                        luck += pc->second[mi];
                        ++nl;
                    }
                if (nl > 0) skill -= sv(S(w).value("valuation", Json::object()), "luckDiscount", 0.5) * (luck / nl - 50.0);
            }
            const double rp = pct_in(ov, w.player(id) ? w.player(id)->overall : 50);
            out[id] = {static_cast<float>(box), static_cast<float>(skill), static_cast<float>(rp)};
        }
    }
}

} // namespace

bool analytics_signals(const World& w, const Player& p, int season, double& box, double& skill)
{
    const auto s = w.analytics.signals.find(season);
    if (s == w.analytics.signals.end()) return false;
    const auto it = s->second.find(p.id);
    if (it == s->second.end()) return false;
    box = std::clamp((it->second[0] - it->second[2]) / 50.0, -1.0, 1.0);
    skill = std::clamp((it->second[1] - it->second[2]) / 50.0, -1.0, 1.0);
    return true;
}

bool analytics_value_signal(const World& w, const std::string& team, const Player& p, double& signal)
{
    double box = 0, skill = 0;
    if (!analytics_signals(w, p, w.year.season - 1, box, skill)) return false;
    const auto t = w.teams.find(team);
    const double scale = t == w.teams.end() ? 10.0 : t->second.philosophy.get("analytics");
    const double a = std::clamp((scale - 1.0) / 19.0, 0.0, 1.0);
    signal = (1 - a) * box + a * skill;
    return true;
}

// ---------------------------------------------------------------------------------------------------------------
// B7 tidbits

const Staff* analytics_director(const World& w, const std::string& team)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Director of analytics" && !s.leaving) return &s;
    return nullptr;
}

double director_quality(const World& w, const std::string& team)
{
    const Staff* d = analytics_director(w, team);
    if (!d) return -1;
    const auto f = d->roleFit.find("Director of analytics");
    const double fit = f == d->roleFit.end() ? 10.0 : f->second;
    // his fit x the facility's x0.90-1.12, spread over the directors' range (qualityFrom = 0, qualityTo = 1)
    const Json T = S(w).value("tidbits", Json::object());
    const double from = sv(T, "qualityFrom", 6), to = sv(T, "qualityTo", 16);
    return std::clamp((fit * facility_effect(w, team, "film") - from) / std::max(1.0, to - from), 0.0, 1.0);
}

namespace {

std::string subject_name(const World& w, const std::string& subject)
{
    if (subject.rfind("team:", 0) == 0) {
        const std::string id = subject.substr(5);
        for (const auto& t : w.L.teams)
            if (t.id == id) return t.name.empty() ? id : t.name;
        return id;
    }
    const Player* p = w.player(subject);
    return p ? p->name() : subject;
}

std::string ordinal(int n)
{
    const int t = n % 100;
    const char* suf = t >= 11 && t <= 13 ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return std::to_string(n) + suf;
}

struct Candidate {
    std::string subject;
    std::size_t mi = 0;
    double pct = 0, value = 0, flash = 0, relevance = 0, score = 0;
    int rank = 0, of = 0;
    std::string extra; // a change over the last weeks
};

// the subject's percentile a few weeks ago (-1 none)
double pct_weeks_ago(const World& w, const std::string& id, std::size_t mi, int weeks)
{
    const auto& H = w.analytics.history;
    if (static_cast<int>(H.size()) < weeks || H.empty()) return -1;
    const AnPercentiles& P = H[H.size() - static_cast<std::size_t>(weeks)];
    if (P.season != w.analytics.now.season) return -1;
    const auto it = P.pct.find(id);
    return it == P.pct.end() ? -1 : it->second[mi];
}

std::vector<Candidate> candidates_for(const World& w, const std::vector<std::string>& subjects, double tail, const std::string& where)
{
    const Json T = S(w).value("tidbits", Json::object());
    const int weeks = static_cast<int>(sv(T, "changeWeeks", 4));
    const double changePts = sv(T, "changePoints", 20);
    std::vector<Candidate> out;
    const auto& defs = w.analytics.defs;
    for (const auto& id : subjects) {
        const auto pc = w.analytics.now.pct.find(id);
        if (pc == w.analytics.now.pct.end()) continue;
        for (std::size_t mi = 0; mi < defs.size(); ++mi) {
            const double p = pc->second[mi];
            if (p < 0) continue;
            const MetricDef& m = defs[mi];
            Candidate c;
            c.subject = id;
            c.mi = mi;
            c.pct = p;
            c.value = w.analytics.now.val.at(id)[mi];
            c.rank = w.analytics.now.rank.at(id)[mi];
            c.of = w.analytics.now.of.at(id)[mi];
            const double ago = where == "practice" ? pct_weeks_ago(w, id, mi, weeks) : -1;
            const bool moved = ago >= 0 && std::fabs(p - ago) >= changePts;
            if (p > tail && p < 100 - tail && !moved) continue;
            c.flash = std::fabs(p - 50) / 50.0;
            if (moved) {
                c.relevance += 0.6;
                c.extra = std::string(p > ago ? "up" : "down") + " from the " + ordinal(std::max(1, static_cast<int>(ago))) + " percentile " + std::to_string(weeks) + " weeks ago";
            }
            // what matters for a game plan: style and Skill metrics; the regulars over the part-timers
            if (where == "opponent") c.relevance += m.better == "style" ? 0.5 : m.band == "Skill" ? 0.4 : m.band == "Luck" ? 0.0 : 0.25;
            if (where == "practice") c.relevance += m.band == "Luck" ? 0.45 : m.better == "style" ? 0.35 : 0.25;
            if (m.team) c.relevance += 0.2;
            // surprise: a player whose numbers run far from his rating's rank
            if (!m.team) {
                const auto sg = w.analytics.signals.find(w.analytics.now.season);
                if (sg != w.analytics.signals.end())
                    if (const auto it = sg->second.find(id); it != sg->second.end()) c.relevance += std::fabs(p - it->second[2]) / 200.0;
            }
            out.push_back(c);
        }
    }
    return out;
}

Tidbit make_tidbit(const World& w, const Candidate& c, const std::string& team, const std::string& where, double q, Rng& r)
{
    const MetricDef& m = w.analytics.defs[c.mi];
    Tidbit t;
    t.season = w.analytics.now.season;
    t.week = w.analytics.now.week;
    t.team = team;
    t.where = where;
    t.subject = c.subject;
    t.metric = m.id;
    t.value = c.value;
    t.pct = c.pct;
    t.rank = c.rank;
    t.of = c.of;
    t.quality = q;
    const bool luck = m.band == "Luck";
    const double misread = q < 0 ? 0.0 : sv(S(w).value("tidbits", Json::object()), "luckMisread", 0.6) * (1 - q);
    t.luckRead = luck && r.chance(misread);
    // the high end of the metric as measured (for "low" metrics the high value is the bad end)
    const bool highValue = m.better == "low" ? c.pct < 50 : c.pct >= 50;
    const std::string meaning = highValue ? m.high : m.low;
    if (where == "opponent") t.tag = luck && !t.luckRead ? "Regression" : "Game plan";
    else if (where == "practice") t.tag = luck && !t.luckRead ? "Regression" : "Self-scout";
    else if (where == "writer") t.tag = luck ? "Regression" : "Scouting";
    else t.tag = "Scouting";
    std::string s = subject_name(w, c.subject) + " is " + ordinal(c.rank) + " of " + std::to_string(c.of) + " in " + m.name + " (" + an_format(m, c.value) + ")";
    if (!c.extra.empty()) s += ", " + c.extra;
    s += ": " + meaning + ".";
    if (luck && !t.luckRead) s += " That's mostly luck: expect it to even out.";
    // context (a good director): the schedule so far
    if (q >= sv(S(w).value("tidbits", Json::object()), "contextAt", 0.55) && r.chance(q)) {
        const std::string tm = c.subject.rfind("team:", 0) == 0 ? c.subject.substr(5) : (w.player(c.subject) ? w.player(c.subject)->teamId : "");
        const auto ts = w.analytics.teams.find(t.season);
        if (!tm.empty() && ts != w.analytics.teams.end() && ts->second.count(tm)) {
            const bool off = m.group == "Passing" || m.group == "Rushing" || m.group == "Receiving" || m.group == "Line";
            double sum = 0;
            int n = 0;
            for (const auto& g : ts->second.at(tm).log) {
                const double op = an_pct(w, "team:" + g.opp, off ? "adj_def" : "adj_off");
                if (op >= 0) { sum += op; ++n; }
            }
            if (n >= 3) {
                const double avg = sum / n;
                if (avg <= 35) s += std::string(" Context: against some of the league's weakest ") + (off ? "defences" : "offences") + " so far.";
                else if (avg >= 65) s += std::string(" Context: against some of the league's best ") + (off ? "defences" : "offences") + " so far.";
            }
        }
    }
    t.text = s;
    return t;
}

std::vector<Tidbit> pick(const World& w, std::vector<Candidate> c, const std::string& team, const std::string& where, double q, int count, Rng& r)
{
    for (auto& x : c) x.score = q * x.relevance + (1 - q) * x.flash + r.gauss(0.0, 0.15 * (1 - q));
    std::stable_sort(c.begin(), c.end(), [](const Candidate& a, const Candidate& b) { return a.score > b.score; });
    std::vector<Tidbit> out;
    std::map<std::string, int> per;
    for (const auto& x : c) {
        if (static_cast<int>(out.size()) >= count) break;
        if (per[x.subject] >= 2) continue;
        ++per[x.subject];
        out.push_back(make_tidbit(w, x, team, where, q, r));
    }
    return out;
}

std::vector<std::string> subjects_of(const World& w, const std::string& team)
{
    std::vector<std::string> s{"team:" + team};
    for (const auto& p : w.st.players)
        if (p.teamId == team && p.status == Status::Roster) s.push_back(p.id);
    return s;
}

} // namespace

std::vector<Tidbit> report_tidbits(const World& w, const std::string& team, const std::string& where, const std::string& subjectTeam, int week)
{
    const double q = director_quality(w, team);
    if (q < 0 || w.analytics.now.pct.empty()) return {};
    const Json T = S(w).value("tidbits", Json::object());
    const int count = static_cast<int>(std::lround(sv(T, "countLow", 2) + (sv(T, "countHigh", 5) - sv(T, "countLow", 2)) * q));
    Rng r(w.seed ^ Rng::hash("tidbits/" + team + "/" + where + "/" + std::to_string(w.analytics.now.season) + "/" + std::to_string(week)), 211);
    return pick(w, candidates_for(w, subjects_of(w, subjectTeam), sv(T, "tail", 10), where), team, where, q, count, r);
}

std::vector<Tidbit> player_tidbits(const World& w, const std::string& viewer, const std::string& playerId)
{
    const double q = director_quality(w, viewer);
    if (q < 0 || w.analytics.now.pct.empty()) return {};
    const Json T = S(w).value("tidbits", Json::object());
    Rng r(w.seed ^ Rng::hash("ptidbits/" + viewer + "/" + playerId + "/" + std::to_string(w.analytics.now.week)), 223);
    auto out = pick(w, candidates_for(w, {playerId}, sv(T, "tail", 10) * 1.5, "player"), viewer, "player", q, 3, r);
    // a Contract tidbit when his deal is up (or he's a free agent): the numbers for the talks
    const Player* p = w.player(playerId);
    const auto c = w.contracts.find(playerId);
    const bool talks = p && (p->status == Status::FreeAgent || (c != w.contracts.end() && c->second.last_real_season() <= w.year.season));
    for (auto& t : out) t.tag = talks ? "Contract" : (t.tag == "Regression" ? "Regression" : "Scouting");
    return out;
}

// ---------------------------------------------------------------------------------------------------------------
// B8 decisions and advice

namespace {

AnSituation flipped(const AnSituation& s, int yardline, int clockLost, int addOff, int addDef)
{
    // the other side's ball at `yardline` (theirs), after a play that took clockLost tenths
    AnSituation o;
    o.quarter = s.quarter;
    o.clock = std::max(0, s.clock - clockLost);
    o.down = 1;
    o.distance = 10;
    o.yardline = std::clamp(yardline, 1, 99);
    o.scoreOff = s.scoreDef + addDef;
    o.scoreDef = s.scoreOff + addOff;
    o.toOff = s.toDef;
    o.toDef = s.toOff;
    o.offHome = !s.offHome;
    return o;
}

std::string pctx(double p)
{
    char b[16];
    std::snprintf(b, sizeof b, "%.0f %%", p * 100);
    return b;
}

} // namespace

Advice decision_options(const World& w, const AnSituation& s, const std::string& kind)
{
    Advice a;
    a.kind = kind;
    const int play = 60; // tenths a play takes
    if (kind == "fourth") {
        const double pc = an_convert(w, s.distance);
        // go: converted - a first down at the marker (or a touchdown); stopped - their ball here
        double wpConv;
        if (s.yardline + s.distance >= 100) wpConv = 1 - an_wp(w, flipped(s, 25, play, 7, 0));
        else {
            AnSituation c = s;
            c.clock = std::max(0, s.clock - play);
            c.down = 1;
            c.yardline = s.yardline + s.distance;
            c.distance = std::min(10, 100 - c.yardline);
            wpConv = an_wp(w, c);
        }
        const double wpStop = 1 - an_wp(w, flipped(s, 100 - s.yardline, play, 0, 0));
        a.options.push_back({"go", pc * wpConv + (1 - pc) * wpStop, pc});
        // punt
        const double net = an_punt_net(w, s.yardline);
        const int land = s.yardline + static_cast<int>(std::lround(net));
        a.options.push_back({"punt", 1 - an_wp(w, flipped(s, land >= 100 ? 20 : 100 - land, play, 0, 0)), -1});
        // field goal (from the 37 in, a 63-yarder at most)
        const int dist = 100 - s.yardline + 17;
        if (dist <= 63) {
            const double pf = an_fg(w, dist);
            const double made = 1 - an_wp(w, flipped(s, 25, play, 3, 0)), miss = 1 - an_wp(w, flipped(s, std::max(20, 100 - (s.yardline - 7)), play, 0, 0));
            a.options.push_back({"field goal", pf * made + (1 - pf) * miss, pf});
        }
    } else if (kind == "two") {
        // after the touchdown (the 6 already on the board)
        const double px = an_xp(w), p2 = an_two(w);
        auto after = [&](int add) { return 1 - an_wp(w, flipped(s, 25, 0, add, 0)); };
        a.options.push_back({"kick", px * after(1) + (1 - px) * after(0), px});
        a.options.push_back({"two", p2 * after(2) + (1 - p2) * after(0), p2});
    } else if (kind == "timeout") {
        // the other side has the ball (s is theirs): a timeout stops the clock between plays (saves timeoutSaves s)
        const double saves = sv(S(w).value("advice", Json::object()), "timeoutSaves", 35) * 10;
        AnSituation keep = s, stop = s;
        keep.clock = std::max(0, s.clock - 400);
        stop.clock = std::max(0, s.clock - 400 + static_cast<int>(saves));
        stop.toDef = std::max(0, s.toDef - 1);
        a.options.push_back({"timeout", 1 - an_wp(w, stop), -1});
        a.options.push_back({"save it", 1 - an_wp(w, keep), -1});
    }
    if (a.options.empty()) return a;
    std::size_t best = 0;
    for (std::size_t i = 1; i < a.options.size(); ++i)
        if (a.options[i].wp > a.options[best].wp) best = i;
    a.pick = a.options[best].option;
    const double now = kind == "timeout" ? 1 - an_wp(w, s) : an_wp(w, s);
    const AdviceOption& b = a.options[best];
    std::string verb = b.option == "go" ? "Go for it" : b.option == "punt" ? "Punt" : b.option == "field goal" ? "Kick the field goal"
                     : b.option == "kick" ? "Kick the extra point" : b.option == "two" ? "Go for two" : b.option == "timeout" ? "Call timeout" : "Save the timeout";
    a.line = "Director: " + verb + ": ";
    if (b.chance >= 0) a.line += pctx(b.chance) + (b.option == "go" || b.option == "two" ? " to convert, " : " to make, ");
    a.line += "WP " + pctx(now) + " -> " + pctx(b.wp);
    return a;
}

Advice game_day_advice(const World& w, const std::string& team, const AnSituation& s, const std::string& kind)
{
    Advice none;
    none.kind = kind;
    if (!w.analytics.adviceOn || !analytics_director(w, team)) return none;
    const Json A = S(w).value("advice", Json::object());
    if (kind == "fourth" && !(s.down == 4 && (s.yardline >= sv(A, "fourthFrom", 55) || (s.distance <= sv(A, "short", 3) && s.yardline >= sv(A, "shortFrom", 30)))))
        return none;
    if (kind == "timeout") {
        // you defend: s is the other side's ball; late, trailing (their lead), a timeout left
        if (!(s.quarter == 4 && s.clock <= sv(A, "timeoutAt", 150) * 10 && s.scoreOff > s.scoreDef && s.toDef > 0)) return none;
    }
    Advice a = decision_options(w, s, kind);
    a.available = !a.options.empty();
    return a;
}

// ---------------------------------------------------------------------------------------------------------------
// The weekly pass (B5-B7, B10)

void analytics_week(World& w, int week)
{
    AnalyticsStore& A = w.analytics;
    if (!A.on) return;
    const int season = w.year.season;
    analytics_war(w, season);
    analytics_surplus(w, season);
    analytics_percentiles(w, season, week);
    compute_signals(w, season);
    A.history.push_back(A.now);
    const std::size_t keepWeeks = static_cast<std::size_t>(sv(S(w).value("tidbits", Json::object()), "changeWeeks", 4)) + 1;
    while (A.history.size() > keepWeeks) A.history.erase(A.history.begin());
    // every club's reports: the next opponent (the opponent report's Tidbits) and its own (the practice report's Tendencies)
    if (week > 0) {
        for (const auto& t : w.L.teams) {
            for (const auto& g : w.season.schedule.games) {
                if (g.week != week + 1 || (g.home != t.id && g.away != t.id)) continue;
                for (auto& x : report_tidbits(w, t.id, "opponent", g.home == t.id ? g.away : g.home, week)) A.tidbits.push_back(std::move(x));
            }
            for (auto& x : report_tidbits(w, t.id, "practice", t.id, week)) A.tidbits.push_back(std::move(x));
        }
        // B10 the analytics writer (public): the league's most striking qualified numbers; the hot-take host quotes a
        // box-score leader
        const Json Wr = S(w).value("writer", Json::object());
        Rng r(w.seed ^ Rng::hash("writer/" + std::to_string(season) + "/" + std::to_string(week)), 227);
        std::vector<std::string> everyone;
        for (const auto& t : w.L.teams) everyone.push_back("team:" + t.id);
        for (const auto& p : w.st.players)
            if (p.status == Status::Roster && !p.teamId.empty()) everyone.push_back(p.id);
        auto c = candidates_for(w, everyone, 3, "writer");
        std::vector<Tidbit> wt = pick(w, c, "", "writer", 1.0, static_cast<int>(sv(Wr, "perWeek", 2)), r);
        for (auto& t : wt) {
            t.quality = -1;
            NewsItem n;
            n.day = w.today;
            n.kind = "analytics";
            n.team = t.subject.rfind("team:", 0) == 0 ? t.subject.substr(5) : (w.player(t.subject) ? w.player(t.subject)->teamId : "");
            n.playerId = t.subject.rfind("team:", 0) == 0 ? "" : t.subject;
            n.headline = "The numbers: " + t.text;
            n.tier = "feed";
            w.news.push_back(n);
            A.tidbits.push_back(std::move(t));
        }
        if (sv(Wr, "hotTakes", 1) > 0) {
            // the season's sacks or rushing-yards leader, quoted at face value
            const auto ps = A.players.find(season);
            if (ps != A.players.end()) {
                const bool sacks = week % 2 == 0;
                std::string best;
                double bv = 0;
                for (const auto& [id, s] : ps->second) {
                    const double v = sacks ? at(s.c, PC::sacks) : at(s.c, PC::rush_yards);
                    if (v > bv) { bv = v; best = id; }
                }
                if (!best.empty() && w.player(best)) {
                    NewsItem n;
                    n.day = w.today;
                    n.kind = "hot_take";
                    n.team = w.player(best)->teamId;
                    n.playerId = best;
                    char b[64];
                    std::snprintf(b, sizeof b, "%.0f %s", bv, sacks ? "sacks" : "rushing yards");
                    n.headline = "Hot take: " + w.player(best)->name() + " has " + b + ". Best in football, and it isn't close.";
                    n.tier = "feed";
                    w.news.push_back(n);
                }
            }
        }
    }
    const std::size_t keep = static_cast<std::size_t>(sv(S(w).value("tidbits", Json::object()), "keep", 4000));
    if (A.tidbits.size() > keep) A.tidbits.erase(A.tidbits.begin(), A.tidbits.begin() + static_cast<std::ptrdiff_t>(A.tidbits.size() - keep));
}

void analytics_new_league_year(World& w)
{
    // called at the turn of the league year, while w.year.season is still the season just finished: it and the new
    // one keep their game logs and halves
    AnalyticsStore& A = w.analytics;
    const int season = w.year.season + 1;
    for (auto& [s, m] : A.players)
        if (s < season - 1)
            for (auto& [id, p] : m) {
                p.log.clear();
                p.log.shrink_to_fit();
                p.half.clear();
                p.half.shrink_to_fit();
            }
    for (auto& [s, m] : A.teams)
        if (s < season - 1)
            for (auto& [id, t] : m) {
                t.log.clear();
                t.half.clear();
            }
    A.history.clear();
}

void staff_add_analytics_directors(World& w)
{
    for (const auto& t : w.L.teams) {
        if (analytics_director(w, t.id)) continue;
        Rng r(w.seed ^ Rng::hash("analytics-director/" + t.id), 229);
        const auto tf = w.teams.find(t.id);
        const double lean = tf == w.teams.end() ? 0.0 : (tf->second.philosophy.get("analytics") - 10.0) / 4.0;
        Staff s = generate_staff(w.sd, w.pd, w.gen, w.fog, "Director of analytics", std::clamp(lean + r.gauss(0.0, 1.0), -3.0, 3.0), t.id, w.st.nextStaffId, r);
        refresh_staff(w.sd, s);
        w.st.staff.push_back(s);
    }
}

// ---------------------------------------------------------------------------------------------------------------
// The cards (D2b)

namespace {

OJson metric_row(const World& w, const std::string& id, std::size_t mi)
{
    const MetricDef& m = w.analytics.defs[mi];
    const auto& P = w.analytics.now;
    const float v = P.val.at(id)[mi], p = P.pct.at(id)[mi];
    OJson r{{"metric", m.id}, {"name", m.name}, {"group", m.group}, {"band", m.band}, {"style", m.better == "style"}, {"value", an_format(m, v)}, {"raw", v}};
    if (p >= 0) {
        r["pct"] = std::lround(p);
        r["rank"] = P.rank.at(id)[mi];
        r["of"] = P.of.at(id)[mi];
    } else r["pct"] = nullptr; // below the sample threshold: greyed, unranked
    return r;
}

OJson box_line(const PCounts& c)
{
    auto C = [&](PC k) { return std::lround(at(c, k)); };
    OJson j{{"games", C(PC::games)}, {"snaps", C(PC::snaps)}};
    if (at(c, PC::pass_att) > 0) j["passing"] = OJson::array({C(PC::completions), C(PC::pass_att), C(PC::pass_yards), C(PC::pass_td), C(PC::ints_thrown), C(PC::sacked)});
    if (at(c, PC::rush_att) > 0) j["rushing"] = OJson::array({C(PC::rush_att), C(PC::rush_yards), C(PC::rush_td)});
    if (at(c, PC::targets) > 0) j["receiving"] = OJson::array({C(PC::targets), C(PC::receptions), C(PC::rec_yards), C(PC::rec_td)});
    if (at(c, PC::tackles) + at(c, PC::assists) + at(c, PC::sacks) + at(c, PC::interceptions) > 0)
        j["defence"] = OJson::array({C(PC::tackles), C(PC::assists), C(PC::sacks), C(PC::pressures), C(PC::interceptions), C(PC::pass_breakups), C(PC::forced_fumbles)});
    if (at(c, PC::fg_att) + at(c, PC::xp_att) > 0) j["kicking"] = OJson::array({C(PC::fg_made), C(PC::fg_att), C(PC::xp_made), C(PC::xp_att)});
    if (at(c, PC::punts) > 0) j["punting"] = OJson::array({C(PC::punts), C(PC::punt_yards), C(PC::punt_net), C(PC::punts_in20)});
    return j;
}

} // namespace

OJson analytics_player_card(const World& w, const std::string& id)
{
    const AnalyticsStore& A = w.analytics;
    OJson card = OJson::object();
    if (!A.on) return card;
    card["season"] = A.now.season;
    card["week"] = A.now.week;
    card["group"] = an_group_of(w, id);
    OJson blocks{{"Style", OJson::array()}, {"Efficiency", OJson::array()}, {"Value", OJson::array()}, {"Small sample", OJson::array()}};
    if (A.now.val.count(id))
        for (std::size_t mi = 0; mi < A.defs.size(); ++mi) {
            if (std::isnan(A.now.val.at(id)[mi])) continue;
            const MetricDef& m = A.defs[mi];
            OJson r = metric_row(w, id, mi);
            const char* b = r["pct"].is_null() ? "Small sample" : m.group == "Value" ? "Value" : m.better == "style" ? "Style" : "Efficiency";
            if (m.id == "war") r["range"] = an_war_range(w);
            if (m.id == "surplus") { // WAR's range in dollars ($M), and a game's figure
                r["range"] = an_war_range(w) * an_win_price(w, A.now.season) / 1e6;
                r["perGame"] = an_surplus_per_game(w, id, A.now.season) / 1e6;
                r["winPrice"] = an_win_price(w, A.now.season) / 1e6;
            }
            blocks[b].push_back(r);
        }
    card["blocks"] = blocks;
    // season lines (from the sim's games), this season's game log
    OJson seasons = OJson::array();
    for (const auto& [s, m] : A.players)
        if (const auto it = m.find(id); it != m.end()) {
            OJson row = box_line(it->second.c);
            row["season"] = s;
            row["team"] = it->second.team;
            seasons.push_back(row);
        }
    card["seasons"] = seasons;
    OJson log = OJson::array();
    if (const auto sm = A.players.find(A.now.season); sm != A.players.end())
        if (const auto it = sm->second.find(id); it != sm->second.end())
            for (const auto& g : it->second.log) {
                OJson row = box_line(g.c);
                row["week"] = g.week;
                row["opp"] = (g.home ? "" : "@") + g.opp;
                row["score"] = std::to_string(g.pointsFor) + "-" + std::to_string(g.pointsAgainst);
                log.push_back(row);
            }
    card["gameLog"] = log;
    return card;
}

OJson analytics_team_card(const World& w, const std::string& team)
{
    const AnalyticsStore& A = w.analytics;
    OJson card = OJson::object();
    if (!A.on) return card;
    const std::string id = "team:" + team;
    card["season"] = A.now.season;
    card["week"] = A.now.week;
    OJson blocks{{"Efficiency", OJson::array()}, {"Tendencies", OJson::array()}, {"Luck", OJson::array()}, {"Coaching", OJson::array()}};
    if (A.now.val.count(id))
        for (std::size_t mi = 0; mi < A.defs.size(); ++mi) {
            const MetricDef& m = A.defs[mi];
            if (!m.team || std::isnan(A.now.val.at(id)[mi])) continue;
            const char* b = m.group == "Coaching" ? "Coaching" : m.band == "Luck" ? "Luck" : m.better == "style" ? "Tendencies" : "Efficiency";
            blocks[b].push_back(metric_row(w, id, mi));
        }
    card["blocks"] = blocks;
    OJson splits = OJson::object();
    if (const auto sm = A.teams.find(A.now.season); sm != A.teams.end())
        if (const auto it = sm->second.find(team); it != sm->second.end())
            for (const auto& [k, s] : it->second.splits)
                splits[k] = OJson{{"plays", std::lround(s.plays)}, {"yardsPerPlay", s.plays > 0 ? std::round(s.yards / s.plays * 10) / 10 : 0.0},
                                  {"epaPerPlay", s.plays > 0 ? std::round(s.epa / s.plays * 100) / 100 : 0.0}, {"success", s.plays > 0 ? std::lround(s.success / s.plays * 100) : 0}};
    card["splits"] = splits;
    // D3 surplus value: the roster's, summed ($M), its rank in the league, the best and worst value, the price of a win
    if (const double price = an_win_price(w, A.now.season); price > 0) {
        const AnTeamSurplus t = an_team_surplus(w, team, A.now.season);
        int rank = 1;
        for (const auto& o : w.L.teams)
            if (o.id != team && an_team_surplus(w, o.id, A.now.season).total > t.total) ++rank;
        auto name = [&](const std::string& pid) { const Player* p = w.player(pid); return p ? p->name() : std::string(); };
        auto m1 = [](double v) { return std::round(v / 1e5) / 10; };
        card["surplus"] = OJson{{"total", m1(t.total)}, {"rank", rank}, {"of", static_cast<int>(w.L.teams.size())}, {"players", t.players},
                                {"best", OJson{{"id", t.best}, {"name", name(t.best)}, {"value", m1(t.bestValue)}}},
                                {"worst", OJson{{"id", t.worst}, {"name", name(t.worst)}, {"value", m1(t.worstValue)}}},
                                {"winPrice", m1(price)}};
    }
    return card;
}


// ---------------------------------------------------------------------------------------------------------------
// B11 exports

OJson export_analytics(const World& w)
{
    const AnalyticsStore& A = w.analytics;
    OJson out = OJson::object();
    out["on"] = A.on;
    out["fitted"] = an_models_fitted(w);
    out["fittedFrom"] = A.models.value("fittedFrom", "");
    out["games"] = A.games;
    out["plays"] = A.plays;
    out["season"] = A.now.season;
    out["week"] = A.now.week;
    // the metric table
    OJson table = OJson::array();
    for (const auto& m : A.defs)
        table.push_back(OJson{{"id", m.id}, {"name", m.name}, {"group", m.group}, {"band", m.band}, {"better", m.better}, {"sample", m.sample}, {"threshold", m.threshold}});
    out["metrics"] = table;
    // leaders: the top five qualified on each metric (players by their group)
    OJson leaders = OJson::object();
    for (std::size_t mi = 0; mi < A.defs.size(); ++mi) {
        const MetricDef& m = A.defs[mi];
        std::vector<std::tuple<int, std::string, double, std::string>> rows;
        for (const auto& [id, rk] : A.now.rank)
            if (rk[mi] > 0 && rk[mi] <= 5) rows.push_back({rk[mi], id, A.now.val.at(id)[mi], m.team ? "team" : an_group_of(w, id)});
        std::sort(rows.begin(), rows.end());
        OJson L = OJson::array();
        for (const auto& [rk, id, v, g] : rows) L.push_back(OJson::array({g, rk, id, subject_name(w, id), an_format(m, v)}));
        leaders[m.id] = L;
    }
    out["leaders"] = leaders;
    // tidbits: per report by the director's quality, the luck misreads
    std::map<std::string, std::pair<int, std::set<std::string>>> byQ;
    int luck = 0, misread = 0;
    for (const auto& t : A.tidbits) {
        if (t.quality < 0 || t.season != A.now.season) continue;
        const std::string b = t.quality < 0.4 ? "low" : t.quality < 0.6 ? "middle" : "high";
        byQ[b].first++;
        byQ[b].second.insert(t.team + "|" + t.where + "|" + std::to_string(t.week));
        if (w.analytics.defs.size() > 0) {
            const int mi = an_metric_index(w, t.metric);
            if (mi >= 0 && A.defs[static_cast<std::size_t>(mi)].band == "Luck") {
                ++luck;
                misread += t.luckRead;
            }
        }
    }
    OJson tq = OJson::object();
    for (const auto& [b, x] : byQ) tq[b] = x.second.empty() ? 0.0 : static_cast<double>(x.first) / static_cast<double>(x.second.size());
    out["tidbitsPerReport"] = tq;
    out["luckTidbits"] = luck;
    out["luckMisread"] = misread;
    OJson recent = OJson::array();
    for (std::size_t i = A.tidbits.size() > 40 ? A.tidbits.size() - 40 : 0; i < A.tidbits.size(); ++i) {
        const Tidbit& t = A.tidbits[i];
        recent.push_back(OJson::array({t.week, t.team, t.where, t.tag, t.text}));
    }
    out["recentTidbits"] = recent;
    // the decision review, every head coach
    OJson dr = OJson::array();
    const auto ts = A.teams.find(A.now.season);
    if (ts != A.teams.end())
        for (const auto& [id, t] : ts->second) {
            const Staff* hc = nullptr;
            for (const auto& s : w.st.staff)
                if (s.id == t.headCoach) hc = &s;
            dr.push_back(OJson{{"team", id}, {"headCoach", hc ? hc->name() : t.headCoach}, {"fourthDowns", at(t.c, TC::fourth_n)},
                               {"wentFor", at(t.c, TC::fourth_go)}, {"modelSaidGo", at(t.c, TC::fourth_model_go)}, {"agreed", at(t.c, TC::fourth_agree)},
                               {"wpLost", at(t.c, TC::fourth_wp_lost) + at(t.c, TC::two_wp_lost)}, {"twoPointCalls", at(t.c, TC::two_n)}});
        }
    out["decisionReview"] = dr;
    return out;
}

} // namespace fmgmt
