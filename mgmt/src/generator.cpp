#include "footballmgmt/generator.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace fmgmt {

namespace {

std::vector<std::string> strings(const Json& a)
{
    std::vector<std::string> out;
    for (const auto& x : a) out.push_back(x.get<std::string>());
    return out;
}

void triple(const Json& a, double out[3])
{
    for (int i = 0; i < 3; ++i) out[i] = a.at(static_cast<std::size_t>(i)).get<double>();
}

} // namespace

std::map<std::string, int> allocate(const std::map<std::string, double>& weights, int n)
{
    double total = 0;
    for (const auto& [k, w] : weights) total += w;
    std::map<std::string, int> out;
    std::vector<std::pair<double, std::string>> rem;
    int used = 0;
    for (const auto& [k, w] : weights) {
        const double exact = total > 0 ? n * w / total : 0;
        out[k] = static_cast<int>(std::floor(exact));
        used += out[k];
        rem.push_back({exact - std::floor(exact), k});
    }
    std::stable_sort(rem.begin(), rem.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    for (std::size_t i = 0; used < n && i < rem.size(); ++i, ++used) out[rem[i].second]++;
    return out;
}

GeneratorData load_generator_data(const DataDir& dir, const PlayerDefs& d)
{
    GeneratorData g;
    Problems p("player generator data");
    {
        const Json j = dir.load("players/names/names.json");
        g.first = strings(j.at("first"));
        g.last = strings(j.at("last"));
        const Json pools = j.at("international");
        for (auto it = pools.begin(); it != pools.end(); ++it) g.pools[it.key()] = {strings(it.value().at("first")), strings(it.value().at("last"))};
        if (g.first.size() < 50 || g.last.size() < 100) p.add("names.json: name lists are too short");
    }
    {
        const Json j = dir.load("players/names/blocklist.json");
        for (const auto& n : j.at("fullNames")) g.blocklist.insert(n.get<std::string>());
        for (const auto& x : j.at("surnamePosition"))
            for (const auto& gr : x.at("groups")) g.surnamePosition[x.at("last").get<std::string>()].insert(gr.get<std::string>());
    }
    {
        const Json j = dir.load("players/names/hometowns.json");
        g.europeGrowthPerDecade = j.value("europeGrowthPerDecade", 0.25);
        g.europeGrowthFrom = j.value("europeGrowthFrom", 2020);
        for (const auto& s : j.at("us")) {
            const auto towns = strings(s.at("towns"));
            const double w = s.at("weight").get<double>() / static_cast<double>(towns.size());
            for (const auto& t : towns) g.usTowns.push_back({t + ", " + s.at("state").get<std::string>(), "USA", "", w, false, false});
        }
        for (const auto& x : j.at("international")) {
            Hometown h{x.at("place"), x.at("country"), x.at("pool"), x.at("weight").get<double>(), x.value("europe", false), true};
            if (!g.pools.count(h.pool)) p.add("hometowns.json: " + h.place + " uses unknown name pool " + h.pool);
            g.intlTowns.push_back(h);
        }
    }
    {
        const Json j = dir.load("players/names/colleges.json");
        const Json ps = j.at("prestigeStartPct");
        for (auto it = ps.begin(); it != ps.end(); ++it) g.prestigeStartPct[it.key()] = it.value().get<int>();
        for (const auto& c : j.at("conferences"))
            for (const auto& x : c.at("colleges")) {
                College col{x[0].get<std::string>(), c.at("name").get<std::string>(), x[1].get<std::string>()};
                if (!g.prestigeStartPct.count(col.prestige)) p.add("colleges.json: " + col.name + " has unknown prestige " + col.prestige);
                g.colleges[col.prestige].push_back(col);
            }
        for (const auto& x : j.at("small")) g.colleges["Small"].push_back({x.get<std::string>(), "Small school", "Small"});
        g.internationalPathway = j.value("internationalPathway", "International pathway");
    }
    {
        const Json j = dir.load("players/generator.json");
        const Json rs = j.at("rosterShape");
        int total = 0;
        for (auto it = rs.begin(); it != rs.end(); ++it) {
            if (!d.groups.count(it.key())) p.add("generator.json rosterShape: unknown group " + it.key());
            g.rosterShape[it.key()] = it.value().get<int>();
            total += it.value().get<int>();
        }
        if (total != 53) p.add("generator.json rosterShape adds up to " + std::to_string(total) + ", not 53");
        const Json st = j.at("starters");
        for (auto it = st.begin(); it != st.end(); ++it) g.starters[it.key()] = it.value().get<int>();
        g.specialistRoles = strings(j.at("specialistRoles"));
        const Json dr = j.at("depthRoles");
        for (auto it = dr.begin(); it != dr.end(); ++it) {
            g.depthRoles[it.key()] = strings(it.value());
            for (const auto& r : g.depthRoles[it.key()])
                if (!d.roles.count(r)) p.add("generator.json depthRoles: unknown role " + r);
        }
        const Json t = j.at("talent");
        g.starterMean = t.at("starterMean"); g.starterSd = t.at("starterSd");
        g.backupMean = t.at("backupMean"); g.backupSd = t.at("backupSd");
        g.depthMean = t.at("depthMean"); g.depthSd = t.at("depthSd");
        g.teamQualitySd = t.at("teamQualitySd");
        g.practiceSquadMean = t.at("practiceSquadMean"); g.practiceSquadSd = t.at("practiceSquadSd");
        g.practiceSquadSize = j.at("practiceSquadSize");
        triple(j.at("starterAge"), g.starterAge);
        triple(j.at("backupAge"), g.backupAge);
        triple(j.at("practiceSquadAge"), g.psAge);
        for (const auto& x : j.value("rosterAgeShares", Json::array())) g.rosterAgeShares.push_back({x[0].get<int>(), x[1].get<double>()});
        if (j.contains("rosterAgeShift")) {
            g.starterAgeShift = j.at("rosterAgeShift").value("starter", 1.0);
            g.depthAgeShift = j.at("rosterAgeShift").value("depth", -1.0);
        }
        if (j.contains("veteranPreAge")) {
            g.preAgeFrom = j.at("veteranPreAge").value("fromAge", 0);
            g.preAgeSnapShare = j.at("veteranPreAge").value("snapShare", 0.7);
        }
        const Json gas = j.value("groupAgeShift", Json::object());
        for (auto it = gas.begin(); it != gas.end(); ++it) g.groupAgeShift[it.key()] = it.value().get<double>();
        g.physicalPerTalent = j.at("physicalPerTalent"); g.physicalSd = j.at("physicalSd");
        g.relevantSd = j.at("relevantSd"); g.irrelevantMean = j.at("irrelevantMean"); g.irrelevantSd = j.at("irrelevantSd");
        g.mentalBase = j.at("mentalBase"); g.mentalPerTalent = j.at("mentalPerTalent"); g.mentalSd = j.at("mentalSd");
        g.hiddenMean = j.at("hiddenMean"); g.hiddenSd = j.at("hiddenSd"); g.tendencySd = j.at("tendencySd");
        for (const auto& l : j.at("tendencyLinks")) {
            TendencyLink tl;
            try {
                tl.tendency = d.tendency(l.at("tendency"));
                tl.rating = d.rating(l.at("rating"));
            } catch (const DataError& e) {
                p.add(std::string("generator.json tendencyLinks: ") + e.what());
                continue;
            }
            tl.pivot = l.at("pivot");
            tl.factor = l.at("factor");
            for (const auto& gr : l.at("groups")) tl.groups.insert(gr.get<std::string>());
            g.tendencyLinks.push_back(tl);
        }
        for (const auto& l : j.at("ratingLinks")) {
            RatingLink rl;
            try {
                rl.rating = d.rating(l.at("rating"));
                const std::string src = l.at("source");
                if (src.rfind("body:", 0) == 0) {
                    rl.sourceBody = src.substr(5);
                    if (rl.sourceBody != "arm") p.add("generator.json ratingLinks: body source must be body:arm");
                } else {
                    rl.source = d.rating(src);
                }
            } catch (const DataError& e) {
                p.add(std::string("generator.json ratingLinks: ") + e.what());
                continue;
            }
            rl.pivot = l.at("pivot");
            rl.factor = l.at("factor");
            for (const auto& gr : l.at("groups")) rl.groups.insert(gr.get<std::string>());
            g.ratingLinks.push_back(rl);
        }
        g.veteranGapPerYear = j.at("veteranGapPerYear");
        g.veteranGapSd = j.at("veteranGapSd");
        const Json dc = j.at("draftClass");
        g.classSizePerTeam = dc.at("sizePerTeam"); g.classTop = dc.at("topOverall"); g.classBottom = dc.at("bottomOverall");
        g.classCurve = dc.at("curve"); g.classNoise = dc.at("overallNoise");
        g.classMaxOverall = dc.at("maxOverall"); g.classMaxPotential = dc.at("maxPotential"); g.classMinPotential = dc.at("minPotential");
        if (j.contains("classStrength")) {
            const Json& cs = j.at("classStrength");
            g.strengthEnabled = cs.value("enabled", true);
            g.strengthTopShare = cs.at("topShare");
            double sum = 0;
            for (const auto& l : cs.at("levels")) {
                g.strengthLevels.push_back({l.at("id"), l.at("chance"), l.at("countMult"), l.at("shift"), l.at("potShift")});
                sum += g.strengthLevels.back().chance;
            }
            if (sum < 0.99 || sum > 1.01) p.add("generator.json classStrength.levels: chances must sum to 1");
            sum = 0;
            for (const auto& l : cs.at("classLevels")) {
                g.classLevels.push_back({l.at("id"), l.at("chance"), 1.0, l.at("shift"), 0.0});
                sum += g.classLevels.back().chance;
            }
            if (sum < 0.99 || sum > 1.01) p.add("generator.json classStrength.classLevels: chances must sum to 1");
        }
        g.rookieGapBase = dc.value("rookieGapBase", 6.0);
        g.baseInternationalChance = dc.at("baseInternationalChance");
        const Json gs = dc.at("groupShares");
        for (auto it = gs.begin(); it != gs.end(); ++it) g.classGroupShares[it.key()] = it.value().get<double>();
        const Json gr = j.at("classGuardrails");
        g.minProfileShare = gr.at("minProfileShare"); g.maxTypeShare = gr.at("maxTypeShare");
        g.top32Min = gr.at("top32Mean")[0]; g.top32Max = gr.at("top32Mean")[1];
        g.highPotentialAt = gr.at("highPotential").at("atLeast");
        g.highPotentialMin = gr.at("highPotential").at("count")[0]; g.highPotentialMax = gr.at("highPotential").at("count")[1];
        g.intlShareMin = gr.at("internationalShare")[0]; g.intlShareMax = gr.at("internationalShare")[1];
        const Json cp = j.at("collegePrestige");
        for (auto it = cp.at("top").begin(); it != cp.at("top").end(); ++it) g.collegeTop[it.key()] = it.value().get<double>();
        for (auto it = cp.at("low").begin(); it != cp.at("low").end(); ++it) g.collegeLow[it.key()] = it.value().get<double>();
        g.internationalPathwayChance = j.at("internationalPathwayChance");
    }
    p.throw_if_any();
    return g;
}

std::string PlayerGenerator::pick_type(Rng& rng) const
{
    std::vector<double> w;
    for (const auto& t : D_.prospectTypes) w.push_back(t.weight);
    return D_.prospectTypes[static_cast<std::size_t>(rng.weighted(w))].type;
}

void PlayerGenerator::identity(Player& p, const PlayerSpec& spec, const ProspectTypeDef& t, Rng& rng)
{
    const bool intl = t.international || spec.forceInternational || rng.chance(G_.baseInternationalChance);
    const std::vector<std::string>* first = &G_.first;
    const std::vector<std::string>* last = &G_.last;
    if (intl) {
        std::vector<double> w;
        const double growth = 1.0 + G_.europeGrowthPerDecade * std::max(0, spec.season - G_.europeGrowthFrom) / 10.0;
        for (const auto& h : G_.intlTowns) w.push_back(h.weight * (h.europe ? growth : 1.0));
        const Hometown& h = G_.intlTowns[static_cast<std::size_t>(rng.weighted(w))];
        p.hometown = h.place;
        p.country = h.country;
        p.international = true;
        const auto& pool = G_.pools.at(h.pool);
        // Canadians and some others often carry North American names too
        if (!rng.chance(0.35)) { first = &pool.first; last = &pool.second; }
    } else {
        std::vector<double> w;
        for (const auto& h : G_.usTowns) w.push_back(h.weight);
        const Hometown& h = G_.usTowns[static_cast<std::size_t>(rng.weighted(w))];
        p.hometown = h.place;
        p.country = "USA";
    }
    for (int tries = 0; tries < 50; ++tries) {
        p.first = rng.pick(*first);
        p.last = rng.pick(*last);
        if (G_.blocklist.count(p.first + " " + p.last)) continue;
        auto sp = G_.surnamePosition.find(p.last); // famous real surname at the same position
        if (sp != G_.surnamePosition.end() && sp->second.count(p.group)) continue;
        break;
    }
    // college
    if (p.international && rng.chance(G_.internationalPathwayChance)) {
        p.college = G_.internationalPathway;
        return;
    }
    std::string prestige = "Small";
    if (!t.smallSchool) {
        const double x = clampd((spec.targetOverall - 45.0) / 30.0, 0, 1);
        std::vector<std::string> names;
        std::vector<double> w;
        for (const auto& [k, top] : G_.collegeTop) {
            names.push_back(k);
            const double low = G_.collegeLow.count(k) ? G_.collegeLow.at(k) : 0.0;
            w.push_back(low * (1 - x) + top * x);
        }
        prestige = names[static_cast<std::size_t>(rng.weighted(w))];
    }
    const auto& list = G_.colleges.at(prestige);
    p.college = rng.pick(list).name;
    p.smallSchool = prestige == "Small";
}

Player PlayerGenerator::make(const PlayerSpec& spec, Rng& rng)
{
    Player p;
    char buf[16];
    std::snprintf(buf, sizeof buf, "P%05d", next_id++);
    p.id = buf;
    p.group = spec.group;
    const GroupDef& gd = D_.group(spec.group);
    p.position = spec.role.empty() ? (G_.depthRoles.count(spec.group) ? G_.depthRoles.at(spec.group).front() : gd.roles.front()) : spec.role;
    p.age = spec.age;
    p.status = spec.status;
    p.teamId = spec.teamId;
    const bool prospect = spec.status == Status::DraftProspect;

    p.prospectType = spec.prospectType.empty() ? pick_type(rng) : spec.prospectType;
    const ProspectTypeDef& T = D_.prospect_type(p.prospectType);
    p.prospectProfile = T.profile;

    // development archetype (nudged by the prospect type)
    {
        std::vector<double> w;
        for (const auto& a : D_.devArchetypes) w.push_back(a.weight * (T.development.count(a.name) ? T.development.at(a.name) : 1.0));
        p.devArchetype = D_.devArchetypes[static_cast<std::size_t>(rng.weighted(w))].name;
    }
    const DevArchetypeDef& DA = D_.dev_archetype(p.devArchetype);
    const auto roleIt = gd.roleAges.find(p.position);
    for (int a = 0; a < 3; ++a) {
        const auto& base = roleIt != gd.roleAges.end() ? roleIt->second.areaAges[static_cast<std::size_t>(a)] : gd.areaAges[static_cast<std::size_t>(a)];
        auto& ag = p.ages[static_cast<std::size_t>(a)];
        ag.peak = base[0] + roundi(rng.gauss(0, 0.9)) + DA.ageShift[static_cast<std::size_t>(a)][0] + T.ageShift;
        ag.end = base[1] + roundi(rng.gauss(0, 0.9)) + DA.ageShift[static_cast<std::size_t>(a)][1] + T.ageShift;
        if (ag.end < ag.peak + 2) ag.end = ag.peak + 2;
    }
    // the cliff (MG22A): a random age in the group's (or role's) range, +/- a little, moved by his
    // development archetype's late shift; never before his physical peak end
    {
        const auto& cr = roleIt != gd.roleAges.end() ? roleIt->second.cliff : gd.cliff;
        const int archShift = roundi((DA.ageShift[1][1] + DA.ageShift[2][1]) / 2.0);
        p.cliffAge = std::max(p.ages[0].end + 1, rng.range(cr[0], cr[1]) + roundi(rng.gauss(0, 0.8)) + archShift);
    }

    // body
    {
        const double shift = T.bodySd > 1.0 ? (T.bodySd - 1.0) * 2.0 : 0.0; // size prospects are bigger
        p.body.heightIn = clampi(roundi(rng.gauss(gd.heightMean + shift * gd.heightSd, gd.heightSd)), 64, 82);
        const double hz = (p.body.heightIn - gd.heightMean) / gd.heightSd;
        p.body.weightLb = clampi(roundi(rng.gauss(gd.weightMean + (0.5 * hz + shift) * gd.weightSd, gd.weightSd * 0.85)), 155, 385);
        p.body.armIn = round1(clampd(rng.gauss(gd.armMean + 0.5 * hz * gd.armSd, gd.armSd * 0.85), 28, 38));
        p.body.handIn = round1(clampd(rng.gauss(gd.handMean + 0.3 * hz * gd.handSd, gd.handSd), 8, 11.5));
    }

    // ratings around the target
    const double T0 = spec.targetOverall;
    const RoleDef& role = D_.role(p.position);
    std::vector<double> roleW(D_.ratings.size(), 0), groupW(D_.ratings.size(), 0);
    for (const auto& [i, w] : role.weights) roleW[static_cast<std::size_t>(i)] = w / 5.0;
    for (const auto& r : D_.graded_roles(p.group))
        for (const auto& [i, w] : D_.role(r).weights) groupW[static_cast<std::size_t>(i)] = std::max(groupW[static_cast<std::size_t>(i)], w / 5.0 * (r == p.position ? 1.0 : 0.8));
    p.ratings.assign(D_.ratings.size(), 0);
    const auto& ages = p.ages;
    for (std::size_t i = 0; i < D_.ratings.size(); ++i) {
        const RatingDef& rd = D_.ratings[i];
        const double rel = 0.7 * roleW[i] + 0.3 * groupW[i];
        double mean, sd;
        if (rd.area == Area::Physical) {
            mean = (gd.physical.count(static_cast<int>(i)) ? gd.physical.at(static_cast<int>(i)) : 60.0) + (T0 - 75) * G_.physicalPerTalent;
            sd = G_.physicalSd;
            if (p.age > ages[0].end) mean -= (p.age - ages[0].end) * 1.2;
        } else if (rd.area == Area::Mental) {
            mean = G_.mentalBase + (T0 - 50) * G_.mentalPerTalent;
            if (rel > 0) mean += rel * (T0 + 2 - mean) * 0.6;
            mean += std::min(std::max(p.age - 22, 0), 8) * 0.8;
            sd = G_.mentalSd;
        } else if (rel > 0) {
            mean = G_.irrelevantMean + (T0 + 2 - G_.irrelevantMean) * (0.35 + 0.65 * rel);
            sd = G_.relevantSd;
        } else {
            mean = G_.irrelevantMean;
            sd = G_.irrelevantSd;
        }
        mean += T.areaShift[static_cast<std::size_t>(rd.area)];
        p.ratings[i] = clampd(rng.gauss(mean, sd), 1, 99);
    }
    if (T.spikeSpeed) {
        const auto s = static_cast<std::size_t>(D_.rating("speed"));
        p.ratings[s] = clampd(p.ratings[s] + 12, 1, 99);
    }
    for (int k = 0; k < T.spikes; ++k) {
        const int i = rng.below(static_cast<int>(D_.ratings.size()));
        if (roleW[static_cast<std::size_t>(i)] == 0) p.ratings[static_cast<std::size_t>(i)] = clampd(p.ratings[static_cast<std::size_t>(i)] + 20 + rng.gauss(0, 4), 1, 95);
    }

    // linked ratings (route squeeze follows press, strength and arm length; ...)
    for (const auto& l : G_.ratingLinks) {
        if (!l.groups.count(p.group)) continue;
        const double src = l.source >= 0 ? p.ratings[static_cast<std::size_t>(l.source)] : p.body.armIn;
        auto& r = p.ratings[static_cast<std::size_t>(l.rating)];
        r = clampd(r + (src - l.pivot) * l.factor, 1, 99);
    }

    // proficiency (calibrate at full proficiency, then set the real values)
    for (const auto& r : D_.graded_roles(p.group)) p.proficiency[r] = 100;
    for (int iter = 0; iter < 10; ++iter) {
        const double diff = T0 - role_overall(D_, p, p.position);
        if (std::fabs(diff) < 0.25) break;
        for (const auto& [i, w] : role.weights) p.ratings[static_cast<std::size_t>(i)] = clampd(p.ratings[static_cast<std::size_t>(i)] + diff, 1, 99);
    }
    for (const auto& r : gd.roles) {
        if (r == p.position) p.proficiency[r] = (prospect && T.profMin < 100) ? rng.range(T.profMin, T.profMax) : 100;
        else {
            const int fl = D_.floor(p.position, r);
            p.proficiency[r] = clampi(fl + roundi(rng.unit() * (95 - fl) * 0.7), fl, 100);
        }
    }
    for (const auto& r : gd.extraRoles) p.proficiency[r] = clampi(30 + roundi(rng.unit() * 55), 1, 100);

    // hidden ratings
    p.hidden.assign(D_.hidden.size(), 50);
    for (std::size_t i = 0; i < D_.hidden.size(); ++i) p.hidden[i] = clampi(roundi(rng.gauss(G_.hiddenMean, G_.hiddenSd)), 1, 99);

    // tendencies
    p.tendencies.assign(D_.tendencies.size(), 50);
    for (std::size_t i = 0; i < D_.tendencies.size(); ++i) {
        double mean = 50;
        for (const auto& l : G_.tendencyLinks)
            if (l.tendency == static_cast<int>(i) && l.groups.count(p.group)) mean += (p.ratings[static_cast<std::size_t>(l.rating)] - l.pivot) * l.factor;
        p.tendencies[i] = clampi(roundi(rng.gauss(mean, G_.tendencySd)), 0, 99);
    }

    // personality: archetype recipe first, then traits around it (P8)
    {
        std::vector<double> w;
        for (const auto& a : D_.personalityArchetypes) {
            double x = a.weight * (T.personality.count(a.name) ? T.personality.at(a.name) : 1.0);
            if (a.name == "Mentor" && p.age < 27) x *= 0.15;
            w.push_back(x);
        }
        const auto& pa = D_.personalityArchetypes[static_cast<std::size_t>(rng.weighted(w))];
        p.personalityRecipe = pa.name;
        p.personality.assign(D_.traits.size(), 10);
        for (std::size_t i = 0; i < D_.traits.size(); ++i) {
            auto it = pa.profile.find(static_cast<int>(i));
            const double v = it != pa.profile.end() ? rng.gauss(it->second, D_.personalityRollSd) : rng.gauss(D_.freeTraitMean, D_.freeTraitSd);
            p.personality[i] = clampi(roundi(v), 1, 20);
        }
    }

    // preferences: the full list, most low, a few big ones (Topic 5 S1-S2). Players born abroad are
    // decided in identity(), so the home-country preference is set there.
    p.preferences = roll_preferences(D_.preferences, D_.prefGen, p.personality, false, rng);

    identity(p, spec, T, rng);
    if (p.international)
        for (std::size_t i = 0; i < D_.preferences.size(); ++i)
            if (D_.preferences[i].onlyInternational) {
                p.preferences[i].raw = clampd(rng.gauss(D_.prefGen.bigMean - 3, D_.prefGen.bigSd + 1), 4, 20);
                p.preferences[i].importance = clampi(roundi(p.preferences[i].raw), 1, 20);
            }
    refresh(D_, p);

    // potential: the ceiling of the headline overall
    {
        double gap;
        if (prospect) gap = G_.rookieGapBase + gd.rookieGapBonus + std::max(0.0, rng.gauss(T.gapMean, T.gapSd));
        else gap = std::max(0.0, (ages[1].peak - p.age) * G_.veteranGapPerYear + rng.gauss(0.5, G_.veteranGapSd));
        p.hidden[static_cast<std::size_t>(D_.hidden_index("potential"))] = clampi(roundi(p.overall + gap), std::max(1, p.overall), 99);
    }
    return p;
}

std::vector<Player> PlayerGenerator::roster(const std::string& teamId, double q, int season, Rng& rng)
{
    std::vector<Player> out;
    for (const auto& g : D_.groupOrder) {
        if (!G_.rosterShape.count(g)) continue;
        const int n = G_.rosterShape.at(g);
        const int starters = G_.starters.count(g) ? G_.starters.at(g) : 1;
        for (int i = 0; i < n; ++i) {
            PlayerSpec s;
            s.group = g;
            if (g == "ST") s.role = G_.specialistRoles[static_cast<std::size_t>(i) % G_.specialistRoles.size()];
            else {
                const auto& dr = G_.depthRoles.at(g);
                s.role = dr[static_cast<std::size_t>(i) % dr.size()];
            }
            const bool starter = i < starters || g == "ST";
            const bool backup = !starter && i < starters * 2;
            s.targetOverall = starter ? rng.gauss(G_.starterMean + q, G_.starterSd) : backup ? rng.gauss(G_.backupMean + q * 0.5, G_.backupSd) : rng.gauss(G_.depthMean, G_.depthSd);
            s.targetOverall = clampd(s.targetOverall, 40, 94);
            if (!G_.rosterAgeShares.empty()) {
                std::vector<double> wts;
                for (const auto& [a, sh] : G_.rosterAgeShares) wts.push_back(sh);
                const int base = G_.rosterAgeShares[static_cast<std::size_t>(rng.weighted(wts))].first;
                const double shift = (starter ? G_.starterAgeShift : backup ? 0.0 : G_.depthAgeShift) + (G_.groupAgeShift.count(g) ? G_.groupAgeShift.at(g) : 0.0);
                s.age = clampi(roundi(base + shift + rng.gauss(0, 0.4)), 21, g == "ST" ? 43 : 40);
            } else {
                const double* a = starter ? G_.starterAge : G_.backupAge;
                s.age = clampi(roundi(rng.triangular(a[0], a[1], a[2])), 21, 40);
                if (g == "ST") s.age = clampi(s.age + rng.range(0, 4), 21, 42);
            }
            s.status = Status::Roster;
            s.teamId = teamId;
            s.season = season;
            Player p = make(s, rng);
            p.yearsPro = std::max(0, p.age - 22 + rng.range(-1, 1));
            p.draftYear = season - p.yearsPro;
            p.yearsWithTeam = rng.range(0, p.yearsPro);
            const double trend = clampd((p.ages[1].peak - p.age) * 1.1, -6, 6) + rng.gauss(0, 1.5);
            p.prevOverall = clampi(roundi(p.overall - trend), 20, 99);
            p.snapsLastSeason = starter ? rng.range(750, 1080) : backup ? rng.range(120, 450) : rng.range(0, 150);
            out.push_back(p);
        }
    }
    // practice squad
    std::vector<std::string> groups;
    std::vector<double> w;
    for (const auto& [g, share] : G_.classGroupShares) { groups.push_back(g); w.push_back(g == "ST" ? 0.3 : share); }
    for (int i = 0; i < G_.practiceSquadSize; ++i) {
        PlayerSpec s;
        s.group = groups[static_cast<std::size_t>(rng.weighted(w))];
        s.role = s.group == "ST" ? rng.pick(G_.specialistRoles) : G_.depthRoles.at(s.group).front();
        s.targetOverall = rng.gauss(G_.practiceSquadMean, G_.practiceSquadSd);
        s.age = clampi(roundi(rng.triangular(G_.psAge[0], G_.psAge[1], G_.psAge[2])), 21, 30);
        s.status = Status::PracticeSquad;
        s.teamId = teamId;
        s.season = season;
        Player p = make(s, rng);
        p.yearsPro = std::max(0, p.age - 22);
        p.draftYear = season - p.yearsPro;
        p.prevOverall = clampi(p.overall - rng.range(0, 4), 20, 99);
        out.push_back(p);
    }
    return out;
}

std::vector<GuardrailCheck> check_class(const GeneratorData& g, const std::vector<Player>& cls, int teams)
{
    std::vector<GuardrailCheck> out;
    const double n = static_cast<double>(cls.size());
    std::map<std::string, int> prof, type;
    int intl = 0, high = 0, maxOv = 0, maxPot = 0;
    std::vector<int> ov;
    for (const auto& p : cls) {
        prof[p.prospectProfile]++;
        type[p.prospectType]++;
        intl += p.international;
        ov.push_back(p.overall);
        maxOv = std::max(maxOv, p.overall);
        // potential is hidden[potential]; we look it up through the last entry (potential is in the data)
    }
    std::sort(ov.rbegin(), ov.rend());
    const int topN = std::min<int>(teams, static_cast<int>(ov.size()));
    double top = 0;
    for (int i = 0; i < topN; ++i) top += ov[static_cast<std::size_t>(i)];
    top /= std::max(1, topN);
    double minProf = 1;
    for (const auto& [k, c] : prof) minProf = std::min(minProf, c / n);
    double maxType = 0;
    for (const auto& [k, c] : type) maxType = std::max(maxType, c / n);
    (void)high; (void)maxPot;
    out.push_back({"Smallest visible-profile share", round1(minProf * 100) / 100, g.minProfileShare, 1.0, minProf >= g.minProfileShare});
    out.push_back({"Largest hidden-type share", round1(maxType * 100) / 100, 0.0, g.maxTypeShare, maxType <= g.maxTypeShare});
    out.push_back({"Mean overall of the top " + std::to_string(topN), round1(top), g.top32Min, g.top32Max, top >= g.top32Min && top <= g.top32Max});
    out.push_back({"Highest rookie overall", static_cast<double>(maxOv), 0.0, static_cast<double>(g.classMaxOverall), maxOv <= g.classMaxOverall});
    const double share = intl / n;
    out.push_back({"International share", std::round(share * 1000) / 1000, g.intlShareMin, g.intlShareMax, share >= g.intlShareMin && share <= g.intlShareMax});
    return out;
}

std::vector<Player> PlayerGenerator::draft_class(int teams, int season, Rng& rngIn, std::vector<GuardrailCheck>* checks, ClassStrength* strengthOut)
{
    // class-strength rolls: fixed for the class (outside the guardrail retries)
    ClassStrength cs;
    std::map<std::string, const StrengthLevel*> lvl;
    if (G_.strengthEnabled && !G_.strengthLevels.empty()) {
        Rng sr = rngIn.fork("strength/" + std::to_string(season));
        std::vector<double> w;
        for (const auto& l : G_.strengthLevels) w.push_back(l.chance);
        for (const auto& [g, share] : G_.classGroupShares) {
            const StrengthLevel& l = G_.strengthLevels[static_cast<std::size_t>(sr.weighted(w))];
            cs.groupLevel[g] = l.id;
            lvl[g] = &l;
        }
        std::vector<double> cw;
        for (const auto& l : G_.classLevels) cw.push_back(l.chance);
        if (!cw.empty()) {
            const StrengthLevel& l = G_.classLevels[static_cast<std::size_t>(sr.weighted(cw))];
            cs.classLevel = l.id;
            cs.classShift = l.shift;
        }
    } else {
        for (const auto& [g, share] : G_.classGroupShares) cs.groupLevel[g] = "normal";
    }
    if (strengthOut) *strengthOut = cs;
    const int n = std::max(10, roundi(teams * G_.classSizePerTeam));
    const int potIdx = D_.hidden_index("potential");
    std::vector<Player> best;
    std::vector<GuardrailCheck> bestChecks;
    const int firstId = next_id;
    for (int attempt = 0; attempt < 20; ++attempt) {
        Rng rng = rngIn.fork("class/" + std::to_string(season) + "/" + std::to_string(attempt));
        next_id = firstId;
        // quotas: position groups and prospect types (largest remainder), then shuffled and paired
        std::vector<std::string> groups, types;
        for (const auto& [g, c] : allocate(G_.classGroupShares, n))
            for (int i = 0; i < c; ++i) groups.push_back(g);
        std::map<std::string, double> tw;
        for (const auto& t : D_.prospectTypes) tw[t.type] = t.weight;
        for (const auto& [t, c] : allocate(tw, n))
            for (int i = 0; i < c; ++i) types.push_back(t);
        rng.shuffle(groups);
        rng.shuffle(types);
        // talent targets: a smooth curve from the top of the class to the bottom, plus noise
        std::vector<double> targets;
        for (int i = 0; i < n; ++i) {
            const double x = 1.0 - static_cast<double>(i) / std::max(1, n - 1);
            targets.push_back(G_.classBottom + (G_.classTop - G_.classBottom) * std::pow(x, G_.classCurve));
        }
        rng.shuffle(targets);
        std::vector<double> topBar(1, 1e9);
        if (!lvl.empty()) {
            // strong groups win more of the top talent slots; every group keeps its quota
            std::vector<std::pair<double, int>> order;
            for (int i = 0; i < n; ++i) order.push_back({targets[static_cast<std::size_t>(i)], i});
            std::sort(order.begin(), order.end(), std::greater<>());
            std::map<std::string, int> left;
            for (const auto& g : groups) left[g]++;
            std::vector<std::string> assigned(static_cast<std::size_t>(n));
            for (const auto& [t, i] : order) {
                std::vector<std::string> keys;
                std::vector<double> ww;
                for (const auto& [g, k] : left)
                    if (k > 0) { keys.push_back(g); ww.push_back(k * (lvl.count(g) ? lvl.at(g)->countMult : 1.0)); }
                const std::string& pick = keys[static_cast<std::size_t>(rng.weighted(ww))];
                assigned[static_cast<std::size_t>(i)] = pick;
                left[pick]--;
            }
            groups = assigned;
            std::vector<double> sorted = targets;
            std::sort(sorted.begin(), sorted.end(), std::greater<>());
            topBar[0] = sorted[static_cast<std::size_t>(std::clamp(static_cast<int>(n * G_.strengthTopShare), 0, n - 1))];
        }
        std::vector<Player> cls;
        for (int i = 0; i < n; ++i) {
            const auto& T = D_.prospect_type(types[static_cast<std::size_t>(i)]);
            PlayerSpec s;
            s.group = groups[static_cast<std::size_t>(i)];
            if (s.group == "ST") s.role = rng.chance(0.45) ? "K" : rng.chance(0.82) ? "P" : "LS";
            else {
                const auto& dr = G_.depthRoles.at(s.group);
                s.role = rng.pick(dr);
            }
            double strengthShift = cs.classShift;
            const bool topSlot = targets[static_cast<std::size_t>(i)] >= topBar[0];
            if (topSlot && lvl.count(s.group)) strengthShift += lvl.at(s.group)->shift;
            s.targetOverall = clampd(targets[static_cast<std::size_t>(i)] + T.overallShift + strengthShift + rng.gauss(0, G_.classNoise), 35, G_.classMaxOverall);
            s.age = clampi(roundi(rng.gauss(T.draftAgeMean, T.draftAgeSd)), 20, 25);
            s.status = Status::DraftProspect;
            s.prospectType = T.type;
            s.season = season;
            Player p = make(s, rng);
            p.draftYear = season + 1;
            int& pot = p.hidden[static_cast<std::size_t>(potIdx)];
            if (topSlot && lvl.count(s.group)) pot += roundi(lvl.at(s.group)->potShift);
            pot = clampi(pot, std::max(G_.classMinPotential, p.overall), G_.classMaxPotential);
            cls.push_back(p);
        }
        auto ch = check_class(G_, cls, teams);
        int high = 0;
        for (const auto& p : cls) high += p.hidden[static_cast<std::size_t>(potIdx)] >= G_.highPotentialAt;
        const double scale = teams / 32.0;
        const int hiMin = std::max(1, roundi(G_.highPotentialMin * scale)), hiMax = std::max(2, roundi(G_.highPotentialMax * scale));
        ch.push_back({"Prospects with potential " + std::to_string(G_.highPotentialAt) + "+", static_cast<double>(high), static_cast<double>(hiMin), static_cast<double>(hiMax), high >= hiMin && high <= hiMax});
        int maxPot = 0;
        for (const auto& p : cls) maxPot = std::max(maxPot, p.hidden[static_cast<std::size_t>(potIdx)]);
        ch.push_back({"Highest rookie potential", static_cast<double>(maxPot), 0.0, static_cast<double>(G_.classMaxPotential), maxPot <= G_.classMaxPotential});
        bool ok = true;
        for (const auto& c : ch) ok = ok && c.pass;
        if (ok || attempt == 0) { best = cls; bestChecks = ch; }
        if (ok) break;
    }
    if (checks) *checks = bestChecks;
    next_id = firstId + static_cast<int>(best.size());
    return best;
}

} // namespace fmgmt
