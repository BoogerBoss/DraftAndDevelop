#include "footballmgmt/scouting.h"

#include <algorithm>
#include <map>
#include <set>

namespace fmgmt {

namespace {

double coverage(const FogSettings& fs, const ScoutSkills& s) { return fs.weeklyBase + fs.weeklyPerOrganisation * s.organisation; }

ScoutSkills blend(const ScoutSkills& a, const ScoutSkills& b, double shareB)
{
    ScoutSkills k = a;
    auto mix = [&](double x, double y) { return x * (1 - shareB) + y * shareB; };
    k.athleticism = mix(a.athleticism, b.athleticism);
    k.technique = mix(a.technique, b.technique);
    k.mental = mix(a.mental, b.mental);
    k.potential = mix(a.potential, b.potential);
    k.character = mix(a.character, b.character);
    return k;
}

} // namespace

double prospect_base_pct(const FogSettings& fs, const PlayerDefs& pd, const GeneratorData& gen, const Player& p)
{
    double pct = fs.combinePct + fs.everyoneDirectorPct;
    if (p.college != gen.internationalPathway) {
        for (const auto& [prestige, list] : gen.colleges)
            for (const auto& c : list)
                if (c.name == p.college) { pct += gen.prestigeStartPct.count(prestige) ? gen.prestigeStartPct.at(prestige) : 0; goto found; }
    found:;
    }
    if (!p.prospectType.empty()) pct += pd.prospect_type(p.prospectType).fogStartPct;
    return clampd(pct, 0, 100);
}

std::vector<ScoutAssignment> make_assignments(const LeagueState& st, const StaffDefs& sd, const std::vector<BoardEntry>& publicBoard, std::uint64_t seed)
{
    std::vector<ScoutAssignment> out;
    std::map<std::string, int> pubRank;
    for (const auto& e : publicBoard) pubRank[e.playerId] = e.rank;
    std::vector<const Player*> prospects = st.draft_class();
    for (const auto& s : st.staff) {
        auto it = sd.assignments.find(s.role);
        if (it == sd.assignments.end()) continue;
        const auto& a = it->second;
        Rng rng(seed ^ Rng::hash("assign/" + s.id));
        // candidate pool and how much this scout wants each candidate
        std::vector<const Player*> pool;
        std::vector<double> w;
        if (a.pool == "prospects") {
            for (const Player* p : prospects) {
                const int r = pubRank.count(p->id) ? pubRank[p->id] : 999;
                double x = r <= 64 ? 3.0 : r <= 160 ? 1.5 : 0.5;
                if (s.role == "Director of player personnel") x = r <= 100 ? 3.0 : 0.05;
                if (std::find(s.expertise.begin(), s.expertise.end(), p->group) != s.expertise.end()) x *= 2.0;
                pool.push_back(p);
                w.push_back(x);
            }
        } else {
            for (const auto& p : st.players) {
                if (p.status != Status::Roster || p.teamId == s.teamId || p.snapsLastSeason < 500) continue;
                double x = 1.0;
                if (std::find(s.expertise.begin(), s.expertise.end(), p.group) != s.expertise.end()) x *= 2.5;
                pool.push_back(&p);
                w.push_back(x);
            }
        }
        int left = a.weeks;
        while (left > 0 && !pool.empty()) {
            const int i = rng.weighted(w);
            const int wk = std::min(left, rng.range(a.perMin, a.perMax));
            out.push_back({s.id, s.teamId, pool[static_cast<std::size_t>(i)]->id, wk});
            left -= wk;
            pool.erase(pool.begin() + i);
            w.erase(w.begin() + i);
        }
    }
    return out;
}

TeamKnowledge build_team_knowledge(const ScoutingInputs& in, const std::string& teamId, bool full)
{
    const LeagueState& st = *in.state;
    const StaffDefs& sd = *in.staffDefs;
    const FogSettings& fs = *in.fog;
    const PlayerDefs& pd = *in.playerDefs;
    TeamKnowledge tk;
    tk.teamId = teamId;
    tk.full = full;

    std::map<std::string, const Staff*> byRole;
    std::map<std::string, ScoutSkills> skills;
    for (const auto& s : st.staff) {
        if (s.teamId != teamId) continue;
        skills[s.id] = scout_skills(sd, s);
        if (!byRole.count(s.role)) byRole[s.role] = &s;
    }
    const Staff* dpp = byRole.count("Director of player personnel") ? byRole["Director of player personnel"] : nullptr;
    const Staff* hc = byRole.count("Head coach") ? byRole["Head coach"] : nullptr;
    ScoutSkills none;
    const ScoutSkills& dppSkills = dpp ? skills[dpp->id] : none;

    // weeks per player for this team, by scout
    std::map<std::string, std::map<std::string, int>> weeks; // player -> scout -> weeks
    for (const auto& a : *in.assignments)
        if (a.teamId == teamId) weeks[a.playerId][a.scoutId] += a.weeks;
    auto scouted = [&](const Player& p, double basePct) {
        double pct = basePct;
        std::string lead = dpp ? dpp->id : "";
        int most = 0;
        auto it = weeks.find(p.id);
        if (it != weeks.end())
            for (const auto& [sid, wk] : it->second) {
                pct += wk * coverage(fs, skills[sid]);
                if (wk > most) { most = wk; lead = sid; }
            }
        return std::pair<int, std::string>{clampi(roundi(pct), 0, 100), lead};
    };

    std::vector<const Player*> prospects = st.draft_class();
    for (const Player* p : prospects) {
        const auto [pct, lead] = scouted(*p, prospect_base_pct(fs, pd, *in.gen, *p));
        AssessContext ctx{teamId, lead.empty() ? &dppSkills : &skills[lead], pct, false, full, st.seed, st.season};
        tk.players.push_back(assess(fs, pd, *p, ctx));
    }
    // own players: practice reports by the side's coordinator, with the head coach's share (F12)
    auto coordFor = [&](const std::string& group) -> const Staff* {
        auto in_ = [&](const std::vector<std::string>& v) { return std::find(v.begin(), v.end(), group) != v.end(); };
        const char* role = in_(sd.offenceGroups) ? "Offensive coordinator" : in_(sd.defenceGroups) ? "Defensive coordinator" : "Special teams coordinator";
        return byRole.count(role) ? byRole[role] : hc;
    };
    for (const Player* p : st.team_players(teamId, true)) {
        const Staff* coord = coordFor(p->group);
        ScoutSkills sk = coord ? skills[coord->id] : none;
        if (hc && coord) sk = blend(sk, skills[hc->id], sd.headCoachShare);
        const double pct = p->yearsWithTeam >= 1 ? fs.ownVeteranPct : fs.ownNewPct + std::min(20.0, p->snapsLastSeason / 50.0);
        AssessContext ctx{teamId, &sk, clampi(roundi(pct), 0, 100), true, full, st.seed, st.season};
        tk.players.push_back(assess(fs, pd, *p, ctx));
    }
    // other teams' players: those the pro scouts watched, plus (full detail) some starters on tape
    if (full) {
        std::set<std::string> picked;
        for (const auto& [pid, m] : weeks) picked.insert(pid);
        const KeyedNoise kn{st.seed ^ Rng::hash("tape/" + teamId)};
        std::vector<std::pair<double, const Player*>> others;
        for (const auto& p : st.players)
            if (p.status == Status::Roster && p.teamId != teamId && p.snapsLastSeason >= 500 && !picked.count(p.id)) others.push_back({kn.unit(p.id), &p});
        std::sort(others.begin(), others.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        for (int i = 0; i < in.extraProsFull && i < static_cast<int>(others.size()); ++i) picked.insert(others[static_cast<std::size_t>(i)].second->id);
        for (const auto& id : picked) {
            const Player* p = st.player(id);
            if (!p || p->status == Status::DraftProspect || p->teamId == teamId) continue;
            const auto [pct, lead] = scouted(*p, std::min(fs.proMax, p->yearsPro * fs.perYearPro));
            AssessContext ctx{teamId, lead.empty() ? &dppSkills : &skills[lead], pct, false, true, st.seed, st.season};
            tk.players.push_back(assess(fs, pd, *p, ctx));
        }
    }
    std::sort(tk.players.begin(), tk.players.end(), [](const PlayerKnowledge& a, const PlayerKnowledge& b) { return a.playerId < b.playerId; });
    std::map<std::string, const PlayerKnowledge*> known;
    for (const auto& k : tk.players) known[k.playerId] = &k;
    tk.directorBoard = director_board(prospects, known, *in.publicBoard);
    return tk;
}

} // namespace fmgmt
