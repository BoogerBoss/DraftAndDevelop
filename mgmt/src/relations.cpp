// #5 Relationships and memory (relations.h).
#include "footballmgmt/staff_career.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/discipline.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

namespace {

const Json& R(const World& w) { return w.dir.cached("locker/relations.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
std::string key(const std::string& a, const std::string& b) { return a + "|" + b; }
bool is_player(const World& w, const std::string& id) { return w.player(id) != nullptr; }
int trait(const World& w, const Player& p, const char* k) { const int i = w.pd.trait(k); return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10; }
double years_since(const World& w, int day) { return std::max(0.0, (w.today - day) / 365.0); }

// a reason's size today
double reason_now(const World& w, const TieReason& r)
{
    const double y = years_since(w, r.day);
    if (!r.schedule.empty()) {
        const std::size_t i = static_cast<std::size_t>(y);
        if (i >= r.schedule.size()) return 0.0;
        const double scale = r.schedule.front() != 0 ? r.size / r.schedule.front() : 1.0; // his personality's sizing
        return r.schedule[i] * scale;
    }
    if (r.seasons > 0) return r.size * std::max(0.0, 1.0 - y / r.seasons);
    return r.size; // a formation reason: fades only while apart (season end)
}

bool teammates(const World& w, const std::string& a, const std::string& b)
{
    const Player* x = w.player(a);
    const Player* y = w.player(b);
    return x && y && !x->teamId.empty() && x->teamId == y->teamId && x->status != Status::Retired;
}

bool has_kind(const Tie& t, const std::string& kind)
{
    for (const auto& r : t.lasting)
        if (r.kind == kind) return true;
    return false;
}

// the player's tier on his team (#87 renames: Team leaders, Locker room voices, Core players, Low sway)
std::string tier(const World& w, const Player& p) { return p.teamId.empty() ? "" : tier_of(w, p.teamId, p.id); }
bool leader_tier(const std::string& t) { return t == "leader"; }
bool voice_tier(const std::string& t) { return leader_tier(t) || t == "voice"; }

void both_ways(World& w, const std::string& a, const std::string& b, const std::string& kind, double size, const std::string& cause)
{
    tie_reason(w, a, b, kind, size, cause);
    tie_reason(w, b, a, kind, size, cause);
}

// the players on a team's 53 and reserve lists
std::vector<Player*> roster(World& w, const std::string& team)
{
    std::vector<Player*> out = w.on_team(team, Status::Roster);
    for (Player* p : w.on_team(team, Status::Reserve)) out.push_back(p);
    return out;
}

} // namespace

std::string person_team(const std::string& team) { return "team:" + team; }

std::string decision_maker(const World& w, const std::string& team)
{
    if (!w.userTeam.empty() && team == w.userTeam) return "you";
    return gm_of(w, team);
}

double tie_score(const World& w, const std::string& from, const std::string& to)
{
    const auto it = w.ties.find(key(from, to));
    if (it == w.ties.end()) return 0.0;
    return tie_score(w, it->second);
}

double tie_score(const World& w, const Tie& t)
{
    double s = t.score;
    for (const auto& r : t.lasting) s += reason_now(w, r);
    return std::clamp(s, -100.0, 100.0);
}

std::string tie_word(const World& w, double score)
{
    std::string word = "Neutral";
    for (const auto& b : R(w).at("words"))
        if (score >= b[0].get<double>()) word = b[1].get<std::string>();
    return word;
}

void tie_reason(World& w, const std::string& from, const std::string& to, const std::string& kind, double size, const std::string& cause, const std::vector<double>& schedule,
                double seasons)
{
    if (from.empty() || to.empty() || from == to) return;
    Tie& t = w.ties[key(from, to)];
    t.seeded = true;
    TieReason r;
    r.day = w.today;
    r.kind = kind;
    r.cause = cause;
    r.size = size;
    r.schedule = schedule;
    r.seasons = seasons;
    t.lasting.push_back(r);
}

double you_reason(World& w, const std::string& team, const std::string& playerId, const std::string& kind, const std::string& cause, double scale)
{
    const Json& Y = R(w).at("you");
    if (!Y.contains(kind)) return 0;
    const Player* p = w.player(playerId);
    if (!p || team.empty()) return 0;
    const Json& e = Y.at(kind);
    std::vector<double> sched;
    for (const auto& x : e.value("schedule", Json::array())) sched.push_back(x.get<double>());
    double size = (sched.empty() ? e.value("size", 0.0) : sched.front()) * scale; // (#7: a partial break is a share of the full)
    // personality: bad reasons hit harder with low resilience, good ones count more with high loyalty
    if (size < 0) size *= 1.0 + num(R(w), "badResilience", 0.3) * (10 - trait(w, *p, "resilience")) / 10.0;
    else size *= 1.0 + num(R(w), "goodLoyalty", 0.3) * (trait(w, *p, "loyalty") - 10) / 10.0;
    const std::string line = (cause.empty() ? e.value("label", kind) : cause) + ", " + std::to_string(w.year.season);
    const double seasons = e.value("seasons", 0.0);
    const std::string dm = decision_maker(w, team);
    tie_reason(w, playerId, dm, kind, size, line, sched, seasons);
    tie_reason(w, playerId, person_team(team), kind, size, line, sched, seasons);
    // trust spreads from a leader or a voice: his friends and the tiers below take a smaller lasting reason
    if (size < 0 && p->teamId == team) {
        const Json& S = R(w).at("spread");
        const std::string t = tier(w, *p);
        bool from = false;
        for (const auto& x : S.at("fromTiers")) from = from || x.get<std::string>() == t;
        if (from || voice_tier(t)) {
            const bool lead = leader_tier(t);
            for (Player* q : roster(w, team)) {
                if (q->id == p->id) continue;
                double share = 0;
                if (tie_score(w, q->id, p->id) >= num(R(w), "notable", 15)) share = num(S, "friends", 0.3);
                else if (lead ? !leader_tier(tier(w, *q)) : !voice_tier(tier(w, *q))) share = num(S, "below", 0.15);
                if (share <= 0) continue;
                const std::string sl = "Saw how " + p->name() + " was treated, " + std::to_string(w.year.season);
                tie_reason(w, q->id, dm, "spread", size * share, sl, {}, 3);
                tie_reason(w, q->id, person_team(team), "spread", size * share, sl, {}, 3);
            }
        }
    }
    return size;
}

std::vector<NotableTie> notable_ties(const World& w, const std::string& playerId)
{
    std::vector<NotableTie> out;
    const double notable = num(R(w), "notable", 15);
    const std::string pre = playerId + "|";
    for (auto it = w.ties.lower_bound(pre); it != w.ties.end() && it->first.compare(0, pre.size(), pre) == 0; ++it) {
        const std::string other = it->first.substr(pre.size());
        if (!is_player(w, other)) continue;
        const double s = tie_score(w, playerId, other);
        if (std::abs(s) < notable) continue;
        NotableTie n;
        n.other = other;
        n.score = s;
        n.word = tie_word(w, s);
        for (const auto& r : it->second.lasting)
            if (std::abs(reason_now(w, r)) >= 0.5) n.reasons.push_back(r.cause);
        out.push_back(n);
    }
    std::stable_sort(out.begin(), out.end(), [](const NotableTie& a, const NotableTie& b) { return std::abs(a.score) > std::abs(b.score); });
    return out;
}

int friends_on_team(const World& w, const std::string& playerId, const std::string& team)
{
    int n = 0;
    for (const auto& t : notable_ties(w, playerId))
        if (t.score >= num(R(w), "notable", 15) && w.player(t.other) && w.player(t.other)->teamId == team) ++n;
    return n;
}

bool hostile_with(const World& w, const std::string& a, const std::string& b) { return tie_score(w, a, b) <= -50 || tie_score(w, b, a) <= -50; }

namespace {

// keep each player's strongest goodKept good and badKept bad player ties; the rest fall back to Neutral
void trim(World& w)
{
    const int good = static_cast<int>(num(R(w), "goodKept", 4)), bad = static_cast<int>(num(R(w), "badKept", 3));
    std::map<std::string, std::vector<std::pair<double, std::string>>> by; // player -> (score, key)
    for (const auto& [k, t] : w.ties) {
        const auto bar = k.find('|');
        const std::string a = k.substr(0, bar), b = k.substr(bar + 1);
        if (!is_player(w, a) || !is_player(w, b)) continue;
        by[a].push_back({tie_score(w, a, b), k});
    }
    std::vector<std::string> drop;
    for (auto& [p, v] : by) {
        std::vector<std::pair<double, std::string>> pos, neg;
        for (const auto& x : v) (x.first >= 0 ? pos : neg).push_back(x);
        std::stable_sort(pos.begin(), pos.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        std::stable_sort(neg.begin(), neg.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        for (std::size_t i = static_cast<std::size_t>(good); i < pos.size(); ++i) drop.push_back(pos[i].second);
        for (std::size_t i = static_cast<std::size_t>(bad); i < neg.size(); ++i) drop.push_back(neg[i].second);
        for (const auto& x : v)
            if (std::abs(x.first) < 0.5) drop.push_back(x.second); // faded to nothing
    }
    for (const auto& k : drop) w.ties.erase(k);
}

// the starter and first backup at each base-package slot
std::vector<std::pair<std::string, std::string>> job_battles(const World& w, const std::string& team)
{
    std::vector<std::pair<std::string, std::string>> out;
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def"}) {
        const auto it = chart.find(pk);
        if (it == chart.end()) continue;
        for (const auto& [slot, list] : it->second)
            if (list.size() >= 2) out.push_back({list[0], list[1]});
    }
    return out;
}

} // namespace

void relations_seed_team(World& w, const std::string& team)
{
    const Json& F = R(w).at("form");
    std::vector<Player*> ros = roster(w, team);
    std::map<std::string, int> fromCountry;
    for (const Player* p : ros)
        if (p->international) fromCountry[p->country]++;
    const double minority = F.at("countrymen").value("minorityShare", 0.1) * static_cast<double>(std::max<std::size_t>(1, ros.size()));
    for (std::size_t i = 0; i < ros.size(); ++i)
        for (std::size_t j = i + 1; j < ros.size(); ++j) {
            const Player& a = *ros[i];
            const Player& b = *ros[j];
            if (!a.college.empty() && a.college == b.college && std::abs(a.age - b.age) <= F.at("sameCollege").value("maxAgeGap", 3)) {
                if (!w.ties.count(key(a.id, b.id)) || !has_kind(w.ties.at(key(a.id, b.id)), "college"))
                    both_ways(w, a.id, b.id, "college", F.at("sameCollege").value("size", 30.0), "College teammates at " + a.college);
            }
            if (a.international && b.international && a.country == b.country && fromCountry[a.country] <= minority) {
                if (!w.ties.count(key(a.id, b.id)) || !has_kind(w.ties.at(key(a.id, b.id)), "countrymen"))
                    both_ways(w, a.id, b.id, "countrymen", F.at("countrymen").value("size", 25.0), "Countrymen (" + a.country + ")");
            }
        }
}

void relations_daily(World& w)
{
    // a team's roster, seeded for newcomers once a week (college and country starts)
    if (w.today % 7 == 0)
        for (const auto& t : w.L.teams) relations_seed_team(w, t.id);
    relations_scan_log(w);
    // the first of the month in camp and the season: job rivals and personality clashes
    if (civil(w.today).day != 1 || (w.offseason_roster() && w.today < w.year.day_of("camp"))) return;
    const Json& F = R(w).at("form");
    for (const auto& t : w.L.teams) {
        // job rivals: the one losing out resents the starter, more with ego
        for (const auto& [starter, backup] : job_battles(w, t.id)) {
            const Player* s = w.player(starter);
            const Player* b = w.player(backup);
            if (!s || !b || std::abs(s->overall - b->overall) > F.at("jobRival").value("maxGap", 4)) continue;
            const double size = F.at("jobRival").value("size", -3.0) * (1.0 + F.at("jobRival").value("egoPerPoint", 0.1) * (trait(w, *b, "ego") - 10));
            tie_reason(w, b->id, s->id, "job_rival", std::min(0.0, size), "Competing with him for the job");
        }
        // personality clash in the same social group
        std::vector<Player*> ros = w.on_team(t.id, Status::Roster);
        const int gap = F.at("clash").value("gap", 8);
        for (std::size_t i = 0; i < ros.size(); ++i)
            for (std::size_t j = i + 1; j < ros.size(); ++j) {
                const int ga = group_of(w, t.id, ros[i]->id);
                if (ga < 0 || ga != group_of(w, t.id, ros[j]->id)) continue;
                if (std::abs(trait(w, *ros[i], "work_ethic") - trait(w, *ros[j], "work_ethic")) < gap &&
                    std::abs(trait(w, *ros[i], "professionalism") - trait(w, *ros[j], "professionalism")) < gap)
                    continue;
                both_ways(w, ros[i]->id, ros[j]->id, "clash", F.at("clash").value("size", -2.0), "Rubs him the wrong way");
            }
        // A6b leaders take sides: a Team leader Hostile with a teammate cools his group toward that teammate
        for (Player* l : ros) {
            if (!leader_tier(tier(w, *l))) continue;
            const int g = group_of(w, t.id, l->id);
            for (const auto& n : notable_ties(w, l->id)) {
                if (n.score > -50 || !teammates(w, l->id, n.other)) continue;
                for (Player* q : ros)
                    if (q->id != l->id && q->id != n.other && g >= 0 && group_of(w, t.id, q->id) == g)
                        tie_reason(w, q->id, n.other, "sides", num(R(w).at("voices"), "sides", -3), "Takes " + l->name() + "'s side");
            }
        }
    }
    trim(w);
}

void relations_week(World& w, const std::string& team)
{
    const Json& M = R(w).at("morale");
    std::vector<Player*> ros = w.on_team(team, Status::Roster);
    for (Player* p : ros) {
        const int friends = std::min(static_cast<int>(num(M, "friendMax", 3)), friends_on_team(w, p->id, team));
        add_mood_reason(w, p->id, "friends_on_team", "", friends * num(M, "friendPer", 1.0));
        // a Hostile tie in his room (his group) or elsewhere on the roster; on the wrong side of a Team leader
        double room = 0;
        bool wrong = false;
        std::string leader;
        const int g = group_of(w, team, p->id);
        for (const auto& n : notable_ties(w, p->id)) {
            if (n.score > -50 || !teammates(w, p->id, n.other)) continue;
            const Player* o = w.player(n.other);
            room = std::min(room, g >= 0 && group_of(w, team, n.other) == g ? num(M, "hostileGroup", -2) : num(M, "hostileRoom", -1));
            if (o && leader_tier(tier(w, *o)) && !voice_tier(tier(w, *p))) { wrong = true; leader = o->name(); }
        }
        add_mood_reason(w, p->id, "hostile_in_room", "", -room / 2.0); // (the reason's size is -2: scale 1 = in his group)
        add_mood_reason(w, p->id, "wrong_side", leader, wrong ? 1.0 : 0.0);
    }
}

void relations_season_end(World& w)
{
    const Json& F = R(w).at("form");
    // a season in the same social group; a duo or a line that stayed together; a title together
    std::string champ = w.season.bracket.champion;
    for (const auto& t : w.L.teams) {
        std::vector<Player*> ros = w.on_team(t.id, Status::Roster);
        for (std::size_t i = 0; i < ros.size(); ++i)
            for (std::size_t j = i + 1; j < ros.size(); ++j) {
                const int g = group_of(w, t.id, ros[i]->id);
                if (g >= 0 && g == group_of(w, t.id, ros[j]->id)) both_ways(w, ros[i]->id, ros[j]->id, "season_group", F.value("socialGroup", 6.0), "A season in the same group, " + std::to_string(w.year.season));
            }
        const auto& chart = w.teams.at(t.id).depth.chart;
        if (const auto it = chart.find("base_off"); it != chart.end()) {
            auto first = [&](const char* s) { const auto x = it->second.find(s); return x == it->second.end() || x->second.empty() ? std::string() : x->second.front(); };
            const std::string qb = first("QB");
            for (const char* wr : {"WR1", "WR2", "SLOT"})
                if (!qb.empty() && !first(wr).empty()) both_ways(w, qb, first(wr), "duo", F.value("duo", 8.0), "A season as a pass-catching duo, " + std::to_string(w.year.season));
            std::vector<std::string> line;
            for (const char* s : {"LT", "LG", "C", "RG", "RT"})
                if (!first(s).empty()) line.push_back(first(s));
            for (std::size_t i = 0; i < line.size(); ++i)
                for (std::size_t j = i + 1; j < line.size(); ++j) both_ways(w, line[i], line[j], "line", F.value("duo", 8.0), "A season on the same line, " + std::to_string(w.year.season));
        }
        if (t.id == champ) {
            std::vector<double> sched;
            for (const auto& x : F.at("title")) sched.push_back(x.get<double>());
            for (std::size_t i = 0; i < ros.size(); ++i) {
                you_reason(w, t.id, ros[i]->id, "title");
                for (std::size_t j = i + 1; j < ros.size(); ++j) {
                    tie_reason(w, ros[i]->id, ros[j]->id, "title", sched.front(), "A title together, " + std::to_string(w.year.season), sched);
                    tie_reason(w, ros[j]->id, ros[i]->id, "title", sched.front(), "A title together, " + std::to_string(w.year.season), sched);
                }
            }
        }
        // drafted him and gave him his first start
        for (Player* p : ros) {
            const PlayerFile& f = w.files.at(p->id);
            if (p->yearsPro != 0 || f.draftedBy != t.id) continue;
            if (const SeasonLine* l = f.line_of(w.year.season); l && l->gamesStarted > 0) you_reason(w, t.id, p->id, "first_start");
        }
    }
    // apart, formation reasons fade toward Neutral
    const Json& A = R(w).at("apartFade");
    for (auto& [k, tie] : w.ties) {
        const auto bar = k.find('|');
        const std::string a = k.substr(0, bar), b = k.substr(bar + 1);
        if (!is_player(w, a) || !is_player(w, b) || teammates(w, a, b)) continue;
        for (auto& r : tie.lasting) {
            if (!r.schedule.empty() || r.seasons > 0) continue;
            const double step = r.size > 0 ? A.value("good", 5.0) : A.value("bad", 3.0);
            r.size = r.size > 0 ? std::max(0.0, r.size - step) : std::min(0.0, r.size + step);
        }
    }
    // reasons that have faded to nothing go
    for (auto& [k, tie] : w.ties)
        tie.lasting.erase(std::remove_if(tie.lasting.begin(), tie.lasting.end(), [&](const TieReason& r) { return (!r.schedule.empty() || r.seasons > 0) && std::abs(reason_now(w, r)) < 0.01 && years_since(w, r.day) > 0.5; }),
                          tie.lasting.end());
    trim(w);
}

void relations_scan_log(World& w)
{
    const Json& C = R(w).at("cutHurt");
    const Json& S = R(w).at("settlement");
    for (; w.relationsLogCursor < w.log.size(); ++w.relationsLogCursor) {
        const Transaction& t = w.log[w.relationsLogCursor];
        if (t.playerId.empty() || t.teamId.empty() || !w.teams.count(t.teamId)) continue;
        const Player* p = w.player(t.playerId);
        if (!p) continue;
        if (t.kind == "release" || t.kind == "waive") {
            if (t.detail.find("injury settlement") != std::string::npos) continue; // (its reason came with the settlement)
            const auto f = w.files.find(t.playerId);
            if (f == w.files.end() || f->second.injuryGames <= 0) continue;
            const double out = doctor_expected(f->second);
            const bool serious = out >= C.value("seriousGames", 6) || f->second.reserve == Reserve::IR;
            if (!serious && out < C.value("moderateGames", 2)) continue; // an ordinary cut
            // an AI GM may settle (by how ruthless he is); your cuts settle through cut_with_settlement
            bool settled = false;
            if (t.teamId != w.userTeam) {
                Rng r = w.rng("settle/" + t.playerId);
                settled = r.chance(S.value("settleBase", 0.5) + S.value("settlePerLoyalty", 0.3) * (10 - w.teams.at(t.teamId).philosophy.get("ruthless")) / 10.0);
            }
            you_reason(w, t.teamId, t.playerId, std::string(serious ? "cut_hurt_serious" : "cut_hurt_moderate") + (settled ? "_settled" : ""));
            if (!settled)
                for (const auto& n : notable_ties(w, t.playerId))
                    if (n.score >= 50)
                        if (const Player* fr = w.player(n.other); fr && fr->teamId == t.teamId) {
                            you_reason(w, t.teamId, fr->id, "friend_cut_hurt", "Cut his friend " + p->name() + " while he was hurt");
                            add_mood_reason(w, fr->id, "lost_friend", p->name());
                        }
        } else if (t.kind == "trade_acquire") {
            // a close friend traded away: his friends left behind lose a friend, as with a cut (the "lost a friend"
            // reason, which also brings the friend_left talk). Audit F12: the branch read the deal's own line, which
            // names no player, so it never ran. (No "you cut him while hurt" here: a trade isn't that.)
            for (const auto& n : notable_ties(w, t.playerId))
                if (n.score >= 50)
                    if (const Player* fr = w.player(n.other); fr && fr->teamId == t.otherTeamId) add_mood_reason(w, fr->id, "lost_friend", p->name());
        } else if (t.kind == "tag") {
            const auto c = w.contracts.find(t.playerId);
            if (c != w.contracts.end() && c->second.tagCount >= 2) you_reason(w, t.teamId, t.playerId, "tagged_again");
        } else if (t.kind == "conduct_fine" || t.kind == "flagrant_fine") {
            you_reason(w, t.teamId, t.playerId, "fined");
        } else if (t.kind == "talks_walked") {
            you_reason(w, t.teamId, t.playerId, "lowball");
        } else if (t.kind == "core_extension") {
            you_reason(w, t.teamId, t.playerId, "extended_early");
        } else if (t.kind == "trade_permission") {
            you_reason(w, t.teamId, t.playerId, "trade_granted");
        } else if (t.kind == "role_broken") {
            you_reason(w, t.teamId, t.playerId, "role_broken");
        }
    }
}

void practice_fights(World& w, const std::string& team, double intensity, bool camp)
{
    const Json& F = R(w).at("fights");
    std::vector<Player*> ros = w.on_team(team, Status::Roster);
    if (ros.size() < 2) return;
    // the head coach's Influence
    double influence = 10;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Head coach") influence = s.ratings[static_cast<std::size_t>(w.sd.rating("influence"))];
    // a leader keeping the peace (a professional Team leader)
    bool peace = false;
    for (const Player* p : ros) peace = peace || (leader_tier(tier(w, *p)) && trait(w, *p, "professionalism") >= 14);
    // the pairs: bad ties, then hot heads with their job rival
    std::set<std::pair<std::string, std::string>> pairs;
    for (const Player* p : ros)
        for (const auto& n : notable_ties(w, p->id))
            if (n.score <= -15 && teammates(w, p->id, n.other)) pairs.insert(std::minmax(p->id, n.other));
    for (const auto& [s, b] : job_battles(w, team)) {
        const Player* x = w.player(s);
        const Player* y = w.player(b);
        if (!x || !y) continue;
        auto hot = [&](const Player& q) { return trait(w, q, "professionalism") <= F.value("hotPro", 6) || trait(w, q, "ego") >= F.value("hotEgo", 15); };
        if (hot(*x) || hot(*y)) pairs.insert(std::minmax(s, b));
    }
    Rng r = w.rng("fights/" + team);
    for (const auto& [a, b] : pairs) {
        const Player* x = w.player(a);
        const Player* y = w.player(b);
        if (!x || !y) continue;
        const double s = std::min(tie_score(w, a, b), tie_score(w, b, a));
        double odds = F.value("base", 0.01) * (s <= -50 ? F.value("hostile", 4.0) : s <= -15 ? F.value("wary", 2.0) : 1.0);
        odds *= 1.0 + F.value("proPull", 0.6) * (10 - std::min(trait(w, *x, "professionalism"), trait(w, *y, "professionalism"))) / 10.0;
        odds *= 1.0 + F.value("egoPull", 0.4) * (std::max(trait(w, *x, "ego"), trait(w, *y, "ego")) - 10) / 10.0;
        if (mood_score(w, a) <= -8 || mood_score(w, b) <= -8) odds *= F.value("unhappy", 1.5);
        odds *= intensity * (camp ? F.value("camp", 1.5) : 1.0);
        odds /= 1.0 + F.value("coachPull", 0.5) * influence / 20.0;
        if (peace) odds *= F.value("leaderPeace", 0.6);
        const std::string pk = key(a, b);
        if (const auto c = w.fightCoolOff.find(pk); c != w.fightCoolOff.end() && w.today - c->second < F.value("coolOffDays", 21)) odds *= F.value("coolOff", 0.1);
        if (!r.chance(std::clamp(odds, 0.0, 0.5))) continue;
        w.fightCoolOff[pk] = w.today;
        ++w.practiceFights;
        // the outcome, shifted by professionalism and the coach (and a leader keeping the peace)
        const double shift = F.value("proShift", 0.02) * ((trait(w, *x, "professionalism") + trait(w, *y, "professionalism")) / 2.0 - 10) + (influence - 10) / 200.0 + (peace ? 0.05 : 0.0);
        const double clear = std::clamp(F.value("clear", 0.35) + shift, 0.05, 0.9), esc = std::clamp(F.value("escalate", 0.15) - shift / 2, 0.02, 0.5);
        const double u = r.unit();
        const std::string line = x->name() + " and " + y->name();
        if (u < clear) {
            both_ways(w, a, b, "fight_cleared", F.value("clearSize", 20.0), "A practice fight that cleared the air, " + std::to_string(w.year.season));
            w.log_tx(team, "practice_fight", a, line + " fought in practice; it cleared the air", "");
        } else {
            both_ways(w, a, b, "fight", F.value("deepenSize", -20.0), "A practice fight, " + std::to_string(w.year.season));
            const bool escalated = u > 1.0 - esc;
            add_mood_reason(w, a, "scuffle", y->name());
            add_mood_reason(w, b, "scuffle", x->name());
            if (escalated) {
                ++w.fightEscalations;
                // your call (Fine the instigator, Fine both, Let it go, Address the team): the head coach's default
                // for now, the instigator the less professional of the two
                const Player* inst = trait(w, *x, "professionalism") <= trait(w, *y, "professionalism") ? x : y;
                discipline_infraction(w, team, inst->id, "conduct", "a fight with a teammate at practice"); // #107: the code's line
                if (r.chance(F.value("leakChance", 0.3))) w.log_tx(team, "fight_leak", a, line + " came to blows at practice (leaked)", "");
            } else {
                w.log_tx(team, "practice_fight", a, line + " fought in practice", "");
            }
        }
    }
}

std::string cut_with_settlement(World& w, const std::string& team, const std::string& playerId, double extraWeeks, bool& accepted)
{
    accepted = false;
    const Player* p = w.player(playerId);
    if (!p || p->teamId != team) return playerId + " is not on " + team;
    const auto f = w.files.find(playerId);
    if (f == w.files.end() || f->second.injuryGames <= 0) return p->name() + " isn't hurt";
    const Json& C = R(w).at("cutHurt");
    const Json& S = R(w).at("settlement");
    const double out = doctor_expected(f->second);
    const bool serious = out >= C.value("seriousGames", 6) || f->second.reserve == Reserve::IR;
    if (!serious && out < C.value("moderateGames", 2)) return "a minor injury: an ordinary cut";
    const double weeks = out + extraWeeks;
    // his agent's answer: his weeks against yours, his ties with you, his financial ambition
    Rng r = w.rng("settlement/" + playerId);
    const double tie = tie_score(w, playerId, decision_maker(w, team));
    const double odds = S.value("accept", 0.75) + S.value("tiePull", 0.3) * tie / 100.0 + 0.05 * extraWeeks - S.value("ambitionPull", 0.02) * (trait(w, *p, "financial_ambition") - 10);
    if (!r.chance(std::clamp(odds, 0.05, 0.98))) return p->name() + "'s agent turned the settlement down";
    // the money: weekly pay x weeks, dead this season on top of the cut
    const int s = cap_season(w);
    const auto c = w.contracts.find(playerId);
    Money weekly = 0;
    if (c != w.contracts.end())
        if (const ContractYear* y = c->second.year(s)) weekly = y->base / std::max<Money>(1, static_cast<Money>(w.year.weekGames.size()));
    const Money amount = static_cast<Money>(static_cast<double>(weekly) * weeks);
    const std::string why = "injury settlement (" + std::to_string(static_cast<int>(weeks + 0.5)) + " weeks)";
    if (const std::string e = release_player(w, team, playerId, why); !e.empty()) return e;
    w.teams[team].cap.dead.push_back({s, w.today, playerId, "injury settlement", amount});
    accepted = true;
    you_reason(w, team, playerId, std::string(serious ? "cut_hurt_serious" : "cut_hurt_moderate") + "_settled");
    w.settlementUntil[team + "|" + playerId] = w.today + static_cast<int>((weeks + S.value("blockExtraWeeks", 6)) * 7);
    return "";
}

bool settlement_blocks(const World& w, const std::string& team, const std::string& playerId)
{
    const auto it = w.settlementUntil.find(team + "|" + playerId);
    return it != w.settlementUntil.end() && w.today < it->second;
}

double relation_ask_factor(const World& w, const std::string& playerId, const std::string& team)
{
    const Json& F = R(w).at("freeAgency");
    const double t = (tie_score(w, playerId, person_team(team)) + tie_score(w, playerId, decision_maker(w, team))) / 2.0;
    double f = 1.0;
    if (t >= 50) f += F.value("close", -0.04);
    else if (t <= -50) f += F.value("hostile", 0.06);
    f -= F.value("reasonPull", 0.05) * t / 100.0;
    // wants a close friend back: letting him go raises his ask a little (counted on the team he's re-signing with)
    return std::clamp(f, 0.85, 1.2);
}

double relation_interest(const World& w, const std::string& playerId, const std::string& team)
{
    const Json& F = R(w).at("freeAgency");
    double f = 1.0;
    const int friends = std::min(3, friends_on_team(w, playerId, team));
    f *= 1.0 + F.value("friendInterest", 0.05) * friends;
    for (const auto& n : notable_ties(w, playerId))
        if (n.score <= -50)
            if (const Player* o = w.player(n.other); o && o->teamId == team) { f *= 1.0 - F.value("hostileTeammate", 0.6); break; }
    const double t = tie_score(w, playerId, person_team(team));
    f *= 1.0 + 0.1 * t / 100.0;
    f *= staff_tie_interest(w, playerId, team); // #13 S3: his position coach and coordinator
    return std::max(0.05, f);
}

std::string staff_tie_word(const World& w, const std::string& team, const std::string& from, const std::string& to)
{
    const double s = tie_score(w, from, to);
    // the staff's read: one step off now and then, by the head coach's Influence (as good as their morale reads)
    double skill = 10;
    for (const auto& st : w.st.staff)
        if (st.teamId == team && st.role == "Head coach") skill = st.ratings[static_cast<std::size_t>(w.sd.rating("influence"))];
    const double off = 0.3 * (1.0 - skill / 20.0);
    const double u = static_cast<double>(Rng::hash("tieread/" + team + "/" + from + "/" + to + "/" + std::to_string(w.year.season)) % 10000) / 10000.0;
    const double nudge = u < off / 2 ? -40.0 : u > 1.0 - off / 2 ? 40.0 : 0.0;
    return tie_word(w, std::clamp(s + nudge, -100.0, 100.0));
}

} // namespace fmgmt
