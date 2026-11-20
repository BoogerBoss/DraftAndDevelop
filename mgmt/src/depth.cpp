#include "footballmgmt/depth.h"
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
    for (const Player* p : w.on_team(team, Status::Roster))
        if (!w.injured(*p)) out.push_back(p);
    for (const Player* p : w.on_team(team, Status::PracticeSquad))
        if (w.files.at(p->id).elevated && !w.injured(*p)) out.push_back(p);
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

void build_depth_chart(World& w, const std::string& team)
{
    TeamDepth& td = w.teams[team].depth;
    td.chart.clear();
    const auto pool = available(w, team);
    // players promised a start: their best package role in the base packages
    std::vector<const Player*> promised;
    for (const Player* p : pool) {
        const TagDef* t = w.depthData.tag(tag_of(w, p->id));
        if (t && t->promise == "start") promised.push_back(p);
    }
    for (const auto& pk : team_packages(w, team)) {
        auto& chart = td.chart[pk.id];
        std::set<std::string> starters;
        std::map<std::string, std::string> pinned; // slot -> player
        // overrides first, then promises (special teams aren't promised)
        for (const auto& sl : pk.slots) {
            auto it = td.overrides.find(pk.id + "/" + sl.id);
            if (it == td.overrides.end()) continue;
            const Player* p = w.player(it->second);
            if (p && std::find(pool.begin(), pool.end(), p) != pool.end() && !starters.count(p->id) && can_play(w, *p, sl.role)) {
                pinned[sl.id] = p->id;
                starters.insert(p->id);
            }
        }
        if (pk.side != "special")
            for (const Player* p : promised) {
                if (starters.count(p->id)) continue;
                const DepthSlot* best = nullptr;
                double bestG = -1;
                for (const auto& sl : pk.slots) {
                    if (pinned.count(sl.id) || !can_play(w, *p, sl.role)) continue;
                    const double g = role_overall(w.pd, *p, sl.role);
                    if (p->proficiency.count(sl.role) && g > bestG) { bestG = g; best = &sl; }
                }
                if (best) { pinned[best->id] = p->id; starters.insert(p->id); }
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
            if (pinned.count(sl.id)) list.push_back(pinned[sl.id]);
            for (const auto& [g, p] : cands) {
                if (static_cast<int>(list.size()) >= w.depthData.depth) break;
                if (std::find(list.begin(), list.end(), p->id) != list.end()) continue;
                // a starter elsewhere in this package can't also start here (specialists may double up)
                if (list.empty() && pk.side != "special" && starters.count(p->id)) continue;
                list.push_back(p->id);
                if (list.size() == 1) starters.insert(p->id);
            }
        }
    }
    td.builtDay = w.today;
}

void build_all_depth_charts(World& w)
{
    for (const auto& t : w.L.teams) build_depth_chart(w, t.id);
}

std::string set_depth_override(World& w, const std::string& team, const std::string& package, const std::string& slot, const std::string& playerId)
{
    const DepthPackage* pk = nullptr;
    for (const auto& p : team_packages(w, team))
        if (p.id == package) pk = &p;
    if (!pk) return "unknown package " + package;
    const DepthSlot* sl = nullptr;
    for (const auto& s : pk->slots)
        if (s.id == slot) sl = &s;
    if (!sl) return "unknown slot " + slot;
    const Player* p = w.player(playerId);
    if (!p || p->teamId != team || (p->status != Status::Roster && p->status != Status::PracticeSquad)) return playerId + " is not on " + team + "'s roster";
    if (!can_play(w, *p, sl->role)) return p->name() + " can't play " + sl->role;
    // benching someone promised a start breaks the promise
    TeamDepth& td = w.teams[team].depth;
    auto it = td.chart.find(package);
    if (it != td.chart.end() && it->second.count(slot) && !it->second[slot].empty()) {
        const std::string& cur = it->second[slot].front();
        const TagDef* t = w.depthData.tag(tag_of(w, cur));
        if (cur != playerId && t && t->promise == "start" && package == w.depthData.packages.front().id) {
            w.teams[team].brokenPromises += t->breakCost;
            w.teams[team].reputation.credibility = std::max(0, w.teams[team].reputation.credibility - 2 * t->breakCost);
            rep_event(w, team, "breaks_promises");
            w.log_tx(team, "tag_broken", cur, t->label + ": benched");
        }
    }
    td.overrides[package + "/" + slot] = playerId;
    build_depth_chart(w, team);
    w.log_tx(team, "depth_override", playerId, package + "/" + slot);
    return "";
}

std::string clear_depth_override(World& w, const std::string& team, const std::string& package, const std::string& slot)
{
    TeamDepth& td = w.teams[team].depth;
    if (!td.overrides.erase(package + "/" + slot)) return "no override at " + package + "/" + slot;
    build_depth_chart(w, team);
    return "";
}

std::map<std::string, double> snap_shares(const World& w, const std::string& team)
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
            out[s->second[0]] += pk.share * (1.0 - rot);
            if (s->second.size() > 1) out[s->second[1]] += pk.share * rot;
        }
    }
    for (auto& [id, v] : out) v = std::min(1.0, v);
    return out;
}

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
            out[s->second[0]][sl.role] += pk.share * (1.0 - rot);
            if (s->second.size() > 1) out[s->second[1]][sl.role] += pk.share * rot;
        }
    }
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
