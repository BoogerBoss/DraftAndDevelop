#include "footballmgmt/development.h"

#include <algorithm>
#include <cmath>

namespace fmgmt {

namespace {

std::array<double, 3> area_triple(const Json& j)
{
    return {j.value("physical", 0.0), j.value("technical", 0.0), j.value("mental", 0.0)};
}

} // namespace

DevSettings load_dev_settings(const DataDir& dir, const PlayerDefs& d)
{
    const Json j = dir.load("players/development.json");
    Problems p("players/development.json");
    DevSettings s;
    s.naturalGrowth = get_num(j, "naturalGrowth", p, 1.0);
    s.growthTaper = get_num(j, "growthTaper", p, 6);
    s.unusedRatingGrowth = get_num(j, "unusedRatingGrowth", p, 0.3);
    s.practiceGrowth = area_triple(j.at("practiceGrowth"));
    s.playingTimeGrowth = area_triple(j.at("playingTimeGrowth"));
    s.preEndDecline = area_triple(j.at("preEndDecline"));
    s.postEndDecline = area_triple(j.at("postEndDecline"));
    s.postEndExponent = get_num(j, "postEndExponent", p, 1.25);
    s.headroomFull = get_num(j, "headroomFull", p, 6.0);
    s.plateauHold = get_num(j, "plateauHold", p, 0.6);
    if (j.contains("cliff")) {
        const Json& cl = j.at("cliff");
        s.cliffExtra = {cl.at("extra").at("physical").get<double>(), cl.at("extra").at("technical").get<double>(), cl.at("extra").at("mental").get<double>()};
        s.cliffGrowth = cl.at("growth");
        s.cliffInjurySeverity = cl.at("injurySeverityForward");
    }
    if (j.contains("softCeiling")) {
        const Json& sc = j.at("softCeiling");
        s.softLimit = sc.at("limit");
        s.softRate = sc.at("rate");
        s.softCostExponent = sc.at("costExponent");
        s.softFocusWeight = sc.at("focusWeight");
    }
    s.practiceSlowsDecline = get_num(j, "practiceSlowsDecline", p, 0.35);
    s.outOfLeagueMultiplier = get_num(j, "outOfLeagueMultiplier", p, 2.5);
    s.missedSeasonMultiplier = get_num(j, "missedSeasonMultiplier", p, 2.0);
    s.workEthicWeight = get_num(j, "workEthicWeight", p);
    s.professionalismWeight = get_num(j, "professionalismWeight", p);
    s.coachabilityWeight = get_num(j, "coachabilityWeight", p);
    s.coachingEffect = get_num(j, "coachingEffect", p);
    s.growthNoise = get_num(j, "growthNoise", p);
    s.declineNoise = get_num(j, "declineNoise", p);
    s.proficiencyGainPerSeason = get_num(j, "proficiencyGainPerSeason", p);
    s.proficiencyUnusedDecay = get_num(j, "proficiencyUnusedDecay", p);
    const Json inj = j.at("injury");
    s.injuryLossPerSeverity = inj.value("lossPerSeverity", 1.2);
    s.injuryHealingProtection = inj.value("healingProtection", 140.0);
    s.injuryPotentialShare = inj.value("potentialShare", 0.5);
    const Json parts = inj.at("bodyParts");
    for (auto it = parts.begin(); it != parts.end(); ++it)
        for (const auto& r : it.value()) {
            try { s.injuryBodyParts[it.key()].push_back(d.rating(r.get<std::string>())); }
            catch (const DataError& e) { p.add(std::string("injury.bodyParts.") + it.key() + ": " + e.what()); }
        }
    const Json ret = j.at("retirement");
    for (const auto& x : ret.at("byYearsPastRegression")) s.retirementByYears.push_back({x[0].get<int>(), x[1].get<double>()});
    s.retireLowOverall = ret.value("lowOverall", 58.0);
    s.retireLowMult = ret.value("lowOverallMultiplier", 2.2);
    s.retireHighOverall = ret.value("highOverall", 80.0);
    s.retireHighMult = ret.value("highOverallMultiplier", 0.5);
    s.retireUnsignedMult = ret.value("unsignedMultiplier", 2.5);
    s.retireMaxAge = ret.value("maxAge", 44);
    s.retireOutOfLeague = ret.value("outOfLeagueSeason", 0.0);
    const Json g = j.at("guardrail");
    s.guardrailRating = g.value("rating", "acceleration");
    s.guardrailStart = g.value("start", 99);
    s.guardrailStartAge = g.value("startAge", 21);
    s.guardrailCheckAge = g.value("checkAge", 26);
    s.guardrailMin = g.value("minAtCheck", 97);
    try { d.rating(s.guardrailRating); } catch (const DataError& e) { p.add(std::string("guardrail: ") + e.what()); }
    if (s.growthTaper <= 0) p.add("growthTaper must be positive");
    p.throw_if_any();
    return s;
}

DevYear develop_one_year(const PlayerDefs& d, const DevSettings& s, Player& p, const DevInputs& in, Rng& rng)
{
    drift_preferences(d, p.preferences, p.age); // importance drifts slowly with age (Topic 5 S2)
    refresh(d, p);
    DevYear y;
    y.overallBefore = p.overall;
    for (int a = 0; a < 3; ++a) y.areaBefore[static_cast<std::size_t>(a)] = area_score(d, p, static_cast<Area>(a));

    const DevArchetypeDef& DA = d.dev_archetype(p.devArchetype);
    const RoleDef& role = d.role(p.bestRole.empty() ? p.position : p.bestRole);
    std::vector<bool> used(d.ratings.size(), false);
    std::array<double, 3> roleShare{};
    for (const auto& [i, w] : role.weights) {
        used[static_cast<std::size_t>(i)] = true;
        roleShare[static_cast<std::size_t>(d.ratings[static_cast<std::size_t>(i)].area)] += w / role.weightSum;
    }
    const double work = p.personality[static_cast<std::size_t>(d.trait("work_ethic"))];
    const double prof = p.personality[static_cast<std::size_t>(d.trait("professionalism"))];
    const double coachable = p.personality[static_cast<std::size_t>(d.trait("coachability"))];
    const double pers = (1.0 - s.workEthicWeight / 2 + s.workEthicWeight * work / 20.0) * (1.0 + s.professionalismWeight * (prof - 10.5) / 10.0);
    const double coachFactor = 1.0 + s.coachingEffect * (in.coaching - 0.5) * 2.0 * (1.0 - s.coachabilityWeight + s.coachabilityWeight * coachable / 20.0);
    const double envFactor = 1.0 + 0.2 * (in.environment - 0.5);
    const double gap = std::max(0, p.potential(d) - p.overall);
    double splitNorm = 0;
    for (int a = 0; a < 3; ++a) splitNorm += DA.split[static_cast<std::size_t>(a)] * roleShare[static_cast<std::size_t>(a)];
    if (splitNorm <= 0) splitNorm = 1;

    for (int a = 0; a < 3; ++a) {
        const auto ai = static_cast<std::size_t>(a);
        const AreaAges& ag = p.ages[ai];
        double nat = 0;
        if (p.age < ag.peak && gap > 0) {
            const double yrs = std::max(1, ag.peak - p.age);
            nat = gap * (DA.split[ai] / splitNorm) / yrs * s.naturalGrowth;
        }
        double practice = s.practiceGrowth[ai] * coachFactor * in.practiceQuality * in.practiceArea[ai];
        double playing = s.playingTimeGrowth[ai] * in.snapShare;
        if (in.outOfLeague) practice = playing = 0;
        if (in.missedSeason) playing = 0;
        // Practice and playing time build toward the potential; at the potential they only hold off
        // decline (the plateau between peak and peak end).
        double headroom = std::min(1.0, gap / s.headroomFull);
        // soft ceiling: at or past potential, invested growth still works a little for young players
        if (gap <= 0 && s.softLimit > 0) {
            const double over = static_cast<double>(p.overall - p.potential(d));
            const double ageWindow = p.age < ag.peak ? 1.0 : p.age >= ag.end ? 0.0 : static_cast<double>(ag.end - p.age) / std::max(1, ag.end - ag.peak);
            const double room = std::max(0.0, 1.0 - over / s.softLimit);
            headroom = s.softRate * ageWindow * std::pow(room, s.softCostExponent) * (1.0 + s.softFocusWeight * in.practiceFocus);
        }
        double hold = (practice + playing) * pers;
        double extra = hold * headroom;
        const double wearMult = a == static_cast<int>(Area::Physical) ? in.physicalGrowth : 1.0; // #32
        const double gf = std::max(0.0, 1.0 + rng.gauss(0, s.growthNoise * in.randomness));
        const double growthNat = (nat * envFactor * coachFactor) * pers * gf * wearMult;
        const double growthExtra = extra * gf * wearMult;
        y.natural += roleShare[ai] * nat * envFactor * coachFactor * pers * gf;
        (gap > 0 ? y.invested : y.soft) += roleShare[ai] * extra * gf;

        double dec;
        if (p.age <= ag.end) dec = s.preEndDecline[ai];
        else {
            dec = s.postEndDecline[ai] * std::pow(static_cast<double>(p.age - ag.end), s.postEndExponent) * DA.declineMultiplier[ai] * d.group(p.group).declineMultiplier;
            const double effort = std::min(1.0, (in.snapShare + in.coaching) / 1.5) * work / 20.0;
            dec *= 1.0 - s.practiceSlowsDecline * effort;
        }
        const double cliffPart = p.cliffAge > 0 && p.age >= p.cliffAge ? s.cliffExtra[ai] * (1.0 + s.cliffGrowth * (p.age - p.cliffAge)) : 0.0;
        dec += cliffPart; // over the cliff
        if (in.outOfLeague) dec *= s.outOfLeagueMultiplier;
        if (in.missedSeason) dec *= s.missedSeasonMultiplier;
        dec *= std::max(0.0, 1.0 + rng.gauss(0, s.declineNoise * in.randomness));
        // what practice and playing time did not spend on growth holds off decline (never below zero)
        if (p.age > ag.peak) dec = std::max(0.0, dec - (hold - extra) * s.plateauHold);
        {
            const double raw = dec; // split the year's decline into before-cliff and cliff parts
            const double cliffShare = cliffPart > 0 && raw > 0 ? std::min(1.0, cliffPart / std::max(raw, cliffPart)) : 0.0;
            y.cliff += roleShare[ai] * raw * cliffShare;
            y.decline += roleShare[ai] * raw * (1.0 - cliffShare);
        }

        // #22: practice's per-rating emphasis spreads the practice / playing part, averaging 1 over used ratings
        double emphMean = 1.0;
        if (in.practiceEmphasis.size() == d.ratings.size()) {
            double sum = 0;
            int n = 0;
            for (std::size_t i = 0; i < d.ratings.size(); ++i)
                if (static_cast<int>(d.ratings[i].area) == a && used[i]) { sum += in.practiceEmphasis[i]; ++n; }
            if (n > 0 && sum > 0) emphMean = sum / n;
        }
        for (std::size_t i = 0; i < d.ratings.size(); ++i) {
            if (static_cast<int>(d.ratings[i].area) != a) continue;
            double& r = p.ratings[i];
            const double taper = (99.0 - r) / (99.0 - r + s.growthTaper);
            const double emph = in.practiceEmphasis.size() == d.ratings.size() ? in.practiceEmphasis[i] / emphMean : 1.0;
            const double g = (growthNat + growthExtra * emph) * (used[i] ? 1.0 : s.unusedRatingGrowth) * std::max(0.0, taper);
            r = clampd(r + g - dec, 0, 99);
        }
    }

    // Proficiency: reps at his role raise it; unused roles fall back toward their floors.
    const int learning = p.hidden[static_cast<std::size_t>(d.hidden_index("learning"))];
    const std::string& mine = p.bestRole.empty() ? p.position : p.bestRole;
    for (auto& [r, v] : p.proficiency) {
        if (r == mine) v = clampi(roundi(v + s.proficiencyGainPerSeason * std::max(in.snapShare, 0.25) * (0.5 + learning / 100.0)), 1, 100);
        else if (std::find(d.group(p.group).roles.begin(), d.group(p.group).roles.end(), r) != d.group(p.group).roles.end())
            v = std::max(d.floor(mine, r), roundi(v - s.proficiencyUnusedDecay));
    }

    refresh(d, p);
    // the hard limit of the soft ceiling
    const int hardMax = p.potential(d) + static_cast<int>(s.softLimit);
    for (int guard = 0; guard < 20 && p.overall > hardMax && p.overall > y.overallBefore; ++guard) {
        for (const auto& [i, w] : role.weights) p.ratings[static_cast<std::size_t>(i)] = clampd(p.ratings[static_cast<std::size_t>(i)] - 0.5, 0, 99);
        refresh(d, p);
    }
    y.overallAfter = p.overall;
    for (int a = 0; a < 3; ++a) y.areaAfter[static_cast<std::size_t>(a)] = area_score(d, p, static_cast<Area>(a));
    return y;
}

int pre_age_veteran(const PlayerDefs& d, const DevSettings& s, Player& p, int fromAge, double snapShare, std::uint64_t seed)
{
    if (p.age <= fromAge) return p.overall;
    DevInputs in;
    in.snapShare = snapShare;
    auto run = [&](Player q) {
        const int to = p.age;
        Rng r(seed, 0x9e37u);
        for (int a = fromAge; a < to; ++a) {
            q.age = a;
            develop_one_year(d, s, q, in, r);
        }
        q.age = to;
        return q;
    };
    const Player plain = run(p);
    const double drop = p.overall - plain.overall;
    if (drop <= 0) return p.overall;
    Player lifted = p;
    for (auto& v : lifted.ratings) v = std::min(99.0, v + drop);
    refresh(d, lifted);
    const int prime = lifted.overall;
    const Player aged = run(lifted);
    p.ratings = aged.ratings;
    p.proficiency = aged.proficiency;
    refresh(d, p);
    return prime;
}

double apply_injury(const PlayerDefs& d, const DevSettings& s, Player& p, const std::string& bodyPart, int severity)
{
    if (severity >= s.cliffInjurySeverity && p.cliffAge > 0) p.cliffAge = std::max(p.age + 1, p.cliffAge - 1); // a serious injury brings the cliff forward
    auto it = s.injuryBodyParts.find(bodyPart);
    if (it == s.injuryBodyParts.end()) throw DataError("unknown body part '" + bodyPart + "'");
    const int healing = p.hidden[static_cast<std::size_t>(d.hidden_index("healing"))];
    const double each = severity / 10.0 * s.injuryLossPerSeverity * std::max(0.0, 1.0 - healing / s.injuryHealingProtection);
    double total = 0;
    for (int i : it->second) {
        double& r = p.ratings[static_cast<std::size_t>(i)];
        const double before = r;
        r = clampd(r - each, 0, 99);
        total += before - r;
    }
    int& pot = p.hidden[static_cast<std::size_t>(d.hidden_index("potential"))];
    pot = clampi(roundi(pot - each * s.injuryPotentialShare), 1, 99);
    refresh(d, p);
    return total;
}

double retirement_chance(const PlayerDefs& d, const DevSettings& s, const Player& p, bool unsigned_)
{
    if (p.age >= s.retireMaxAge) return 1.0;
    const int past = p.age - d.group(p.group).defaultRegression;
    double c = 0;
    for (const auto& [y, chance] : s.retirementByYears)
        if (past >= y) c = chance;
    if (p.overall < s.retireLowOverall) c *= s.retireLowMult;
    if (p.overall > s.retireHighOverall) c *= s.retireHighMult;
    if (unsigned_) c *= s.retireUnsignedMult;
    return clampd(c, 0, 1);
}

std::vector<double> guardrail_curve(const PlayerDefs& d, const DevSettings& s, int years, Rng& rng, Player* out)
{
    Player p;
    p.id = "GUARDRAIL";
    p.first = "Guardrail";
    p.last = "Test";
    p.group = "WR";
    p.position = "Boundary";
    p.age = s.guardrailStartAge;
    p.ratings.assign(d.ratings.size(), 40);
    const GroupDef& g = d.group(p.group);
    for (const auto& [i, v] : g.physical) p.ratings[static_cast<std::size_t>(i)] = v;
    for (const auto& [i, w] : d.role(p.position).weights)
        if (d.ratings[static_cast<std::size_t>(i)].area != Area::Physical) p.ratings[static_cast<std::size_t>(i)] = 62;
    const int acc = d.rating(s.guardrailRating);
    p.ratings[static_cast<std::size_t>(acc)] = s.guardrailStart;
    p.hidden.assign(d.hidden.size(), 50);
    p.tendencies.assign(d.tendencies.size(), 50);
    p.personality.assign(d.traits.size(), 11);
    for (const auto& r : d.graded_roles(p.group)) p.proficiency[r] = r == p.position ? 100 : d.floor(p.position, r);
    for (int a = 0; a < 3; ++a) p.ages[static_cast<std::size_t>(a)] = {g.areaAges[static_cast<std::size_t>(a)][0], g.areaAges[static_cast<std::size_t>(a)][1]};
    p.devArchetype = "Prime athlete";
    p.prospectType = "Blue chip";
    p.prospectProfile = "Traits-based";
    refresh(d, p);
    p.hidden[static_cast<std::size_t>(d.hidden_index("potential"))] = std::min(99, p.overall + 15);
    std::vector<double> curve{p.ratings[static_cast<std::size_t>(acc)]};
    for (int y = 0; y < years; ++y) {
        DevInputs in;
        in.snapShare = 0.85;
        in.coaching = 0.5;
        develop_one_year(d, s, p, in, rng);
        p.age++;
        curve.push_back(p.ratings[static_cast<std::size_t>(acc)]);
    }
    if (out) *out = p;
    return curve;
}

} // namespace fmgmt
