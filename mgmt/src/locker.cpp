#include "footballmgmt/locker.h"
#include "footballmgmt/relations.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/news.h"
#include "footballmgmt/room.h"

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

double standing(const World& w, const std::string& team, const Player& p) { return standing_points(w, team, p); } // #87 C1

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

[[maybe_unused]] double win_share(const World& w, const std::string& team)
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
    // #87 C2: tiers by thresholds, at most `maxLeaders` Team leaders (a young or rebuilt room can have one or none)
    const Json& T = R(w).at("tiers");
    LockerRoom& L = w.teams.at(team).locker;
    std::vector<std::pair<double, std::string>> s;
    for (const Player* p : w.on_team(team, Status::Roster)) s.push_back({standing(w, team, *p), p->id});
    std::sort(s.rbegin(), s.rend());
    L.tier.clear();
    L.standing.clear();
    int leaders = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        std::string t = "low";
        const Player* p = w.player(s[i].second);
        const bool rookie = p && p->yearsPro <= 0;
        if (!rookie && leaders < T.value("maxLeaders", 3) && s[i].first >= T.value("leader", 45.0)) { t = "leader"; ++leaders; }
        else if (s[i].first >= T.value("voice", 25.0)) t = "voice";
        else if (s[i].first >= T.value("core", 12.0)) t = "core";
        L.tier[s[i].second] = t;
        L.standing[s[i].second] = s[i].first;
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
        if (t != "leader" && t != "voice") continue;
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
    const std::vector<std::string> before = L.captains;
    L.captains.clear();
    if (staff_hold(w, team, "captains")) { // the staff pop-up (Rob 2026-12-12): yours: none named until you name them (yours stay while here)
        for (const auto& id : before)
            if (const Player* p = w.player(id); p && p->teamId == team && p->status == Status::Roster) L.captains.push_back(id);
        return;
    }
    for (int side = 0; side < 3 && static_cast<int>(L.captains.size()) < R(w).at("captains").value("count", 3); ++side)
        for (const auto& [sc, p] : ranked)
            if (side_of(*p) == side) {
                L.captains.push_back(p->id);
                // the +3 only when he's newly named (audit F13: it came again at every re-form, the same captain)
                if (std::find(before.begin(), before.end(), p->id) == before.end()) add_mood_reason(w, p->id, "captain", "named captain");
                break;
            }
    if (team == w.userTeam && L.captains != before) { // (the staff pop-up's preview reads it)
        std::string names;
        for (const auto& id : L.captains)
            if (const Player* p = w.player(id)) names += (names.empty() ? "" : ", ") + p->position + " " + p->name();
        w.log_tx(team, "captains", "", "captains named: " + (names.empty() ? std::string("none") : names));
    }
}

std::string name_captains(World& w, const std::string& team, const std::vector<std::string>& ids)
{
    if (!w.teams.count(team)) return "no such team";
    LockerRoom& L = w.teams.at(team).locker;
    const int most = R(w).at("captains").value("count", 3);
    if (static_cast<int>(ids.size()) > most) return "at most " + std::to_string(most) + " captains";
    std::set<std::string> seen;
    for (const auto& id : ids) {
        const Player* p = w.player(id);
        if (!p || p->teamId != team || p->status != Status::Roster) return id + " isn't on your 53";
        if (!seen.insert(id).second) return p->name() + " is listed twice";
    }
    const std::vector<std::string> before = L.captains;
    L.captains = ids;
    std::string names;
    for (const auto& id : ids) {
        const Player* p = w.player(id);
        names += (names.empty() ? "" : ", ") + p->position + " " + p->name();
        if (std::find(before.begin(), before.end(), id) == before.end()) add_mood_reason(w, id, "captain", "named captain");
    }
    w.log_tx(team, "captains", "", "captains named: " + (names.empty() ? std::string("none") : names));
    return "";
}

double player_opinion(const World& w, const std::string& team, const Player& p)
{
    (void)team;
    return player_buy_in_score(w, p) / R(w).at("sides").value("opinionPer", 5.0); // #87 B: his buy-in (ties with the coach and you)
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
        // #87 F4: morale spreads through his group by his voice (a Team leader 4x, a Locker room voice 2x)
        const double voice = voice_weight(w, team, seed->id) / std::max(1.0, R(w).at("tiers").at("weights").value("leader", 4.0));
        const double pull = R(w).value("pull", 1.2) * voice * mood_score(w, seed->id) / 10.0 * (captain ? R(w).value("captainBoost", 1.5) : 1.0);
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
    // #87: chemistry (pairs), buy-in (ties), the Room
    chemistry_week(w, team);
    room_week(w, team);
}

double chemistry_strength(const World& w, const std::string& team) { return room_strength(w, team); } // #87: chemistry, buy-in, the Room

namespace {

void turnover(World& w, const std::string& team)
{
    LockerRoom& L = w.teams.at(team).locker;
    std::vector<std::string> now;
    for (const Player* p : w.on_team(team, Status::Roster)) now.push_back(p->id);
    std::sort(now.begin(), now.end());
    L.lastRoster = now; // (#87: turnover needs no rule: a new player's pairs start at zero)
}

} // namespace

void locker_new_league_year(World& w)
{
    chemistry_new_league_year(w); // #87: retired players' pairs go
    for (const auto& t : w.L.teams) {
        LockerRoom& L = w.teams.at(t.id).locker;
        L.bonded = false;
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
        if (!L.bonded && t.id != w.userTeam && 0.5 * (side_chemistry(w, t.id, "offence") + side_chemistry(w, t.id, "defence")) < Bd.value("aiBelow", 0.45)) { // team bonding in camp
            L.bonded = true; // #87 A5: extra camp time for every pair
            w.teams.at(t.id).cap.cash[w.year.season] -= static_cast<Money>(Bd.value("costM", 0.4) * 1e6);
            w.log_tx(t.id, "team_bonding", "", "team-bonding event in camp");
        }
        locker_form(w, t.id);
    }
}

} // namespace fmgmt
