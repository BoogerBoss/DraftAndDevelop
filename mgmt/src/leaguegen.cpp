#include "footballmgmt/leaguegen.h"
#include "footballmgmt/brand.h"
#include "footballmgmt/settings.h"

#include <algorithm>

namespace fmgmt {

std::vector<const Player*> LeagueState::team_players(const std::string& teamId, bool ps) const
{
    std::vector<const Player*> out;
    for (const auto& p : players)
        if (p.teamId == teamId && (p.status == Status::Roster || (ps && p.status == Status::PracticeSquad))) out.push_back(&p);
    return out;
}

std::vector<const Player*> LeagueState::draft_class() const
{
    std::vector<const Player*> out;
    for (const auto& p : players)
        if (p.status == Status::DraftProspect && (draftClassYear == 0 || p.classYear == 0 || p.classYear == draftClassYear)) out.push_back(&p);
    return out;
}

const Player* LeagueState::player(const std::string& id) const
{
    for (const auto& p : players)
        if (p.id == id) return &p;
    return nullptr;
}

Player* LeagueState::player(const std::string& id)
{
    for (auto& p : players)
        if (p.id == id) return &p;
    return nullptr;
}

LeagueState generate_league(const DataDir& dir, const LeagueGenOptions& opt, const PlayerDefs& defs, const GeneratorData& gen)
{
    LeagueState st;
    if (opt.rules.empty() && opt.leaguePreset.empty()) st.league = load_league(dir, opt.config);
    else { // M7 setup's presets: the configuration with its rules preset swapped and the season format laid on top
        st.league = load_league(dir, opt.config); // checks the configuration exists
        Json cfg = dir.load("league/configs/" + opt.config + ".json");
        if (!opt.rules.empty()) cfg["rules"] = opt.rules;
        Json over = cfg.value("rulesOverrides", Json::object());
        if (const LeaguePreset* lp = league_preset(opt.leaguePreset))
            over.merge_patch(Json{{"leagueAndCap", {{"seasonGames", lp->seasonGames}, {"preseasonGames", lp->preseasonGames}}}});
        cfg["rulesOverrides"] = over;
        st.league = load_league_config(dir, cfg);
    }
    st.seed = opt.seed;
    st.season = st.league.firstSeason;
    apply_build(dir, st, opt.build); // #23: Build your own team dresses its slot before anything is generated
    // "generate fresh" (Rob 2026-11-27, your team only): the built team's players and staff from a different stream
    const std::string fresh = st.build.is_object() && st.build.value("fresh", false) ? st.build.value("slot", "") : "";
    Rng root(opt.seed);
    PlayerGenerator pg(defs, gen);
    for (const auto& t : st.league.teams) {
        Rng tr = root.fork("roster/" + t.id + (t.id == fresh ? "/fresh" : ""));
        const double q = clampd(tr.gauss(0, gen.teamQualitySd), -2.5 * gen.teamQualitySd, 2.5 * gen.teamQualitySd);
        st.teamQuality[t.id] = round1(q);
        auto roster = pg.roster(t.id, q, st.season, tr);
        st.players.insert(st.players.end(), roster.begin(), roster.end());
    }
    Rng cr = root.fork("draft-class");
    auto cls = pg.draft_class(st.league.team_count(), st.season, cr);
    st.players.insert(st.players.end(), cls.begin(), cls.end());
    st.nextPlayerId = pg.next_id;
    return st;
}

void add_staff(LeagueState& st, const StaffDefs& sd, const PlayerDefs& defs, const GeneratorData& gen, const FogSettings& fs)
{
    Rng root(st.seed ^ Rng::hash("staff"));
    for (const auto& t : st.league.teams) {
        const bool fresh = st.build.is_object() && st.build.value("fresh", false) && st.build.value("slot", "") == t.id;
        Rng tr = root.fork(t.id + (fresh ? "/fresh" : "")); // #23: a built team's "generate fresh"
        auto list = generate_team_staff(sd, defs, gen, fs, t.id, st.nextStaffId, tr);
        st.staff.insert(st.staff.end(), list.begin(), list.end());
    }
}

std::map<std::string, std::vector<const Player*>> depth_chart(const LeagueState& st, const std::string& teamId)
{
    std::map<std::string, std::vector<const Player*>> out;
    for (const Player* p : st.team_players(teamId, true)) out[p->group].push_back(p);
    for (auto& [g, list] : out)
        std::stable_sort(list.begin(), list.end(), [](const Player* a, const Player* b) {
            if ((a->status == Status::Roster) != (b->status == Status::Roster)) return a->status == Status::Roster;
            return a->overall > b->overall;
        });
    return out;
}

std::map<std::string, double> snap_shares(const LeagueState& st, const GeneratorData& gen, const std::string& teamId)
{
    std::map<std::string, double> out;
    for (const auto& [g, list] : depth_chart(st, teamId)) {
        const int starters = gen.starters.count(g) ? gen.starters.at(g) : 1;
        for (std::size_t i = 0; i < list.size(); ++i) {
            const Player* p = list[i];
            double share;
            if (p->status != Status::Roster) share = 0.0;
            else if (static_cast<int>(i) < starters) share = g == "ST" ? 0.25 : 0.92;
            else if (static_cast<int>(i) < starters * 2) share = 0.30;
            else share = 0.06;
            out[p->id] = share;
        }
    }
    return out;
}

std::map<std::string, double> team_strength(const LeagueState& st, const GeneratorData& gen)
{
    std::map<std::string, double> out;
    for (const auto& t : st.league.teams) {
        double s = 0;
        int n = 0;
        for (const auto& [g, list] : depth_chart(st, t.id)) {
            if (g == "ST") continue;
            const int starters = gen.starters.count(g) ? gen.starters.at(g) : 1;
            for (int i = 0; i < starters && i < static_cast<int>(list.size()); ++i) { s += list[static_cast<std::size_t>(i)]->overall; ++n; }
        }
        out[t.id] = round1(n ? s / n - 75.0 : 0.0);
    }
    return out;
}

} // namespace fmgmt
