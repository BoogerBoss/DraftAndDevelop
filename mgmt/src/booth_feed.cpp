#include "footballmgmt/booth_feed.h"

#include "footballcall/words.h"

namespace fmgmt {

namespace {
// The player in a sim person's place: the lineup, or the kicker / punter (not sim people).
const Player* who(const World& w, const SimMatch& m, int side, int person)
{
    std::string id;
    if (person == fsim::kKickerPerson) id = m.specialists[std::size_t(side)][0];
    else if (person == fsim::kPunterPerson) id = m.specialists[std::size_t(side)][1];
    else if (person >= 0 && person < fsim::kPeople) id = m.lineups[std::size_t(side)][std::size_t(person)];
    return id.empty() ? nullptr : w.player(id);
}

std::string round_words(int round)
{
    static const char* const r[] = {"", "first", "second", "third", "fourth", "fifth", "sixth", "seventh"};
    return round >= 1 && round <= 7 ? std::string(r[round]) + "-round pick" : std::string();
}
} // namespace

fcall::BoothInfo booth_info(World& w, const SimMatch& m, const SimEngine* engine)
{
    fcall::BoothInfo info;
    const std::array<std::string, 2> ids = {m.request.home, m.request.away};
    for (std::size_t s = 0; s < 2; ++s) {
        const Team& t = w.L.team(ids[s]);
        info.team[s] = t.name;
        info.city[s] = t.city;
    }
    info.playoff = m.request.playoff;
    info.seed = m.setup.seed;
    const SimMatch mc = m; // (copied into the callbacks: the match may not outlive the booth)
    World* wp = &w;
    info.full_name = [wp, mc](int side, int person) {
        const Player* p = who(*wp, mc, side, person);
        return p ? p->name() : std::string();
    };
    info.last_name = [wp, mc](int side, int person) {
        const Player* p = who(*wp, mc, side, person);
        return p ? p->last : std::string();
    };
    const int season = w.year.season;
    info.background = [wp, mc, ids, season, engine](int side, int person, fcall::Facts& f, fcall::Tokens& t) {
        const Player* p = who(*wp, mc, side, person);
        if (!p) return;
        World& W = *wp;
        const PlayerFile& file = W.file(p->id);
        f["rookie"] = p->yearsPro == 0;
        f["years_pro"] = p->yearsPro;
        f["draft_round"] = file.draftRound;
        f["pro_bowls"] = file.proBowls;
        if (!p->college.empty()) t["college"] = p->college;
        if (!p->hometown.empty()) t["hometown"] = p->hometown;
        if (file.draftRound >= 1) t["draft_words"] = "a " + round_words(file.draftRound);
        else if (file.draftYear > 0 || p->yearsPro > 0) t["draft_words"] = "undrafted";
        // A contract year: his deal ends this season (public).
        if (const auto c = W.contracts.find(p->id); c != W.contracts.end()) {
            const Contract& k = c->second;
            if (!k.years.empty() && k.years.back().season == season) f["contract_year"] = 1;
        }
        // Revenge: he played for the other team in the last three seasons.
        const std::string& other = ids[std::size_t(1 - side)];
        for (const SeasonLine& l : file.seasons)
            if (l.teamId == other && l.season >= season - 3 && l.season < season + 1 && p->teamId != other) f["revenge"] = 1;
        // Career touchdowns before this game, from the sim's box scores (unknown without the engine).
        f["career_td"] = -1;
        f["career_pass_td"] = -1;
        if (engine) {
            int td = 0, ptd = 0;
            if (const auto it = engine->seasonStats.find(p->id); it != engine->seasonStats.end())
                for (const auto& [yr, s] : it->second) {
                    td += s.line.rush_td + s.line.rec_td;
                    ptd += s.line.pass_td;
                }
            f["career_td"] = td;
            f["career_pass_td"] = ptd;
        }
        // Reputation from what he has visibly done (#74 style stats, this season and last).
        StyleStats st;
        for (const auto& [yr, s] : file.style)
            if (yr >= season - 1) {
                st.dropbacks += s.dropbacks;
                st.throws += s.throws;
                st.scrambles += s.scrambles;
                st.throwDepth += s.throwDepth;
                st.interceptions += s.interceptions;
                st.games += s.games;
            }
        if (person == fsim::kPersonQB) {
            if (st.throws >= 120 && st.throwDepth / st.throws >= 9.5) f["rep_deep_thrower"] = 1;
            if (st.dropbacks >= 150 && double(st.scrambles) / st.dropbacks >= 0.07) f["rep_scrambler"] = 1;
        }
        if (st.games >= 8 && st.interceptions >= 4) f["rep_ball_hawk"] = 1;
    };
    info.said_this_season = [wp, mc, season](int side, int person, const std::string& topic) {
        const Player* p = who(*wp, mc, side, person);
        if (!p) return false;
        const auto it = wp->boothSaid.find(p->id + "|" + topic);
        return it != wp->boothSaid.end() && it->second == season;
    };
    info.mark_said = [wp, mc, season](int side, int person, const std::string& topic) {
        const Player* p = who(*wp, mc, side, person);
        if (p) wp->boothSaid[p->id + "|" + topic] = season;
    };
    return info;
}

} // namespace fmgmt
