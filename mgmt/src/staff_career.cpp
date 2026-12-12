// #13 staff loop (group 8 M2): see staff_career.h.
#include "footballmgmt/staff_career.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/ladders.h"
#include "footballmgmt/scout_review.h"

namespace fmgmt {

namespace {

const Json& CR(const World& w) { return w.dir.cached("staff/career.json"); }

bool coach_role(const World& w, const std::string& role)
{
    for (const auto& r : w.sd.duties.at("coachRoles"))
        if (r.get<std::string>() == role) return true;
    return false;
}

// His side of the ball for sliders: coordinators by role, a head coach his own side, position coaches by their place on
// the staff (the first offence, the second defence, as duties.cpp), anyone else his side if set.
std::string slider_side(const World& w, const Staff& s)
{
    if (s.role == "Offensive coordinator") return "offence";
    if (s.role == "Defensive coordinator") return "defence";
    if (s.role == "Special teams coordinator") return "special";
    if (s.role == "Position coach" && !s.teamId.empty()) {
        int k = 0;
        for (const auto& o : w.st.staff) {
            if (o.teamId != s.teamId || o.role != "Position coach") continue;
            if (&o == &s) return k == 0 ? "offence" : k == 1 ? "defence" : s.side;
            ++k;
        }
    }
    return s.side;
}

void seed_groups(World& w, Staff& s)
{
    const Json& G = CR(w).at("groupSliders");
    Rng r(w.seed ^ Rng::hash("staff-groups/" + s.id), 47);
    const std::string side = slider_side(w, s);
    auto on = [&](const char* list, const std::string& g) {
        for (const auto& x : G.at(list))
            if (x.get<std::string>() == g) return true;
        return false;
    };
    for (const auto& gj : G.at("groups")) {
        const std::string g = gj.get<std::string>();
        Json ms;
        if (!coach_role(w, s.role)) ms = G.at("nonCoach");
        else if (side == "special") ms = G.at("special");
        else if ((side == "offence" && on("offence", g)) || (side == "defence" && on("defence", g)) || side.empty())
            ms = G.at("ownSide").contains(s.role) ? G.at("ownSide").at(s.role) : G.at("ownSide").at("default");
        else ms = G.at("otherSide");
        s.groups[g] = std::clamp(std::round(10.0 * (ms[0].get<double>() + r.gauss(0.0, ms[1].get<double>()))) / 10.0, 1.0, 20.0);
    }
}

double fit_for(const World& w, const Staff& s, const std::string& role)
{
    if (w.sd.roles.count(role)) return role_fit(w.sd, s, role);
    const auto it = s.roleFit.find(s.role);
    return it == s.roleFit.end() ? 10.0 : it->second;
}

int range_of(Rng& r, const Json& a) { return r.range(a[0].get<int>(), a[1].get<int>()); }

// "a|b": either (his side of the ball when he has one)
std::string pick_role(const std::string& spec, const std::string& side, Rng& r)
{
    const auto bar = spec.find('|');
    if (bar == std::string::npos) return spec;
    const std::string a = spec.substr(0, bar), b = spec.substr(bar + 1);
    if (side == "offence") return a;
    if (side == "defence") return b;
    return r.chance(0.5) ? a : b;
}

std::string college_name(const World& w, double fit, Rng& r)
{
    // a better man more often came from a big programme
    const char* tiers[] = {"Powerhouse", "Solid", "Mid", "Small"};
    const double top = std::clamp((fit - 6.0) / 12.0, 0.0, 1.0);
    const std::vector<double> wts = {0.1 + 0.6 * top, 0.3, 0.3, 0.3 * (1.0 - top) + 0.05};
    const std::string tier = tiers[r.weighted(wts)];
    const auto it = w.gen.colleges.find(tier);
    if (it == w.gen.colleges.end() || it->second.empty()) return "a college";
    return it->second[static_cast<std::size_t>(r.range(0, static_cast<int>(it->second.size()) - 1))].name;
}

std::string ordinal(int n)
{
    const int t = n % 100;
    const char* suf = (t >= 11 && t <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return std::to_string(n) + suf;
}

// #68: 1-3 past jobs matching his numbers, then his current one.
void seed_history(World& w, Staff& s, Rng& r)
{
    const Json& H = CR(w).at("history");
    const int season = (w.year.season > 0 ? w.year.season : w.st.season);
    const int start = range_of(r, H.at("startAge"));
    const int careerYears = std::max(1, s.age - start);
    const int cur = std::clamp(r.range(1, std::min(8, careerYears)), 1, careerYears);
    const double fit = fit_for(w, s, s.role);
    std::vector<std::string> chain;
    std::string side = s.side;
    if (s.role == "General manager") {
        const auto it = w.gmPhilosophy.find(s.id);
        const std::string bg = it == w.gmPhilosophy.end() ? "scouting" : it->second.background;
        if (it != w.gmPhilosophy.end() && bg == "coaching") side = it->second.coachingSide;
        if (H.at("gm").contains(bg))
            for (const auto& x : H.at("gm").at(bg)) chain.push_back(x.get<std::string>());
    } else if (H.at("previous").contains(s.role))
        for (const auto& x : H.at("previous").at(s.role)) chain.push_back(x.get<std::string>());
    std::vector<CareerJob> past;
    int remaining = careerYears - cur, end = season - cur; // the last season before his current job
    const auto& pc = H.at("proChance");
    const double pro = pc[0].get<double>() + (pc[1].get<double>() - pc[0].get<double>()) * std::clamp((fit - 1.0) / 19.0, 0.0, 1.0);
    for (std::size_t k = 0; k < chain.size() && static_cast<int>(past.size()) < H.value("maxJobs", 3) && remaining >= 2; ++k) {
        const int yrs = std::min(remaining, range_of(r, H.at("jobYears")));
        CareerJob j;
        j.role = pick_role(chain[k], side, r);
        j.from = end - yrs + 1;
        j.to = end;
        const bool college = j.role.find("college") != std::string::npos || j.role == "Graduate assistant";
        if (!college && r.chance(pro) && w.L.teams.size() > 1) {
            std::string t;
            for (int guard = 0; guard < 8 && (t.empty() || t == s.teamId); ++guard)
                t = w.L.teams[static_cast<std::size_t>(r.range(0, static_cast<int>(w.L.teams.size()) - 1))].id;
            j.team = t;
        } else j.place = college_name(w, fit, r);
        // a coordinator's unit, from his reputation: a well-known name ran good units
        if (j.role == "Offensive coordinator" || j.role == "Defensive coordinator") {
            const int rank = std::clamp(static_cast<int>(std::lround(33.0 - 1.6 * s.reputation + r.gauss(0.0, 4.0))), 1, 32);
            if (!j.team.empty()) j.note = "unit ranked " + ordinal(rank) + " in his last season";
            else j.note = rank <= 10 ? "one of the best units in the country" : rank <= 22 ? "a middling unit" : "a struggling unit";
        }
        past.push_back(j);
        remaining -= yrs;
        end = j.from - 1;
    }
    s.career.assign(past.rbegin(), past.rend()); // oldest first
    // a playing career first: a share of coaches played in the league (#68 matching #95 T8: his group's slider high)
    const Json& PL = H.at("played");
    if (PL.contains(s.role) && r.chance(PL.at(s.role).get<double>()) && s.groups.size() > 0) {
        const Json& G = CR(w).at("groupSliders");
        const std::string sideKey = s.side == "defence" || s.role == "Defensive coordinator" ? "defence" : s.side == "offence" || s.role == "Offensive coordinator" ? "offence" : (r.chance(0.5) ? "offence" : "defence");
        const Json& groups = G.at(sideKey);
        const std::string g = groups[static_cast<std::size_t>(r.range(0, static_cast<int>(groups.size()) - 1))].get<std::string>();
        const int firstJob = s.career.empty() ? season - cur + 1 : s.career.front().from;
        const int seasons = std::clamp(r.range(PL.at("seasons")[0].get<int>(), PL.at("seasons")[1].get<int>()), 1, std::max(1, firstJob - (season - (s.age - 22))));
        CareerJob pj;
        pj.role = "Player (" + g + ")";
        pj.to = firstJob - 1 - r.range(0, 2);
        pj.from = pj.to - seasons + 1;
        std::string t;
        for (int guard = 0; guard < 4 && t.empty(); ++guard) t = w.L.teams[static_cast<std::size_t>(r.range(0, static_cast<int>(w.L.teams.size()) - 1))].id;
        pj.team = t;
        s.career.insert(s.career.begin(), pj);
        s.seasonsPlayed = seasons;
        s.playedGroups = {g};
        const Json& P2 = G.at("played");
        s.groups[g] = std::max(s.groups[g], P2.value("low", 14.0) + (P2.value("high", 18.0) - P2.value("low", 14.0)) * std::min(1.0, (seasons - 1.0) / (P2.value("fullAt", 12.0) - 1.0)));
    }
    CareerJob now;
    now.role = s.role;
    now.team = s.teamId;
    now.from = season - cur + 1;
    s.career.push_back(now);
    s.teamSince = now.from;
}

} // namespace

PersonRef find_person(World& w, const std::string& id)
{
    PersonRef p;
    p.player = w.player(id);
    if (!p.player) p.staff = find_staff(w, id);
    return p;
}

Staff* find_staff(World& w, const std::string& id)
{
    for (auto& s : w.st.staff)
        if (s.id == id) return &s;
    return nullptr;
}

const Staff* find_staff(const World& w, const std::string& id)
{
    for (const auto& s : w.st.staff)
        if (s.id == id) return &s;
    return nullptr;
}

std::string slider_group(const std::string& g)
{
    if (g == "FB") return "RB";
    if (g == "CB" || g == "S") return "DB";
    if (g == "QB" || g == "RB" || g == "WR" || g == "TE" || g == "OL" || g == "DL" || g == "Edge" || g == "LB" || g == "DB") return g;
    return "";
}

double group_slider(const Staff* s, const std::string& playerGroup)
{
    if (!s) return 10.0;
    const auto it = s->groups.find(slider_group(playerGroup));
    return it == s->groups.end() ? 10.0 : it->second;
}

double group_teaching_factor(const World& w, const Staff* s, const std::string& playerGroup)
{
    if (!s || s->groups.empty() || slider_group(playerGroup).empty()) return 1.0;
    // person-bible, Group sliders (Locked 2026-11-18): teaching x (1 - (20 - group) / 30); never on game day (audit F4)
    (void)w;
    return std::clamp(1.0 - (20.0 - group_slider(s, playerGroup)) / 30.0, 0.0, 1.0);
}

std::string reputation_word(const World& w, double rep)
{
    const Json& R = CR(w).at("reputation");
    std::string word = R.at("words")[0].get<std::string>();
    for (std::size_t i = 0; i < R.at("cuts").size(); ++i)
        if (rep >= R.at("cuts")[i].get<double>()) word = R.at("words")[i].get<std::string>();
    return word;
}

double perceived_fit(const World& w, const Staff& s, const std::string& role)
{
    const double fit = fit_for(w, s, role);
    if (!w.ladders.contains("ladders") || !w.ladders.at("ladders").contains("quality")) return fit;
    const Json& C = w.ladders.at("ladders").at("quality").at("cuts").at("1-20");
    double lo = 1, hi = 20;
    for (std::size_t i = 0; i < C.size(); ++i)
        if (fit >= C[i].get<double>()) { lo = std::max(1.0, C[i].get<double>()); hi = i + 1 < C.size() ? C[i + 1].get<double>() : 20.0; }
    return (lo + hi) / 2.0;
}

double market_rating(const World& w, const Staff& s, const std::string& role)
{
    const double rep = s.reputation < 0 ? fit_for(w, s, role) : s.reputation;
    return std::clamp(0.5 * perceived_fit(w, s, role) + 0.5 * rep, 1.0, 20.0);
}

long long market_value(const World& w, const Staff& s, const std::string& role)
{
    const Json& M = CR(w).at("market");
    const Json& c = M.at("curve").contains(role) ? M.at("curve").at(role) : M.at("curve").at("default");
    const double m = market_rating(w, s, role);
    double v = c[0].get<double>() + (c[1].get<double>() - c[0].get<double>()) * std::pow((m - 1.0) / 19.0, M.value("exponent", 2.2));
    // his money preference and financial ambition, half each
    double money = 0;
    for (const auto& p : s.preferences)
        if (p.key == "money") money = (p.raw - 10.5) / 9.5 * p.direction;
    const int fa = w.pd.trait("financial_ambition");
    const double amb = fa >= 0 && static_cast<std::size_t>(fa) < s.personality.size() ? (s.personality[static_cast<std::size_t>(fa)] - 10.5) / 9.5 : 0.0;
    v *= 1.0 + M.value("moneyLean", 0.1) * std::clamp(0.5 * money + 0.5 * amb, -1.0, 1.0);
    if (s.age >= M.value("oldFrom", 62)) v *= M.value("oldMult", 0.9);
    if (const auto it = w.staffDemand.find(role); it != w.staffDemand.end()) v *= it->second;
    v *= scout_pay_factor(w, s); // #111: a scout's record moves his pay (1 for everyone else)
    return static_cast<long long>(std::llround(v * 1e6 / 1000.0)) * 1000;
}

std::pair<int, int> contract_years(const World& w, const std::string& role)
{
    const Json& Y = CR(w).at("market").at("years");
    const Json& y = Y.contains(role) ? Y.at(role) : Y.at("default");
    return {y[0].get<int>(), y[1].get<int>()};
}

bool business_role(const World& w, const std::string& role)
{
    for (const auto& r : CR(w).at("market").at("businessRoles"))
        if (r.get<std::string>() == role) return true;
    return false;
}

double staff_payroll_m(const World& w, const std::string& team)
{
    double m = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && !business_role(w, s.role)) m += static_cast<double>(s.salary) / 1e6;
    // #16 (Q3 as Rob changed it): your salary is paid from the club's staff budget (the front-office line)
    if (w.you.active && w.you.team == team) m += static_cast<double>(w.you.salary) / 1e6;
    return m;
}

void staff_career_seed(World& w)
{
    const Json& R = CR(w).at("reputation");
    const Json& M = CR(w).at("market");
    for (auto& s : w.st.staff) {
        if (s.groups.empty()) seed_groups(w, s);
        Rng r(w.seed ^ Rng::hash("staff-career/" + s.id), 53);
        if (s.reputation < 0) {
            const double rep = perceived_fit(w, s, s.role) + R.value("perYearOver45", 0.06) * (s.age - 45) + r.gauss(0.0, R.value("seedSd", 2.0));
            s.reputation = std::clamp(std::round(rep * 10.0) / 10.0, 1.0, 20.0);
        }
        if (s.career.empty()) seed_history(w, s, r);
        if (!s.teamId.empty() && s.contractEnd == 0) {
            const double v = static_cast<double>(market_value(w, s, s.role));
            s.salary = static_cast<long long>(std::llround(v * (1.0 + r.gauss(0.0, M.value("startSpread", 0.08))) / 1000.0)) * 1000;
            const auto [lo, hi] = contract_years(w, s.role);
            const int length = r.range(lo, hi);
            s.contractEnd = (w.year.season > 0 ? w.year.season : w.st.season) + r.range(1, length) - 1; // somewhere in his deal
        }
    }
}

} // namespace fmgmt
