#include "footballmgmt/generator.h"
#include "footballmgmt/tendencies.h"

#include <algorithm>
#include <cctype>
#include <climits>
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
    g.tendencySeed = dir.load("players/tendencies.json"); // #74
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
        const Json gas = j.value("groupAgeShift", Json::object());
        for (auto it = gas.begin(); it != gas.end(); ++it) g.groupAgeShift[it.key()] = it.value().get<double>();
        const Json as = j.at("agingShare");
        g.agingStarter = as.at("starter"); g.agingBackup = as.at("backup"); g.agingDepth = as.at("depth");
        g.tendencySd = j.at("tendencySd");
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
        g.baseInternationalChance = j.at("baseInternationalChance");
        const Json cp = j.at("collegePrestige");
        for (auto it = cp.at("top").begin(); it != cp.at("top").end(); ++it) g.collegeTop[it.key()] = it.value().get<double>();
        for (auto it = cp.at("low").begin(); it != cp.at("low").end(); ++it) g.collegeLow[it.key()] = it.value().get<double>();
        g.internationalPathwayChance = j.at("internationalPathwayChance");
    }
    p.throw_if_any();
    g.prog = load_prog_settings(dir, d);
    {
        Problems q("players/progression.json classes");
        const Json& C = g.prog.classes;
        for (auto it = C.at("groupShares").begin(); it != C.at("groupShares").end(); ++it) {
            if (!d.groups.count(it.key())) q.add("groupShares: unknown group " + it.key());
            g.classGroupShares[it.key()] = it.value().get<double>();
        }
        g.intlShareMin = C.at("internationalShare")[0];
        g.intlShareMax = C.at("internationalShare")[1];
        q.throw_if_any();
    }
    return g;
}

namespace {
std::string lower(const std::string& s)
{
    std::string o = s;
    for (char& c : o) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return o;
}
bool vowel(char c, bool yToo) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || (yToo && c == 'y'); }
} // namespace

std::string name_opening(const std::string& last)
{
    // the first syllable, roughly: leading consonants, the vowels, and one consonant after them
    const std::string n = lower(last);
    std::size_t i = 0;
    while (i < n.size() && !vowel(n[i], i > 0)) ++i;
    while (i < n.size() && vowel(n[i], true)) ++i;
    if (i < n.size()) ++i;
    return n.substr(0, i);
}

bool sound_alike(const std::string& a, const std::string& b)
{
    const std::string x = lower(a), y = lower(b);
    if (x.empty() || y.empty()) return false;
    if (x == y || name_opening(x) == name_opening(y)) return true;
    auto tail = [](const std::string& s, std::size_t k) { return s.size() >= k ? s.substr(s.size() - k) : s; };
    if (x.size() >= 5 && y.size() >= 5 && tail(x, 4) == tail(y, 4)) return true;
    return x.size() >= 4 && y.size() >= 4 && x[0] == y[0] && tail(x, 3) == tail(y, 3);
}

void PlayerGenerator::note(const Player& p)
{
    if (p.last.empty() || p.status == Status::Retired) return;
    ++openingUse_[name_opening(p.last)];
    if (!p.teamId.empty()) teamNames_[p.teamId].push_back(p.last);
}

void PlayerGenerator::note(const std::vector<Player>& players)
{
    for (const auto& p : players) note(p);
}

void PlayerGenerator::identity(Player& p, const PlayerSpec& spec, double level, Rng& rng)
{
    const double intlChance = spec.internationalChance >= 0 ? spec.internationalChance : G_.baseInternationalChance;
    const bool intl = spec.forceInternational || rng.chance(intlChance);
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
    // A few valid names are drawn and the one whose surname opening the league has used least is kept, so openings
    // spread out (Craw- once, not three times); a surname that sounds like a teammate's isn't valid.
    const auto team = spec.teamId.empty() ? teamNames_.end() : teamNames_.find(spec.teamId);
    int bestUse = INT_MAX, valid = 0;
    std::string bestFirst, bestLast;
    for (int tries = 0; tries < 80 && valid < kNameChoices; ++tries) {
        p.first = rng.pick(*first);
        p.last = rng.pick(*last);
        if (G_.blocklist.count(p.first + " " + p.last)) continue;
        auto sp = G_.surnamePosition.find(p.last); // famous real surname at the same position
        if (sp != G_.surnamePosition.end() && sp->second.count(p.group)) continue;
        if (team != teamNames_.end() &&
            std::any_of(team->second.begin(), team->second.end(), [&](const std::string& t) { return sound_alike(t, p.last); }))
            continue;
        ++valid;
        const auto u = openingUse_.find(name_opening(p.last));
        const int use = u == openingUse_.end() ? 0 : u->second;
        if (use < bestUse) { bestUse = use; bestFirst = p.first; bestLast = p.last; }
    }
    if (valid > 0) { p.first = bestFirst; p.last = bestLast; } // (none valid in 80 draws: the last one drawn)
    ++openingUse_[name_opening(p.last)];
    if (!spec.teamId.empty()) teamNames_[spec.teamId].push_back(p.last);
    // college: the better the player, the likelier a powerhouse
    if (p.international && rng.chance(G_.internationalPathwayChance)) {
        p.college = G_.internationalPathway;
        p.bg.school = "International";
        return;
    }
    const double x = clampd((level - 45.0) / 30.0, 0, 1);
    std::vector<std::string> names;
    std::vector<double> w;
    for (const auto& [k, top] : G_.collegeTop) {
        names.push_back(k);
        const double low = G_.collegeLow.count(k) ? G_.collegeLow.at(k) : 0.0;
        w.push_back(low * (1 - x) + top * x);
    }
    const std::string prestige = names[static_cast<std::size_t>(rng.weighted(w))];
    p.college = rng.pick(G_.colleges.at(prestige)).name;
    p.smallSchool = prestige == "Small";
    p.bg.school = prestige;
}

namespace {

// Draft age from the class's spread (#2 section 6).
int roll_draft_age(const ProgSettings& s, Rng& rng)
{
    std::vector<int> ages;
    std::vector<double> w;
    for (const auto& x : s.classes.at("draftAge")) { ages.push_back(x[0].get<int>()); w.push_back(x[1].get<double>()); }
    return ages[static_cast<std::size_t>(rng.weighted(w))];
}

} // namespace

Player PlayerGenerator::make(const PlayerSpec& spec, Rng& rng)
{
    const ProgSettings& S = G_.prog;
    Player p;
    char buf[16];
    std::snprintf(buf, sizeof buf, "P%05d", next_id++);
    p.id = buf;
    p.group = spec.group;
    const GroupDef& gd0 = D_.group(spec.group);
    p.position = spec.role.empty() ? (G_.depthRoles.count(spec.group) ? G_.depthRoles.at(spec.group).front() : gd0.roles.front()) : spec.role;
    p.status = spec.status;
    p.teamId = spec.teamId;
    // a veteran is rolled at his draft age and aged forward (#2: one generator, "aged forward")
    const int entry = spec.rolled ? spec.age : std::min(spec.age, roll_draft_age(S, rng));
    p.age = entry;
    p.bg.draftAge = entry;
    const double level = spec.rolled ? spec.level : spec.targetOverall - 6.0;
    const double talent = spec.rolled ? spec.talent : tail_gauss(rng, S.talentSd * 0.35, S.tails);

    // background facts (#2 section 6): they nudge the rolls, they are not types
    RollSpec rs;
    rs.age = entry;
    rs.level = level;
    rs.talent = talent;
    const Json& F = S.classes.at("facts");
    identity(p, spec, level + talent, rng);
    if (spec.rolled) {
        const double intlLean = p.international ? 5.0 : 1.0; // international prospects lean toward new to the game, two-sport
        p.bg.twoSport = rng.chance(F.value("twoSport", 0.025) * intlLean);
        p.bg.newToGame = rng.chance(F.value("newToGame", 0.02) * intlLean);
        p.bg.convert = rng.chance(F.value("convert", 0.03));
        if (p.bg.newToGame) { rs.techniqueShift += F.value("newToGameTechnique", -6.0); rs.roomBonus += F.value("newToGameRoom", 4.0); rs.timingShift += F.value("newToGameTiming", 0.3); }
        if (p.bg.convert) rs.roomBonus += F.value("convertTechRoom", 3.0) / 1.2;
    }
    // body first, inside the position's limits; a body that fits a neighbour much better is generated there
    {
        const double z = roll_body(D_, S, p, rng);
        if (spec.rolled && std::fabs(z) > S.mismatchZ && S.neighbours.count(p.group))
            for (const auto& ng : S.neighbours.at(p.group)) {
                const GroupDef& nd = D_.group(ng);
                const double zw = (p.body.weightLb - nd.weightMean) / std::max(1.0, nd.weightSd);
                const double zh = (p.body.heightIn - nd.heightMean) / std::max(0.1, nd.heightSd);
                if (std::fabs(zw) <= S.fitsZ && std::fabs(zh) <= S.fitsZ + 0.5 && !nd.roles.empty()) {
                    p.bg.convert = true;
                    p.bg.convertFrom = p.group;
                    p.group = ng;
                    p.position = G_.depthRoles.count(ng) ? rng.pick(G_.depthRoles.at(ng)) : nd.roles.front();
                    p.body.group = D_.body_group(ng, p.position); // #184: his body is now judged against his new group's
                    break;
                }
            }
    }
    const GroupDef& gd = D_.group(p.group);
    roll_development(D_, S, p, rs, rng);
    if (spec.rolled) {
        // #2 section 9: projection difficulty from the rolls and facts (~60 %) plus his own readability roll (~40 %)
        const Json R = S.classes.value("readability", Json::object());
        double f = 0.5 + R.value("perRoom", 0.015) * (p.room - S.roomMedian) + R.value("perTiming", 0.15) * (p.dials.timing - 1.0);
        if (p.bg.school == "Small") f += R.value("smallSchool", 0.15);
        if (p.bg.school == "Powerhouse") f -= R.value("powerhouse", 0.1);
        if (p.international) f += R.value("international", 0.2);
        if (p.bg.convert) f += R.value("convert", 0.15);
        if (p.bg.newToGame) f += R.value("newToGame", 0.2);
        if (p.age <= 20) f += R.value("young", 0.15);
        else if (p.age >= 23) f -= R.value("older", 0.1);
        const double roll = 0.5 + tail_gauss(rng, R.value("rollSd", 0.2), S.tails);
        const double share = R.value("factorShare", 0.6);
        p.readability = clampd(share * clampd(f, 0, 1) + (1.0 - share) * clampd(roll, 0, 1), 0, 1);
        if (p.readability >= R.value("reasonFrom", 0.6)) {
            std::vector<std::string> why{"inconsistent tape", "a coaching change"};
            std::vector<double> ww{1.0, 0.4};
            if (p.bg.school == "Small" || p.international || p.age <= 20) { why.push_back("limited film"); ww.push_back(2.0); }
            if (p.bg.convert || p.bg.newToGame) { why.push_back("played out of position or in an unusual scheme"); ww.push_back(2.0); }
            p.readReason = why[static_cast<std::size_t>(rng.weighted(ww))];
        }
    }

    // proficiency: his role full (a convert starts low at his new position), the group's others from their floors
    for (const auto& r : D_.graded_roles(p.group)) p.proficiency[r] = 100;
    for (const auto& r : gd.roles) {
        if (r == p.position) {
            if (p.bg.convert) p.proficiency[r] = rng.range(F.at("convertProficiency")[0].get<int>(), F.at("convertProficiency")[1].get<int>());
        } else {
            const int fl = D_.floor(p.position, r);
            p.proficiency[r] = clampi(fl + roundi(rng.unit() * (95 - fl) * 0.7), fl, 100);
        }
    }
    for (const auto& r : gd.extraRoles) p.proficiency[r] = clampi(30 + roundi(rng.unit() * 55), 1, 100);

    // tendencies: #74 seeds them after his personality (below); the old rolls are drawn and dropped so every later
    // roll of the generator stays where it was
    p.tendencies.assign(D_.tendencies.size(), 10);
    for (std::size_t i = 0; i < D_.tendencies.size(); ++i)
        if (!D_.tendencies[i].coachOnly) (void)rng.gauss(50.0, G_.tendencySd); // #95: not for the coach-only four (added later)

    // personality: archetype recipe first, then traits around it (P8); no link to talent (#2 section 7)
    {
        std::vector<double> w;
        for (const auto& a : D_.personalityArchetypes) {
            double x = a.weight;
            if (a.name == "Mentor" && spec.age < 27) x *= 0.15;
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
        roll_leadership(D_, pa, S.tails, p.personality, rng); // #184 74
    }
    // preferences: the full list, most low, a few big ones (Topic 5 S1-S2)
    p.preferences = roll_preferences(D_.preferences, D_.prefGen, p.personality, false, rng);
    if (p.international)
        for (std::size_t i = 0; i < D_.preferences.size(); ++i)
            if (D_.preferences[i].onlyInternational) {
                p.preferences[i].raw = clampd(rng.gauss(D_.prefGen.bigMean - 3, D_.prefGen.bigSd + 1), 4, 20);
                p.preferences[i].importance = clampi(roundi(p.preferences[i].raw), 1, 20);
            }
    // #74 A3: tendencies as odds from his personality, body and college scheme (never his ratings)
    if (!G_.tendencySeed.is_null()) seed_tendencies(D_, G_.tendencySeed, p);
    refresh(D_, p);
    cap_overall_potential(D_, p, S.overallPotentialCap);

    if (!spec.rolled) {
        // aged forward to his age through the weekly model, then calibrated to the slot's target overall: his
        // ratings and potentials move together (room kept), on the ratings his role uses
        const int was = p.yearsPro;
        age_forward(D_, S, p, spec.age, spec.share);
        p.yearsPro = was;
        const double target = std::min<double>(spec.targetOverall, S.overallPotentialCap);
        const RoleDef& role = D_.role(p.position);
        for (int iter = 0; iter < 12; ++iter) {
            refresh(D_, p);
            const double diff = target - role_overall(D_, p, p.position);
            if (std::fabs(diff) < 0.25) break;
            for (const auto& [i, w] : role.weights) {
                const auto ii = static_cast<std::size_t>(i);
                if (D_.ratings[ii].column == ColOutside) continue;
                const double room = std::max(0.0, p.pot[ii] - p.ratings[ii]);
                const RollDef* rr = D_.roll(i, p.body.group); // #184: a physical roll's limits hold
                const double lo = rr ? std::max(1.0, rr->lo) : 1.0, hi = rr ? rr->hi : 99.0;
                p.ratings[ii] = clampd(p.ratings[ii] + diff, lo, hi);
                p.pot[ii] = std::min(hi, p.ratings[ii] + room);
            }
        }
        refresh(D_, p);
        cap_overall_potential(D_, p, S.overallPotentialCap);
    }
    p.mark.assign(D_.ratings.size(), -1.0);
    refresh(D_, p);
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
            s.targetOverall = clampd(s.targetOverall, 40, G_.prog.overallPotentialCap);
            s.share = starter ? G_.agingStarter : backup ? G_.agingBackup : G_.agingDepth;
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
            p.yearsPro = std::max(0, p.age - p.bg.draftAge);
            p.draftYear = season - p.yearsPro;
            p.yearsWithTeam = rng.range(0, p.yearsPro);
            const double trend = clampd((p.colAges[ColTechnical].peak - p.age) * 1.1, -6, 6) + rng.gauss(0, 1.5);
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
        s.share = G_.agingDepth;
        s.status = Status::PracticeSquad;
        s.teamId = teamId;
        s.season = season;
        Player p = make(s, rng);
        p.yearsPro = std::max(0, p.age - p.bg.draftAge);
        p.draftYear = season - p.yearsPro;
        p.prevOverall = clampi(p.overall - rng.range(0, 4), 20, 99);
        out.push_back(p);
    }
    return out;
}

std::vector<GuardrailCheck> check_class(const PlayerDefs& d, const GeneratorData& g, const std::vector<Player>& cls, int teams)
{
    (void)teams;
    std::vector<GuardrailCheck> out;
    const double n = std::max<std::size_t>(1, cls.size());
    std::map<std::string, int> byGroup;
    int intl = 0, broken = 0, overCap = 0, badRating = 0;
    for (const auto& p : cls) {
        byGroup[p.group]++;
        intl += p.international;
        const BodyDef& bd = d.body(p.body.group.empty() ? d.body_group(p.group, p.position) : p.body.group); // #184: the group's limits
        if (p.body.weightLb < bd.weight.lo - 1 || p.body.weightLb > bd.weight.hi + 1 || p.body.heightIn < bd.height.lo - 0.5 || p.body.heightIn > bd.height.hi + 0.5) ++broken;
        if (p.overallPotential > g.prog.overallPotentialCap) ++overCap;
        for (std::size_t i = 0; i < p.ratings.size(); ++i)
            if (p.ratings[i] < 0 || p.ratings[i] > 99 || p.pot[i] < p.ratings[i] - 1e-6 || p.pot[i] > 99) { ++badRating; break; }
    }
    int empty = 0;
    for (const auto& [grp, share] : g.classGroupShares) empty += byGroup[grp] == 0;
    out.push_back({"Position groups with no prospect", static_cast<double>(empty), 0.0, 0.0, empty == 0});
    out.push_back({"Bodies outside their position's limits", static_cast<double>(broken), 0.0, 0.0, broken == 0});
    out.push_back({"Overall potential above the cap", static_cast<double>(overCap), 0.0, 0.0, overCap == 0});
    out.push_back({"Ratings outside 0-99 or below their potential", static_cast<double>(badRating), 0.0, 0.0, badRating == 0});
    const double share = intl / n;
    out.push_back({"International share", std::round(share * 1000) / 1000, g.intlShareMin, g.intlShareMax, share >= g.intlShareMin && share <= g.intlShareMax});
    return out;
}

void college_year(const PlayerDefs& d, const ProgSettings& s, Player& p, Rng& rng, bool backward)
{
    const Json& C = s.classes.at("collegeYear");
    if (p.pot.size() != p.ratings.size()) return;
    for (int c = 0; c < kColumns; ++c) {
        // the share of this column's room, rolled per year and following his growth timing (front-loaded grows now)
        double f = clampd(C.value("mean", 0.15) + C.value("timingLean", 0.05) * (1.0 - p.dials.timing) + tail_gauss(rng, C.value("sd", 0.07), s.tails), 0.0, C.value("max", 0.35));
        if (hard_column(c)) f *= std::min(1.0, body_maturity(s, p.age) / std::max(0.05, body_maturity(s, 21)));
        const bool loss = !backward && rng.chance(C.value("lossChance", 0.05));
        const double lost = loss ? rng.range(C.at("loss")[0].get<int>(), C.at("loss")[1].get<int>()) : 0.0;
        for (std::size_t i = 0; i < d.ratings.size(); ++i) {
            if (d.ratings[i].column != c) continue;
            double& r = p.ratings[i];
            const double P = p.pot[i];
            if (backward) r = std::max(1.0, f < 0.999 ? (r - f * P) / (1.0 - f) : r);
            else r = std::max(1.0, r + f * std::max(0.0, P - r) - lost);
        }
    }
    refresh(d, p);
}

std::vector<Player> PlayerGenerator::draft_class(int teams, int season, Rng& rngIn, std::vector<GuardrailCheck>* checks, ClassStrength* strengthOut, std::map<std::string, double>* trendIo)
{
    const ProgSettings& S = G_.prog;
    const Json& C = S.classes;
    Rng rng = rngIn.fork("class/" + std::to_string(season));
    // 1. position volume: the slow trends (pulled back toward normal, capped), this year's roll on top
    std::map<std::string, double> trend = trendIo ? *trendIo : std::map<std::string, double>{};
    const Json& T = C.at("trend");
    std::map<std::string, double> shares;
    for (const auto& [g, base] : G_.classGroupShares) {
        double& t = trend[g];
        t = clampd(t * (1.0 - T.value("pull", 0.15)) + rng.gauss(0, T.value("step", 0.06)), -T.value("cap", 0.25), T.value("cap", 0.25));
        shares[g] = base * std::max(0.3, (1.0 + t) * (1.0 + rng.gauss(0, T.value("yearRoll", 0.12))));
    }
    if (trendIo) *trendIo = trend;
    const int n = std::max(10, roundi(teams * C.value("sizePerTeam", 12.0)));
    auto counts = allocate(shares, n);
    for (auto& [g, c] : counts) c = std::max(1, c); // no group is ever empty
    // 2. class level (modest) and position-in-class level (aggressive), with tails
    ClassStrength cs;
    cs.classShift = tail_gauss(rng, C.value("classLevelSd", 1.2), S.tails);
    for (const auto& [g, c] : counts) {
        cs.groupShift[g] = tail_gauss(rng, C.value("groupLevelSd", 3.5), S.tails);
        cs.groupCount[g] = c;
    }
    const double intlChance = std::min(C.at("international").value("cap", 0.06),
                                       C.at("international").value("at2027", 0.035) + C.at("international").value("perDecade", 0.005) * (season - 2027) / 10.0);
    const double eliteLine = C.value("eliteLine", 8.0);
    const Json& shape = C.at("shape");
    std::vector<Player> cls;
    for (const auto& [g, c] : counts)
        for (int k = 0; k < c; ++k) {
            PlayerSpec s;
            s.group = g;
            if (g == "ST") s.role = rng.chance(0.45) ? "K" : rng.chance(0.82) ? "P" : "LS";
            else s.role = rng.pick(G_.depthRoles.at(g));
            s.rolled = true;
            s.age = roll_draft_age(S, rng);
            s.status = Status::DraftProspect;
            s.season = season;
            s.internationalChance = intlChance;
            // talent: his level, never his shape; the position's spread and elite share bend the roll (odds, never caps)
            const Json sh = shape.value(g, Json::object());
            double t = tail_gauss(rng, S.talentSd * sh.value("spread", 1.0), S.tails);
            if (t > eliteLine / 2) t = eliteLine / 2 + (t - eliteLine / 2) * std::sqrt(sh.value("elite", 1.0));
            s.talent = t + cs.classShift + cs.groupShift[g];
            s.level = S.prospectLevel;
            Player p = make(s, rng);
            p.draftYear = season + 1;
            p.talent = t; // his own roll (the levels are the class's)
            p.bg.junior = p.age <= 20 || (p.age == 21 && rng.chance(C.value("juniorShare", 0.28) > 0.04 ? (C.value("juniorShare", 0.28) - 0.04) / 0.26 : 0.0));
            cls.push_back(std::move(p));
        }
    rng.shuffle(cls); // no order by group: the board orders them
    // ids in the shuffled order (deterministic)
    {
        int id = next_id - static_cast<int>(cls.size());
        for (auto& p : cls) {
            char buf[16];
            std::snprintf(buf, sizeof buf, "P%05d", id++);
            p.id = buf;
        }
    }
    // 3. measure the class: each group's realised talent (with the levels) against what an average class gives it,
    //    and the whole class the same way. The reference is the talent roll's expected mean after the position's elite
    //    stretch (#2 section 11), so a group with a big elite share isn't "elite" every year.
    {
        const double sd = S.talentSd, c = eliteLine / 2.0;
        const double gsd = C.value("groupLevelSd", 3.5), csd = C.value("classLevelSd", 1.2);
        auto label = [&](double z) {
            for (const auto& b : C.at("labels"))
                if (z < b[1].get<double>()) return b[0].get<std::string>();
            return std::string("elite");
        };
        auto pdf = [](double x) { return std::exp(-0.5 * x * x) / std::sqrt(2.0 * 3.14159265358979); };
        auto cdf = [](double x) { return 0.5 * std::erfc(-x / std::sqrt(2.0)); };
        double sumAll = 0, expAll = 0, varAll = 0, nAll = 0, nSq = 0;
        for (const auto& [g, cnt] : counts) {
            const Json sh = shape.value(g, Json::object());
            const double sg = sd * sh.value("spread", 1.0), k = std::sqrt(sh.value("elite", 1.0));
            const double expected = (k - 1.0) * (sg * pdf(c / sg) - c * (1.0 - cdf(c / sg))); // E[stretched t]
            double sum = 0;
            int n = 0;
            for (const auto& p : cls)
                if (p.group == g) { sum += p.talent + cs.groupShift[g] + cs.classShift; ++n; }
            const double mean = n ? sum / n : 0.0;
            cs.groupMean[g] = mean;
            cs.groupZ[g] = (mean - expected) / std::sqrt(gsd * gsd + csd * csd + sg * sg / std::max(1, n));
            cs.groupLevel[g] = label(cs.groupZ[g]);
            sumAll += sum;
            expAll += expected * n;
            varAll += sg * sg * n;
            nAll += n;
            nSq += static_cast<double>(n) * n;
        }
        cs.classMean = nAll > 0 ? sumAll / nAll : 0.0;
        const double sdClass = std::sqrt(csd * csd + gsd * gsd * nSq / std::max(1.0, nAll * nAll) + varAll / std::max(1.0, nAll * nAll));
        cs.classZ = nAll > 0 ? (cs.classMean - expAll / nAll) / sdClass : 0.0;
        cs.classLevel = cs.classZ < -1.0 ? "weak" : cs.classZ > 1.0 ? "strong" : "normal";
    }    if (strengthOut) *strengthOut = cs;
    if (checks) *checks = check_class(D_, G_, cls, teams);
    return cls;
}

} // namespace fmgmt
