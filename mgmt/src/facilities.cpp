#include "footballmgmt/facilities.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <vector>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/stadium.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/business.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/sponsors.h"

namespace fmgmt {

namespace {

const Json& F(const World& w) { return w.facilityData; }

double prices(const World& w, int season = 0)
{
    return price_index(w, season ? season : w.year.season); // #17
}

std::string money(double m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.1fM", m);
    return b;
}

bool you_run_team(const World& w, const std::string& team) { return !w.userTeam.empty() && team == w.userTeam; }

int age_days(const World& w) { return static_cast<int>(std::lround(365.25 * F(w).value("ageYears", 5))); }

double step_of(const World& w, int level)
{
    return F(w).at("steps")[static_cast<std::size_t>(std::clamp(level, 1, 5) - 1)].get<double>();
}

const Json& part_data(const World& w, const std::string& part) { return F(w).at("subs").at(part); }
const Json& size_of(const World& w, const std::string& part) { return F(w).at("sizes").at(part_data(w, part).value("size", std::string("medium"))); }

// one step's price (2027 $M x prices x the club's cost terms) from level L to L+1
double step_cost(const World& w, const std::string& team, const std::string& part, int L)
{
    const double e = F(w).value("costExponent", 1.6);
    const double base = F(w).value("cost", 12.0) * size_of(w, part).value("costScale", 0.25);
    return base * (std::pow(L + 1.0, e) - std::pow(static_cast<double>(L), e)) * prices(w) * facility_cost_mult(w, team);
}

double upkeep_of(const World& w, const std::string& team, const std::string& part, int level, int season = 0)
{
    return F(w).value("upkeep", 1.5) * size_of(w, part).value("upkeep", 0.15) * level * prices(w, season) * facility_cost_mult(w, team);
}

int build_weeks(const World& w, const std::string& part, int L)
{
    const Json& wk = size_of(w, part).at("weeks");
    const double lo = wk[0].get<double>(), hi = wk[1].get<double>();
    return static_cast<int>(std::lround(lo + (hi - lo) * (std::clamp(L, 1, 4) - 1) / 3.0));
}

// what a project pays between days [a, b): its daily rate over the build
double paid_between(const Facility& f, int a, int b)
{
    if (f.project.empty() || f.readyDay <= f.startDay) return 0;
    const int lo = std::max(a, std::max(f.startDay, 0)), hi = std::min(b, f.readyDay);
    if (hi <= lo) return 0;
    return f.costM * (hi - lo) / static_cast<double>(f.readyDay - f.startDay);
}

// the plan the AI builds by (F7)
std::string ai_plan(const World& w, const std::string& team)
{
    const TeamFile& tf = w.teams.at(team);
    const double winNow = tf.philosophy.get("win_now");
    if (tf.direction == "rebuild" || tf.direction == "blow_it_up" || winNow <= 8.0) return "rebuilder";
    if (tf.direction == "win_now" || tf.direction == "contending" || winNow >= 13.0) return "contender";
    auto it = tf.owner.scales.find("motive");
    if (it != tf.owner.scales.end() && it->second >= 14) return "profit";
    return "balanced";
}

int ageing_due(const World& w, const Facility& f) { return f.clockDay + age_days(w); }

// #106: a step's base cost (2027 $M, no club terms), and the cut for a big project: the top `bigShare` of every part's
// step costs
double base_step(const World& w, const std::string& part, int L)
{
    const double e = F(w).value("costExponent", 1.6);
    return F(w).value("cost", 12.0) * size_of(w, part).value("costScale", 0.25) * (std::pow(L + 1.0, e) - std::pow(static_cast<double>(L), e));
}

double big_cut(const World& w)
{
    std::vector<double> all;
    const Json& subs = F(w).at("subs");
    for (auto it = subs.begin(); it != subs.end(); ++it)
        for (int L = 1; L <= 4; ++L) all.push_back(base_step(w, it.key(), L));
    if (all.empty()) return 1e18;
    std::sort(all.begin(), all.end());
    const double share = F(w).contains("ribbon") ? F(w).at("ribbon").value("bigShare", 0.333) : 0.333;
    const std::size_t at = std::min(all.size() - 1, static_cast<std::size_t>(std::floor((1.0 - share) * all.size())));
    return all[at];
}

std::string group_of(const World& w, const std::string& part) { return part_data(w, part).value("group", std::string()); }

double group_mean(const World& w, const std::string& team, const std::string& group)
{
    double s = 0;
    int n = 0;
    for (const auto& [p, f] : w.teams.at(team).facilities)
        if (F(w).at("subs").contains(p) && group_of(w, p) == group) {
            s += f.level;
            ++n;
        }
    return n ? s / n : 3.0;
}

int group_rank(const World& w, const std::string& team, const std::string& group)
{
    const double mine = group_mean(w, team, group);
    int r = 1;
    for (const auto& t : w.L.teams) r += group_mean(w, t.id, group) > mine + 1e-9;
    return r;
}

// #106 the ribbon cutting: a big upgrade (or one that lifts its group's word) makes the league news; at most
// `perSeason` a season, your own always
void ribbon(World& w, const std::string& team, const std::string& part, int fromLevel, int wordBefore)
{
    if (!F(w).contains("ribbon")) return;
    const Json& R = F(w).at("ribbon");
    const std::string group = group_of(w, part);
    const int wordAfter = static_cast<int>(std::lround(group_mean(w, team, group)));
    const bool big = base_step(w, part, std::clamp(fromLevel, 1, 4)) >= big_cut(w) - 1e-9 || wordAfter > wordBefore;
    if (!big) return;
    const bool yours = you_run_team(w, team);
    int& told = w.stadiums.ribbons[w.year.season];
    if (!yours && told >= R.value("perSeason", 8)) return;
    ++told;
    const std::string city = w.L.team(team).city;
    std::string label = part_data(w, part).value("label", part);
    std::transform(label.begin(), label.end(), label.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    std::string glabel = F(w).at("groups").contains(group) ? F(w).at("groups").at(group).value("label", group) : group;
    std::transform(glabel.begin(), glabel.end(), glabel.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    const bool one = group == "stadium"; // "the stadium ranks" / "the training facilities rank"
    const int teams = static_cast<int>(w.L.teams.size());
    std::string text = "Ribbon cut in " + city + ": a new " + label + " opens (" + facility_word(w, std::clamp(fromLevel + 1, 1, 5)) + ")";
    if (group_rank(w, team, group) <= std::max(1, teams / 8)) text += "; " + city + "'s " + glabel + (one ? " now ranks" : " now rank") + " among the league's best";
    else if (wordAfter > wordBefore) text += "; " + city + "'s " + glabel + (one ? " is" : " are") + " now " + facility_word(w, wordAfter);
    NewsItem n;
    n.day = w.today;
    n.team = team;
    n.kind = "facility";
    n.tier = "feed";
    n.headline = text;
    w.news.push_back(n);
    seat_count(w, "news:ribbon");
    if (yours) seat_count(w, "news:ribbonYours");
}

std::string start_project(World& w, const std::string& team, const std::string& part, bool renovate)
{
    const FacilityQuote q = facility_quote(w, team, part, renovate);
    if (!q.ok) return q.why;
    // the cash check (#49 F8): this league year's share against Facilities' free money
    if (const std::string cash = budget_check_facilities(w, team, q.thisYearM); !cash.empty()) return cash;
    Facility& f = w.teams.at(team).facilities.at(part);
    double cost = q.costM;
    if (!renovate) cost = sponsor_discount(w, team, cost, true); // #49 B7 C1: a fixed discount on a project of its size
    f.project = renovate ? "renovate" : "upgrade";
    f.target = renovate ? 0 : f.level + 1;
    f.startDay = w.today;
    f.readyDay = w.today + 7 * q.weeks;
    f.costM = cost;
    f.paidM = 0;
    const std::string label = part_data(w, part).value("label", part);
    w.log_tx(team, renovate ? "facility_renovate" : "facility_order", "",
             label + (renovate ? ": renovation (" : ": to " + facility_word(w, f.level + 1) + " (") + money(cost) + ", ready " + iso_date(f.readyDay) + ")");
    seat_count(w, renovate ? "fac:renovations" : "fac:upgrades");
    // #106 Q5: the groundbreaking line when a big stadium project starts
    if (!renovate && group_of(w, part) == "stadium" && F(w).contains("ribbon") && F(w).at("ribbon").value("groundbreaking", true) &&
        base_step(w, part, std::clamp(f.target - 1, 1, 4)) >= big_cut(w) - 1e-9) {
        NewsItem n;
        n.day = w.today;
        n.team = team;
        n.kind = "facility";
        n.tier = "feed";
        n.headline = "Groundbreaking in " + w.L.team(team).city + ": work starts on " + label + " (" + facility_word(w, f.target) + " when it opens, " + iso_date(f.readyDay) + ")";
        w.news.push_back(n);
        seat_count(w, "news:groundbreaking");
    }
    return "";
}

} // namespace

std::string facility_word(const World& w, int level)
{
    const Json& ws = F(w).at("words");
    return ws[static_cast<std::size_t>(std::clamp(level, 1, 5) - 1)].get<std::string>();
}

void init_facilities(World& w)
{
    const Json& subs = F(w).at("subs");
    const int ad = age_days(w);
    for (const auto& t : w.L.teams) {
        Rng r(w.seed ^ Rng::hash("facilities/" + t.id), 19);
        auto& fs = w.teams.at(t.id).facilities;
        const auto old = fs; // a league from before #78: the five old types
        const int mi = std::clamp(w.L.city_of(t.id).marketIndex, 1, 5);
        fs.clear();
        for (auto it = subs.begin(); it != subs.end(); ++it) {
            Facility f;
            const std::string from = it.value().value("from", std::string());
            if (!from.empty() && old.count(from)) f.level = std::clamp(old.at(from).level, 1, 5);
            else {
                f.level = r.range(F(w).at("startLevel")[0].get<int>(), F(w).at("startLevel")[1].get<int>());
                // stadium parts lean with the market: +1 half the time at market 5, -1 at market 1
                if (it.value().value("group", std::string()) == "stadium" && r.chance(0.5)) f.level += (mi == 5) - (mi == 1);
                f.level = std::clamp(f.level, 1, 5);
            }
            f.clockDay = w.today - r.range(0, ad - 1); // staggered: not every part ages in the same year
            f.spentM = upkeep_of(w, t.id, it.key(), f.level); // the first year's upkeep, committed
            fs[it.key()] = f;
        }
    }
}

void facilities_year_start(World& w)
{
    const int ad = age_days(w);
    for (const auto& t : w.L.teams) {
        auto& fs = w.teams.at(t.id).facilities;
        double up = 0;
        for (auto& [part, f] : fs) {
            f.spentM = 0;
            // F5 ageing: a step every `ageYears` since the last upgrade or renovation, never below the lowest
            if (f.project.empty() && w.today >= ageing_due(w, f)) {
                f.clockDay += ad;
                if (f.level > 1) {
                    --f.level;
                    seat_count(w, "fac:aged");
                    w.log_tx(t.id, "facility_aged", "", part_data(w, part).value("label", part) + " aged to " + facility_word(w, f.level));
                }
            }
            // F5 upkeep, committed first
            const double u = upkeep_of(w, t.id, part, f.level);
            f.spentM += u;
            up += u;
        }
        seat_count(w, "fac:upkeepM", up / prices(w));
    }
}

void facilities_new_league_year(World& w)
{
    // the soak's yearly reads (F2 spread, poor markets, wins against facilities)
    {
        std::vector<std::pair<double, std::string>> byMean;
        for (const auto& t : w.L.teams) {
            const auto& fs = w.teams.at(t.id).facilities;
            int good = 0;
            double sum = 0;
            for (const auto& [part, f] : fs) {
                seat_count(w, "fac:word:" + std::to_string(f.level));
                seat_count(w, "fac:parts");
                good += f.level >= 3;
                sum += f.level;
            }
            if (w.L.city_of(t.id).marketIndex <= 2) {
                seat_count(w, "fac:poorN");
                if (2 * good >= static_cast<int>(fs.size())) seat_count(w, "fac:poorGood");
            }
            if (!fs.empty()) byMean.push_back({sum / fs.size(), t.id});
            const BusinessState& b = w.teams.at(t.id).business;
            if (b.budget.count("facilities") && area_free_m(w, t.id, "facilities") < -0.5) seat_count(w, "fac:overspent");
        }
        std::stable_sort(byMean.begin(), byMean.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        if (!w.history.empty() && byMean.size() >= 16) {
            double top = 0, bottom = 0;
            for (int i = 0; i < 8; ++i) {
                top += w.history.back().standings.of(byMean[static_cast<std::size_t>(i)].second).pct();
                bottom += w.history.back().standings.of(byMean[byMean.size() - 1 - static_cast<std::size_t>(i)].second).pct();
            }
            seat_count(w, "fac:winGapN");
            seat_count(w, "fac:winGap", (top - bottom) / 8.0);
        }
        double all = 0;
        for (const auto& [m, id] : byMean) all += m;
        if (!byMean.empty()) {
            seat_count(w, "fac:meanN");
            seat_count(w, "fac:mean", all / byMean.size());
        }
    }
    // F7 the AI: renovate what's due, then upgrade its plan's weakest part
    const Json& A = F(w).at("ai");
    for (const auto& t : w.L.teams) {
        if (you_run_team(w, t.id) || !w.teams.at(t.id).business.budget.count("facilities")) continue;
        auto& fs = w.teams.at(t.id).facilities;
        std::vector<std::pair<int, std::string>> due;
        for (const auto& [part, f] : fs)
            if (f.project.empty() && f.level >= 2 && ageing_due(w, f) - w.today <= 365) due.push_back({f.level, part});
        std::stable_sort(due.begin(), due.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (const auto& [lv, part] : due) {
            const FacilityQuote q = facility_quote(w, t.id, part, true);
            if (q.ok && q.thisYearM <= area_free_m(w, t.id, "facilities")) start_project(w, t.id, part, true);
        }
        const Json& pri = A.at(ai_plan(w, t.id));
        int projects = A.value("projectsAYear", 2);
        for (int k = 0; k < projects; ++k) {
            std::string pick;
            int low = 5;
            for (const auto& p : pri) {
                const std::string id = p.get<std::string>();
                auto it = fs.find(id);
                if (it == fs.end() || !it->second.project.empty() || it->second.level >= low) continue;
                low = it->second.level;
                pick = id;
            }
            if (pick.empty()) {
                for (const auto& [part, f] : fs) // the plan's parts are all strong: the weakest part anywhere
                    if (f.project.empty() && f.level < low) { low = f.level; pick = part; }
            }
            if (pick.empty()) break;
            const FacilityQuote q = facility_quote(w, t.id, pick, false);
            if (!q.ok) break;
            const double free = area_free_m(w, t.id, "facilities");
            if (q.thisYearM <= free) start_project(w, t.id, pick, false);
            else if (free >= 0.5 * q.thisYearM) { // short: ask the owner, half of it out of next year (#49 B3)
                const OwnerAnswer a = budget_ask_owner(w, t.id, "facilities", q.thisYearM - std::max(0.0, free), 0.5);
                if (a.answer == "yes") start_project(w, t.id, pick, false);
                break;
            } else break;
        }
    }
}

void facilities_daily(World& w)
{
    for (const auto& t : w.L.teams) {
        for (auto& [part, f] : w.teams.at(t.id).facilities) {
            if (f.project.empty()) continue;
            const double pay = w.today >= f.readyDay ? f.costM - f.paidM : std::min(f.costM - f.paidM, paid_between(f, w.today, w.today + 1));
            if (pay > 0) {
                f.paidM += pay;
                f.spentM += pay;
            }
            if (w.today < f.readyDay) continue;
            const std::string label = part_data(w, part).value("label", part);
            if (f.project == "upgrade") {
                const int from = f.level;
                const int wordBefore = static_cast<int>(std::lround(group_mean(w, t.id, group_of(w, part))));
                f.level = std::clamp(f.target, 1, 5);
                w.log_tx(t.id, "facility_ready", "", label + " now " + facility_word(w, f.level));
                ribbon(w, t.id, part, from, wordBefore); // #106
            } else
                w.log_tx(t.id, "facility_renovated", "", label + " renovated");
            f.clockDay = w.today;
            f.project.clear();
            f.target = 0;
            f.costM = f.paidM = 0;
            f.startDay = f.readyDay = -1;
        }
    }
}

int facility_part_level(const World& w, const std::string& team, const std::string& part)
{
    const auto t = w.teams.find(team);
    if (t == w.teams.end()) return 3;
    auto it = t->second.facilities.find(part);
    return it == t->second.facilities.end() ? 3 : std::clamp(it->second.level, 1, 5);
}

double facility_value(const World& w, const std::string& team, const std::string& key, const std::string& sub)
{
    const auto t = w.teams.find(team);
    if (t == w.teams.end()) return 0;
    double v = 0;
    const Json& subs = F(w).at("subs");
    for (auto it = subs.begin(); it != subs.end(); ++it) {
        if (!it.value().contains(key)) continue;
        const Json& e = it.value().at(key);
        double size = 0;
        if (sub.empty() && e.is_number()) size = e.get<double>();
        else if (!sub.empty() && e.is_object() && e.contains(sub)) size = e.at(sub).get<double>();
        if (size == 0) continue;
        auto ft = t->second.facilities.find(it.key());
        v += size * step_of(w, ft == t->second.facilities.end() ? 3 : ft->second.level);
    }
    return v;
}

double facility_effect(const World& w, const std::string& team, const std::string& type)
{
    if (type == "training") return facility_value(w, team, "dev");
    if (type == "medical") return facility_value(w, team, "treat");
    if (type == "film") return 1.0 + facility_value(w, team, "film");
    if (type == "strength") return 0.9 * (1.0 - facility_value(w, team, "lifting"));
    if (type == "amenities") return facility_value(w, team, "faPull");
    return 0.0;
}

FacilityQuote facility_quote(const World& w, const std::string& team, const std::string& part, bool renovate)
{
    FacilityQuote q;
    const auto t = w.teams.find(team);
    if (t == w.teams.end() || !F(w).at("subs").contains(part)) { q.why = "unknown facility " + part; return q; }
    auto it = t->second.facilities.find(part);
    if (it == t->second.facilities.end()) { q.why = "unknown facility " + part; return q; }
    const Facility& f = it->second;
    if (!f.project.empty()) { q.why = "already a project under way (ready " + iso_date(f.readyDay) + ")"; return q; }
    if (group_of(w, part) == "stadium" && stadium_building(w, team)) { q.why = "a new stadium is being built: its parts come with it"; return q; } // #104
    if (!renovate && f.level >= 5) { q.why = "already " + facility_word(w, 5); return q; }
    if (renovate) {
        q.costM = F(w).value("renovateShare", 0.12) * step_cost(w, team, part, std::min(f.level, 4));
        q.weeks = F(w).value("renovateWeeks", 3);
    } else {
        q.costM = step_cost(w, team, part, f.level);
        q.weeks = build_weeks(w, part, f.level);
    }
    const int days = 7 * q.weeks;
    const int inYear = std::max(0, std::min(days, w.year.nextStart - w.today));
    q.thisYearM = days > 0 ? q.costM * inYear / days : q.costM;
    q.ok = true;
    return q;
}

std::string facility_upgrade(World& w, const std::string& team, const std::string& part) { return start_project(w, team, part, false); }
std::string facility_renovate(World& w, const std::string& team, const std::string& part) { return start_project(w, team, part, true); }

std::string buy_facility_level(World& w, const std::string& team, const std::string& part, int level)
{
    if (!F(w).at("subs").contains(part)) return "unknown facility " + part;
    if (level != facility_part_level(w, team, part) + 1) return "one step at a time: the next step is " + facility_word(w, facility_part_level(w, team, part) + 1);
    return facility_upgrade(w, team, part);
}

double facilities_committed_m(const World& w, const std::string& team)
{
    double m = 0;
    for (const auto& [part, f] : w.teams.at(team).facilities) m += f.spentM + paid_between(f, w.today + 1, w.year.nextStart);
    return m;
}

double facilities_due_in_m(const World& w, const std::string& team, int season)
{
    const int k = season - w.year.season;
    if (k <= 0) return facilities_committed_m(w, team);
    const int a = w.year.nextStart + 365 * (k - 1), b = a + 365;
    double m = 0;
    for (const auto& [part, f] : w.teams.at(team).facilities)
        m += paid_between(f, a, b) + upkeep_of(w, team, part, f.project == "upgrade" && f.readyDay < a ? f.target : f.level, season);
    return m;
}

int facilities_rank(const World& w, const std::string& team, const std::string& part)
{
    auto score = [&](const std::string& id) {
        const auto& fs = w.teams.at(id).facilities;
        if (!part.empty()) return static_cast<double>(facility_part_level(w, id, part));
        double s = 0;
        for (const auto& [p, f] : fs) s += f.level;
        return fs.empty() ? 0.0 : s / fs.size();
    };
    const double mine = score(team);
    int r = 1;
    for (const auto& t : w.L.teams) r += score(t.id) > mine + 1e-9;
    return r;
}

Json facilities_view(const World& w, const std::string& team)
{
    Json v = Json::object();
    const auto& fs = w.teams.at(team).facilities;
    double sum = 0, up = 0;
    for (const auto& [p, f] : fs) {
        sum += f.level;
        up += upkeep_of(w, team, p, f.level);
    }
    const double mean = fs.empty() ? 3.0 : sum / fs.size();
    v["word"] = facility_word(w, static_cast<int>(std::lround(mean)));
    v["rank"] = facilities_rank(w, team);
    v["upkeepM"] = std::round(up * 10) / 10;
    v["committedM"] = std::round(facilities_committed_m(w, team) * 10) / 10;
    Json groups = Json::array();
    const Json& G = F(w).at("groups");
    for (auto g = G.begin(); g != G.end(); ++g) {
        Json gj = Json::object();
        gj["id"] = g.key();
        gj["label"] = g.value().value("label", g.key());
        Json parts = Json::array();
        double gs = 0;
        int gn = 0;
        const Json& subs = F(w).at("subs");
        for (auto it = subs.begin(); it != subs.end(); ++it) {
            if (it.value().value("group", std::string()) != g.key() || !fs.count(it.key())) continue;
            const Facility& f = fs.at(it.key());
            gs += f.level;
            ++gn;
            Json pj = Json::object();
            pj["id"] = it.key();
            pj["label"] = it.value().value("label", it.key());
            pj["job"] = it.value().value("job", std::string());
            pj["level"] = f.level;
            pj["word"] = facility_word(w, f.level);
            const int due = ageing_due(w, f);
            std::string arrow, why;
            if (f.project == "upgrade") { arrow = "up"; why = "being upgraded to " + facility_word(w, f.target) + ", ready " + iso_date(f.readyDay); }
            else if (f.project == "renovate") why = "being renovated, ready " + iso_date(f.readyDay);
            else {
                const int yrs = std::max(0, (w.today - f.clockDay) / 365);
                why = std::to_string(yrs) + (yrs == 1 ? " year" : " years") + " since its last upgrade or renovation";
                if (f.level > 1 && due - w.today <= 365) { arrow = "down"; why += "; it loses a step by " + iso_date(due) + " without a renovation"; }
            }
            pj["arrow"] = arrow;
            pj["why"] = why;
            pj["rank"] = facilities_rank(w, team, it.key());
            pj["upkeepM"] = std::round(upkeep_of(w, team, it.key(), f.level) * 10) / 10;
            for (const bool ren : {false, true}) {
                const FacilityQuote q = facility_quote(w, team, it.key(), ren);
                Json qj = Json::object();
                qj["ok"] = q.ok;
                if (!q.ok) qj["why"] = q.why;
                else {
                    qj["costM"] = std::round(q.costM * 10) / 10;
                    qj["thisYearM"] = std::round(q.thisYearM * 10) / 10;
                    qj["weeks"] = q.weeks;
                }
                pj[ren ? "renovate" : "upgrade"] = qj;
            }
            parts.push_back(pj);
        }
        gj["word"] = facility_word(w, gn ? static_cast<int>(std::lround(gs / gn)) : 3);
        gj["parts"] = parts;
        groups.push_back(gj);
    }
    v["groups"] = groups;
    return v;
}

} // namespace fmgmt
