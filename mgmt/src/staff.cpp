#include "footballmgmt/staff.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace fmgmt {

int StaffDefs::rating(const std::string& key) const
{
    auto it = idx_.find(key);
    if (it == idx_.end()) throw DataError("unknown staff rating '" + key + "'");
    return it->second;
}

const StaffRole& StaffDefs::role(const std::string& id) const
{
    auto it = roles.find(id);
    if (it == roles.end()) throw DataError("unknown staff role '" + id + "'");
    return it->second;
}

StaffDefs load_staff_defs(const DataDir& dir)
{
    const Json j = dir.load("staff/staff.json");
    Problems p("staff/staff.json");
    StaffDefs s;
    for (const auto& g : j.at("ratings"))
        for (const auto& r : g.at("ratings")) {
            StaffRatingDef d{r.at("key"), r.at("label"), g.at("group"), g.at("label")};
            if (s.idx_.count(d.key)) p.add("staff rating " + d.key + " defined twice");
            s.idx_[d.key] = static_cast<int>(s.ratings.size());
            s.ratings.push_back(d);
        }
    if (s.ratings.size() != 24) p.add("expected 24 staff ratings, found " + std::to_string(s.ratings.size()));
    auto parse = [&](const Json& list, const std::string& role, std::vector<std::vector<int>>& out, std::vector<std::string>& keys) {
        for (const auto& e : list) {
            const std::string text = e.get<std::string>();
            keys.push_back(text);
            std::vector<int> alts;
            std::size_t start = 0;
            while (start <= text.size()) {
                const std::size_t bar = text.find('|', start);
                const std::string k = text.substr(start, bar == std::string::npos ? std::string::npos : bar - start);
                if (s.idx_.count(k)) alts.push_back(s.idx_[k]);
                else p.add("role " + role + ": unknown rating '" + k + "'");
                if (bar == std::string::npos) break;
                start = bar + 1;
            }
            if (!alts.empty()) out.push_back(alts);
        }
    };
    const Json roles = j.at("roles");
    for (auto it = roles.begin(); it != roles.end(); ++it) {
        StaffRole r;
        r.id = it.key();
        parse(it.value().at("primary"), r.id, r.primary, r.primaryKeys);
        parse(it.value().value("secondary", Json::array()), r.id, r.secondary, r.secondaryKeys);
        const Json w = it.value().value("weights", Json::object());
        for (auto wit = w.begin(); wit != w.end(); ++wit) {
            if (!s.idx_.count(wit.key())) p.add("role " + r.id + ": weight on unknown rating " + wit.key());
            else r.weights[s.idx_[wit.key()]] = wit.value().get<double>();
        }
        if (r.primary.empty()) p.add("role " + r.id + " has no primary ratings");
        s.roles[r.id] = r;
        s.roleOrder.push_back(r.id);
    }
    for (const auto& x : j.at("teamStaff")) {
        s.teamStaff.push_back(x.get<std::string>());
        if (!s.roles.count(s.teamStaff.back())) p.add("teamStaff: unknown role " + s.teamStaff.back());
    }
    const Json g = j.at("generator");
    s.primaryMean = g.at("primaryMean"); s.secondaryMean = g.at("secondaryMean"); s.otherMean = g.at("otherMean");
    s.sd = g.at("sd"); s.teamQualitySd = g.at("teamQualitySd");
    const Json ages = g.at("ages");
    for (auto it = ages.begin(); it != ages.end(); ++it) s.ages[it.key()] = {it.value()[0].get<double>(), it.value()[1].get<double>(), it.value()[2].get<double>()};
    s.peakMean = g.at("peakAge")[0]; s.peakSd = g.at("peakAge")[1];
    s.endMean = g.at("endAge")[0]; s.endSd = g.at("endAge")[1];
    s.potentialRoom = g.at("potentialRoom");
    s.expertiseMin = g.at("expertise")[0]; s.expertiseMax = g.at("expertise")[1];
    s.biasMin = g.at("biases")[0]; s.biasMax = g.at("biases")[1];
    for (const auto& x : j.at("scoutGrades")) s.scoutGrades.push_back({x.at("min").get<double>(), x.at("label").get<std::string>()});
    const Json as = j.at("assignments");
    for (auto it = as.begin(); it != as.end(); ++it) {
        StaffDefs::Assignment a;
        a.weeks = it.value().at("weeks");
        a.perMin = it.value().at("perPlayer")[0];
        a.perMax = it.value().at("perPlayer")[1];
        a.pool = it.value().at("pool");
        if (!s.roles.count(it.key())) p.add("assignments: unknown role " + it.key());
        s.assignments[it.key()] = a;
    }
    s.personalityDrift = j.value("personalityDrift", Json::object());
    s.duties = j.value("duties", Json::object());
    if (s.duties.contains("list"))
        for (const auto& x : s.duties.at("list")) {
            DutyDef d;
            d.id = x.at("id").get<std::string>();
            d.label = x.value("label", d.id);
            d.side = x.value("side", "");
            d.group = x.value("group", "");
            d.only = x.value("only", "");
            d.defaultRole = x.value("default", "");
            d.load = x.value("load", 2.0);
            d.shareable = x.value("share", true);
            for (const auto& r : x.value("ratings", Json::array())) d.ratings.push_back(r.get<std::string>());
            if (x.contains("uncovered")) { d.coverDuty = x.at("uncovered")[0].get<std::string>(); d.coverShare = x.at("uncovered")[1].get<double>(); }
            s.dutyList.push_back(d);
        }
    const Json pr = j.at("practiceReports");
    for (const auto& x : pr.at("offence")) s.offenceGroups.push_back(x.get<std::string>());
    for (const auto& x : pr.at("defence")) s.defenceGroups.push_back(x.get<std::string>());
    for (const auto& x : pr.at("specialTeams")) s.stGroups.push_back(x.get<std::string>());
    p.throw_if_any();
    return s;
}

double role_fit(const StaffDefs& sd, const Staff& s, const std::string& roleId)
{
    const StaffRole& r = sd.role(roleId);
    auto mean = [&](const std::vector<std::vector<int>>& list) {
        double sum = 0, w = 0;
        for (const auto& alts : list) {
            double best = 0;
            for (int i : alts) best = std::max(best, static_cast<double>(s.ratings[static_cast<std::size_t>(i)]));
            const double wt = alts.size() == 1 && r.weights.count(alts[0]) ? r.weights.at(alts[0]) : 1.0;
            sum += wt * best;
            w += wt;
        }
        return w > 0 ? sum / w : 0.0;
    };
    const double p = mean(r.primary);
    return r.secondary.empty() ? p : (2 * p + mean(r.secondary)) / 3.0;
}

void refresh_staff(const StaffDefs& sd, Staff& s)
{
    s.roleFit.clear();
    for (const auto& r : sd.roleOrder) s.roleFit[r] = round1(role_fit(sd, s, r));
    double sc = 0;
    for (const char* k : {"sc_athleticism", "sc_technique", "sc_mental", "sc_potential", "sc_character"}) sc += s.ratings[static_cast<std::size_t>(sd.rating(k))];
    sc /= 5.0;
    s.scoutGrade = sd.scoutGrades.empty() ? "" : sd.scoutGrades.front().second;
    for (const auto& [min, label] : sd.scoutGrades)
        if (sc >= min) s.scoutGrade = label;
}

ScoutSkills scout_skills(const StaffDefs& sd, const Staff& s)
{
    ScoutSkills k;
    k.staffId = s.id;
    k.athleticism = s.ratings[static_cast<std::size_t>(sd.rating("sc_athleticism"))];
    k.technique = s.ratings[static_cast<std::size_t>(sd.rating("sc_technique"))];
    k.mental = s.ratings[static_cast<std::size_t>(sd.rating("sc_mental"))];
    k.potential = s.ratings[static_cast<std::size_t>(sd.rating("sc_potential"))];
    k.character = s.ratings[static_cast<std::size_t>(sd.rating("sc_character"))];
    k.organisation = s.ratings[static_cast<std::size_t>(sd.rating("organisation"))];
    k.expertise = s.expertise;
    k.biases = s.biases;
    k.favouredGroup = s.expertise.empty() ? "" : s.expertise.front();
    return k;
}

Staff generate_staff(const StaffDefs& sd, const PlayerDefs& pd, const GeneratorData& gd, const FogSettings& fs, const std::string& roleId,
                     double quality, const std::string& teamId, int& nextId, Rng& rng)
{
    Staff s;
    char buf[16];
    std::snprintf(buf, sizeof buf, "S%04d", nextId++);
    s.id = buf;
    s.teamId = teamId;
    s.role = roleId;
    s.first = rng.pick(gd.first);
    s.last = rng.pick(gd.last);
    const StaffRole& r = sd.role(roleId);
    if (roleId == "Head coach" || roleId == "Position coach" || roleId == "Quality control coach") s.side = rng.chance(0.5) ? "offence" : "defence";
    std::vector<double> mean(sd.ratings.size(), sd.otherMean);
    for (const auto& alts : r.secondary)
        for (int i : alts) mean[static_cast<std::size_t>(i)] = std::max(mean[static_cast<std::size_t>(i)], sd.secondaryMean + quality * 0.5);
    for (const auto& alts : r.primary)
        for (int i : alts) mean[static_cast<std::size_t>(i)] = sd.primaryMean + quality;
    if (!s.side.empty()) mean[static_cast<std::size_t>(sd.rating(s.side))] = sd.primaryMean + quality;
    s.ratings.assign(sd.ratings.size(), 10);
    for (std::size_t i = 0; i < sd.ratings.size(); ++i) s.ratings[i] = clampi(roundi(rng.gauss(mean[i], sd.sd)), 1, 20);
    const auto& a = sd.ages.count(roleId) ? sd.ages.at(roleId) : sd.ages.at("default");
    s.age = clampi(roundi(rng.triangular(a[0], a[1], a[2])), 24, 75);
    s.ages.peak = clampi(roundi(rng.gauss(sd.peakMean, sd.peakSd)), 35, 65);
    s.ages.end = std::max(s.ages.peak + 4, clampi(roundi(rng.gauss(sd.endMean, sd.endSd)), 45, 78));
    // personality: coaches have the same traits as players (design 2b)
    {
        std::vector<double> w;
        for (const auto& pa : pd.personalityArchetypes) w.push_back(pa.weight);
        const auto& pa = pd.personalityArchetypes[static_cast<std::size_t>(rng.weighted(w))];
        s.personality.assign(pd.traits.size(), 10);
        for (std::size_t i = 0; i < pd.traits.size(); ++i) {
            auto it = pa.profile.find(static_cast<int>(i));
            s.personality[i] = clampi(roundi(it != pa.profile.end() ? rng.gauss(it->second, pd.personalityRollSd) : rng.gauss(pd.freeTraitMean, pd.freeTraitSd)), 1, 20);
        }
        roll_leadership(pd, pa, gd.prog.tails, s.personality, rng); // #184 74: staff, the same roll
        s.body = roll_body_on(pd, gd.prog, "Staff", rng); // #184 3, 10, 16, 19
        s.preferences = roll_preferences(pd.coachPreferences, pd.prefGen, s.personality, false, rng);
        // #27: the coaches' mind traits, independent 1-20 bell curves (a separate stream keeps the rest of the staff as before)
        Rng mr(Rng::hash("mind/" + s.id + "/" + s.first + " " + s.last), static_cast<std::uint64_t>(s.age) * 2 + 1);
        for (const char* k : {"learning", "adaptability", "consistency", "concentration", "clutch"})
            s.mind[k] = clampi(roundi(gd.prog.hiddenMean + tail_gauss(mr, gd.prog.hiddenSd, gd.prog.tails)), 1, 20);
    }
    const bool scout = roleId == "College scout" || roleId == "Pro scout" || roleId == "Director of player personnel";
    if (scout) {
        std::vector<std::string> groups;
        for (const auto& g : pd.groupOrder)
            if (g != "ST") groups.push_back(g);
        rng.shuffle(groups);
        const int ne = rng.range(sd.expertiseMin, sd.expertiseMax);
        s.expertise.assign(groups.begin(), groups.begin() + ne);
        std::vector<std::string> b = fs.biasTypes;
        rng.shuffle(b);
        const int nb = rng.range(sd.biasMin, sd.biasMax);
        s.biases.assign(b.begin(), b.begin() + std::min<int>(nb, static_cast<int>(b.size())));
    }
    refresh_staff(sd, s);
    const double fit = s.roleFit.at(roleId);
    s.potential = clampi(roundi(fit + std::max(0, s.ages.peak - s.age) * sd.potentialRoom + std::fabs(rng.gauss(0, 1))), roundi(fit), 20);
    return s;
}

std::vector<Staff> generate_team_staff(const StaffDefs& sd, const PlayerDefs& pd, const GeneratorData& gd, const FogSettings& fs,
                                       const std::string& teamId, int& nextId, Rng& rng)
{
    std::vector<Staff> out;
    const double quality = clampd(rng.gauss(0, sd.teamQualitySd), -3, 3);
    for (const auto& role : sd.teamStaff) out.push_back(generate_staff(sd, pd, gd, fs, role, quality, teamId, nextId, rng));
    return out;
}

} // namespace fmgmt
