#include "footballmgmt/player.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/rng.h"

namespace fmgmt {

const char* to_string(Area a)
{
    switch (a) {
    case Area::Physical: return "physical";
    case Area::Technical: return "technical";
    case Area::Mental: return "mental";
    }
    return "?";
}

const char* to_string(Status s)
{
    switch (s) {
    case Status::Roster: return "roster";
    case Status::PracticeSquad: return "practice_squad";
    case Status::DraftProspect: return "draft_prospect";
    case Status::FreeAgent: return "free_agent";
    case Status::Retired: return "retired";
    case Status::Reserve: return "reserve";
    case Status::Waivers: return "waivers";
    }
    return "?";
}

namespace {

template <class M>
int lookup(const M& m, const std::string& key, const char* what)
{
    auto it = m.find(key);
    if (it == m.end()) throw DataError(std::string("unknown ") + what + " '" + key + "'");
    return it->second;
}

Area area_of(const std::string& s, Problems& p, const std::string& where)
{
    if (s == "physical") return Area::Physical;
    if (s == "technical") return Area::Technical;
    if (s == "mental") return Area::Mental;
    p.add(where + ": area must be physical, technical or mental");
    return Area::Technical;
}

} // namespace

int PlayerDefs::rating(const std::string& key) const { return lookup(ratingIdx_, key, "rating"); }
int PlayerDefs::hidden_index(const std::string& key) const { return lookup(hiddenIdx_, key, "hidden rating"); }
int PlayerDefs::tendency(const std::string& key) const { return lookup(tendencyIdx_, key, "tendency"); }
int PlayerDefs::trait(const std::string& key) const { return lookup(traitIdx_, key, "trait"); }

const GroupDef& PlayerDefs::group(const std::string& id) const
{
    auto it = groups.find(id);
    if (it == groups.end()) throw DataError("unknown position group '" + id + "'");
    return it->second;
}

const RoleDef& PlayerDefs::role(const std::string& id) const
{
    auto it = roles.find(id);
    if (it == roles.end()) throw DataError("unknown role '" + id + "'");
    return it->second;
}

const DevArchetypeDef& PlayerDefs::dev_archetype(const std::string& name) const
{
    for (const auto& a : devArchetypes)
        if (a.name == name) return a;
    throw DataError("unknown development archetype '" + name + "'");
}

const ProspectTypeDef& PlayerDefs::prospect_type(const std::string& type) const
{
    for (const auto& t : prospectTypes)
        if (t.type == type) return t;
    throw DataError("unknown prospect type '" + type + "'");
}

std::vector<std::string> PlayerDefs::graded_roles(const std::string& g) const
{
    const GroupDef& gd = group(g);
    std::vector<std::string> out = gd.roles;
    out.insert(out.end(), gd.extraRoles.begin(), gd.extraRoles.end());
    return out;
}

int PlayerDefs::floor(const std::string& a, const std::string& b) const
{
    if (a == b) return 100;
    auto it = floors.find({a, b});
    if (it != floors.end()) return it->second;
    if (role(a).group == role(b).group) return sameGroupFloor;
    return 1;
}

PlayerDefs load_player_defs(const DataDir& dir)
{
    PlayerDefs d;
    Problems p("player data (data/players/)");

    // ---- ratings.json
    {
        const Json j = dir.load("players/ratings.json");
        for (const auto& g : j.at("groups")) {
            const std::string gid = get_str(g, "id", p), glabel = get_str(g, "label", p);
            const Area area = area_of(get_str(g, "area", p), p, "rating group " + gid);
            for (const auto& r : g.at("ratings")) {
                RatingDef rd{get_str(r, "key", p), get_str(r, "label", p), gid, glabel, area};
                if (d.ratingIdx_.count(rd.key)) p.add("rating '" + rd.key + "' defined twice");
                d.ratingIdx_[rd.key] = static_cast<int>(d.ratings.size());
                d.ratings.push_back(rd);
            }
        }
        for (const auto& x : j.value("derived", Json::array())) {
            DerivedDef dd{get_str(x, "key", p), get_str(x, "label", p), get_str(x, "group", p), {}};
            for (const auto& k : x.at("from")) {
                auto it = d.ratingIdx_.find(k.get<std::string>());
                if (it == d.ratingIdx_.end()) p.add("derived " + dd.key + ": unknown rating " + k.get<std::string>());
                else dd.from.push_back(it->second);
            }
            d.derived.push_back(dd);
        }
        for (const auto& x : j.at("hidden")) {
            NamedDef nd{get_str(x, "key", p), get_str(x, "label", p)};
            d.hiddenIdx_[nd.key] = static_cast<int>(d.hidden.size());
            d.hidden.push_back(nd);
        }
        if (!d.hiddenIdx_.count("potential")) p.add("hidden ratings must include 'potential'");
        for (const auto& x : j.at("tendencies")) {
            TendencyDef td{get_str(x, "key", p), get_str(x, "label", p), get_str(x, "low", p), get_str(x, "high", p)};
            d.tendencyIdx_[td.key] = static_cast<int>(d.tendencies.size());
            d.tendencies.push_back(td);
        }
        for (const auto& x : j.at("traits")) {
            TraitDef td{get_str(x, "key", p), get_str(x, "label", p), x.value("drives", "")};
            d.traitIdx_[td.key] = static_cast<int>(d.traits.size());
            d.traits.push_back(td);
        }
        d.proficiencyScaled.assign(d.ratings.size(), false);
        const Json ps = j.value("proficiencyScaled", Json::object());
        for (const auto& a : ps.value("areas", Json::array())) {
            const Area area = area_of(a.get<std::string>(), p, "proficiencyScaled");
            for (std::size_t i = 0; i < d.ratings.size(); ++i)
                if (d.ratings[i].area == area) d.proficiencyScaled[i] = true;
        }
        for (const auto& k : ps.value("extra", Json::array())) {
            auto it = d.ratingIdx_.find(k.get<std::string>());
            if (it == d.ratingIdx_.end()) p.add("proficiencyScaled: unknown rating " + k.get<std::string>());
            else d.proficiencyScaled[static_cast<std::size_t>(it->second)] = true;
        }
    }

    // ---- positions.json
    {
        const Json j = dir.load("players/positions.json");
        auto weightsOf = [&](const Json& w, const std::string& where, std::vector<std::pair<int, double>>& rw, std::vector<std::pair<int, double>>* tw) {
            for (auto it = w.begin(); it != w.end(); ++it) {
                const double v = it.value().get<double>();
                if (d.ratingIdx_.count(it.key())) rw.push_back({d.ratingIdx_[it.key()], v});
                else if (tw && d.tendencyIdx_.count(it.key())) tw->push_back({d.tendencyIdx_[it.key()], v});
                else p.add(where + ": unknown rating" + std::string(tw ? " or tendency" : "") + " '" + it.key() + "'");
            }
        };
        const Json groups = j.at("groups");
        for (auto it = groups.begin(); it != groups.end(); ++it) {
            GroupDef g;
            g.id = it.key();
            const Json& x = it.value();
            g.label = get_str(x, "label", p);
            g.draftValueShift = x.value("draftValueShift", 0.0);
            if (x.contains("roleDraftShift"))
                for (auto rs = x.at("roleDraftShift").begin(); rs != x.at("roleDraftShift").end(); ++rs) g.roleDraftShift[rs.key()] = rs.value().get<double>();
            for (const auto& r : x.at("roles")) g.roles.push_back(r.get<std::string>());
            for (const auto& r : x.value("extraRoles", Json::array())) g.extraRoles.push_back(r.get<std::string>());
            g.defaultPeak = x.at("defaultAges").value("peak", 27);
            g.defaultRegression = x.at("defaultAges").value("regression", 31);
            const char* areas[3] = {"physical", "technical", "mental"};
            for (int a = 0; a < 3; ++a) {
                const Json& aa = x.at("areaAges").at(areas[a]);
                g.areaAges[static_cast<std::size_t>(a)] = {aa[0].get<int>(), aa[1].get<int>()};
                if (aa[0].get<int>() >= aa[1].get<int>()) p.add("group " + g.id + ": " + areas[a] + " peak must come before its end");
            }
            if (x.contains("cliff")) g.cliff = {x.at("cliff")[0].get<int>(), x.at("cliff")[1].get<int>()};
            g.declineMultiplier = x.value("declineMultiplier", 1.0);
            g.rookieGapBonus = x.value("rookieGapBonus", 0);
            if (x.contains("roleAges"))
                for (auto ra = x.at("roleAges").begin(); ra != x.at("roleAges").end(); ++ra) {
                    GroupDef::RoleAges r;
                    for (int a = 0; a < 3; ++a) {
                        const Json& aa = ra.value().at("areaAges").at(areas[a]);
                        r.areaAges[static_cast<std::size_t>(a)] = {aa[0].get<int>(), aa[1].get<int>()};
                    }
                    r.cliff = {ra.value().at("cliff")[0].get<int>(), ra.value().at("cliff")[1].get<int>()};
                    g.roleAges[ra.key()] = r;
                }
            const Json& b = x.at("body");
            g.heightMean = b.at("height")[0]; g.heightSd = b.at("height")[1];
            g.weightMean = b.at("weight")[0]; g.weightSd = b.at("weight")[1];
            g.armMean = b.at("arm")[0]; g.armSd = b.at("arm")[1];
            g.handMean = b.at("hand")[0]; g.handSd = b.at("hand")[1];
            const Json phys = x.at("physical");
            for (auto pit = phys.begin(); pit != phys.end(); ++pit) {
                auto ri = d.ratingIdx_.find(pit.key());
                if (ri == d.ratingIdx_.end() || d.ratings[static_cast<std::size_t>(ri->second)].area != Area::Physical) p.add("group " + g.id + ".physical: '" + pit.key() + "' is not a physical rating");
                else g.physical[ri->second] = pit.value().get<double>();
            }
            const Json arch = x.at("archetypes");
            for (auto ait = arch.begin(); ait != arch.end(); ++ait) {
                ArchetypeDef ad;
                ad.name = ait.key();
                weightsOf(ait.value(), "group " + g.id + " archetype " + ad.name, ad.ratingWeights, &ad.tendencyWeights);
                g.archetypes.push_back(ad);
            }
            if (g.archetypes.empty()) p.add("group " + g.id + " has no archetypes");
            d.groups[g.id] = g;
            d.groupOrder.push_back(g.id);
        }
        // nlohmann::json sorts keys; keep the design's group order instead
        static const std::vector<std::string> designOrder = {"QB", "RB", "FB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S", "ST"};
        std::vector<std::string> ordered;
        for (const auto& g : designOrder)
            if (d.groups.count(g)) ordered.push_back(g);
        for (const auto& g : d.groupOrder)
            if (std::find(ordered.begin(), ordered.end(), g) == ordered.end()) ordered.push_back(g);
        d.groupOrder = ordered;

        const Json roles = j.at("roles");
        for (auto it = roles.begin(); it != roles.end(); ++it) {
            RoleDef r;
            r.id = it.key();
            r.group = get_str(it.value(), "group", p);
            weightsOf(it.value().at("weights"), "role " + r.id, r.weights, nullptr);
            for (const auto& [i, w] : r.weights) r.weightSum += w;
            if (r.weightSum <= 0) p.add("role " + r.id + " has no weights");
            if (!d.groups.count(r.group)) p.add("role " + r.id + ": unknown group " + r.group);
            d.roles[r.id] = r;
        }
        for (const auto& [gid, g] : d.groups) {
            for (const auto& r : g.roles) {
                if (!d.roles.count(r)) p.add("group " + gid + ": role " + r + " has no weights in 'roles'");
                else if (d.roles[r].group != gid) p.add("role " + r + " is listed under group " + gid + " but says group " + d.roles[r].group);
            }
            for (const auto& r : g.extraRoles)
                if (!d.roles.count(r)) p.add("group " + gid + ": extra role " + r + " is not defined");
        }
        d.sameGroupFloor = j.value("sameGroupFloor", 30);
        for (const auto& f : j.value("floors", Json::array())) {
            const std::string a = f[0], b = f[1];
            const int v = f[2];
            if (!d.roles.count(a) || !d.roles.count(b)) p.add("floor " + a + " / " + b + ": unknown role");
            d.floors[{a, b}] = v;
            d.floors[{b, a}] = v;
        }
    }

    // ---- personality.json
    {
        const Json j = dir.load("players/personality.json");
        d.personalityRollSd = j.value("rollSd", 2.6);
        d.freeTraitMean = j.value("freeTraitMean", 10.5);
        d.freeTraitSd = j.value("freeTraitSd", 3.4);
        d.personalityLabelThreshold = j.value("labelThreshold", 0.8);
        for (const auto& a : j.at("archetypes")) {
            PersonalityArchetypeDef pa;
            pa.name = get_str(a, "name", p);
            pa.weight = a.value("weight", 1.0);
            const Json prof = a.value("profile", Json::object());
            for (auto it = prof.begin(); it != prof.end(); ++it) {
                if (!d.traitIdx_.count(it.key())) { p.add("personality archetype " + pa.name + ": unknown trait " + it.key()); continue; }
                const double v = it.value().get<double>();
                if (v < 1 || v > 20) p.add("personality archetype " + pa.name + ": target must be 1–20");
                pa.profile[d.traitIdx_[it.key()]] = v;
            }
            d.personalityArchetypes.push_back(pa);
        }
    }

    // ---- preferences.json
    {
        const Json j = dir.load("players/preferences.json");
        auto read_list = [&](const char* listKey, std::vector<PreferenceDef>& out) {
            std::set<std::string> seen;
            for (const auto& x : j.at(listKey)) {
                PreferenceDef pd;
                pd.key = get_str(x, "key", p);
                pd.label = get_str(x, "label", p);
                pd.low = x.value("low", "");
                pd.high = x.value("high", "");
                if (!seen.insert(pd.key).second) p.add(std::string("preferences.") + listKey + ": duplicate key " + pd.key);
                for (const auto& v : x.at("directions")) pd.directions.push_back(v.get<int>());
                if (pd.directions.empty()) p.add("preference " + pd.key + ": no directions");
                if (x.contains("dirLabels"))
                    for (auto it = x["dirLabels"].begin(); it != x["dirLabels"].end(); ++it) pd.dirLabels[std::stoi(it.key())] = it.value().get<std::string>();
                if (pd.directions.size() > 1 && pd.dirLabels.size() != pd.directions.size()) p.add("preference " + pd.key + ": two-way preferences need dirLabels for each direction");
                if (x.contains("trait")) {
                    const std::string t = x["trait"];
                    if (!d.traitIdx_.count(t)) p.add("preference " + pd.key + ": unknown trait " + t);
                    else pd.trait = d.traitIdx_[t];
                }
                pd.onlyInternational = x.value("onlyInternational", false);
                out.push_back(pd);
            }
        };
        read_list("players", d.preferences);
        read_list("coaches", d.coachPreferences);
        const Json& g = j.at("generation");
        d.prefGen.bigMin = g.at("bigOnes")[0];
        d.prefGen.bigMax = g.at("bigOnes")[1];
        d.prefGen.bigMean = g.at("bigMean");
        d.prefGen.bigSd = g.at("bigSd");
        d.prefGen.lowMean = g.at("lowMean");
        d.prefGen.lowSd = g.at("lowSd");
        d.prefGen.traitPull = g.at("traitPull");
        if (d.prefGen.bigMin < 0 || d.prefGen.bigMax < d.prefGen.bigMin || d.prefGen.bigMax > static_cast<int>(d.coachPreferences.size()))
            p.add("preferences.generation.bigOnes must be a range that fits both lists");
        for (const auto& x : j.at("drift")) {
            PreferenceDrift dr;
            dr.key = get_str(x, "key", p);
            dr.perYear = get_num(x, "perYear", p);
            dr.fromAge = get_int(x, "fromAge", p);
            bool known = false;
            for (const auto& pd : d.preferences) known = known || pd.key == dr.key;
            if (!known) p.add("preferences.drift: unknown preference " + dr.key);
            d.prefDrift.push_back(dr);
        }
    }

    // ---- development-archetypes.json
    {
        const Json j = dir.load("players/development-archetypes.json");
        const char* areas[3] = {"physical", "technical", "mental"};
        for (const auto& x : j.at("archetypes")) {
            DevArchetypeDef da;
            da.name = get_str(x, "name", p);
            da.weight = x.value("weight", 1.0);
            double sum = 0;
            for (int a = 0; a < 3; ++a) {
                da.split[static_cast<std::size_t>(a)] = x.at("split").value(areas[a], 0.0);
                sum += da.split[static_cast<std::size_t>(a)];
                da.ageShift[static_cast<std::size_t>(a)] = {x.at("ageShift").at(areas[a])[0].get<int>(), x.at("ageShift").at(areas[a])[1].get<int>()};
                da.declineMultiplier[static_cast<std::size_t>(a)] = x.at("declineMultiplier").value(areas[a], 1.0);
            }
            if (std::fabs(sum - 100) > 0.5) p.add("development archetype " + da.name + ": split must add up to 100");
            for (auto& s : da.split) s /= 100.0;
            d.devArchetypes.push_back(da);
        }
    }

    // ---- prospect-types.json
    {
        const Json j = dir.load("players/prospect-types.json");
        for (const auto& x : j.at("profiles")) d.prospectProfiles.push_back(x.get<std::string>());
        for (const auto& x : j.at("types")) {
            ProspectTypeDef t;
            t.type = get_str(x, "type", p);
            t.profile = get_str(x, "profile", p);
            if (std::find(d.prospectProfiles.begin(), d.prospectProfiles.end(), t.profile) == d.prospectProfiles.end()) p.add("prospect type " + t.type + ": unknown profile " + t.profile);
            t.weight = x.value("weight", 1.0);
            t.overallShift = x.value("overallShift", 0.0);
            t.gapMean = x.at("potentialGap")[0];
            t.gapSd = x.at("potentialGap")[1];
            const char* areas[3] = {"physical", "technical", "mental"};
            for (int a = 0; a < 3; ++a) t.areaShift[static_cast<std::size_t>(a)] = x.at("areaShift").value(areas[a], 0.0);
            t.draftAgeMean = x.at("draftAge")[0];
            t.draftAgeSd = x.at("draftAge")[1];
            t.ageShift = x.value("ageShift", 0);
            for (const char* k : {"personality", "development"}) {
                const Json m = x.value(k, Json::object());
                for (auto it = m.begin(); it != m.end(); ++it) (std::string(k) == "personality" ? t.personality : t.development)[it.key()] = it.value().get<double>();
            }
            for (const auto& [name, mult] : t.personality) {
                bool found = false;
                for (const auto& pa : d.personalityArchetypes) found = found || pa.name == name;
                if (!found) p.add("prospect type " + t.type + ": unknown personality archetype " + name);
                (void)mult;
            }
            for (const auto& [name, mult] : t.development) {
                bool found = false;
                for (const auto& da : d.devArchetypes) found = found || da.name == name;
                if (!found) p.add("prospect type " + t.type + ": unknown development archetype " + name);
                (void)mult;
            }
            const Json fog = x.value("fog", Json::object());
            t.fogStartPct = fog.value("startPct", 0.0);
            t.fogPublicBias = fog.value("publicBias", 0.0);
            if (x.contains("proficiency")) { t.profMin = x["proficiency"][0]; t.profMax = x["proficiency"][1]; }
            t.smallSchool = x.value("smallSchool", false);
            t.international = x.value("international", false);
            t.spikeSpeed = x.value("spikeSpeed", false);
            t.bodySd = x.value("bodySd", 1.0);
            t.spikes = x.value("spikes", 0);
            d.prospectTypes.push_back(t);
        }
        for (const auto& prof : d.prospectProfiles) {
            bool any = false;
            for (const auto& t : d.prospectTypes) any = any || t.profile == prof;
            if (!any) p.add("prospect profile " + prof + " has no types");
        }
    }
    p.throw_if_any();
    return d;
}

int Player::rating_i(int idx) const { return clampi(roundi(ratings[static_cast<std::size_t>(idx)]), 0, 99); }

double role_overall(const PlayerDefs& d, const Player& p, const std::string& role)
{
    const RoleDef& r = d.role(role);
    auto it = p.proficiency.find(role);
    const double prof = (it == p.proficiency.end() ? d.floor(p.position, role) : it->second) / 100.0;
    double s = 0;
    for (const auto& [i, w] : r.weights) {
        double v = p.ratings[static_cast<std::size_t>(i)];
        if (d.proficiencyScaled[static_cast<std::size_t>(i)]) v *= prof;
        s += w * v;
    }
    return s / r.weightSum;
}

int derived_rating(const PlayerDefs&, const Player& p, const DerivedDef& def)
{
    double s = 0;
    for (int i : def.from) s += p.ratings[static_cast<std::size_t>(i)];
    return clampi(roundi(s / static_cast<double>(def.from.size())), 0, 99);
}

double area_score(const PlayerDefs& d, const Player& p, Area a)
{
    const std::string& role = p.bestRole.empty() ? p.position : p.bestRole;
    double s = 0, w = 0;
    for (const auto& [i, wt] : d.role(role).weights)
        if (d.ratings[static_cast<std::size_t>(i)].area == a) { s += wt * p.ratings[static_cast<std::size_t>(i)]; w += wt; }
    if (w > 0) return s / w;
    for (std::size_t i = 0; i < d.ratings.size(); ++i)
        if (d.ratings[i].area == a) { s += p.ratings[i]; w += 1; }
    return w > 0 ? s / w : 0;
}

std::string derive_archetype_from(const PlayerDefs& d, const std::string& group, const std::vector<double>& ratings, const std::vector<int>& tendencies)
{
    const GroupDef& g = d.group(group);
    // Mean over every key any archetype of the group uses: archetypes compare relative strengths.
    double sum = 0;
    int n = 0;
    std::set<int> rk, tk;
    for (const auto& a : g.archetypes) {
        for (const auto& [i, w] : a.ratingWeights) rk.insert(i);
        for (const auto& [i, w] : a.tendencyWeights) tk.insert(i);
    }
    for (int i : rk) { sum += ratings[static_cast<std::size_t>(i)]; ++n; }
    for (int i : tk) { sum += tendencies[static_cast<std::size_t>(i)]; ++n; }
    const double mean = n ? sum / n : 50.0;
    std::string best;
    double bestScore = -1e300;
    for (const auto& a : g.archetypes) {
        double s = 0, w = 0;
        for (const auto& [i, wt] : a.ratingWeights) { s += wt * (ratings[static_cast<std::size_t>(i)] - mean); w += std::fabs(wt); }
        for (const auto& [i, wt] : a.tendencyWeights) { s += wt * (tendencies[static_cast<std::size_t>(i)] - mean); w += std::fabs(wt); }
        const double score = w > 0 ? s / w : 0;
        if (score > bestScore) { bestScore = score; best = a.name; }
    }
    return best;
}

std::string derive_archetype(const PlayerDefs& d, const Player& p)
{
    return derive_archetype_from(d, p.group, p.ratings, p.tendencies);
}

std::string derive_personality(const PlayerDefs& d, const std::vector<int>& traits)
{
    std::string best = "Steady";
    double bestClose = -1;
    for (const auto& a : d.personalityArchetypes) {
        if (a.profile.empty()) continue;
        double close = 0;
        // closeness per trait, relative to how far the target sits from a neutral 10.5: an average
        // player is close to no profile, an extreme one only to profiles that share his extremes.
        for (const auto& [i, target] : a.profile)
            close += clampd(1.0 - std::fabs(traits[static_cast<std::size_t>(i)] - target) / std::max(std::fabs(target - 10.5), 3.0), 0.0, 1.0);
        close /= static_cast<double>(a.profile.size());
        if (close > bestClose) { bestClose = close; best = a.name; }
    }
    return bestClose >= d.personalityLabelThreshold ? best : "Steady";
}

void refresh(const PlayerDefs& d, Player& p)
{
    p.roleOverall.clear();
    std::string best;
    int bestV = -1;
    for (const auto& role : d.graded_roles(p.group)) {
        const int v = clampi(roundi(role_overall(d, p, role)), 0, 99);
        p.roleOverall[role] = v;
    }
    // Headline overall = best of the group's own roles (extra roles like returner are shown, not headline).
    for (const auto& role : d.group(p.group).roles) {
        const int v = p.roleOverall[role];
        if (v > bestV) { bestV = v; best = role; }
    }
    p.bestRole = best;
    p.overall = bestV;
    p.archetype = derive_archetype(d, p);
    p.personalityArchetype = derive_personality(d, p.personality);
}

std::vector<Preference> roll_preferences(const std::vector<PreferenceDef>& defs, const PreferenceGeneration& g,
                                         const std::vector<int>& personality, bool international, Rng& rng)
{
    std::vector<Preference> out;
    // which ones matter a lot: weighted by the driving trait
    const int big = rng.range(g.bigMin, g.bigMax);
    std::vector<int> left;
    for (int i = 0; i < static_cast<int>(defs.size()); ++i)
        if (!defs[static_cast<std::size_t>(i)].onlyInternational || international) left.push_back(i);
    std::set<int> bigSet;
    for (int n = 0; n < big && !left.empty(); ++n) {
        std::vector<double> w;
        for (int i : left) {
            const auto& pd = defs[static_cast<std::size_t>(i)];
            double x = 1.0;
            if (pd.trait >= 0 && !personality.empty()) x = std::max(0.15, 1.0 + (personality[static_cast<std::size_t>(pd.trait)] - 10.5) * g.traitPull);
            w.push_back(x);
        }
        const int k = rng.weighted(w);
        bigSet.insert(left[static_cast<std::size_t>(k)]);
        left.erase(left.begin() + k);
    }
    for (int i = 0; i < static_cast<int>(defs.size()); ++i) {
        const auto& pd = defs[static_cast<std::size_t>(i)];
        Preference pr;
        pr.key = pd.key;
        pr.direction = pd.directions.size() == 1 ? pd.directions[0] : rng.pick(pd.directions);
        if (pd.onlyInternational && !international) pr.raw = 1;
        else if (bigSet.count(i)) pr.raw = clampd(rng.gauss(g.bigMean, g.bigSd), 12, 20);
        else pr.raw = clampd(rng.gauss(g.lowMean, g.lowSd), 1, 11);
        pr.importance = clampi(roundi(pr.raw), 1, 20);
        out.push_back(pr);
    }
    return out;
}

void drift_preferences(const PlayerDefs& d, std::vector<Preference>& prefs, int age)
{
    for (auto& pr : prefs)
        for (const auto& dr : d.prefDrift)
            if (dr.key == pr.key && age > dr.fromAge) {
                pr.raw = clampd(pr.raw + dr.perYear, 1, 20);
                pr.importance = clampi(roundi(pr.raw), 1, 20);
            }
}

std::string preference_label(const std::vector<PreferenceDef>& defs, const Preference& p)
{
    for (const auto& pd : defs)
        if (pd.key == p.key) {
            auto it = pd.dirLabels.find(p.direction);
            return it == pd.dirLabels.end() ? pd.label : pd.label + ": " + it->second;
        }
    return p.key;
}

double draft_value(const PlayerDefs& d, const std::string& group, double overall, double potential)
{
    return 0.6 * overall + 0.4 * potential + d.group(group).draftValueShift;
}

DraftRole draft_role(const PlayerDefs& d, const Player& p)
{
    const GroupDef& g = d.group(p.group);
    std::vector<double> grade;
    double top = -1;
    for (const auto& r : g.roles) { grade.push_back(role_overall(d, p, r)); top = std::max(top, grade.back()); }
    DraftRole best;
    double bestAdj = -1e9;
    for (std::size_t i = 0; i < g.roles.size(); ++i) {
        const double adj = 0.6 * (grade[i] - top) + g.role_shift(g.roles[i]);
        if (adj > bestAdj + 1e-9) { bestAdj = adj; best.role = g.roles[i]; best.roleShift = g.role_shift(g.roles[i]); }
    }
    best.adj = g.roles.empty() ? 0.0 : bestAdj;
    best.shift = g.draftValueShift + best.roleShift;
    return best;
}

double draft_value(const PlayerDefs& d, const Player& p, double overall, double potential)
{
    return draft_value(d, p.group, overall, potential) + draft_role(d, p).adj;
}

std::uint64_t truth_hash(const std::vector<Player>& players)
{
    std::uint64_t h = Rng::hash("truth");
    auto add = [&](const void* data, std::size_t n) {
        const auto* b = static_cast<const unsigned char*>(data);
        for (std::size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 0x100000001b3ULL;
    };
    auto adds = [&](const std::string& s) { add(s.data(), s.size()); };
    for (const auto& p : players) {
        adds(p.id); adds(p.teamId); adds(p.group); adds(p.position); adds(p.devArchetype); adds(p.prospectType);
        add(&p.age, sizeof p.age);
        for (double r : p.ratings) add(&r, sizeof r);
        for (int v : p.hidden) add(&v, sizeof v);
        for (int v : p.tendencies) add(&v, sizeof v);
        for (int v : p.personality) add(&v, sizeof v);
        for (const auto& [k, v] : p.proficiency) { adds(k); add(&v, sizeof v); }
        for (const auto& a : p.ages) { add(&a.peak, sizeof a.peak); add(&a.end, sizeof a.end); }
        add(&p.body.heightIn, sizeof p.body.heightIn);
        add(&p.body.weightLb, sizeof p.body.weightLb);
    }
    return h;
}

} // namespace fmgmt
