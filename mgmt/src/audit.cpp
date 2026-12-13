#include "footballmgmt/audit.h"
#include "footballmgmt/depth.h"

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/contracts.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

const Json& AU(const World& w) { return w.valuationData.at("audit"); }

std::map<std::uint64_t, std::map<std::string, RosterAudit>>& cache()
{
    static std::map<std::uint64_t, std::map<std::string, RosterAudit>> c;
    return c;
}

RosterAudit build(const World& w, const std::string& team)
{
    const SnapSharesHold hold(w); // a read-only rebuild: each team's snap shares once (every player's "would he start")
    const Json& A = AU(w);
    RosterAudit a;
    a.day = w.today;
    const ProjectedDepth d = project_depth(w, team, A.value("minKeep", 0.5));
    // the season index the "now" column is: the season still to play (after it ends, the next one)
    const bool over = w.season.season == horizon_first_season(w) && w.season.complete;
    const std::size_t now = over ? 1 : 0;
    const Json& weights = A.at("seasonWeight");
    const std::vector<std::string> when = {"this season", "after this season", "in two seasons"};
    for (const auto& [g, starters] : w.gen.starters) {
        const double line = replacement_level(w, g) + A.value("starterMargin", 2.0);
        for (std::size_t k = 0; k < 3 && now + k < d.seasons.size(); ++k) {
            int good = 0;
            auto it = d.seasons[now + k].find(g);
            if (it != d.seasons[now + k].end())
                for (const auto& s : it->second) good += s.overall >= line && (k > 0 || s.games >= A.value("availableFrom", 0.5));
            if (good >= starters) continue;
            Need n;
            n.group = g;
            n.when = static_cast<int>(k);
            n.urgency = (starters - good) * weights[k].get<double>();
            n.reason = "no starter-quality " + g + " " + when[k];
            a.needs.push_back(n);
        }
    }
    // injured starters and short groups, this season
    for (const auto& [g, starters] : w.gen.starters) {
        std::vector<const Player*> grp;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->group == g) grp.push_back(p);
        const int minN = w.policy.minimumByGroup.count(g) ? w.policy.minimumByGroup.at(g) : 0;
        if (static_cast<int>(grp.size()) < minN) a.needs.push_back({g, 0, (minN - static_cast<int>(grp.size())) * A.value("shortWeight", 1.5), "short at " + g});
        std::stable_sort(grp.begin(), grp.end(), [&](const Player* x, const Player* y) { return x->overall > y->overall; });
        for (int i = 0; i < starters && i < static_cast<int>(grp.size()); ++i) {
            const Player* p = grp[static_cast<std::size_t>(i)];
            const auto f = w.files.find(p->id);
            if (f == w.files.end() || f->second.injuryGames < A.value("injuryGames", 3)) continue;
            a.needs.push_back({g, 0, A.value("injuryWeight", 0.8), "starting " + p->position + " out " + std::to_string(f->second.injuryGames) + " weeks"});
        }
    }
    std::stable_sort(a.needs.begin(), a.needs.end(), [](const Need& x, const Need& y) { return x.urgency > y.urgency; });
    // surplus: starter-quality players beyond starters + surplusExtra at a group (this season)
    if (now < d.seasons.size())
        for (const auto& [g, slots] : d.seasons[now]) {
            const int st = w.gen.starters.count(g) ? w.gen.starters.at(g) : 1;
            const double line = replacement_level(w, g) + A.value("starterMargin", 2.0);
            int good = 0;
            for (const auto& s : slots)
                if (s.overall >= line && ++good > st + A.value("surplusExtra", 2)) a.surplus.push_back(s.playerId);
        }
    // dead weight: paid well over his market and projected below a starter
    const int s = cap_season(w);
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto c = w.contracts.find(p->id);
        if (c == w.contracts.end() || c->second.kind == "rookie") continue;
        const Money hit = cap_hit(w, c->second, s), mkt = market_apy(w, *p, s);
        if (static_cast<double>(hit) > A.value("deadWeightOver", 1.5) * static_cast<double>(mkt) && hit > minimum_salary(w, 4, s) * 3 &&
            project(w, team, *p).seasons.front().median < replacement_level(w, p->group) + A.value("starterMargin", 2.0))
            a.deadWeight.push_back(p->id);
    }
    // cap trouble next season
    Money next = w.teams.at(team).cap.dead_in(s + 1);
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == team) next += cap_hit(w, c, s + 1);
    const Money budget = next_cap_budget(w, team);
    if (next > budget) a.capGap = next - budget;
    return a;
}

} // namespace

const RosterAudit& roster_audit(const World& w, const std::string& team)
{
    auto& all = cache();
    if (all.size() > 8 && !all.count(w.serial)) all.erase(all.begin());
    RosterAudit& a = all[w.serial][team];
    if (a.day != w.today) a = build(w, team);
    return a;
}

void roster_audit_forget(std::uint64_t serial) { cache().erase(serial); }

void roster_audit_refresh(const World& w, const std::string& team)
{
    auto& all = cache();
    if (auto it = all.find(w.serial); it != all.end())
        if (auto t = it->second.find(team); t != it->second.end()) t->second.day = -1; // rebuilt at its next read
}

double need_level(const World& w, const std::string& team, const std::string& group)
{
    double u = 0;
    for (const auto& n : roster_audit(w, team).needs)
        if (n.group == group) u += n.urgency;
    return u;
}

bool need_open(const World& w, const std::string& team, const std::string& group)
{
    auto it = w.needFilled.find(team + "|" + group);
    return it == w.needFilled.end() || w.today - it->second >= AU(w).value("filledDays", 7);
}

std::string top_need(const World& w, const std::string& team)
{
    for (const auto& n : roster_audit(w, team).needs)
        if (need_open(w, team, n.group)) return n.group;
    return "";
}

std::string need_reason(const World& w, const std::string& team, const std::string& group)
{
    for (const auto& n : roster_audit(w, team).needs)
        if (n.group == group) return n.reason;
    return "";
}

} // namespace fmgmt
