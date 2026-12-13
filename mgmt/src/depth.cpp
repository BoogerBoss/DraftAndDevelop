#include "footballmgmt/depth.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/health.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/negotiation.h"

namespace fmgmt {

const DepthPackage& DepthData::package(const std::string& id) const
{
    for (const auto& p : packages)
        if (p.id == id) return p;
    throw DataError("depth: unknown package " + id);
}

const TagDef* DepthData::tag(const std::string& id) const
{
    for (const auto& t : tags)
        if (t.id == id) return &t;
    return nullptr;
}

DepthData load_depth_data(const DataDir& dir)
{
    DepthData d;
    Problems p("roster/depth.json + roster/tags.json");
    const Json j = dir.load("roster/depth.json");
    d.depth = get_int(j, "depth", p);
    const Json fbg = j.value("fallbackGroups", Json::object());
    for (auto it = fbg.begin(); it != fbg.end(); ++it)
        for (const auto& g : it.value()) d.fallbackGroups[it.key()].push_back(g.get<std::string>());
    const PlayerDefs pd = load_player_defs(dir);
    std::map<std::string, double> sideShare;
    for (const auto& x : j.at("packages")) {
        DepthPackage pk;
        pk.id = get_str(x, "id", p);
        pk.label = get_str(x, "label", p);
        pk.side = get_str(x, "side", p);
        pk.share = get_num(x, "share", p);
        std::set<std::string> seen;
        for (const auto& s : x.at("slots")) {
            DepthSlot sl{s[0].get<std::string>(), s[1].get<std::string>()};
            if (!seen.insert(sl.id).second) p.add(pk.id + ": slot " + sl.id + " twice");
            if (!pd.roles.count(sl.role)) p.add(pk.id + "/" + sl.id + ": unknown role " + sl.role);
            pk.slots.push_back(sl);
        }
        if (pk.side != "special") sideShare[pk.side] += pk.share;
        d.packages.push_back(pk);
    }
    for (const auto& [side, sum] : sideShare)
        if (sum < 0.99 || sum > 1.01) p.add("package shares for " + side + " sum to " + std::to_string(sum) + ", not 1");
    for (auto it = j.at("rotation").begin(); it != j.at("rotation").end(); ++it) d.rotation[it.key()] = it.value();
    const Json& sn = j.at("staffNoise");
    d.staffMaxNoise = get_num(sn, "maxNoise", p);
    for (const char* side : {"offence", "defence", "special"}) d.staffRole[side] = get_str(sn, side, p);
    const Json t = dir.load("roster/tags.json");
    for (const auto& x : t.at("tags")) {
        TagDef td;
        td.id = get_str(x, "id", p);
        td.label = get_str(x, "label", p);
        td.promise = get_str(x, "promise", p);
        td.ask = x.at("ai").at("ask");
        td.offerRate = x.at("ai").at("offerRate");
        td.mood = get_int(x, "mood", p);
        td.breakCost = get_int(x, "breakCost", p);
        td.maxPerTeam = get_int(x, "maxPerTeam", p);
        d.tags.push_back(td);
    }
    d.maxTaggedPerTeam = get_int(t, "maxTaggedPerTeam", p);
    d.tagAi = t.at("ai");
    p.throw_if_any();
    return d;
}

namespace {

const Staff* coordinator(const World& w, const std::string& team, const std::string& side)
{
    auto it = w.depthData.staffRole.find(side);
    if (it == w.depthData.staffRole.end()) return nullptr;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == it->second) return &s;
    return nullptr;
}

const char* side_rating(const std::string& side) { return side == "offence" ? "offence" : side == "defence" ? "defence" : "special_teams"; }

std::vector<const Player*> available(const World& w, const std::string& team)
{
    std::vector<const Player*> out;
    // a game day with your 48 set (Rob 2026-12-08): the chart is drawn from them only
    if (const TeamFile& tf = w.teams.at(team); w.depthGameDay && tf.activesDay == w.today && !tf.actives.empty()) {
        for (const auto& id : game_day_actives(w, team).actives)
            if (!discipline_benched(w, id)) out.push_back(w.player(id)); // #107: benched by the team: dressed, off the chart
        return out;
    }
    for (const Player* p : w.on_team(team, Status::Roster))
        if (!w.injured(*p) && !(w.depthGameDay && discipline_benched(w, p->id))) out.push_back(p); // #107: a game day's team benching
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated && !w.injured(*p)) out.push_back(p);
    return out;
}

// away from a game day a chart lists who holds each place, injured or not (the game day skips the unavailable)
std::vector<const Player*> chart_pool(const World& w, const std::string& team)
{
    if (w.depthGameDay) return available(w, team);
    std::vector<const Player*> out;
    for (const Player* p : w.on_team(team, Status::Roster)) out.push_back(p);
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated) out.push_back(p);
    return out;
}

bool can_play(const World& w, const Player& p, const std::string& role)
{
    for (const auto& r : w.pd.graded_roles(p.group))
        if (r == role) return true;
    return false;
}

} // namespace

double staff_grade(const World& w, const std::string& team, const Player& p, const std::string& role, const std::string& side)
{
    const double truth = role_overall(w.pd, p, role);
    const Staff* c = coordinator(w, team, side);
    const double skill = c ? c->ratings[static_cast<std::size_t>(w.sd.rating(side_rating(side)))] : 10;
    const double sd = w.depthData.staffMaxNoise * (1.0 - skill / 20.0);
    // keyed noise: the same coach sees the same player the same way all season
    const std::uint64_t h = Rng::hash(team + "/" + p.id + "/" + role + "/" + std::to_string(w.year.season));
    const double u1 = (static_cast<double>(h % 100000) + 0.5) / 100000.0, u2 = (static_cast<double>((h / 100000) % 100000) + 0.5) / 100000.0;
    const double z = std::sqrt(-2.0 * std::log(u1)) * std::cos(6.283185307179586 * u2);
    return truth + z * sd;
}

namespace {

const Json& CH(const World& w) { return w.dir.cached("roster/charts.json"); }

void note(TeamDepth& td, const std::string& line)
{
    td.notes.push_back(line);
    if (td.notes.size() > 40) td.notes.erase(td.notes.begin());
}

const DepthSlot* slot_of(const World& w, const std::string& team, const std::string& package, const std::string& slot)
{
    for (const auto& pk : team_packages(w, team))
        if (pk.id == package)
            for (const auto& s : pk.slots)
                if (s.id == slot) return &s;
    return nullptr;
}

bool on_team_now(const World& w, const std::string& team, const Player* p)
{
    return p && p->teamId == team && (p->status == Status::Roster || p->status == Status::PracticeSquad || p->status == Status::Reserve);
}

// Rob 2026-12-07: your chart keeps its order; a player who left the team leaves a blank spot ("", trailing ones
// dropped); the playbook's packages and slots are always there (an empty one is a hole)
void keep_owned(World& w, const std::string& team)
{
    TeamDepth& td = w.teams[team].depth;
    for (auto& [pk, slots] : td.chart)
        for (auto& [sl, ids] : slots) {
            for (std::size_t i = 0; i < ids.size(); ++i) {
                if (ids[i].empty()) continue;
                const Player* p = w.player(ids[i]);
                if (on_team_now(w, team, p)) continue;
                note(td, (p ? p->name() : ids[i]) + " left the team: a blank spot at " + pk + "/" + sl + " #" + std::to_string(i + 1));
                ids[i].clear();
            }
            while (!ids.empty() && ids.back().empty()) ids.pop_back();
        }
    for (const auto& pk : team_packages(w, team))
        for (const auto& s : pk.slots) td.chart[pk.id][s.id];
}

// the roster a head coach's chart was built for (a move: a signing, release, trade, call-up; not an injury: the chart
// keeps an injured starter in his place)
std::uint64_t roster_key(const World& w, const std::string& team)
{
    std::string k;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        k += p->id;
        k += ',';
    }
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated) {
            k += p->id;
            k += '^';
        }
    for (const auto& pk : team_packages(w, team)) { // a new playbook's packages and slots
        k += pk.id;
        for (const auto& sl : pk.slots) { k += ':'; k += sl.id; }
        k += ';';
    }
    return Rng::hash(k);
}

// the base package of a side (the biggest share): auto starter changes are counted there
std::set<std::string> base_packages(const World& w, const std::string& team)
{
    std::map<std::string, std::pair<double, std::string>> best;
    for (const auto& pk : team_packages(w, team))
        if (pk.side != "special" && pk.share > best[pk.side].first) best[pk.side] = {pk.share, pk.id};
    std::set<std::string> out;
    for (const auto& [s, b] : best) out.insert(b.second);
    return out;
}

} // namespace

// #12: old starter overrides become rank-0 Set pins "until further notice"
void migrate_depth_overrides(TeamDepth& td)
{
    for (const auto& [key, pid] : td.overrides) {
        const auto slash = key.find('/');
        if (slash == std::string::npos) continue;
        DepthPin pin;
        pin.package = key.substr(0, slash);
        pin.slot = key.substr(slash + 1);
        pin.player = pid;
        td.pins.push_back(pin);
    }
    td.overrides.clear();
}

// #12 section 2: pins end when he leaves the team, when they're no longer legal, or when their length runs out
void prune_pins(World& w, const std::string& team)
{
    TeamDepth& td = w.teams[team].depth;
    const auto pool = available(w, team);
    auto avail = [&](const std::string& id) { return std::any_of(pool.begin(), pool.end(), [&](const Player* p) { return p->id == id; }); };
    std::vector<DepthPin> keep;
    for (const auto& pin : td.pins) {
        const Player* p = w.player(pin.player);
        const DepthSlot* sl = slot_of(w, team, pin.package, pin.slot);
        std::string why;
        if (!on_team_now(w, team, p)) why = (p ? p->name() : pin.player) + " left the team";
        else if (!sl) why = pin.package + " is no longer in the playbook";
        else if (!can_play(w, *p, sl->role)) why = p->name() + " can't play " + sl->role + " now";
        else if (pin.length == "date" && w.today > pin.untilDay) why = "its date passed";
        else if (pin.length == "until_return" && avail(pin.untilPlayer)) why = (w.player(pin.untilPlayer) ? w.player(pin.untilPlayer)->name() : pin.untilPlayer) + " is back";
        else if (pin.length == "game")
            for (int gd : w.year.weekGames)
                if (gd >= pin.untilDay && gd < w.today) why = "the game it was for is over";
        if (why.empty()) keep.push_back(pin);
        else {
            note(td, "Pin removed (" + pin.package + "/" + pin.slot + "): " + why);
            w.log_tx(team, "pin_removed", pin.player, why);
        }
    }
    td.pins = keep;
}

void build_depth_chart(World& w, const std::string& team)
{
    TeamDepth& td = w.teams[team].depth;
    if (td.owned && !w.depthGameDay) { keep_owned(w, team); return; } // your chart stays as you set it (Rob 2026-12-07)
    if (!td.overrides.empty()) migrate_depth_overrides(td);
    prune_pins(w, team);
    // a game day with your chart: your order as Locked pins (for this build only); the head coach covers the holes and
    // the injured (an unavailable pinned player waits and the next one moves up)
    const bool coverOwned = td.owned;
    const std::vector<DepthPin> ownPins = td.pins;
    if (coverOwned)
        for (const auto& [pk, slots] : td.chart)
            for (const auto& [sl, ids] : slots)
                for (std::size_t i = 0; i < ids.size(); ++i)
                    if (!ids[i].empty()) {
                        DepthPin pin;
                        pin.package = pk;
                        pin.slot = sl;
                        pin.player = ids[i];
                        pin.rank = static_cast<int>(i);
                        pin.locked = true;
                        td.pins.push_back(pin);
                    }
    const auto oldIncumbent = td.incumbent;
    td.chart.clear();
    const auto pool = chart_pool(w, team); // (Rob 2026-12-07: off a game day, injured players keep their places)
    auto in_pool = [&](const Player* p) { return p && std::find(pool.begin(), pool.end(), p) != pool.end(); };
    // #95 T5: the head coach's patience: how long a starter keeps his job, how slowly a rookie gets one
    const int patience = coach_tendency(w, team_coach(w, team, "Head coach"), "patience");
    const double margin = CH(w).value("hysteresis", 2.0) * coach_effect_mult(w, "hookMargin", patience);
    const double rookieWait = coach_effect(w, "rookieWait", patience);
    const auto bases = base_packages(w, team);
    // players promised a start: their best package role in the base packages
    std::vector<const Player*> promised;
    for (const Player* p : pool) {
        if (promised_start(w, team, p->id)) promised.push_back(p); // #7: an open start promise (unconditional or met)
    }
    for (const auto& pk : team_packages(w, team)) {
        auto& chart = td.chart[pk.id];
        std::set<std::string> starters;
        // #12: pins at every rank (and pins across packages for the same role); an unavailable pinned player waits
        // (he keeps his pin; everyone below moves up a number), so only available ones are placed
        std::map<std::string, std::vector<std::pair<int, std::string>>> pinned; // slot -> (rank, player)
        for (const auto& sl : pk.slots)
            for (const auto& pin : td.pins) {
                bool here = pin.package == pk.id && pin.slot == sl.id;
                if (!here && pin.across)
                    if (const DepthSlot* orig = slot_of(w, team, pin.package, pin.slot)) here = orig->role == sl.role && pin.package != pk.id;
                if (!here) continue;
                const Player* p = w.player(pin.player);
                if (!in_pool(p) || !can_play(w, *p, sl.role)) continue;
                pinned[sl.id].push_back({pin.rank, p->id});
            }
        for (auto& [s, v] : pinned) std::stable_sort(v.begin(), v.end());
        for (const auto& sl : pk.slots)
            if (pinned.count(sl.id) && !pinned[sl.id].empty() && pinned[sl.id].front().first == 0) starters.insert(pinned[sl.id].front().second);
        // promises fill a starting spot no pin holds (special teams aren't promised)
        std::map<std::string, std::string> promisedAt;
        if (pk.side != "special")
            for (const Player* p : promised) {
                if (starters.count(p->id)) continue;
                const DepthSlot* best = nullptr;
                double bestG = -1;
                for (const auto& sl : pk.slots) {
                    if ((pinned.count(sl.id) && !pinned[sl.id].empty() && pinned[sl.id].front().first == 0) || promisedAt.count(sl.id) || !can_play(w, *p, sl.role)) continue;
                    const double g = role_overall(w.pd, *p, sl.role);
                    if (p->proficiency.count(sl.role) && g > bestG) { bestG = g; best = &sl; }
                }
                if (best) { promisedAt[best->id] = p->id; starters.insert(p->id); }
            }
        for (const auto& sl : pk.slots) {
            std::vector<std::pair<double, const Player*>> cands;
            for (const Player* p : pool)
                if (can_play(w, *p, sl.role)) cands.push_back({staff_grade(w, team, *p, sl.role, pk.side), p});
            // the data's fallback groups fill in after every fit player of the role's group, graded at the role
            if (w.depthData.fallbackGroups.count(sl.role))
                for (const Player* p : pool)
                    for (const auto& g : w.depthData.fallbackGroups.at(sl.role))
                        if (p->group == g) cands.push_back({role_overall(w.pd, *p, sl.role) - 1000.0, p});
            std::stable_sort(cands.begin(), cands.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            auto& list = chart[sl.id];
            const std::string key = pk.id + "/" + sl.id;
            std::vector<std::pair<int, std::string>> pins = pinned.count(sl.id) ? pinned[sl.id] : std::vector<std::pair<int, std::string>>{};
            std::size_t nextPin = 0;
            auto take_pins = [&]() { // pins whose rank is reached (numbering moves up past the waiting ones)
                while (nextPin < pins.size() && pins[nextPin].first <= static_cast<int>(list.size())) {
                    if (std::find(list.begin(), list.end(), pins[nextPin].second) == list.end()) list.push_back(pins[nextPin].second);
                    ++nextPin;
                }
            };
            take_pins();
            if (list.empty() && promisedAt.count(sl.id)) list.push_back(promisedAt[sl.id]);
            const bool autoStarter = list.empty();
            // #12 section 5: an Auto starter keeps his job unless beaten by the margin (ties to the incumbent)
            if (autoStarter) {
                auto inc = oldIncumbent.find(key);
                const Player* incP = inc == oldIncumbent.end() ? nullptr : w.player(inc->second);
                double incG = -1e9, bestG = -1e9;
                const Player* bestP = nullptr;
                for (const auto& [g0, p] : cands) {
                    if (pk.side != "special" && starters.count(p->id)) continue;
                    const double g = g0 + (pk.side == "special" ? 0.0 : direction_young_bonus(w, team, *p) - (p->yearsPro == 0 ? rookieWait : 0.0)); // #80, #95
                    if (!bestP || g > bestG) { bestP = p; bestG = g; }
                    if (p == incP) incG = g;
                }
                const Player* pick = bestP;
                if (incP && in_pool(incP) && incG > -1e8 && incG >= bestG - margin) pick = incP;
                if (pick) {
                    list.push_back(pick->id);
                    starters.insert(pick->id);
                    // the job is settled on a game day (Rob 2026-12-07: between games the chart only shows who'd start, an
                    // injured starter in his place); counted in the regular season only
                    if (w.depthGameDay || !incP) {
                        if (w.depthGameDay && bases.count(pk.id) && incP && pick != incP && in_pool(incP) && w.part() == "regular") ++w.depthAutoChanges[w.year.season][team];
                        td.incumbent[key] = pick->id;
                    }
                }
            }
            take_pins();
            for (const auto& [g, p] : cands) {
                if (static_cast<int>(list.size()) >= w.depthData.depth) break;
                take_pins();
                if (static_cast<int>(list.size()) >= w.depthData.depth) break;
                if (std::find(list.begin(), list.end(), p->id) != list.end()) continue;
                bool pinnedElsewhere = false;
                for (std::size_t k = nextPin; k < pins.size(); ++k) pinnedElsewhere = pinnedElsewhere || pins[k].second == p->id;
                if (pinnedElsewhere) continue;
                // a starter elsewhere in this package can't also start here (specialists may double up)
                if (list.empty() && pk.side != "special" && starters.count(p->id)) continue;
                list.push_back(p->id);
                if (list.size() == 1) starters.insert(p->id);
            }
            take_pins();
            if (!autoStarter && w.depthGameDay) td.incumbent.erase(key);
        }
    }
    if (coverOwned) td.pins = ownPins;
    td.builtDay = w.today;
    td.builtKey = roster_key(w, team);
}

void build_all_depth_charts(World& w)
{
    for (const auto& t : w.L.teams) build_depth_chart(w, t.id);
}

GameDayCharts::GameDayCharts(World& world) : w(world)
{
    if (w.depthGameDay) return; // already inside one
    active = true;
    w.depthGameDay = true;
    for (const auto& [id, tf] : w.teams)
        if (tf.depth.owned) kept[id] = tf.depth;
}

GameDayCharts::~GameDayCharts()
{
    if (!active) return;
    w.depthGameDay = false;
    for (auto& [id, d] : kept) {
        TeamDepth& td = w.teams[id].depth;
        // your chart back as you left it; what the day added (notes, injury limits) stays
        d.notes = td.notes;
        d.outSince = td.outSince;
        d.aiLimitGames = td.aiLimitGames;
        d.snapLimits = td.snapLimits;
        td = d;
        keep_owned(w, id);
    }
}

std::vector<std::pair<std::string, std::string>> depth_holes(const World& w, const std::string& team)
{
    std::vector<std::pair<std::string, std::string>> out;
    const TeamDepth& td = w.teams.at(team).depth;
    for (const auto& pk : team_packages(w, team)) {
        const auto it = td.chart.find(pk.id);
        for (const auto& s : pk.slots) {
            bool hole = it == td.chart.end();
            if (!hole) {
                const auto jt = it->second.find(s.id);
                hole = jt == it->second.end() || jt->second.empty() || jt->second.front().empty();
            }
            if (hole) out.push_back({pk.id, s.id});
        }
    }
    return out;
}

std::string depth_place(World& w, const std::string& team, const std::string& package, const std::string& slot, int rank, const std::string& playerId)
{
    if (!w.teams.count(team)) return "unknown team";
    const DepthSlot* sl = slot_of(w, team, package, slot);
    if (!sl) return "no " + package + "/" + slot + " in your playbook";
    const Player* p = w.player(playerId);
    if (!on_team_now(w, team, p)) return "he isn't on your team";
    bool fits = can_play(w, *p, sl->role);
    if (!fits && w.depthData.fallbackGroups.count(sl->role))
        for (const auto& g : w.depthData.fallbackGroups.at(sl->role)) fits = fits || p->group == g;
    if (!fits) return p->name() + " can't play " + sl->role;
    if (rank < 0 || rank >= w.depthData.depth) return "pick a place from 1 to " + std::to_string(w.depthData.depth);
    auto& list = w.teams[team].depth.chart[package][slot];
    list.erase(std::remove(list.begin(), list.end(), playerId), list.end());
    while (static_cast<int>(list.size()) < rank) list.push_back("");
    const auto at = list.begin() + rank;
    if (at != list.end() && at->empty()) *at = playerId;
    else {
        list.insert(at, playerId);
        // the one pushed down fills the first blank below him; past the chart's depth the last one comes off this slot
        for (std::size_t i = static_cast<std::size_t>(rank) + 1; i < list.size(); ++i)
            if (list[i].empty()) {
                list.erase(list.begin() + static_cast<std::ptrdiff_t>(i));
                break;
            }
    }
    while (static_cast<int>(list.size()) > w.depthData.depth) list.pop_back();
    while (!list.empty() && list.back().empty()) list.pop_back();
    return "";
}

std::string depth_blank(World& w, const std::string& team, const std::string& package, const std::string& slot, int rank)
{
    if (!w.teams.count(team)) return "unknown team";
    if (!slot_of(w, team, package, slot)) return "no " + package + "/" + slot + " in your playbook";
    auto& list = w.teams[team].depth.chart[package][slot];
    if (rank < 0 || rank >= static_cast<int>(list.size())) return "";
    list[static_cast<std::size_t>(rank)].clear();
    while (!list.empty() && list.back().empty()) list.pop_back();
    return "";
}

void depth_delegate(World& w, const std::string& team, bool toHeadCoach)
{
    TeamDepth& td = w.teams[team].depth;
    if (td.owned == !toHeadCoach) return;
    td.owned = !toHeadCoach;
    if (toHeadCoach) {
        build_depth_chart(w, team);
        note(td, "Head coach took over the chart");
        w.log_tx(team, "depth_delegated", "", "the head coach keeps the depth chart");
    } else {
        keep_owned(w, team);
        note(td, "You took the chart back");
        w.log_tx(team, "depth_taken_back", "", "you keep the depth chart");
    }
}

void depth_daily(World& w)
{
    for (const auto& t : w.L.teams) {
        TeamDepth& td = w.teams[t.id].depth;
        if (td.owned) keep_owned(w, t.id);
        else if (roster_key(w, t.id) != td.builtKey) build_depth_chart(w, t.id);
    }
}

namespace {

// benching someone promised a start (a pin that takes his starting spot in the base package) breaks the promise
bool benches_promised(const World& w, const std::string& team, const std::string& package, const std::string& slot, const std::string& playerId)
{
    const TeamDepth& td = w.teams.at(team).depth;
    auto it = td.chart.find(package);
    if (it == td.chart.end() || !it->second.count(slot) || it->second.at(slot).empty()) return false;
    const std::string& cur = it->second.at(slot).front();
    // a hurt starter isn't being benched (a player-out chart for him keeps the promise)
    if (const Player* cp = w.player(cur); cp && w.injured(*cp)) return false;
    return cur != playerId && promised_start(w, team, cur) && package == w.depthData.packages.front().id; // #7
}

void break_start_promise(World& w, const std::string& team, const std::string& package, const std::string& slot)
{
    // #7 R4: a benching isn't a break by itself; the promise's window judges it (the user was asked first)
    TeamDepth& td = w.teams[team].depth;
    const std::string cur = td.chart[package][slot].front();
    w.log_tx(team, "promise_benched", cur, "benched against a start promise");
}

bool in_scope(const World& w, const std::string& team, const std::string& package, const std::string& scope)
{
    if (scope == "team") return true;
    for (const auto& pk : team_packages(w, team))
        if (pk.id == package) return pk.side == scope;
    return false;
}

} // namespace

std::string set_depth_pin(World& w, const std::string& team, const DepthPin& pinIn)
{
    if (!w.teams.count(team)) return "unknown team";
    const DepthSlot* sl = slot_of(w, team, pinIn.package, pinIn.slot);
    if (!sl) return "unknown slot " + pinIn.package + "/" + pinIn.slot;
    const Player* p = w.player(pinIn.player);
    if (!p || p->teamId != team || (p->status != Status::Roster && p->status != Status::PracticeSquad && p->status != Status::Reserve)) return pinIn.player + " is not on " + team + "'s roster";
    if (!can_play(w, *p, sl->role)) return p->name() + " can't play " + sl->role;
    if (pinIn.rank < 0 || pinIn.rank >= w.depthData.depth) return "rank out of range";
    if (pinIn.length == "until_return" && pinIn.untilPlayer.empty()) return "until whose return?";
    if (pinIn.rank == 0 && benches_promised(w, team, pinIn.package, pinIn.slot, pinIn.player)) break_start_promise(w, team, pinIn.package, pinIn.slot);
    TeamDepth& td = w.teams[team].depth;
    DepthPin pin = pinIn;
    if (pin.length == "game") pin.untilDay = w.today;
    // one pin per entry, and a player pinned once per slot
    td.pins.erase(std::remove_if(td.pins.begin(), td.pins.end(), [&](const DepthPin& x) {
                      return x.package == pin.package && x.slot == pin.slot && (x.rank == pin.rank || x.player == pin.player);
                  }), td.pins.end());
    td.pins.push_back(pin);
    build_depth_chart(w, team);
    w.log_tx(team, "depth_pin", pin.player, pin.package + "/" + pin.slot + " #" + std::to_string(pin.rank + 1) + (pin.locked ? " Locked" : " Set") + " (" + pin.length + ")");
    return "";
}

std::string clear_depth_pin(World& w, const std::string& team, const std::string& package, const std::string& slot, int rank)
{
    TeamDepth& td = w.teams[team].depth;
    const auto n = td.pins.size();
    td.pins.erase(std::remove_if(td.pins.begin(), td.pins.end(), [&](const DepthPin& x) { return x.package == package && x.slot == slot && (rank < 0 || x.rank == rank); }), td.pins.end());
    if (td.pins.size() == n) return "no pin at " + package + "/" + slot;
    build_depth_chart(w, team);
    return "";
}

std::string set_depth_override(World& w, const std::string& team, const std::string& package, const std::string& slot, const std::string& playerId)
{
    DepthPin pin;
    pin.package = package;
    pin.slot = slot;
    pin.player = playerId;
    const std::string bad = set_depth_pin(w, team, pin);
    if (bad.empty()) w.log_tx(team, "depth_override", playerId, package + "/" + slot);
    return bad;
}

std::string clear_depth_override(World& w, const std::string& team, const std::string& package, const std::string& slot)
{
    return clear_depth_pin(w, team, package, slot, 0);
}

void delegated_overwrite(World& w, const std::string& team)
{
    // #12: delegated staff may overwrite Set pins (never Locked ones)
    TeamDepth& td = w.teams[team].depth;
    td.pins.erase(std::remove_if(td.pins.begin(), td.pins.end(), [](const DepthPin& x) { return !x.locked; }), td.pins.end());
    build_depth_chart(w, team);
}

std::string save_depth_chart(World& w, const std::string& team, const SavedChart& in)
{
    TeamDepth& td = w.teams[team].depth;
    if (in.name.empty()) return "a saved chart needs a name";
    if (in.scope != "team" && in.scope != "offence" && in.scope != "defence" && in.scope != "special") return "unknown scope " + in.scope;
    if (!in.trigger.empty() && in.trigger != "player_out" && in.trigger != "game_type" && in.trigger != "clinched" && in.trigger != "up_by_21") return "unknown trigger " + in.trigger;
    SavedChart c = in;
    c.pins.clear();
    for (const auto& pin : td.pins)
        if (in_scope(w, team, pin.package, c.scope)) c.pins.push_back(pin);
    c.snapLimits = td.snapLimits;
    auto it = std::find_if(td.saved.begin(), td.saved.end(), [&](const SavedChart& x) { return x.name == c.name; });
    if (it != td.saved.end()) *it = c;
    else {
        if (static_cast<int>(td.saved.size()) >= CH(w).value("maxSaved", 12)) return "no room: delete a saved chart first";
        td.saved.push_back(c);
    }
    return "";
}

std::string apply_depth_chart(World& w, const std::string& team, const std::string& name, bool byTrigger)
{
    TeamDepth& td = w.teams[team].depth;
    auto it = std::find_if(td.saved.begin(), td.saved.end(), [&](const SavedChart& x) { return x.name == name; });
    if (it == td.saved.end()) return "no saved chart " + name;
    // #12 section 4: a chart that would bench a promised starter warns first; a trigger never fires it silently
    for (const auto& pin : it->pins)
        if (pin.rank == 0 && benches_promised(w, team, pin.package, pin.slot, pin.player)) {
            if (byTrigger) {
                w.depthTodos.push_back({w.today, team, name, "Applying " + name + " would bench a player promised a start: your call before the next game"});
                return "would bench a promised starter";
            }
            break_start_promise(w, team, pin.package, pin.slot);
        }
    std::vector<DepthPin> keep;
    for (const auto& pin : td.pins)
        if (!in_scope(w, team, pin.package, it->scope)) keep.push_back(pin);
    for (const auto& pin : it->pins) keep.push_back(pin);
    td.pins = keep;
    for (const auto& [pid, tag] : it->snapLimits) td.snapLimits[pid] = tag;
    build_depth_chart(w, team);
    w.log_tx(team, "depth_chart_applied", "", name + (byTrigger ? " (trigger)" : ""));
    return "";
}

std::string delete_depth_chart(World& w, const std::string& team, const std::string& name)
{
    TeamDepth& td = w.teams[team].depth;
    const auto n = td.saved.size();
    td.saved.erase(std::remove_if(td.saved.begin(), td.saved.end(), [&](const SavedChart& x) { return x.name == name; }), td.saved.end());
    return td.saved.size() == n ? "no saved chart " + name : "";
}

void head_coach_sets_chart(World& w, const std::string& team)
{
    // a full refresh to the head coach's chart: every pin and incumbent cleared, the staff's best order
    TeamDepth& td = w.teams[team].depth;
    td.pins.clear();
    td.incumbent.clear();
    td.activeChart.clear();
    td.pinsBeforeTrigger.clear();
    build_depth_chart(w, team);
    note(td, "Head coach set the chart");
    w.log_tx(team, "depth_reset", "", "Head coach sets chart");
}

std::string set_snap_limit(World& w, const std::string& team, const std::string& playerId, const std::string& tag)
{
    if (!tag.empty() && !CH(w).at("snapLimits").contains(tag)) return "unknown snap limit " + tag;
    const Player* p = w.player(playerId);
    if (!p || p->teamId != team) return playerId + " is not on " + team;
    TeamDepth& td = w.teams[team].depth;
    if (tag.empty() || tag == "full") td.snapLimits.erase(playerId);
    else td.snapLimits[playerId] = tag;
    return "";
}

double snap_limit_share(const World& w, const std::string& team, const std::string& playerId)
{
    const auto& td = w.teams.at(team).depth;
    auto it = td.snapLimits.find(playerId);
    return it == td.snapLimits.end() ? 1.0 : CH(w).at("snapLimits").value(it->second, 1.0);
}

void depth_game_day(World& w, const std::string& gameType)
{
    const Json& A = CH(w).at("ai");
    for (const auto& t : w.L.teams) {
        TeamDepth& td = w.teams[t.id].depth;
        // #12 section 3: the first saved chart (in list order) whose trigger fires; a player-out chart ends when he's back
        const auto pool = available(w, t.id);
        auto avail = [&](const std::string& id) { return std::any_of(pool.begin(), pool.end(), [&](const Player* p) { return p->id == id; }); };
        std::string fire;
        for (const auto& c : td.saved) {
            bool on = false;
            if (c.trigger == "player_out") on = !c.triggerPlayer.empty() && !avail(c.triggerPlayer) && w.player(c.triggerPlayer) && w.player(c.triggerPlayer)->teamId == t.id;
            else if (c.trigger == "game_type") on = c.triggerGameType == gameType;
            else if (c.trigger == "clinched") on = gameType == "regular" && w.clinched.count(t.id) > 0;
            if (on) { fire = c.name; break; }
        }
        if (fire != td.activeChart) {
            if (!td.activeChart.empty()) { td.pins = td.pinsBeforeTrigger; note(td, "Trigger ended: " + td.activeChart + "; the previous chart is back"); }
            td.activeChart.clear();
            if (!fire.empty()) {
                const auto before = td.pins;
                if (apply_depth_chart(w, t.id, fire, true).empty()) { td.pinsBeforeTrigger = before; td.activeChart = fire; note(td, "Chart: " + fire + " (auto)"); }
            }
        }
        // AI teams: a starter back from a long injury plays at about 75 % for his first games back (head trainer)
        if (t.id != w.userTeam) {
            for (auto it = td.aiLimitGames.begin(); it != td.aiLimitGames.end();) { // one game served
                if (--it->second <= 0) { td.snapLimits.erase(it->first); it = td.aiLimitGames.erase(it); }
                else ++it;
            }
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                const bool hurt = w.injured(*p);
                auto out = td.outSince.find(p->id);
                if (hurt && out == td.outSince.end()) td.outSince[p->id] = w.today;
                else if (!hurt && out != td.outSince.end()) {
                    if ((w.today - out->second) / 7 >= A.value("returnWeeks", 3)) { td.snapLimits[p->id] = "75"; td.aiLimitGames[p->id] = A.value("returnGames", 2); }
                    td.outSince.erase(out);
                }
            }
        }
    }
}

namespace {
struct HeldShares { const World* w = nullptr; std::map<std::string, std::map<std::string, double>> memo; };
thread_local HeldShares* t_heldShares = nullptr;
std::map<std::string, double> snap_shares_uncached(const World& w, const std::string& team);
} // namespace

SnapSharesHold::SnapSharesHold(const World& w) : owner(t_heldShares == nullptr), rosters(w)
{
    if (owner) t_heldShares = new HeldShares{&w, {}};
}

SnapSharesHold::~SnapSharesHold()
{
    if (!owner) return;
    delete t_heldShares;
    t_heldShares = nullptr;
}

std::map<std::string, double> snap_shares(const World& w, const std::string& team)
{
    if (t_heldShares && t_heldShares->w == &w) {
        auto it = t_heldShares->memo.find(team);
        if (it == t_heldShares->memo.end()) it = t_heldShares->memo.emplace(team, snap_shares_uncached(w, team)).first;
        return it->second;
    }
    return snap_shares_uncached(w, team);
}

namespace {
std::map<std::string, double> snap_shares_uncached(const World& w, const std::string& team)
{
    std::map<std::string, double> out;
    const auto& td = w.teams.at(team).depth;
    for (const auto& pk : team_packages(w, team)) {
        if (pk.side == "special") continue;
        auto it = td.chart.find(pk.id);
        if (it == td.chart.end()) continue;
        for (const auto& sl : pk.slots) {
            auto s = it->second.find(sl.id);
            if (s == it->second.end() || s->second.empty()) continue;
            const Player* starter = w.player(s->second[0]);
            double rot = starter ? std::clamp((w.depthData.rotation.count(starter->group) ? w.depthData.rotation.at(starter->group) : 0.0) + rotation_backup_share(w, team, starter->group), 0.0, 0.6) : 0.0;
            // #33 7c: playing hurt on limited snaps: the backup takes the rest
            if (starter && s->second.size() > 1)
                if (auto f = w.files.find(starter->id); f != w.files.end() && f->second.playingThrough && f->second.hurtLimited)
                    rot = 1.0 - (1.0 - rot) * w.healthData.at("playingHurt").value("limitedShare", 0.5);
            if (starter && s->second.size() > 1) rot = std::max(rot, 1.0 - snap_limit_share(w, team, starter->id)); // #12 5b
            out[s->second[0]] += pk.share * (1.0 - rot);
            if (s->second.size() > 1) out[s->second[1]] += pk.share * rot;
        }
    }
    out.erase(""); // a blank spot on your chart (Rob 2026-12-07)
    for (auto& [id, v] : out) v = std::min(1.0, v);
    return out;
}
} // namespace

std::map<std::string, std::map<std::string, double>> role_snap_shares(const World& w, const std::string& team)
{
    std::map<std::string, std::map<std::string, double>> out;
    const auto& td = w.teams.at(team).depth;
    for (const auto& pk : team_packages(w, team)) {
        if (pk.side == "special") continue;
        auto it = td.chart.find(pk.id);
        if (it == td.chart.end()) continue;
        for (const auto& sl : pk.slots) {
            auto s = it->second.find(sl.id);
            if (s == it->second.end() || s->second.empty()) continue;
            const Player* starter = w.player(s->second[0]);
            double rot = starter ? std::clamp((w.depthData.rotation.count(starter->group) ? w.depthData.rotation.at(starter->group) : 0.0) + rotation_backup_share(w, team, starter->group), 0.0, 0.6) : 0.0;
            if (starter && s->second.size() > 1)
                if (auto f = w.files.find(starter->id); f != w.files.end() && f->second.playingThrough && f->second.hurtLimited)
                    rot = 1.0 - (1.0 - rot) * w.healthData.at("playingHurt").value("limitedShare", 0.5);
            if (starter && s->second.size() > 1) rot = std::max(rot, 1.0 - snap_limit_share(w, team, starter->id)); // #12 5b
            out[s->second[0]][sl.role] += pk.share * (1.0 - rot);
            if (s->second.size() > 1) out[s->second[1]][sl.role] += pk.share * rot;
        }
    }
    out.erase(""); // a blank spot on your chart (Rob 2026-12-07)
    return out;
}

double chart_strength(const World& w, const std::string& team)
{
    const auto& td = w.teams.at(team).depth;
    double off = 0, def = 0;
    for (const auto& pk : team_packages(w, team)) {
        if (pk.side == "special") continue;
        auto it = td.chart.find(pk.id);
        double sum = 0;
        int n = 0;
        for (const auto& sl : pk.slots) {
            ++n;
            const Player* p = nullptr;
            if (it != td.chart.end()) {
                auto s = it->second.find(sl.id);
                if (s != it->second.end() && !s->second.empty()) p = w.player(s->second[0]);
            }
            if (!p) { sum += 45.0; continue; } // nobody: plays like a 45
            auto f = w.files.find(p->id);
            if (f != w.files.end() && f->second.playingThrough) {
                // #33 7c: playing hurt: the dip, and on limited snaps the backup plays the rest
                Player hurt = *p;
                apply_hurt_dip(w, hurt);
                double v = role_overall(w.pd, hurt, sl.role);
                if (f->second.hurtLimited) {
                    const Player* b = nullptr;
                    if (it != td.chart.end())
                        if (auto s = it->second.find(sl.id); s != it->second.end() && s->second.size() > 1) b = w.player(s->second[1]);
                    const double ls = w.healthData.at("playingHurt").value("limitedShare", 0.5);
                    v = ls * v + (1.0 - ls) * (b ? role_overall(w.pd, *b, sl.role) : 45.0);
                }
                sum += v;
            } else sum += role_overall(w.pd, *p, sl.role);
        }
        (pk.side == "offence" ? off : def) += pk.share * (n ? sum / n : 45);
    }
    return (off + def) / 2.0 - 75.0;
}

const std::string& tag_of(const World& w, const std::string& id)
{
    static const std::string none;
    auto it = w.files.find(id);
    return it == w.files.end() ? none : it->second.tag;
}

std::string set_tag(World& w, const std::string& team, const std::string& id, const std::string& tag)
{
    const Player* p = w.player(id);
    if (!p || p->teamId != team) return id + " is not on " + team;
    PlayerFile& f = w.file(id);
    if (tag.empty()) {
        if (f.tag.empty()) return "";
        const TagDef* old = w.depthData.tag(f.tag);
        w.log_tx(team, "untag", id, old ? old->label : f.tag);
        f.tag.clear();
        return "";
    }
    const TagDef* t = w.depthData.tag(tag);
    if (!t) return "unknown tag " + tag;
    int sameTag = 0, tagged = 0;
    for (const auto& q : w.st.players) {
        if (q.teamId != team || q.id == id) continue;
        const std::string& qt = tag_of(w, q.id);
        sameTag += qt == tag;
        tagged += !qt.empty();
    }
    if (sameTag + 1 > t->maxPerTeam) return team + " already has " + std::to_string(sameTag) + " players tagged " + t->label;
    if (f.tag.empty() && tagged + 1 > w.depthData.maxTaggedPerTeam) return "tags are for a select few: " + team + " has " + std::to_string(tagged) + " tagged players";
    f.tag = tag;
    f.tagDay = w.today;
    w.log_tx(team, "tag", id, t->label);
    return "";
}

TagReaction tag_reaction(const World& w, const std::string& id)
{
    const TagDef* t = w.depthData.tag(tag_of(w, id));
    if (!t) return {};
    return {t->ask, t->offerRate};
}

void ai_assign_tags(World& w)
{
    const Json& ai = w.depthData.tagAi;
    for (const auto& team : w.L.teams) {
        if (staff_hold(w, team.id, "tags")) continue; // M3: yours
        // tags are re-decided each camp: clear the AI's old ones (promises it kept stay kept)
        for (Player* p : w.on_team(team.id, Status::Roster))
            if (!w.file(p->id).tag.empty()) set_tag(w, team.id, p->id, "");
        auto roster = w.on_team(team.id, Status::Roster);
        std::stable_sort(roster.begin(), roster.end(), [&](const Player* a, const Player* b) { return a->overall > b->overall; });
        // franchise player: the best young star (a QB first)
        const Player* fp = nullptr;
        for (const Player* p : roster)
            if (p->overall >= ai.at("franchisePlayer").at("minOverall").get<int>() && p->age <= ai.at("franchisePlayer").at("maxAge").get<int>() &&
                (!fp || (p->group == "QB" && fp->group != "QB")))
                fp = p;
        if (fp) set_tag(w, team.id, fp->id, "franchise_player");
        // day-1 starters: this year's early picks
        for (const Player* p : roster) {
            const auto& f = w.files.at(p->id);
            if (f.draftYear == w.year.season && f.draftRound >= 1 && f.draftRound <= ai.at("day1Starter").at("draftRoundMax").get<int>() && f.tag.empty())
                set_tag(w, team.id, p->id, "day1_starter");
        }
        // developing: young players with lots of room
        int dev = 0;
        for (const Player* p : roster)
            if (dev < ai.at("developing").at("max").get<int>() && p->age <= ai.at("developing").at("maxAge").get<int>() &&
                p->potential(w.pd) - p->overall >= ai.at("developing").at("minHeadroom").get<int>() && w.files.at(p->id).tag.empty() &&
                set_tag(w, team.id, p->id, "developing").empty())
                ++dev;
        // veteran leader
        int vl = 0;
        for (const Player* p : roster)
            if (vl < ai.at("veteranLeader").at("max").get<int>() && p->age >= ai.at("veteranLeader").at("minAge").get<int>() &&
                p->overall >= ai.at("veteranLeader").at("minOverall").get<int>() && w.files.at(p->id).tag.empty() && set_tag(w, team.id, p->id, "veteran_leader").empty())
                ++vl;
        // for sale: older players the team has replaced (deeper than the top two at their position)
        int fs = 0;
        std::map<std::string, int> rank;
        for (const Player* p : roster) {
            const int r = ++rank[p->group];
            if (fs < ai.at("forSale").at("max").get<int>() && p->age >= ai.at("forSale").at("minAge").get<int>() && r > ai.at("forSale").at("maxDepth").get<int>() &&
                p->group != "ST" && p->overall >= 66 && w.files.at(p->id).tag.empty() && set_tag(w, team.id, p->id, "for_sale").empty())
                ++fs;
        }
    }
}

} // namespace fmgmt
