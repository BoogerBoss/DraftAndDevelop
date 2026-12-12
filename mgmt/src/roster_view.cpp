// #12 Part B: the cut-down table, daily waiver flags and the roster tabs' counter strip. Settings: roster/charts.json.
#include "footballmgmt/roster_view.h"
#include "footballmgmt/roster_games.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

namespace {
const Json& CH(const World& w) { return w.dir.cached("roster/charts.json"); }

// the chance another team claims him, as the staff estimate it (the fog, Rob 2026-12-06): the share of the other teams
// whose weakest healthy player at his group they read below him; never another team's own read
double claim_chance(const World& w, const std::string& team, const Player& p)
{
    int want = 0, others = 0;
    const double mine = w.value(p, team);
    for (const auto& t : w.L.teams) {
        if (t.id == team) continue;
        ++others;
        const double weakest = visible_weakest(w, team, t.id, p.group);
        if (weakest > 0 && mine > weakest) ++want;
    }
    // the first in the claim order who wants him takes him: about 1 - (1 - share)^... simply the share, capped
    return others ? std::min(0.95, 3.0 * static_cast<double>(want) / others) : 0.0;
}
} // namespace

std::vector<CutRow> cutdown_table(const World& w, const std::string& team)
{
    std::vector<const Player*> roster;
    for (const Player* p : w.on_team(team, Status::Roster)) roster.push_back(p);
    std::stable_sort(roster.begin(), roster.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) > w.value(*b, team); });
    const Json& C = CH(w);
    const int keep = w.rules.roster.rosterSize;
    const int s = cap_season(w);
    std::vector<CutRow> out;
    for (std::size_t i = 0; i < roster.size(); ++i) {
        const Player* p = roster[i];
        CutRow r;
        r.playerId = p->id;
        r.group = p->group;
        r.position = p->position;
        r.keepRank = static_cast<int>(i) + 1;
        r.suggestedCut = r.keepRank > keep;
        r.bubble = r.keepRank >= C.value("bubbleFrom", 46) && r.keepRank <= C.value("bubbleTo", 60);
        r.psEligible = !practice_squad_veteran(w, p->id);
        r.claimChance = claim_chance(w, team, *p);
        r.claimWord = label_for(w, "likelihood", r.claimChance, "0-1");
        if (r.psEligible) {
            r.comeBackChance = stash_return_estimate(w, team, *p);
            r.comeBackWord = label_for(w, "likelihood", r.comeBackChance, "0-1");
        }
        r.takers = likely_takers(w, team, *p);
        if (auto c = w.contracts.find(p->id); c != w.contracts.end()) {
            r.saving = release_saving(w, p->id);
            r.deadMoney = std::max<Money>(0, cap_hit(w, c->second, s) - r.saving);
        }
        out.push_back(r);
    }
    return out;
}

std::vector<CountRow> position_counts(const World& w, const std::string& team)
{
    std::vector<CountRow> out;
    const Json& M = CH(w).at("staffMinimums");
    for (auto it = M.begin(); it != M.end(); ++it) {
        CountRow r;
        r.group = it.key();
        r.minimum = it.value().get<int>();
        for (const Player* p : w.on_team(team, Status::Roster)) r.have += p->group == r.group;
        r.under = r.have < r.minimum;
        out.push_back(r);
    }
    return out;
}

void waiver_flags_daily(World& w)
{
    const Json& WV = CH(w).at("waivers");
    std::vector<const Player*> wire;
    for (const auto& p : w.st.players)
        if (p.status == Status::Waivers && w.files.count(p.id) && w.files.at(p.id).waiverDay == w.today) wire.push_back(&p);
    if (wire.empty()) return;
    for (const auto& t : w.L.teams) {
        int rows = 0;
        for (const Player* p : wire) {
            if (rows >= WV.value("maxRows", 3) || w.files.at(p->id).waivedBy == t.id) continue;
            double weakest = 1e9;
            for (const Player* q : w.on_team(t.id, Status::Roster))
                if (q->group == p->group) weakest = std::min(weakest, believed(w, t.id, *q).overall); // M1: his own band's centre, not the truth
            const Belief b = believed(w, t.id, *p);
            if (weakest >= 1e9 || b.overall < weakest + WV.value("flagOver", 0.0)) continue;
            ++rows;
            w.waiverFlags.push_back({w.today, t.id, p->id, "Scouts have him at about " + std::to_string(static_cast<int>(std::lround(b.overall))) + ", over our weakest " + p->group});
            // the stop (only for the user's team, unless muted)
            if (t.id == w.userTeam && (!w.waiverMuteUntil.count(t.id) || w.waiverMuteUntil.at(t.id) < w.today)) w.log_tx(t.id, "waiver_stop", p->id, "a scout flagged a waiver player");
        }
    }
    if (w.waiverFlags.size() > 4000) w.waiverFlags.erase(w.waiverFlags.begin(), w.waiverFlags.begin() + 2000);
}

std::string mute_waiver_stops(World& w, const std::string& team, int days)
{
    if (!w.teams.count(team)) return "unknown team";
    w.waiverMuteUntil[team] = days < 0 ? 1 << 30 : w.today + days;
    return "";
}

CounterStrip counter_strip(const World& w, const std::string& team)
{
    CounterStrip c;
    c.active = static_cast<int>(w.on_team(team, Status::Roster).size());
    c.activeMax = w.offseason_roster() ? w.rules.roster.offseasonRosterSize : w.rules.roster.rosterSize;
    c.ps = static_cast<int>(w.on_team(team, Status::PracticeSquad).size());
    c.psMax = w.rules.roster.practiceSquadSize;
    c.returnsMax = w.rules.roster.injuredReserveReturns;
    for (const auto& p : w.st.players) {
        if (p.teamId != team) continue;
        auto f = w.files.find(p.id);
        if (f == w.files.end()) continue;
        c.returnsUsed += f->second.irDesignations;
        c.callUpsUsed += f->second.elevations;
    }
    return c;
}

} // namespace fmgmt
