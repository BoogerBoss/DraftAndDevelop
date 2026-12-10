#include "footballmgmt/scouting.h"

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/health.h"
#include "footballmgmt/knowledge.h"

namespace fmgmt {

namespace {

// A scout-week's football gain on one player (#36 section 3: gain x the Full workup football share).
double coverage(const FogSettings& fs, const ScoutSkills& s)
{
    const Json& W = fs.tracks.at("scoutWeek");
    const double split = fs.tracks.at("focus").at("full").at("split")[0].get<double>();
    return (W.value("gainBase", 4.0) + W.value("gainPerOrganisation", 0.35) * s.organisation) * split;
}

// Other teams' players without a franchise: the public football floor by role (#25 section 4).
double pro_floor_static(const FogSettings& fs, const Player& p)
{
    const Json& f = fs.tracks.at("floors").at("football");
    if (p.overall >= 85) return f.value("star", 90.0);
    if (p.snapsLastSeason >= 500) return p.yearsPro >= 3 ? f.value("established", 80.0) : f.at("starter")[0].get<double>();
    return f.value("backup", 40.0);
}

} // namespace

double prospect_base_pct(const FogSettings& fs, const PlayerDefs& pd, const GeneratorData& gen, const Player& p, int rank)
{
    (void)pd;
    (void)gen;
    const Json& f = fs.tracks.at("floors").at("football");
    if (p.international || p.bg.newToGame) return f.value("prospectUnknown", 5.0);
    if (rank > 0 && rank <= 32) return f.value("prospectR1", 40.0);
    if (rank > 0 && rank <= 128) return f.value("prospectR2to4", 25.0);
    return f.value("prospectLate", 10.0);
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

    std::map<std::string, int> pubRank;
    for (const auto& e : *in.publicBoard) pubRank[e.playerId] = e.rank;
    const World* W = in.world;
    auto tracks = [&](const Player& p, AssessContext& ctx) {
        if (!W) return;
        ctx.pctCharacter = clampi(roundi(known_pct(*W, teamId, p, TrCharacter)), 0, 100);
        ctx.pctMedical = clampi(roundi(known_pct(*W, teamId, p, TrMedical)), 0, 100);
        ctx.known = known_of(*W, teamId, p.id);
    };
    std::vector<const Player*> prospects = st.draft_class();
    const RatingRefs refs = prospects.empty() ? RatingRefs{} : rating_refs(pd, st.players); // #184 scout lines
    for (const Player* p : prospects) {
        const double base = W ? known_pct(*W, teamId, *p, TrFootball) : prospect_base_pct(fs, pd, *in.gen, *p, pubRank.count(p->id) ? pubRank[p->id] : 0);
        auto [pct, lead] = scouted(*p, base);
        if (in.lowCertainty && in.lowCertainty->count(p->id)) pct = clampi(roundi(base + (pct - base) * in.lowCertaintyMult), 0, 100); // #33 9: slower film
        AssessContext ctx{teamId, lead.empty() ? &dppSkills : &skills[lead], pct, false, full, st.seed, st.season};
        ctx.refs = &refs;
        tracks(*p, ctx);
        tk.players.push_back(assess(fs, pd, *p, ctx));
    }
    // own players: practice reports by the side's reader (#28: one reader per side, the duty holder; F12)
    auto sideOf = [&](const std::string& group) -> std::string {
        auto in_ = [&](const std::vector<std::string>& v) { return std::find(v.begin(), v.end(), group) != v.end(); };
        return in_(sd.offenceGroups) ? "offence" : in_(sd.defenceGroups) ? "defence" : "special";
    };
    auto coordFor = [&](const std::string& side) -> const Staff* {
        const char* role = side == "offence" ? "Offensive coordinator" : side == "defence" ? "Defensive coordinator" : "Special teams coordinator";
        return byRole.count(role) ? byRole[role] : hc;
    };
    for (const Player* p : st.team_players(teamId, true)) {
        const std::string side = sideOf(p->group);
        ScoutSkills sk = none;
        bool given = false;
        if (in.ownReaders)
            if (auto t = in.ownReaders->find(teamId); t != in.ownReaders->end())
                if (auto s = t->second.find(side); s != t->second.end()) { sk = s->second; given = true; }
        if (!given)
            if (const Staff* coord = coordFor(side)) sk = skills[coord->id];
        // #25: own players read through their seasonal band (practice reports); without a franchise, exactly
        const double pct = W ? known_pct(*W, teamId, *p, TrFootball) : 100.0;
        AssessContext ctx{teamId, &sk, clampi(roundi(pct), 0, 100), true, full, st.seed, st.season};
        ctx.ownHalfWidth = W ? season_band(*W, teamId, *p).second : 0.0;
        if (W)
            if (auto f = W->files.find(p->id); f != W->files.end() && f->second.bandTeam == teamId) {
                ctx.ownRatingWidth = f->second.ratingBand;
                const auto& tiers = fs.bands.potInjuryTiers;
                ctx.potentialInjury = W->injured(*p) && std::find(tiers.begin(), tiers.end(), f->second.injuryTier) != tiers.end();
            }
        tracks(*p, ctx);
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
            const auto [pct, lead] = scouted(*p, W ? known_pct(*W, teamId, *p, TrFootball) : pro_floor_static(fs, *p));
            AssessContext ctx{teamId, lead.empty() ? &dppSkills : &skills[lead], pct, false, true, st.seed, st.season};
            if (W) { // the new-year reset (Rob 2026-12-07): the same read the AI has of him
                const Json& SB = W->healthData.at("seasonBands");
                ctx.othersOpen = others_new_year_open(*W, teamId, *p);
                ctx.othersLean = SB.value("othersLean", 1.0);
                ctx.othersWiden = others_new_year_widen(*W); // from the offseason programme
                ctx.othersLast = p->prevOverall;
            }
            tracks(*p, ctx);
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
