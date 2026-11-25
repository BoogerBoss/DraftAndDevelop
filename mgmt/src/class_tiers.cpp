#include "footballmgmt/class_tiers.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/generator.h"

namespace fmgmt {

namespace {

const Json& CT(const World& w) { return w.draftData.classTiers; }

// tier id -> mean true draft value per prospect for a class (ranks by true value, tiers by rounds x teams)
std::map<std::string, double> tier_means(const World& w, std::vector<double> values)
{
    std::sort(values.rbegin(), values.rend());
    const int teams = w.L.team_count();
    std::map<std::string, double> out;
    for (const auto& t : CT(w).at("tiers")) {
        const int a = (t.at("rounds")[0].get<int>() - 1) * teams, b = t.at("rounds")[1].get<int>() * teams;
        double s = 0;
        int n = 0;
        for (int i = a; i < b && i < static_cast<int>(values.size()); ++i) { s += values[static_cast<std::size_t>(i)]; ++n; }
        if (n > 0) out[t.at("id").get<std::string>()] = s / n;
    }
    return out;
}

// the generator's long-run reference per tier (mean, sd), sampled once with a fixed seed
const std::map<std::string, std::pair<double, double>>& reference(const World& w)
{
    if (!w.tierRef.empty()) return w.tierRef;
    PlayerGenerator pg(w.pd, w.gen);
    std::map<std::string, std::vector<double>> samples;
    const int n = CT(w).value("referenceClasses", 8);
    for (int i = 0; i < n; ++i) {
        Rng r(Rng::hash("tier-reference/" + std::to_string(i)), 17);
        pg.next_id = 900000;
        const auto cls = pg.draft_class(w.L.team_count(), 3000 + i, r);
        std::vector<double> v;
        for (const auto& p : cls) v.push_back(draft_value(w.pd, p, p.overall, p.potential(w.pd)));
        for (const auto& [t, m] : tier_means(w, v)) samples[t].push_back(m);
    }
    for (const auto& [t, xs] : samples) {
        double m = 0;
        for (double x : xs) m += x;
        m /= static_cast<double>(xs.size());
        double s = 0;
        for (double x : xs) s += (x - m) * (x - m);
        w.tierRef[t] = {m, std::max(0.25, std::sqrt(s / std::max<std::size_t>(1, xs.size() - 1)))};
    }
    return w.tierRef;
}

int level_index(const World& w, const std::string& level)
{
    const auto& L = tier_levels(w);
    auto it = std::find(L.begin(), L.end(), level);
    return it == L.end() ? 2 : static_cast<int>(it - L.begin());
}

double team_skill(const World& w, const std::string& team)
{
    double s = 0;
    int n = 0;
    for (const auto& st : w.st.staff)
        if (st.teamId == team && (st.role == "Director of player personnel" || st.role == "College scout"))
            for (const char* k : {"sc_athleticism", "sc_technique", "sc_mental", "sc_potential"}) { s += st.ratings[static_cast<std::size_t>(w.sd.rating(k))]; ++n; }
    return n ? s / n / 20.0 : 0.5;
}

} // namespace

const std::vector<std::string>& tier_levels(const World& w)
{
    static std::vector<std::string> levels;
    if (levels.empty())
        for (const auto& l : CT(w).at("levels")) levels.push_back(l.get<std::string>());
    return levels;
}

std::string tier_of_round(const World& w, int round)
{
    for (const auto& t : CT(w).at("tiers"))
        if (round >= t.at("rounds")[0].get<int>() && round <= t.at("rounds")[1].get<int>()) return t.at("id").get<std::string>();
    return "r47";
}

std::map<std::string, std::string> class_tier_truth(const World& w, int year)
{
    auto c = w.tierTruthCache.find(year);
    if (c != w.tierTruthCache.end() && c->second.first == w.today) return c->second.second;
    std::vector<double> v;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == year) v.push_back(draft_value(w.pd, p, p.overall, p.potential(w.pd)));
    std::map<std::string, std::string> out;
    if (static_cast<int>(v.size()) >= w.L.team_count() * 2) {
        const auto& ref = reference(w);
        const Json& cuts = CT(w).at("zCuts");
        for (const auto& [t, m] : tier_means(w, v)) {
            auto r = ref.find(t);
            if (r == ref.end()) continue;
            const double z = (m - r->second.first) / r->second.second;
            int idx = 0;
            for (const auto& cut : cuts) idx += z >= cut.get<double>();
            out[t] = tier_levels(w)[static_cast<std::size_t>(idx)];
        }
    }
    w.tierTruthCache[year] = {w.today, out};
    return out;
}

double class_tier_miss(const World& w, const std::string& team, int year)
{
    const Json& V = CT(w).at("view");
    const int up = w.upcoming_draft_year();
    if (team.empty()) return V.value("publicMiss", 0.3) + (year > up ? V.value("nextYearExtra", 0.2) : 0.0);
    double progress = 0;
    if (year == up) {
        const int start = w.year.start, draft = w.year.day_of("draft");
        progress = draft > start ? std::clamp(static_cast<double>(w.today - start) / (draft - start), 0.0, 1.0) : 1.0;
    }
    double miss = V.value("missMax", 0.6) - V.value("skillWeight", 0.3) * team_skill(w, team) - V.value("progressWeight", 0.25) * progress;
    if (year > up) miss += V.value("nextYearExtra", 0.2);
    return std::clamp(miss, V.value("missMin", 0.05), V.value("missMax", 0.6) + V.value("nextYearExtra", 0.2));
}

std::string class_tier_view(const World& w, const std::string& team, int year, const std::string& tier)
{
    const int up = w.upcoming_draft_year();
    if (year < up || year > up + 1) return "";
    const auto truth = class_tier_truth(w, year);
    auto it = truth.find(tier);
    if (it == truth.end()) return "";
    const KeyedNoise kn{w.seed ^ Rng::hash("tier-view")};
    const std::string key = (team.empty() ? std::string("public") : team) + "/" + std::to_string(year) + "/" + tier;
    if (kn.unit(key) >= class_tier_miss(w, team, year)) return it->second;
    const int n = static_cast<int>(tier_levels(w).size());
    int idx = level_index(w, it->second) + (kn.unit(key + "/dir") < 0.5 ? -1 : 1);
    if (idx < 0) idx = 1;
    if (idx >= n) idx = n - 2;
    return tier_levels(w)[static_cast<std::size_t>(idx)];
}

double pick_class_adj(const World& w, const std::string& team, const DraftPick& pk)
{
    const int up = w.upcoming_draft_year();
    if (pk.year > up + 1 || pk.year < up) return 0;
    const std::string tier = tier_of_round(w, pk.round);
    if (w.fogOff) return 0; // #62: the referee's fog-off view (no team's read of the class)
    const std::string view = class_tier_view(w, team, pk.year, tier);
    if (view.empty()) return 0;
    const Json& adj = CT(w).at("pickValueAdj").at(tier);
    const double a = adj[static_cast<std::size_t>(level_index(w, view))].get<double>();
    return pk.year == up ? a : a * CT(w).value("nextYearFactor", 0.5);
}

} // namespace fmgmt
