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

const char* column_name(int c)
{
    switch (c) {
    case ColSize: return "size";
    case ColSpeed: return "speed";
    case ColTechnical: return "technical";
    case ColMental: return "mental";
    default: return "outside";
    }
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

std::string PlayerDefs::body_group(const std::string& group, const std::string& role) const
{
    if (const auto it = roleBody.find(role); it != roleBody.end()) return it->second;
    if (bodies.count(group)) return group;
    if (group == "OL") return "Guard/center"; // an OL man made at no OL role
    return bodies.count("ST") ? "ST" : bodies.begin()->first;
}

const BodyDef& PlayerDefs::body(const std::string& bodyGroup) const
{
    const auto it = bodies.find(bodyGroup);
    if (it == bodies.end()) throw DataError("unknown body group '" + bodyGroup + "'");
    return it->second;
}

const RollDef* PlayerDefs::roll(int rating, const std::string& bodyGroup) const
{
    const auto it = physRolls.find(rating);
    if (it == physRolls.end()) return nullptr;
    const auto b = it->second.by.find(bodyGroup);
    return b == it->second.by.end() ? nullptr : &b->second;
}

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
                RatingDef rd{get_str(r, "key", p), get_str(r, "label", p), gid, glabel, area, area == Area::Mental ? ColMental : ColTechnical};
                if (d.ratingIdx_.count(rd.key)) p.add("rating '" + rd.key + "' defined twice");
                d.ratingIdx_[rd.key] = static_cast<int>(d.ratings.size());
                d.ratings.push_back(rd);
            }
        }
        // growth columns: size and speed are listed; the rest follow their area (technical / mental)
        const Json cols = j.value("columns", Json::object());
        for (const auto& [key, col] : std::vector<std::pair<const char*, int>>{{"size", ColSize}, {"speed", ColSpeed}, {"outside", ColOutside}})
            for (const auto& k : cols.value(key, Json::array())) {
                auto it = d.ratingIdx_.find(k.get<std::string>());
                if (it == d.ratingIdx_.end()) p.add(std::string("columns.") + key + ": unknown rating " + k.get<std::string>());
                else d.ratings[static_cast<std::size_t>(it->second)].column = col;
            }
        for (const auto& rd : d.ratings)
            if (rd.area == Area::Physical && !hard_column(rd.column)) p.add("rating " + rd.key + " is physical but in no physical column (size / speed)");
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
        for (const char* need : {"learning", "recovery", "injury_proneness", "clutch", "consistency", "adaptability", "dirtiness"})
            if (!d.hiddenIdx_.count(need)) p.add(std::string("hidden traits must include '") + need + "'");
        for (const auto& x : j.at("tendencies")) {
            TendencyDef td{get_str(x, "key", p), get_str(x, "label", p), get_str(x, "low", p), get_str(x, "high", p), x.value("coach", false)};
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
            // the four columns from the three areas: speed and movement follow the physical ages, size and strength
            // hold a year longer (progression.md section 6: "size and strength hold a little longer")
            auto columns = [](const std::array<std::array<int, 2>, 3>& a) {
                std::array<std::array<int, 2>, kColumns> c{};
                c[ColSpeed] = a[0];
                c[ColSize] = {a[0][0] + 1, a[0][1] + 1};
                c[ColTechnical] = a[1];
                c[ColMental] = a[2];
                return c;
            };
            g.colAges = columns(g.areaAges);
            if (x.contains("roleAges"))
                for (auto ra = x.at("roleAges").begin(); ra != x.at("roleAges").end(); ++ra) {
                    GroupDef::RoleAges r;
                    std::array<std::array<int, 2>, 3> aa3{};
                    for (int a = 0; a < 3; ++a) {
                        const Json& aa = ra.value().at("areaAges").at(areas[a]);
                        aa3[static_cast<std::size_t>(a)] = {aa[0].get<int>(), aa[1].get<int>()};
                    }
                    r.colAges = columns(aa3);
                    r.cliff = {ra.value().at("cliff")[0].get<int>(), ra.value().at("cliff")[1].get<int>()};
                    g.roleAges[ra.key()] = r;
                }
            // body and physical centres: from person-rolls.json (#184), below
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

    // ---- person-rolls.json (#184; person-bible Part 12)
    {
        const Json j = dir.load("players/person-rolls.json");
        auto curve = [&](const Json& a, const std::string& where) {
            BodyCurve c;
            if (!a.is_array() || a.size() != 4) { p.add(where + ": [average, spread, low, high]"); return c; }
            c = {a[0].get<double>(), a[1].get<double>(), a[2].get<double>(), a[3].get<double>()};
            if (c.sd <= 0 || c.lo > c.mean || c.hi < c.mean) p.add(where + ": spread > 0 and low <= average <= high");
            return c;
        };
        for (auto it = j.at("body").begin(); it != j.at("body").end(); ++it) {
            const std::string w = "body." + it.key();
            d.bodies[it.key()] = {curve(it.value().at("height"), w + ".height"), curve(it.value().at("weight"), w + ".weight"),
                                  curve(it.value().at("arm"), w + ".arm"), curve(it.value().at("hand"), w + ".hand")};
        }
        for (auto it = j.at("roleBody").begin(); it != j.at("roleBody").end(); ++it) {
            if (!d.bodies.count(it.value().get<std::string>())) p.add("roleBody." + it.key() + ": unknown body group");
            d.roleBody[it.key()] = it.value().get<std::string>();
        }
        if (!d.bodies.count("Staff")) p.add("body: no Staff curve");
        for (const auto& gid : d.groupOrder)
            if (!d.bodies.count(gid) && gid != "OL") p.add("body: no curve for group " + gid);
        d.leftHanded = j.value("leftHanded", 0.1);
        for (auto it = j.at("ratings").begin(); it != j.at("ratings").end(); ++it) {
            auto ri = d.ratingIdx_.find(it.key());
            if (ri == d.ratingIdx_.end()) { p.add("ratings: unknown rating " + it.key()); continue; }
            PhysRoll pr;
            pr.per10lb = it.value().value("per10lb", 0.0);
            pr.perInch = it.value().value("perInch", 0.0);
            const bool from99 = it.value().value("spreadFrom99", false);
            const Json lim = it.value().value("limits", Json::object());
            for (auto b = it.value().at("by").begin(); b != it.value().at("by").end(); ++b) {
                const Json& a = b.value();
                RollDef r;
                r.typical = a[0]; r.elite = a[1]; r.ceiling = a[2];
                r.spread = a.size() > 3 ? a[3].get<double>() : from99 ? (99.0 - r.typical) / 3.09 : (r.elite - r.typical) / 1.96;
                if (lim.contains(b.key())) { r.lo = lim.at(b.key())[0]; r.hi = lim.at(b.key())[1]; }
                if (!d.bodies.count(b.key())) p.add("ratings." + it.key() + ": unknown body group " + b.key());
                if (r.spread <= 0) p.add("ratings." + it.key() + "." + b.key() + ": spread must be > 0");
                pr.by[b.key()] = r;
            }
            d.physRolls[ri->second] = pr;
        }
        auto links = [&](const char* key, std::map<int, double>& out) {
            for (auto it = j.at(key).begin(); it != j.at(key).end(); ++it) {
                auto ri = d.ratingIdx_.find(it.key());
                if (ri == d.ratingIdx_.end()) p.add(std::string(key) + ": unknown rating " + it.key());
                else out[ri->second] = it.value().get<double>();
            }
        };
        links("perHandInch", d.perHandInch);
        links("perArmInch", d.perArmInch);
        d.drills = j.at("drills");
        for (std::size_t i = 0; i < d.ratings.size(); ++i)
            if (d.ratings[i].area == Area::Physical && !d.physRolls.count(static_cast<int>(i))) p.add("rating " + d.ratings[i].key + " is physical but has no roll");
        // the groups' body and physical centres (a group's average man; OL: between tackles and guard/centers)
        for (auto& [gid, g] : d.groups) {
            std::vector<std::string> bgs;
            if (d.bodies.count(gid)) bgs.push_back(gid);
            else for (const auto& [role, bg] : d.roleBody) if (std::find(bgs.begin(), bgs.end(), bg) == bgs.end()) bgs.push_back(bg);
            if (bgs.empty()) continue;
            g.heightMean = g.heightSd = g.weightMean = g.weightSd = g.armMean = g.armSd = g.handMean = g.handSd = 0;
            for (const auto& bg : bgs) {
                const BodyDef& b = d.bodies.at(bg);
                const double n = static_cast<double>(bgs.size());
                g.heightMean += b.height.mean / n; g.heightSd += b.height.sd / n; g.weightMean += b.weight.mean / n; g.weightSd += b.weight.sd / n;
                g.armMean += b.arm.mean / n; g.armSd += b.arm.sd / n; g.handMean += b.hand.mean / n; g.handSd += b.hand.sd / n;
                for (const auto& [ri, pr] : d.physRolls)
                    if (const auto r = pr.by.find(bg); r != pr.by.end() && d.ratings[static_cast<std::size_t>(ri)].area == Area::Physical) g.physical[ri] += r->second.typical / n;
            }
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

double role_potential(const PlayerDefs& d, const Player& p, const std::string& role)
{
    if (p.pot.size() != p.ratings.size()) return role_overall(d, p, role);
    const RoleDef& r = d.role(role);
    auto it = p.proficiency.find(role);
    const double prof = (it == p.proficiency.end() ? d.floor(p.position, role) : it->second) / 100.0;
    double s = 0;
    for (const auto& [i, w] : r.weights) {
        double v = std::max(p.pot[static_cast<std::size_t>(i)], p.ratings[static_cast<std::size_t>(i)]);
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
    p.overallPotential = best.empty() ? bestV : std::max(bestV, clampi(roundi(role_potential(d, p, best)), 0, 99));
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
        adds(p.id); adds(p.teamId); adds(p.group); adds(p.position);
        add(&p.age, sizeof p.age);
        for (double r : p.ratings) add(&r, sizeof r);
        for (double r : p.pot) add(&r, sizeof r);
        add(&p.room, sizeof p.room);
        add(&p.dials, sizeof p.dials);
        for (int v : p.hidden) add(&v, sizeof v);
        for (int v : p.tendencies) add(&v, sizeof v);
        for (int v : p.personality) add(&v, sizeof v);
        for (const auto& [k, v] : p.proficiency) { adds(k); add(&v, sizeof v); }
        for (const auto& a : p.colAges) { add(&a.peak, sizeof a.peak); add(&a.end, sizeof a.end); }
        add(&p.body.heightIn, sizeof p.body.heightIn);
        add(&p.body.weightLb, sizeof p.body.weightLb);
    }
    return h;
}

} // namespace fmgmt
