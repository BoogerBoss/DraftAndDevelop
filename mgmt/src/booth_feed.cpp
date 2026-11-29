#include "footballmgmt/booth_feed.h"

#include <memory>
#include <set>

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

fcall::BoothInfo booth_snapshot(World& w, const SimMatch& m, const SimEngine* engine, std::shared_ptr<std::vector<std::string>> said)
{
    const fcall::BoothInfo live = booth_info(w, m, engine);
    struct Person {
        std::string full, last, id;
        fcall::Facts facts;
        fcall::Tokens tokens;
        std::set<std::string> said; // topics already told this season
    };
    auto people = std::make_shared<std::map<std::pair<int, int>, Person>>();
    const int season = w.year.season;
    for (int side = 0; side < 2; ++side)
        for (int p = fsim::kPunterPerson; p < fsim::kPeople; ++p) {
            const Player* pl = who(w, m, side, p);
            if (!pl) continue;
            Person& x = (*people)[{side, p}];
            x.full = pl->name();
            x.last = pl->last;
            x.id = pl->id;
            live.background(side, p, x.facts, x.tokens);
            for (const char* topic : {"first_td", "contract_year", "background"})
                if (const auto it = w.boothSaid.find(pl->id + "|" + topic); it != w.boothSaid.end() && it->second == season) x.said.insert(topic);
        }
    fcall::BoothInfo info = live; // the teams, the seed, playoff
    auto find = [people](int side, int p) -> const Person* {
        const auto it = people->find({side, p});
        return it == people->end() ? nullptr : &it->second;
    };
    info.full_name = [find](int side, int p) { const Person* x = find(side, p); return x ? x->full : std::string(); };
    info.last_name = [find](int side, int p) { const Person* x = find(side, p); return x ? x->last : std::string(); };
    info.background = [find](int side, int p, fcall::Facts& f, fcall::Tokens& t) {
        if (const Person* x = find(side, p)) {
            for (const auto& [k, v] : x->facts) f[k] = v;
            for (const auto& [k, v] : x->tokens) t[k] = v;
        }
    };
    info.said_this_season = [find](int side, int p, const std::string& topic) { const Person* x = find(side, p); return x && x->said.count(topic) > 0; };
    info.mark_said = [people, said](int side, int p, const std::string& topic) {
        const auto it = people->find({side, p});
        if (it == people->end()) return;
        it->second.said.insert(topic);
        if (said) said->push_back(it->second.id + "|" + topic);
    };
    return info;
}

void apply_booth_said(World& w, const std::vector<std::string>& said)
{
    for (const std::string& k : said) w.boothSaid[k] = w.year.season;
}

} // namespace fmgmt
