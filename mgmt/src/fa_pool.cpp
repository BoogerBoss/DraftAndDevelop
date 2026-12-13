// #81 In-season free agents and tryouts (fa_pool.h).
#include "footballmgmt/fa_pool.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

namespace {

const Json& F(const World& w) { return w.dir.cached("roster/fa_pool.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }

bool in_season(const World& w)
{
    return !w.year.weekGames.empty() && w.today >= w.year.day_of("cutdown") && w.today <= w.year.weekGames.back();
}

// the Monday after a game (the recap), or -1
int recap_week(const World& w)
{
    for (std::size_t i = 0; i < w.year.weekGames.size(); ++i)
        if (w.today == w.year.weekGames[i] + 1) return static_cast<int>(i);
    return -1;
}

bool listed(const Shortlist& l, const std::string& id)
{
    for (const auto& e : l.entries)
        if (e.playerId == id) return true;
    return false;
}

// injuries that cost the team time since the last recap (the transaction log, newest first)
std::vector<std::string> new_injuries(const World& w, const std::string& team)
{
    std::vector<std::string> out;
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.today - 7; ++it)
        if (it->teamId == team && it->kind == "injury") out.push_back(it->playerId);
    return out;
}

// the groups a team is shopping at: groups of fresh injuries to players still hurt, then groups below the minimum
std::vector<std::string> shopping_groups(World& w, const std::string& team)
{
    std::vector<std::string> gs;
    auto add = [&](const std::string& g) { if (!g.empty() && std::find(gs.begin(), gs.end(), g) == gs.end()) gs.push_back(g); };
    for (const auto& id : new_injuries(w, team))
        if (const Player* p = w.player(id); p && p->teamId == team && w.injured(*p)) add(p->group);
    for (const auto& [g, n] : w.policy.minimumByGroup) {
        int have = 0;
        for (const Player* p : w.on_team(team, Status::Roster)) have += p->group == g && !w.injured(*p);
        if (have < n) add(g);
    }
    return gs;
}

void keep_emergency(World& w, Shortlist& l)
{
    const int per = static_cast<int>(num(F(w).at("emergency"), "perGroup", 2));
    std::vector<Shortlist::Entry> keep;
    for (const auto& e : l.entries)
        if (const Player* p = w.player(e.playerId); e.pinned && p && p->status == Status::FreeAgent) keep.push_back(e);
    for (const auto& [g, n] : w.policy.minimumByGroup) {
        std::vector<std::pair<double, const Player*>> c;
        for (const auto& p : w.st.players)
            if (p.status == Status::FreeAgent && p.group == g) c.push_back({w.value(p, l.team), &p});
        std::stable_sort(c.begin(), c.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        int have = 0;
        for (const auto& e : keep) have += w.player(e.playerId)->group == g;
        for (const auto& [v, p] : c) {
            if (have >= per) break;
            bool dup = false;
            for (const auto& e : keep) dup |= e.playerId == p->id;
            if (dup) continue;
            keep.push_back({p->id, false, true});
            ++have;
        }
    }
    l.entries = keep;
}

void keep_ranked(World& w, Shortlist& l, Status s, int n)
{
    std::vector<Shortlist::Entry> keep;
    for (const auto& e : l.entries)
        if (const Player* p = w.player(e.playerId); p && p->status == s && (e.pinned || !e.staffAdded)) keep.push_back(e);
    std::vector<std::pair<double, const Player*>> c;
    for (const auto& p : w.st.players)
        if (p.status == s) c.push_back({w.value(p, l.team), &p});
    std::stable_sort(c.begin(), c.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    for (const auto& [v, p] : c) {
        if (static_cast<int>(keep.size()) >= n) break;
        bool dup = false;
        for (const auto& e : keep) dup |= e.playerId == p->id;
        if (!dup) keep.push_back({p->id, false, true});
    }
    l.entries = keep;
}

} // namespace

// ------------------------------------------------------------------ A3 shortlists
const Shortlist* find_shortlist(const World& w, const std::string& team, const std::string& kind)
{
    for (const auto& l : w.shortlists)
        if (l.team == team && l.kind == kind) return &l;
    return nullptr;
}

Shortlist& default_shortlist(World& w, const std::string& team, const std::string& kind)
{
    for (auto& l : w.shortlists)
        if (l.team == team && l.kind == kind) return l;
    Shortlist l;
    l.id = ++w.nextShortlistId;
    l.team = team;
    l.kind = kind;
    l.name = kind == "emergency" ? "Emergency list" : kind == "prospects" ? "Prospects" : "Free agents";
    l.managedBy = kind == "emergency" ? "staff" : "me";
    w.shortlists.push_back(l);
    return w.shortlists.back();
}

Shortlist* shortlist_by_id(World& w, int id)
{
    for (auto& l : w.shortlists)
        if (l.id == id) return &l;
    return nullptr;
}

Shortlist& new_shortlist(World& w, const std::string& team, const std::string& name)
{
    Shortlist l;
    l.id = ++w.nextShortlistId;
    l.team = team;
    l.kind = "custom";
    l.name = name;
    l.managedBy = "me";
    w.shortlists.push_back(l);
    return w.shortlists.back();
}

std::string set_managed_by(World& w, int listId, const std::string& who)
{
    Shortlist* l = shortlist_by_id(w, listId);
    if (!l) return "no such shortlist";
    if (who != "me" && who != "staff") return "managed by me or staff";
    l->managedBy = who;
    if (who == "me")
        for (auto& e : l->entries) e.staffAdded = false; // yours now: the staff won't take them off
    return "";
}

std::string shortlist_add(World& w, int listId, const std::string& playerId)
{
    Shortlist* l = shortlist_by_id(w, listId);
    if (!l) return "no such shortlist";
    if (!w.player(playerId)) return "unknown player";
    if (listed(*l, playerId)) return "already on the list";
    l->entries.push_back({playerId, l->managedBy == "staff", false}); // added by you on a Staff list: pinned
    return "";
}

std::string shortlist_remove(World& w, int listId, const std::string& playerId)
{
    Shortlist* l = shortlist_by_id(w, listId);
    if (!l) return "no such shortlist";
    const auto n = l->entries.size();
    l->entries.erase(std::remove_if(l->entries.begin(), l->entries.end(), [&](const auto& e) { return e.playerId == playerId; }), l->entries.end());
    return l->entries.size() == n ? "not on the list" : "";
}

std::string shortlist_pin(World& w, int listId, const std::string& playerId, bool pinned)
{
    Shortlist* l = shortlist_by_id(w, listId);
    if (!l) return "no such shortlist";
    for (auto& e : l->entries)
        if (e.playerId == playerId) { e.pinned = pinned; return ""; }
    return "not on the list";
}

void staff_keep_lists(World& w, const std::string& team)
{
    default_shortlist(w, team, "emergency");
    const Json& S = F(w).at("staffLists");
    for (auto& l : w.shortlists) {
        if (l.team != team || l.managedBy != "staff") continue;
        if (l.kind == "emergency") keep_emergency(w, l);
        else if (l.kind == "free_agents") keep_ranked(w, l, Status::FreeAgent, static_cast<int>(num(S, "freeAgents", 15)));
        else if (l.kind == "prospects") keep_ranked(w, l, Status::DraftProspect, static_cast<int>(num(S, "prospects", 25)));
        else { // a list you made, handed to the staff: they rank it by value and drop who's gone, pins stay
            std::vector<Shortlist::Entry> keep;
            for (const auto& e : l.entries)
                if (const Player* p = w.player(e.playerId); p && (e.pinned || p->status == Status::FreeAgent || p->status == Status::DraftProspect)) keep.push_back(e);
            std::stable_sort(keep.begin(), keep.end(), [&](const auto& a, const auto& b) { return w.value(*w.player(a.playerId), team) > w.value(*w.player(b.playerId), team); });
            l.entries = keep;
        }
    }
}

Player* emergency_pick(World& w, const std::string& team, const std::string& group, double minValue)
{
    const Shortlist* l = find_shortlist(w, team, "emergency");
    if (!l) return nullptr;
    Player* best = nullptr;
    for (const auto& e : l->entries) {
        Player* p = w.player(e.playerId);
        if (!p || p->status != Status::FreeAgent || (!group.empty() && p->group != group)) continue;
        const double v = w.value(*p, team);
        if (v >= minValue && (!best || v > w.value(*best, team))) best = p;
    }
    return best;
}

// ------------------------------------------------------------------ A2 tryouts
int tryouts_left(const World& w, const std::string& team)
{
    const int cap = static_cast<int>(num(F(w).at("tryouts"), "perWeek", 4));
    const auto it = w.tryoutsThisWeek.find(team);
    const int used = (it != w.tryoutsThisWeek.end() && w.tryoutWeekStart >= w.today - 6) ? it->second : 0;
    return std::max(0, cap - used);
}

std::string run_tryout(World& w, const std::string& team, const std::string& playerId)
{
    if (!w.teams.count(team)) return team + " is not a team";
    Player* p = w.player(playerId);
    if (!p || p->status != Status::FreeAgent) return "only a free agent can try out";
    if (tryouts_left(w, team) <= 0) return "no tryouts left this week";
    if (w.tryoutWeekStart < w.today - 6) { w.tryoutsThisWeek.clear(); w.tryoutWeekStart = w.today; }
    const double floor = num(F(w).at("tryouts"), "floor", 50);
    const double before = known_pct(w, team, *p, 0);
    if (before < floor) knowledge_gain(w, team, *p, {floor - before, 0, 0});
    ++w.tryoutsThisWeek[team];
    ++w.tryoutsRun;
    TryoutRecord r;
    r.day = w.today;
    r.team = team;
    r.playerId = playerId;
    r.pctBefore = before;
    r.pctAfter = known_pct(w, team, *p, 0);
    r.rust = w.file(playerId).rust; // exact on the day
    w.tryouts.push_back(r);
    w.log_tx(team, "tryout", playerId, "worked out " + p->position);
    return "";
}

std::vector<std::string> staff_tryout_picks(World& w, const std::string& team, int n)
{
    std::vector<std::string> out;
    if (n <= 0) return out;
    const double floor = num(F(w).at("tryouts"), "floor", 50);
    const Shortlist* em = find_shortlist(w, team, "emergency");
    for (const auto& g : shopping_groups(w, team)) {
        // the emergency list's players at the group first, then the pool's best there; worth a look only below the floor
        std::vector<std::pair<double, const Player*>> c;
        for (const auto& p : w.st.players) {
            if (p.status != Status::FreeAgent || p.group != g) continue;
            if (known_pct(w, team, p, 0) >= floor - 1e-9) continue;
            const bool onList = em && listed(*em, p.id);
            c.push_back({w.value(p, team) + (onList ? 100.0 : 0.0), &p});
        }
        std::stable_sort(c.begin(), c.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        const int perGroup = static_cast<int>(num(F(w).at("tryouts"), "perGroup", 2));
        for (int i = 0; i < perGroup && i < static_cast<int>(c.size()) && static_cast<int>(out.size()) < n; ++i) out.push_back(c[static_cast<std::size_t>(i)].second->id);
        if (static_cast<int>(out.size()) >= n) break;
    }
    return out;
}

std::string choose_tryouts(World& w, const std::vector<std::string>& ids)
{
    if (w.userTeam.empty()) return "no team of yours";
    const int cap = static_cast<int>(num(F(w).at("tryouts"), "perWeek", 4));
    if (static_cast<int>(ids.size()) > cap) return "at most " + std::to_string(cap) + " tryouts a week";
    for (const auto& id : ids)
        if (const Player* p = w.player(id); !p || p->status != Status::FreeAgent) return id + " is not a free agent";
    w.userTryoutChoice = ids;
    w.userTryoutChosen = true;
    return "";
}

// ------------------------------------------------------------------ A1 the pool, the weekly pass
void pool_cutdown(World& w)
{
    const double start = num(F(w).at("pool"), "rustAtCutdown", 0.4);
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && w.files.count(p.id)) {
            PlayerFile& f = w.file(p.id);
            f.rust = std::min(f.rust, start);
            f.weeksUnsigned = 0;
        }
    w.poolLastWeek.clear();
    w.poolRust.clear();
    for (const auto& t : w.L.teams) staff_keep_lists(w, t.id);
}

void pool_week(World& w)
{
    if (!in_season(w) || recap_week(w) < 0) return;
    const Json& P = F(w).at("pool");
    const Json& T = F(w).at("tryouts");
    // A1: who signed since last week (their rust when they last waited unsigned), and rust for the rest
    std::set<std::string> now;
    for (auto& p : w.st.players) {
        if (p.status == Status::FreeAgent && w.files.count(p.id)) {
            PlayerFile& f = w.file(p.id);
            ++f.weeksUnsigned;
            f.rust = std::min(1.0, f.rust + num(P, "rustWeekly", 0.08));
            now.insert(p.id);
            w.poolRust[p.id] = f.rust;
        } else if (w.poolLastWeek.count(p.id) && p.status == Status::Roster && !p.teamId.empty()) {
            ++w.inSeasonSignings;
            const double r = w.poolRust.count(p.id) ? w.poolRust.at(p.id) : 0.0;
            w.rustWatch.push_back({p.id, p.teamId, w.today, r});
            w.rustAtSignSum += r;
            ++w.rustAtSignN;
            if (w.files.count(p.id)) w.file(p.id).weeksUnsigned = 0;
        }
    }
    w.poolLastWeek = now;
    // rust three weeks after an in-season signing (still on the team)
    const int after = static_cast<int>(num(P, "rustCheckDays", 21));
    std::vector<RustWatch> keep;
    for (const auto& rw : w.rustWatch) {
        if (rw.day > w.today - after) { keep.push_back(rw); continue; }
        if (const Player* p = w.player(rw.id); p && p->teamId == rw.team && w.files.count(rw.id)) {
            w.rustAfterSum += w.files.at(rw.id).rust;
            ++w.rustAfterN;
        }
    }
    w.rustWatch = keep;
    // A2 tryouts: AI teams by need, mostly after injuries; your team runs your choice, else the staff's picks
    w.tryoutsThisWeek.clear();
    w.tryoutWeekStart = w.today;
    for (const auto& t : w.L.teams) {
        const bool hurt = !new_injuries(w, t.id).empty();
        std::vector<std::string> picks;
        if (t.id == w.userTeam && w.userTryoutChosen) picks = w.userTryoutChoice;
        else {
            const auto groups = shopping_groups(w, t.id);
            Rng r = w.rng("tryouts|" + t.id);
            int n = 0;
            if (!groups.empty()) n = static_cast<int>(std::lround(num(T, "perShoppingGroup", 1.5) * static_cast<double>(groups.size())));
            else if (r.chance(num(T, "quietChance", 0.2))) n = 1;
            n = std::min(n, tryouts_left(w, t.id));
            if (n > 0) picks = staff_tryout_picks(w, t.id, n);
            if (picks.empty() && n > 0 && groups.empty()) { // a quiet week's look: the best unknown free agent at the thinnest group
                const std::string g = neediest_group(w, t.id);
                const Player* best = nullptr;
                for (const auto& p : w.st.players)
                    if (p.status == Status::FreeAgent && p.group == g && known_pct(w, t.id, p, 0) < num(T, "floor", 50) &&
                        (!best || w.value(p, t.id) > w.value(*best, t.id)))
                        best = &p;
                if (best) picks.push_back(best->id);
            }
            if (!picks.empty() && staff_hold(w, t.id, "tryouts")) { // the staff pop-up (Rob 2026-12-12): left alone, no tryouts this week
                std::string who, ids;
                for (const auto& id : picks)
                    if (const Player* p = w.player(id)) {
                        who += (who.empty() ? "" : ", ") + p->position + " " + p->name();
                        ids += (ids.empty() ? "" : ",") + id;
                    }
                staff_ask(w, t.id, "tryouts", "work out " + who + " this week", "tryouts|" + ids);
                picks.clear();
            }
        }
        int ran = 0;
        std::map<std::string, int> byPos;
        for (const auto& id : picks)
            if (run_tryout(w, t.id, id).empty()) { ++ran; ++byPos[w.player(id)->position]; }
        (hurt ? w.tryoutTeamWeeksHurt : w.tryoutTeamWeeksCalm) += 1;
        (hurt ? w.tryoutsHurt : w.tryoutsCalm) += ran;
        if (ran > 0) { // the news line: "worked out three linebackers"
            std::string line = "worked out";
            bool first = true;
            for (const auto& [pos, k] : byPos) { line += (first ? " " : ", ") + std::to_string(k) + " " + pos; first = false; }
            w.log_tx(t.id, "tryouts", "", line);
        }
    }
    w.userTryoutChoice.clear();
    w.userTryoutChosen = false;
    // A3: the staff keep every Staff list (after the tryouts, so what they learned counts)
    for (const auto& t : w.L.teams) staff_keep_lists(w, t.id);
}

// ------------------------------------------------------------------ A4 futures
std::vector<std::string> futures_picks(World& w, const std::string& team)
{
    const Json& U = F(w).at("futures");
    const int maxN = static_cast<int>(num(U, "maxPerTeam", 12));
    const int room = w.rules.roster.offseasonRosterSize - static_cast<int>(num(U, "keepForDraft", 12)) - w.count(team, Status::Roster);
    const int n = std::min(maxN, room);
    if (n <= 0) return {};
    // the bar: a camp body worth a look is within `margin` of the team's weakest keepers at his group
    std::map<std::string, double> bar;
    for (const auto& [g, k] : w.policy.minimumByGroup) {
        auto ks = keepers(w, team, g);
        const double weakest = ks.empty() ? 0.0 : w.value(*ks.back(), team);
        bar[g] = weakest - num(U, "margin", 6.0);
    }
    std::vector<std::pair<double, std::string>> c;
    auto consider = [&](const Player& p) {
        if (p.age > static_cast<int>(num(U, "maxAge", 30))) return;
        const auto b = bar.find(p.group);
        const double v = w.value(p, team);
        if (b != bar.end() && v < b->second) return;
        const double need = need_open(w, team, p.group) ? num(U, "needBonus", 3.0) : 0.0;
        const double own = p.teamId == team ? num(U, "ownBonus", 2.0) : 0.0; // he knows the playbook
        c.push_back({v + need + own, p.id});
    };
    for (const Player* p : w.on_team(team, Status::PracticeSquad)) consider(*p);
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent) consider(p);
    std::stable_sort(c.begin(), c.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<std::string> out;
    std::map<std::string, int> perGroup;
    const int groupCap = static_cast<int>(num(U, "perGroup", 3));
    for (const auto& [s, id] : c) {
        if (static_cast<int>(out.size()) >= n) break;
        const std::string& g = w.player(id)->group;
        if (perGroup[g] >= groupCap) continue;
        ++perGroup[g];
        out.push_back(id);
    }
    return out;
}

namespace {

void sign_futures_list(World& w, const std::string& team, const std::vector<std::string>& ids)
{
    for (const auto& id : ids) {
        const Player* p = w.player(id);
        if (!p) continue;
        const bool pool = p->status == Status::FreeAgent;
        if (sign_futures(w, team, id).empty()) {
            ++w.futuresSigned;
            w.futuresFromPool += pool;
        }
    }
    for (const Player* p : w.on_team(team, Status::PracticeSquad)) release_player(w, team, p->id, "season over");
}

} // namespace

void futures_season_end(World& w)
{
    // the staff's picks for every team first, then signed in rounds (one each a round, so no team takes the pool first)
    std::map<std::string, std::vector<std::string>> picks;
    for (const auto& t : w.L.teams) picks[t.id] = futures_picks(w, t.id);
    const bool userTodo = !w.userTeam.empty() && !(w.delegationLimits.count(w.userTeam) && w.delegationLimits.at(w.userTeam).on) &&
                          (!w.rosterHold || staff_hold(w, w.userTeam, "futures")); // (in a session: unless you handed futures deals over)
    if (userTodo) {
        w.futuresTodo = FuturesTodo{};
        w.futuresTodo->team = w.userTeam;
        w.futuresTodo->staffPicks = picks[w.userTeam];
        w.futuresTodo->decideDay = w.today + static_cast<int>(num(F(w).at("futures"), "answerDays", 3));
    }
    std::map<std::string, std::vector<std::string>> taken;
    std::set<std::string> gone;
    for (std::size_t round = 0;; ++round) {
        bool any = false;
        for (const auto& t : w.L.teams) {
            if (userTodo && t.id == w.userTeam) continue;
            const auto& v = picks[t.id];
            if (round >= v.size()) continue;
            any = true;
            if (gone.insert(v[round]).second) taken[t.id].push_back(v[round]);
        }
        if (!any) break;
    }
    for (const auto& t : w.L.teams) {
        if (userTodo && t.id == w.userTeam) continue;
        sign_futures_list(w, t.id, taken[t.id]);
        ++w.futuresTeams;
    }
}

std::string answer_futures(World& w, const std::vector<std::string>& ids)
{
    if (!w.futuresTodo) return "no futures decision waiting";
    const std::string team = w.futuresTodo->team;
    const int maxN = static_cast<int>(num(F(w).at("futures"), "maxPerTeam", 12));
    if (static_cast<int>(ids.size()) > maxN) return "at most " + std::to_string(maxN) + " futures deals";
    for (const auto& id : ids) {
        const Player* p = w.player(id);
        if (!p || !((p->status == Status::PracticeSquad && p->teamId == team) || p->status == Status::FreeAgent)) return id + " can't sign a futures deal with " + team;
    }
    sign_futures_list(w, team, ids);
    ++w.futuresTeams;
    w.log_tx(team, "futures_todo", "", "answered: " + std::to_string(ids.size()) + " futures deals");
    w.futuresTodo.reset();
    return "";
}

void futures_daily(World& w)
{
    if (!w.futuresTodo || w.today < w.futuresTodo->decideDay) return;
    std::vector<std::string> ids; // the staff's picks still available
    // the staff pop-up (Rob 2026-12-12): yours and unanswered, it lapses: nobody signed (the squad still goes at season end)
    if (!staff_hold(w, w.futuresTodo->team, "futures"))
        for (const auto& id : w.futuresTodo->staffPicks)
            if (const Player* p = w.player(id); p && ((p->status == Status::PracticeSquad && p->teamId == w.futuresTodo->team) || p->status == Status::FreeAgent)) ids.push_back(id);
    answer_futures(w, ids);
}

} // namespace fmgmt
