#include "footballmgmt/locker.h"
#include "footballmgmt/relations.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/news.h"

namespace fmgmt {

namespace {

const Json& R(const World& w) { return w.roomData; }

double trait_of(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

bool offence(const Player& p) { return p.group == "QB" || p.group == "RB" || p.group == "FB" || p.group == "WR" || p.group == "TE" || p.group == "OL"; }

int side_of(const Player& p) { return p.group == "ST" ? 2 : offence(p) ? 0 : 1; }

bool starter(const World& w, const std::string& team, const std::string& id)
{
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def", "special"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty() && ids.front() == id) return true;
    return false;
}

double standing(const World& w, const std::string& team, const Player& p)
{
    const Json& W = R(w).at("tiers").at("w");
    return p.overall * W.value("overall", 0.6) + p.yearsWithTeam * W.value("tenure", 2.0) + p.yearsPro * W.value("experience", 0.8) +
           (starter(w, team, p.id) ? W.value("starter", 8.0) : 0.0) + p.ratings[static_cast<std::size_t>(w.pd.rating("leadership"))] * W.value("leadership", 0.25) +
           trait_of(w, p, "professionalism") * W.value("professionalism", 0.6);
}

double similarity(const World& w, const Player& a, const Player& b, bool countryCounts, bool bonded)
{
    const Json& S = R(w).at("groups").at("similarity");
    double s = 0;
    if (side_of(a) == side_of(b)) s += S.value("side", 2.0);
    if (std::abs(a.age - b.age) <= 3) s += S.value("age", 1.0);
    if (!a.college.empty() && a.college == b.college) s += S.value("college", 2.0);
    if (a.yearsWithTeam >= 3 && b.yearsWithTeam >= 3) s += S.value("tenure", 1.0);
    double d = 0;
    for (std::size_t i = 0; i < a.personality.size(); ++i) d += std::abs(a.personality[i] - b.personality[i]);
    if (d / std::max<std::size_t>(1, a.personality.size()) < 3.5) s += S.value("personality", 1.0);
    if (countryCounts && a.international && a.country == b.country) s += S.value("country", 2.0);
    if (bonded) s += 1.0;
    // #5 A6: friends lean together, Hostile pairs apart (so the spread rule needs no change)
    const double t = (tie_score(w, a.id, b.id) + tie_score(w, b.id, a.id)) / 2.0;
    if (t >= 15) s += S.value("friends", 2.0);
    else if (t <= -50) s += S.value("hostile", -6.0);
    return s;
}

double win_share(const World& w, const std::string& team)
{
    int g = 0;
    double won = 0;
    for (const auto& r : w.season.results) {
        if (r.home != team && r.away != team) continue;
        ++g;
        const int m = r.home == team ? r.homeScore : r.awayScore, o = r.home == team ? r.awayScore : r.homeScore;
        won += m > o ? 1.0 : m == o ? 0.5 : 0.0;
    }
    if (g == 0 && !w.history.empty()) return w.history.back().standings.of(team).pct();
    return g ? won / g : 0.5;
}

} // namespace

std::string tier_of(const World& w, const std::string& team, const std::string& id)
{
    const auto& t = w.teams.at(team).locker.tier;
    auto it = t.find(id);
    return it == t.end() ? "other" : it->second;
}

int group_of(const World& w, const std::string& team, const std::string& id)
{
    const auto& g = w.teams.at(team).locker.group;
    auto it = g.find(id);
    return it == g.end() ? -1 : it->second;
}

void locker_tiers(World& w, const std::string& team)
{
    const Json& T = R(w).at("tiers");
    LockerRoom& L = w.teams.at(team).locker;
    std::vector<std::pair<double, std::string>> s;
    for (const Player* p : w.on_team(team, Status::Roster)) s.push_back({standing(w, team, *p), p->id});
    std::sort(s.rbegin(), s.rend());
    L.tier.clear();
    int leaders = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        std::string t = "other";
        if (leaders < T.value("leaders", 3) && s[i].first >= T.value("leaderMin", 75.0)) { t = "leader"; ++leaders; }
        else if (static_cast<int>(i) < leaders + T.value("highly", 8)) t = "highly";
        else if (static_cast<int>(i) < leaders + T.value("highly", 8) + T.value("influential", 14)) t = "influential";
        L.tier[s[i].second] = t;
    }
}

void locker_form(World& w, const std::string& team)
{
    locker_tiers(w, team);
    LockerRoom& L = w.teams.at(team).locker;
    const Json& G = R(w).at("groups");
    auto roster = w.on_team(team, Status::Roster);
    // home country counts only for a minority
    std::map<std::string, int> countries;
    for (const Player* p : roster)
        if (p->international) countries[p->country]++;
    // seeds: leaders, then highly influential players from other sides / ages
    std::vector<std::pair<double, const Player*>> ranked;
    for (const Player* p : roster) ranked.push_back({standing(w, team, *p), p});
    std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    L.groupSeeds.clear();
    for (const auto& [sc, p] : ranked) {
        if (static_cast<int>(L.groupSeeds.size()) >= G.value("maxGroups", 5)) break;
        const std::string t = L.tier[p->id];
        if (t != "leader" && t != "highly") continue;
        bool distinct = true;
        for (const auto& sid : L.groupSeeds) {
            const Player* q = w.player(sid);
            if (q && side_of(*q) == side_of(*p) && std::abs(q->age - p->age) <= 3) distinct = false;
        }
        if (distinct || L.groupSeeds.empty()) L.groupSeeds.push_back(p->id);
    }
    L.group.clear();
    for (std::size_t g = 0; g < L.groupSeeds.size(); ++g) L.group[L.groupSeeds[g]] = static_cast<int>(g);
    for (const Player* p : roster) {
        if (L.group.count(p->id)) continue;
        int best = -1;
        double bestS = G.value("minSimilarity", 2.5) - 1e-9;
        for (std::size_t g = 0; g < L.groupSeeds.size(); ++g) {
            const Player* seed = w.player(L.groupSeeds[g]);
            if (!seed) continue;
            const bool countryCounts = p->international && countries[p->country] <= std::max(1.0, G.value("countryMinorityShare", 0.15) * roster.size());
            const double s = similarity(w, *p, *seed, countryCounts, L.bonded);
            if (s > bestS) { bestS = s; best = static_cast<int>(g); }
        }
        L.group[p->id] = best;
    }
    // captains: the head coach names the highest-standing player on offence, defence and special teams
    L.captains.clear();
    for (int side = 0; side < 3 && static_cast<int>(L.captains.size()) < R(w).at("captains").value("count", 3); ++side)
        for (const auto& [sc, p] : ranked)
            if (side_of(*p) == side) {
                L.captains.push_back(p->id);
                add_mood_reason(w, p->id, "captain", "named captain");
                break;
            }
}

double player_opinion(const World& w, const std::string& team, const Player& p)
{
    const Json& B = R(w).at("buyIn");
    return mood_score(w, p.id) + (win_share(w, team) - 0.5) * B.value("results", 16.0) + (credibility(w, team) - 50) * B.value("credibility", 0.08);
}

void locker_week(World& w, const std::string& team)
{
    LockerRoom& L = w.teams.at(team).locker;
    if (L.tier.empty()) locker_form(w, team);
    else locker_tiers(w, team);
    auto roster = w.on_team(team, Status::Roster);
    // a leader's mood pulls his group; troublemakers spread unrest
    for (std::size_t g = 0; g < L.groupSeeds.size(); ++g) {
        const Player* seed = w.player(L.groupSeeds[g]);
        if (!seed || seed->teamId != team) continue;
        const bool captain = std::count(L.captains.begin(), L.captains.end(), seed->id) > 0;
        const double pull = R(w).value("pull", 1.2) * mood_score(w, seed->id) / 10.0 * (captain ? R(w).value("captainBoost", 1.5) : 1.0);
        bool trouble = false;
        for (const Player* p : roster)
            if (L.group[p->id] == static_cast<int>(g) && trait_of(w, *p, "professionalism") <= 7 && trait_of(w, *p, "ego") >= 15) {
                const std::string lvl = morale_level(w, p->id).at("id").get<std::string>();
                trouble = trouble || lvl == "unhappy" || lvl == "checked_out";
            }
        for (const Player* p : roster) {
            if (L.group[p->id] != static_cast<int>(g) || p->id == seed->id) continue;
            if (std::abs(pull) > 0.05) add_mood_reason(w, p->id, "leader", seed->name(), pull);
            if (trouble) add_mood_reason(w, p->id, "troublemaker", "a troublemaker in the group", R(w).value("troublemaker", 1.0));
        }
    }
    // trade requests; leaders take sides
    const Json& TR = R(w).at("tradeRequest");
    const Json& SD = R(w).at("sides");
    for (const Player* p : roster) {
        PlayerFile& f = w.file(p->id);
        const std::string lvl = morale_level(w, p->id).at("id").get<std::string>();
        const bool down = lvl == "unhappy" || lvl == "checked_out";
        f.unhappyWeeks = down ? f.unhappyWeeks + 1 : 0;
        if (f.tradeRequested && !down) { f.tradeRequested = false; w.log_tx(team, "trade_request_withdrawn", p->id); }
        if (!f.tradeRequested && f.unhappyWeeks >= TR.value("weeks", 3) &&
            std::max(trait_of(w, *p, "ego"), trait_of(w, *p, "financial_ambition")) >= TR.value("minTrait", 12) - (agent_hardliner(w, p->id) ? 2 : 0)) { // #42 A5
            f.tradeRequested = true;
            w.log_tx(team, "trade_request", p->id, "asks to be traded");
            if (agent_goes_public(w, p->id, std::to_string(w.today))) { // #42 A5: his agent makes it public
                w.log_tx(team, "trade_request_public", p->id, "his agent made the request public");
                add_rumour(w, team, p->id, "agent_leak", 0.9, p->name() + "'s agent says he wants out of " + w.L.team(team).fullName);
            }
            set_tag(w, team, p->id, "for_sale"); // the AI shops him
            // the leaders' side decides how the room hears it
            double backs = 0, against = 0;
            for (const Player* q : roster)
                if (L.tier[q->id] == "leader") {
                    const double o = player_opinion(w, team, *q);
                    backs += o >= SD.value("backs", 4.0);
                    against += o <= SD.value("against", -4.0);
                }
            const double spread = SD.value("spread", 1.5) * against * (backs > 0 ? SD.value("dampen", 0.5) : 1.0);
            if (spread > 0)
                for (const Player* q : roster)
                    if (L.group[q->id] == L.group[p->id] && q->id != p->id) add_mood_reason(w, q->id, "room_unrest", p->name() + " spoke out", spread / std::max(0.5, SD.value("spread", 1.5)));
        }
    }
    // chemistry grows with time together; pairings
    const Json& C = R(w).at("chemistry");
    L.chemistry = std::min(100.0, L.chemistry + C.value("growthPerWeek", 1.2) * (1.0 - L.chemistry / 110.0));
    std::vector<std::string> ol;
    if (auto it = w.teams.at(team).depth.chart.find("base_off"); it != w.teams.at(team).depth.chart.end())
        for (const auto& [slot, ids] : it->second)
            if (!ids.empty())
                if (const Player* q = w.player(ids.front()); q && q->group == "OL") ol.push_back(q->id);
    std::sort(ol.begin(), ol.end());
    if (ol == L.olStarters) ++L.olGames;
    else { L.olStarters = ol; L.olGames = 1; }
    // buy-in: leaders weigh most
    const Json& B = R(w).at("buyIn");
    double sum = 0, wsum = 0, mood = 0;
    for (const Player* p : roster) {
        const std::string t = L.tier[p->id];
        const double wt = t == "leader" ? B.value("leaderWeight", 4.0) : t == "highly" ? B.value("highlyWeight", 2.0) : 1.0;
        sum += wt * player_opinion(w, team, *p);
        wsum += wt;
        mood += mood_score(w, p->id);
    }
    L.buyIn = std::clamp(50.0 + B.value("scale", 2.5) * (wsum > 0 ? sum / wsum : 0.0), 0.0, 100.0);
    const double atm = (roster.empty() ? 0.0 : mood / roster.size()) + (L.chemistry - 50) / 10.0 + (L.buyIn - 50) / 10.0;
    for (const auto& a : R(w).at("atmosphere"))
        if (atm >= a.at("min").get<double>()) { L.atmosphere = a.at("label").get<std::string>(); break; }
}

double chemistry_strength(const World& w, const std::string& team)
{
    const LockerRoom& L = w.teams.at(team).locker;
    const Json& C = R(w).at("chemistry");
    double s = C.value("strengthPerPoint", 0.02) * (L.chemistry - 50.0);
    s += std::min(C.value("duoMax", 0.45), C.value("duoPerSeason", 0.15) * L.duoSeasons);
    s += std::min(C.value("olMax", 0.4), C.value("olPerGame", 0.02) * L.olGames);
    // starters who share a group gel a little
    int same = 0, n = 0;
    std::vector<int> groups;
    if (auto it = w.teams.at(team).depth.chart.find("base_off"); it != w.teams.at(team).depth.chart.end())
        for (const auto& [slot, ids] : it->second)
            if (!ids.empty()) groups.push_back(group_of(w, team, ids.front()));
    for (std::size_t i = 0; i < groups.size(); ++i)
        for (std::size_t j = i + 1; j < groups.size(); ++j) { ++n; same += groups[i] >= 0 && groups[i] == groups[j]; }
    if (n) s += C.value("groupBoost", 0.05) * 10.0 * same / n;
    return s;
}

namespace {

void turnover(World& w, const std::string& team)
{
    LockerRoom& L = w.teams.at(team).locker;
    std::vector<std::string> now;
    for (const Player* p : w.on_team(team, Status::Roster)) now.push_back(p->id);
    std::sort(now.begin(), now.end());
    if (!L.lastRoster.empty()) {
        int fresh = 0;
        for (const auto& id : now) fresh += !std::binary_search(L.lastRoster.begin(), L.lastRoster.end(), id);
        const double share = now.empty() ? 0.0 : static_cast<double>(fresh) / now.size();
        L.chemistry = std::max(0.0, L.chemistry * (1.0 - R(w).at("chemistry").value("turnover", 0.9) * share) + 50.0 * R(w).at("chemistry").value("turnover", 0.9) * share * 0.5);
    }
    L.lastRoster = now;
}

} // namespace

void locker_new_league_year(World& w)
{
    for (const auto& t : w.L.teams) {
        LockerRoom& L = w.teams.at(t.id).locker;
        L.bonded = false;
        // the QB-receiver duo: seasons together
        const Player* qb = nullptr;
        const Player* wr = nullptr;
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            if (p->group == "QB" && (!qb || p->overall > qb->overall)) qb = p;
            if (p->group == "WR" && (!wr || p->overall > wr->overall)) wr = p;
        }
        if (qb && wr && qb->id == L.duoQb && wr->id == L.duoWr) ++L.duoSeasons;
        else { L.duoQb = qb ? qb->id : ""; L.duoWr = wr ? wr->id : ""; L.duoSeasons = 0; }
        turnover(w, t.id);
        locker_form(w, t.id);
    }
}

void locker_cutdown(World& w)
{
    const Json& Bd = R(w).at("bonding");
    for (const auto& t : w.L.teams) {
        LockerRoom& L = w.teams.at(t.id).locker;
        turnover(w, t.id);
        if (!L.bonded && L.chemistry < Bd.value("aiBelow", 45.0)) { // team bonding in camp
            L.bonded = true;
            L.chemistry = std::min(100.0, L.chemistry + Bd.value("chemistry", 8.0));
            w.teams.at(t.id).cap.cash[w.year.season] -= static_cast<Money>(Bd.value("costM", 0.4) * 1e6);
            w.log_tx(t.id, "team_bonding", "", "team-bonding event in camp");
        }
        locker_form(w, t.id);
    }
}

} // namespace fmgmt
