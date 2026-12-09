#include "footballmgmt/fog.h"
#include "footballmgmt/tendencies.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/rng.h"

namespace fmgmt {

std::string FogSettings::letter(double v) const
{
    std::string g = letterScale.empty() ? "?" : letterScale.front().first;
    for (const auto& [grade, min] : letterScale)
        if (v >= min) g = grade;
    return g;
}

int FogSettings::letter_index(const std::string& grade) const
{
    for (std::size_t i = 0; i < letterScale.size(); ++i)
        if (letterScale[i].first == grade) return static_cast<int>(i);
    return -1;
}

double FogSettings::letter_share(double pct) const
{
    double share = 0;
    for (const auto& [from, s] : letterShares)
        if (pct >= from) share = s;
    return share;
}

FogSettings load_fog_settings(const DataDir& dir, const PlayerDefs& d)
{
    const Json j = dir.load("fog/fog.json");
    Problems p("fog/fog.json");
    FogSettings f;
    f.tendencyData = dir.load("players/tendencies.json"); // #74
    {
        const Json L = dir.load("fog/scout-lines.json"); // #184
        f.lineSolid = L.value("solid", 3.0);
        f.linePlus = L.value("plus", 6.0);
        f.lineMax = L.value("maxLines", 6);
        for (const auto& x : L.at("lines")) {
            FogSettings::RatingLine rl;
            try { rl.rating = d.rating(x.at("rating").get<std::string>()); } catch (const DataError& e) { p.add(std::string("scout-lines: ") + e.what()); continue; }
            rl.roll = x.value("basis", std::string("roll")) == "roll";
            if (x.at("bands").size() != 5) { p.add("scout-lines: " + x.at("rating").get<std::string>() + " needs five bands"); continue; }
            for (std::size_t k = 0; k < 5; ++k) rl.bands[k] = x.at("bands")[k].get<std::string>();
            f.ratingLines.push_back(rl);
        }
        const Json H = L.value("hands", Json::object());
        f.handsAt = H.value("at", 0.75);
        f.bigHands = H.value("big", f.bigHands);
        f.smallHands = H.value("small", f.smallHands);
    }
    int last = -1;
    for (const auto& x : j.at("letterScale")) {
        f.letterScale.push_back({x.at("grade").get<std::string>(), x.at("min").get<int>()});
        if (x.at("min").get<int>() <= last) p.add("letterScale must be in increasing order");
        last = x.at("min").get<int>();
    }
    f.noiseBase = get_num(j, "noiseBase", p);
    f.noiseFloor = get_num(j, "noiseFloor", p);
    f.skillHigh = get_num(j, "skillHigh", p);
    f.skillSpan = get_num(j, "skillSpan", p);
    f.expertiseBonus = get_num(j, "expertiseBonus", p);
    const Json c = j.at("confidence");
    f.confBase = c.value("base", 0.12);
    f.confPerPct = c.value("perPct", 0.62);
    f.confPerSkill = c.value("perSkill", 0.22);
    f.confNoise = c.value("noise", 0.06);
    f.verdictThresholds.clear();
    for (const auto& x : j.at("verdictThresholds")) f.verdictThresholds.push_back(x.get<int>());
    for (const auto& x : j.at("roundCutoffs")) f.roundCutoffs.push_back(x.get<double>());
    for (const auto& x : j.at("dayOfRound")) f.dayOfRound.push_back(x.get<std::string>());
    if (f.roundCutoffs.size() != f.dayOfRound.size()) p.add("roundCutoffs and dayOfRound must have the same length");
    for (const auto& x : j.at("roleVerdicts")) f.roleVerdicts.push_back({x.at("min").get<int>(), x.at("label").get<std::string>()});
    f.potentialNoiseBase = get_num(j, "potentialNoiseBase", p);
    f.potentialNoiseFloor = j.value("potentialNoiseFloor", 6.0);
    f.potentialBandOffset = j.value("potentialBandOffset", 0.333);
    // #25 seasonal bands
    if (!j.contains("seasonalBands")) p.add("seasonalBands is missing");
    else {
        const Json& B = j.at("seasonalBands");
        auto arr4 = [&](const char* k, std::array<double, 4>& out) {
            const Json& a = B.at(k);
            if (a.size() != 4) { p.add(std::string("seasonalBands.") + k + " needs 4 values (rookie, year 2, year 3, year 4+)"); return; }
            for (std::size_t i = 0; i < 4; ++i) out[i] = a[i].get<double>();
        };
        arr4("open", f.bands.open);
        arr4("floor", f.bands.floor);
        for (std::size_t i = 0; i < 4; ++i)
            if (f.bands.floor[i] > f.bands.open[i]) p.add("seasonalBands: a floor wider than its opening width");
        f.bands.exactAt = B.value("exactAt", 0.5);
        f.bands.newTeam = B.value("newTeam", 2.0);
        f.bands.seasonWithYou = B.value("seasonWithYou", 1.0);
        f.bands.offseasonExposure = B.value("offseasonExposure", 0.5);
        f.bands.injuryReopen = B.value("injuryReopen", 3.0);
        for (const auto& x : B.value("injuryTiers", Json::array())) f.bands.injuryTiers.push_back(x.get<std::string>());
        f.bands.othersBase = B.at("others").value("base", 11.0);
        f.bands.othersFloor = B.at("others").value("floor", 2.0);
        const Json& P = B.at("potential");
        f.bands.potStart = {P.at("start")[0].get<double>(), P.at("start")[1].get<double>()};
        f.bands.potStep = {P.at("step")[0].get<double>(), P.at("step")[1].get<double>()};
        f.bands.potOlderPerYear = P.value("olderPerYear", 1.3);
        f.bands.potFloor = P.value("floor", 6.0);
        f.bands.potOwnFloor = P.value("ownVeteranFloor", 4.0);
        f.bands.potOwnYear = P.value("ownVeteranYear", 4);
        f.bands.potMargin = P.value("margin", 16.0);
        f.bands.potInjuryWiden = P.value("injuryWiden", 6.0);
        for (const auto& x : P.value("potentialInjuryTiers", Json::array())) f.bands.potInjuryTiers.push_back(x.get<std::string>());
        const Json& M = B.at("meter");
        for (std::size_t i = 0; i < 3; ++i) {
            f.bands.meterCurrent[i] = M.at("current")[i].get<double>();
            f.bands.meterPotential[i] = M.at("potential")[i].get<double>();
            f.bands.meterLetter[i] = M.at("letter")[i].get<double>();
        }
    }
    // #36 tracks
    if (!j.contains("tracks")) p.add("tracks is missing");
    else {
        f.tracks = j.at("tracks");
        const Json& U = f.tracks.at("unlocks");
        for (const auto& x : U.at("letters")) f.letterShares.push_back({x[0].get<double>(), x[1].get<double>()});
        f.verdictAt.clear();
        for (const auto& x : U.at("verdictAt")) f.verdictAt.push_back(x.get<int>());
        if (f.verdictAt.size() != f.verdictThresholds.size()) p.add("tracks.unlocks.verdictAt must match verdictThresholds");
        f.verdictThresholds = f.verdictAt;
        f.archetypeAt = U.value("archetypeAt", 40);
        f.tendencyStrongAt = U.value("tendencyStrongAt", 40);
        f.tendencyMildAt = U.value("tendencyMildAt", 75);
        f.personalityAt = U.value("personalityAt", 50);
        f.notesStrongAt = U.value("notesStrongAt", 50);
        f.notesSubtleAt = U.value("notesSubtleAt", 75);
        f.traitStrongAt = U.value("traitStrongAt", 25);
        f.traitMostAt = U.value("traitMostAt", 75);
        f.traitSubtleAt = U.value("traitSubtleAt", 90);
        f.medicalNotesAt = U.value("medicalNotesAt", 50);
        f.healingAt = U.value("healingAt", 75);
        f.medicalCap = f.tracks.value("medicalCap", 90.0);
        for (const char* k : {"football", "character", "medical"})
            if (!f.tracks.at("floors").contains(k)) p.add(std::string("tracks.floors.") + k + " is missing");
    }
    f.biasMagnitude = get_num(j, "biasMagnitude", p);
    for (const auto& x : j.at("biasTypes")) f.biasTypes.push_back(x.get<std::string>());
    f.potentialLean = j.value("potentialLean", 3.0);
    if (j.contains("projection")) {
        const Json& pj = j.at("projection");
        f.hardWidth = {pj.at("hardWidth")[0].get<double>(), pj.at("hardWidth")[1].get<double>()};
        f.hardNarrowing = pj.value("hardNarrowing", 0.35);
        f.hardLineError = pj.value("hardLineError", 0.5);
        f.linesAtPct = pj.value("linesAtPct", 25);
    }
    f.publicBoardNoise = get_num(j, "publicBoardNoise", p);
    f.falseNoteChance = get_num(j, "falseNoteChance", p);
    for (const auto& x : j.at("hiddenNotes")) {
        FogSettings::HiddenNote n;
        try { n.hidden = d.hidden_index(x.at("hidden")); } catch (const DataError& e) { p.add(std::string("hiddenNotes: ") + e.what()); continue; }
        n.above = x.value("above", -1.0);
        n.below = x.value("below", -1.0);
        n.text = x.at("text");
        n.source = x.value("source", "scout");
        f.hiddenNotes.push_back(n);
    }
    for (const auto& x : j.at("traitNotes")) {
        FogSettings::TraitNote n;
        try { n.trait = d.trait(x.at("trait")); } catch (const DataError& e) { p.add(std::string("traitNotes: ") + e.what()); continue; }
        n.above = x.value("above", -1.0);
        n.below = x.value("below", -1.0);
        n.text = x.at("text");
        n.tape = x.value("track", std::string()) == "tape";
        f.traitNotes.push_back(n);
    }
    if (f.note_count() > 64) p.add("at most 64 notes (hiddenNotes + traitNotes): the knowledge layer keeps one bit each");
    f.tendencyNoteThreshold = j.value("tendencyNoteThreshold", 20);
    p.throw_if_any();
    return f;
}

// ------------------------------------------------------------------ #25 bands and the meter

double s_curve(double p)
{
    p = std::clamp(p, 0.0, 1.0);
    return 3.0 * p * p - 2.0 * p * p * p;
}

double others_half_width(const FogSettings& fs, double footballPct)
{
    return fs.bands.othersBase * (1.0 - std::clamp(footballPct, 0.0, 100.0) / 100.0) + fs.bands.othersFloor;
}

double potential_year_width(const FogSettings& fs, const Player& p, bool own)
{
    const auto& B = fs.bands;
    const double hard = std::clamp(p.readability, 0.0, 1.0);
    const bool prospect = p.status == Status::DraftProspect;
    const int seasons = prospect ? 0 : std::max(0, p.yearsPro);
    const double entryAge = prospect ? p.age : p.age - seasons; // the age he entered the league
    const double start = B.potStart[0] + (B.potStart[1] - B.potStart[0]) * hard - B.potOlderPerYear * std::max(0.0, entryAge - 21.0);
    const double step = B.potStep[0] + (B.potStep[1] - B.potStep[0]) * hard;
    const double floor = own && !prospect && seasons + 1 >= B.potOwnYear ? B.potOwnFloor : B.potFloor;
    return std::max(floor, start - step * seasons);
}

double potential_width(const FogSettings& fs, const Player& p, double footballPct, bool own, bool injured)
{
    if (footballPct <= 0) return 0;
    double w = potential_year_width(fs, p, own) + fs.bands.potMargin * (1.0 - s_curve(footballPct / 100.0));
    if (injured) w += fs.bands.potInjuryWiden;
    return w;
}

int meter_current(const FogSettings& fs, double halfWidth)
{
    const auto& M = fs.bands.meterCurrent;
    if (halfWidth <= fs.bands.exactAt) return 4;
    if (halfWidth >= M[0]) return 1;
    if (halfWidth >= M[1]) return 2;
    return 3;
}

int meter_potential(const FogSettings& fs, double width)
{
    const auto& M = fs.bands.meterPotential;
    if (width <= 0) return 0;
    if (width >= M[0]) return 1;
    if (width >= M[1]) return 2;
    if (width >= M[2]) return 3;
    return 4;
}

int meter_letter(const FogSettings& fs, double conf)
{
    const auto& M = fs.bands.meterLetter;
    if (conf < M[0]) return 1;
    if (conf < M[1]) return 2;
    if (conf < M[2]) return 3;
    return 4;
}

// ------------------------------------------------------------------ #36 notes: which track and from what %

NoteSpec note_spec(const FogSettings& fs, const PlayerDefs& d, const Player& truth, int i)
{
    NoteSpec n;
    const int nh = static_cast<int>(fs.hiddenNotes.size());
    auto strong = [](double v) { return v >= 17 || v <= 4; };
    if (i < nh) {
        const auto& r = fs.hiddenNotes[static_cast<std::size_t>(i)];
        const double v = truth.hidden[static_cast<std::size_t>(r.hidden)];
        n.hit = (r.above >= 0 && v >= r.above) || (r.below >= 0 && v <= r.below);
        n.text = r.text;
        n.source = r.source;
        const std::string key = d.hidden[static_cast<std::size_t>(r.hidden)].key;
        if (r.source == "medical") {
            n.track = TrMedical;
            n.from = key == "recovery" ? fs.healingAt : fs.medicalNotesAt;
        } else if (key == "learning" || key == "adaptability") {
            n.track = TrCharacter; // #36 section 2: learning and adaptability at character 75 (Rob 2026-11-20)
            n.from = fs.traitMostAt;
        } else {
            n.track = TrFootball;
            n.from = !n.hit || strong(v) ? fs.notesStrongAt : fs.notesSubtleAt;
        }
    } else {
        const auto& r = fs.traitNotes[static_cast<std::size_t>(i - nh)];
        const double v = truth.personality[static_cast<std::size_t>(r.trait)];
        n.hit = r.above >= 0 && r.below >= 0 ? v >= r.above && v <= r.below : (r.above >= 0 && v >= r.above) || (r.below >= 0 && v <= r.below);
        n.text = r.text;
        n.source = "scout";
        n.track = r.tape ? TrFootball : TrCharacter; // #184 82: motor is read from tape
        n.from = r.tape ? fs.notesStrongAt : !n.hit || strong(v) ? fs.traitStrongAt : fs.traitMostAt;
    }
    return n;
}

RatingRefs rating_refs(const PlayerDefs& d, const std::vector<Player>& players)
{
    // #184: each group's league mean and top-2.5 % line per rating, over rostered players
    std::map<std::pair<std::string, int>, std::vector<double>> vals;
    for (const auto& p : players)
        if (p.status == Status::Roster)
            for (std::size_t i = 0; i < d.ratings.size() && i < p.ratings.size(); ++i) vals[{p.group, static_cast<int>(i)}].push_back(p.ratings[i]);
    RatingRefs r;
    for (auto& [key, v] : vals) {
        if (v.size() < 5) continue;
        std::sort(v.begin(), v.end());
        double sum = 0;
        for (double x : v) sum += x;
        r.bySlot[key] = {sum / static_cast<double>(v.size()), v[std::min(v.size() - 1, static_cast<std::size_t>(0.975 * static_cast<double>(v.size())))]};
    }
    return r;
}

double bias_shift(const FogSettings& fs, const PlayerDefs& d, const Player& t, const ScoutSkills& scout)
{
    const GroupDef& g = d.group(t.group);
    double s = 0;
    for (const auto& b : scout.biases) {
        if (b == "size") { // #184 6: height and weight together, against his body group
            const BodyDef& bd = d.body(t.body.group.empty() ? d.body_group(t.group, t.position) : t.body.group);
            s += clampd(((t.body.weightLb - bd.weight.mean) / bd.weight.sd + (t.body.heightIn - bd.height.mean) / bd.height.sd) / 2.0, -2, 2) * 0.5;
        }
        else if (b == "speed") {
            const int sp = d.rating("speed");
            const double mean = g.physical.count(sp) ? g.physical.at(sp) : 75.0;
            s += clampd((t.ratings[static_cast<std::size_t>(sp)] - mean) / 8.0, -2, 2) * 0.5;
        } else if (b == "production") s += area_score(d, t, Area::Technical) >= 62 ? 1.0 : 0.0; // a polished college producer
        else if (b == "technique") s += area_score(d, t, Area::Technical) >= area_score(d, t, Area::Physical) - 8 ? 1.0 : 0.0;
        else if (b == "small schools") s += t.smallSchool ? 1.0 : 0.0;
        else if (b == "avoids character risks") {
            const bool risk = t.personality[static_cast<std::size_t>(d.trait("professionalism"))] <= 7 || t.personality[static_cast<std::size_t>(d.trait("ego"))] >= 16;
            s -= risk ? 1.0 : 0.0;
        } else if (b == "favours a position") s += t.group == scout.favouredGroup ? 1.0 : 0.0;
    }
    return clampd(s * fs.biasMagnitude, -fs.biasMagnitude, fs.biasMagnitude);
}

PlayerKnowledge assess(const FogSettings& fs, const PlayerDefs& d, const Player& truth, const AssessContext& ctx)
{
    static const ScoutSkills kNobody{};
    const ScoutSkills& sc = ctx.scout ? *ctx.scout : kNobody;
    PlayerKnowledge k;
    k.playerId = truth.id;
    k.pctScouted = clampi(ctx.pct, 0, 100);
    k.pctCharacter = clampi(ctx.pctCharacter >= 0 ? ctx.pctCharacter : ctx.pct, 0, 100);
    k.pctMedical = clampi(ctx.pctMedical >= 0 ? ctx.pctMedical : ctx.pct, 0, 100);
    k.source = ctx.practice ? "practice" : "scouting";
    k.scoutId = sc.staffId;
    k.full = ctx.full;
    const int pct = k.pctScouted, pctC = k.pctCharacter, pctM = k.pctMedical;
    const bool prospect = truth.status == Status::DraftProspect;
    const bool own = ctx.ownHalfWidth >= 0; // #25 section 2: an own player's seasonal band
    const bool exact = own && ctx.ownHalfWidth <= fs.bands.exactAt;
    k.exact = exact;
    const KeyedNoise kn{ctx.seed ^ Rng::hash("fog/" + ctx.teamId)};
    const std::string base = truth.id + "/";
    // the new-year reset for another team's player (Rob 2026-12-07): a wider read leaning toward last year's overall
    const bool reset = !own && truth.status != Status::DraftProspect && ctx.othersOpen > 0;
    const double widen = reset ? 1.0 + ctx.othersWiden * ctx.othersOpen : 1.0;
    const double lean = reset && ctx.othersLast > 0 ? ctx.othersLean * ctx.othersOpen * (ctx.othersLast - truth.overall) : 0.0;
    const bool expert = std::find(sc.expertise.begin(), sc.expertise.end(), truth.group) != sc.expertise.end();
    auto skill = [&](Area a) {
        const double s = a == Area::Physical ? sc.athleticism : a == Area::Technical ? sc.technique : sc.mental;
        return clampd(s + (expert ? fs.expertiseBonus : 0.0), 1, 20);
    };
    auto err = [&](double sk, double atPct) {
        if (exact) return 0.0;
        const double e = (fs.noiseBase * (1.0 - atPct / 100.0) + fs.noiseFloor) * (fs.skillHigh - sk / 20.0 * fs.skillSpan);
        return own ? std::min(e, ctx.ownHalfWidth * 0.5) : e * widen; // own: the read sits inside his band
    };
    const double bias = bias_shift(fs, d, truth, sc);
    const double truePot = truth.overallPotential;
    // #2 section 9: projection difficulty (prospects): slower-narrowing potential estimates and more misjudged ratings
    // for a hard read; a scout's leaning moves the potential band too (+/- potentialLean)
    const double hard = prospect ? clampd(truth.readability, 0, 1) : 0.0;
    const double potBias = prospect && fs.biasMagnitude > 0 ? clampd(bias / fs.biasMagnitude, -1, 1) * fs.potentialLean : 0.0;
    const double potSkill = clampd(sc.potential + (expert ? fs.expertiseBonus : 0.0), 1, 20);

    // The scout's estimate of every rating at a given % (same noise, smaller as % rises; own: inside his band).
    auto estimate = [&](double atPct) {
        std::vector<double> est(d.ratings.size());
        for (std::size_t i = 0; i < d.ratings.size(); ++i) {
            double e = truth.ratings[i] + lean + kn.gauss(base + "r" + std::to_string(i)) * err(skill(d.ratings[i].area), atPct) * (1.0 + fs.hardLineError * hard);
            if (own) e = clampd(e, truth.ratings[i] - ctx.ownHalfWidth, truth.ratings[i] + ctx.ownHalfWidth);
            est[i] = clampd(e, 0, 99);
        }
        return est;
    };
    auto est_overall = [&](const std::vector<double>& est) {
        Player view = truth; // a copy: the scout's picture of the player
        view.ratings = est;
        return role_overall(d, view, truth.bestRole.empty() ? truth.position : truth.bestRole) + (own ? 0.0 : bias);
    };
    auto pot_est = [&](double atPct) { // #25 3b: never exact, an error floor scouting can't remove
        const double slow = atPct * (1.0 - fs.hardNarrowing * hard); // a hard read narrows slower
        return truePot + potBias + kn.gauss(base + "pot") * (fs.potentialNoiseBase * (1.0 - slow / 100.0) + fs.potentialNoiseFloor) * (fs.skillHigh - potSkill / 20.0 * fs.skillSpan);
    };
    auto value_at = [&](double atPct) {
        Player view = truth; // the scout's picture picks the role he values him at
        view.ratings = estimate(atPct);
        return draft_value(d, view, est_overall(view.ratings), pot_est(atPct));
    };
    auto verdict_at = [&](int atPct, int tier) -> std::string {
        if (prospect) {
            const double v = value_at(atPct);
            int round = static_cast<int>(fs.roundCutoffs.size()) + 1;
            for (std::size_t r = 0; r < fs.roundCutoffs.size(); ++r)
                if (v >= fs.roundCutoffs[r]) { round = static_cast<int>(r) + 1; break; }
            const int rounds = static_cast<int>(fs.roundCutoffs.size());
            if (round > rounds) return "Priority free agent";
            if (tier == 0) return fs.dayOfRound[static_cast<std::size_t>(round - 1)];
            if (tier == 1) {
                const int lo = std::max(1, round - (round == rounds ? 1 : 0)), hi = std::min(rounds, round + (round == rounds ? 0 : 1));
                return "Rounds " + std::to_string(lo) + "–" + std::to_string(hi);
            }
            const double top = round == 1 ? 99.0 : fs.roundCutoffs[static_cast<std::size_t>(round - 2)];
            const double bottom = fs.roundCutoffs[static_cast<std::size_t>(round - 1)];
            return std::string(v >= (top + bottom) / 2 ? "Early" : "Late") + " round " + std::to_string(round);
        }
        const double o = est_overall(estimate(atPct));
        std::string label = fs.roleVerdicts.back().second;
        double lo = 0, hi = 99;
        for (std::size_t i = 0; i < fs.roleVerdicts.size(); ++i)
            if (o >= fs.roleVerdicts[i].first) {
                label = fs.roleVerdicts[i].second;
                lo = fs.roleVerdicts[i].first;
                hi = i == 0 ? 99 : fs.roleVerdicts[i - 1].first;
                break;
            }
        if (tier == 0) return label;
        if (tier == 1) {
            std::string lower = label;
            if (!lower.empty() && lower[0] >= 'A' && lower[0] <= 'Z' && lower.rfind("All-", 0) != 0 && lower.rfind("Pro ", 0) != 0) lower[0] = static_cast<char>(lower[0] - 'A' + 'a');
            return std::string(o >= (lo + hi) / 2 ? "High-end " : "Low-end ") + lower;
        }
        return label + " (est. " + std::to_string(roundi(o)) + ")";
    };

    const std::vector<double> est = estimate(pct);
    const double estO = est_overall(est);
    {
        Player view = truth;
        view.ratings = est;
        k.draftValue = draft_value(d, view, estO, pot_est(pct));
    }

    // Verdict and how it narrowed (F1, #36 section 2): none under the first threshold.
    for (std::size_t t = 0; t < fs.verdictThresholds.size(); ++t)
        if (pct >= fs.verdictThresholds[t]) k.verdictHistory.push_back({fs.verdictThresholds[t], verdict_at(fs.verdictThresholds[t], static_cast<int>(t))});
    if (!k.verdictHistory.empty()) {
        int tier = 0;
        for (std::size_t t = 0; t < fs.verdictThresholds.size(); ++t)
            if (pct >= fs.verdictThresholds[t]) tier = static_cast<int>(t);
        k.verdict = verdict_at(pct, tier);
    }

    // Bands (#25): own players their seasonal half-width; others from the football %; potential the year width + margin
    if (pct > 0 || own) {
        const double w = own ? ctx.ownHalfWidth : others_half_width(fs, pct) * widen;
        k.overallHalfWidth = exact ? 0.0 : w;
        k.overallMeter = meter_current(fs, k.overallHalfWidth);
        const double o = exact ? truth.overall : estO;
        k.overallBand = std::pair<int, int>{clampi(roundi(o - k.overallHalfWidth), 0, 99), clampi(roundi(o + k.overallHalfWidth), 0, 99)};
        const double pw = potential_width(fs, truth, own ? std::max(pct, 1) : pct, own, ctx.potentialInjury);
        if (pw > 0) {
            const int width = std::min(98, std::max(1, roundi(pw)));
            const double offset = (kn.unit(base + "potoff") * 2.0 - 1.0) * fs.potentialBandOffset * width; // #25 3b
            const int lo = clampi(roundi(pot_est(pct) - width / 2.0 + offset), 1, 99 - width);
            k.potentialBand = {lo, lo + width};
            k.potentialKnown = true;
            k.potentialMeter = meter_potential(fs, width);
            if (!own) { // #36: a letter range for anyone not on your team, one letter at the floor
                const std::string a = fs.letter(lo), b = fs.letter(lo + width);
                k.potentialLetters = a == b ? a : a + " to " + b;
            }
        }
    }

    // Area grades (25 %), archetype (40 %), personality archetype (character 50 %)
    if (pct >= fs.verdictThresholds.front()) {
        Player view = truth;
        view.ratings = est;
        k.areaGrades["athleticism"] = fs.letter(area_score(d, view, Area::Physical) + bias);
        k.areaGrades["technical"] = fs.letter(area_score(d, view, Area::Technical) + bias);
        k.areaGrades["mental"] = fs.letter(area_score(d, view, Area::Mental) + bias);
    }
    if (pct >= fs.archetypeAt) {
        std::vector<int> tend(d.tendencies.size());
        for (std::size_t i = 0; i < tend.size(); ++i)
            tend[i] = clampi(roundi(truth.tendencies[i] + kn.gauss(base + "t" + std::to_string(i)) * err(skill(Area::Mental), pct) * 0.3), 1, 20); // #74: 1-20
        k.archetypeGuess = derive_archetype_from(d, truth.group, est, tend);
        // #74 A6: the style the scouts read from tape (the fogged tendencies; possibly wrong)
        if (!fs.tendencyData.is_null() && pct >= fs.tendencyMildAt) {
            k.styleGuess = style_label(d, fs.tendencyData, truth.group, tend);
            if (!k.styleGuess.empty()) k.notes.push_back({"Style: leans " + k.styleGuess, "scout", sc.staffId, k.styleGuess == style_label(d, fs.tendencyData, truth.group, truth.tendencies)});
        }
    }
    if (pctC >= fs.personalityAt) {
        std::vector<int> traits(d.traits.size());
        const double chSkill = clampd(sc.character, 1, 20);
        for (std::size_t i = 0; i < traits.size(); ++i)
            traits[i] = clampi(roundi(truth.personality[i] + kn.gauss(base + "p" + std::to_string(i)) * err(chSkill, pctC) / 4.0), 1, 20);
        k.personalityGuess = derive_personality(d, traits);
    }

    // "What the scout says" (#2 section 9): lines from the scout's per-rating belief and his potential read, so they
    // never contradict his band; a wrong line comes from a misjudged rating. Placeholder line set (the library is polish).
    if (prospect && pct >= fs.linesAtPct) {
        Player view = truth;
        view.ratings = est;
        const double room = pot_est(pct) - estO;
        if (room >= 15) k.scoutLines.push_back("Two or three years away");
        else if (room >= 9) k.scoutLines.push_back("Will need a year or two");
        else if (room <= 4) k.scoutLines.push_back(estO >= 62 ? "Ready to play now" : "Close to a finished product");
        // growth timing, read through the fog (a hard read blurs it)
        const double timing = truth.dials.timing + kn.gauss(base + "timing") * (0.25 + 0.5 * hard) * (1.0 - pct / 200.0);
        if (timing < 0.6) k.scoutLines.push_back("Could click quickly");
        else if (timing > 1.4) k.scoutLines.push_back("Will need patience");
        // body
        const int fill = truth.body.settledLb - truth.body.weightLb;
        if (fill >= 6) k.scoutLines.push_back("Body still filling out");
        else if (fill <= -6) k.scoutLines.push_back("Needs to drop weight to keep his speed");
        else if (truth.age >= 23) k.scoutLines.push_back("Maxed out physically");
        // standouts and holes among the ratings his role uses, against his own level
        const RoleDef& role = d.role(truth.bestRole.empty() ? truth.position : truth.bestRole);
        int hi = -1, lo = -1;
        double hiV = -1e9, loV = 1e9;
        for (const auto& [i, wt] : role.weights) {
            if (d.ratings[static_cast<std::size_t>(i)].column == ColOutside || wt < 2) continue;
            const double v = est[static_cast<std::size_t>(i)] - estO;
            if (v > hiV) { hiV = v; hi = i; }
            if (v < loV) { loV = v; lo = i; }
        }
        auto lower = [](std::string s) { if (!s.empty() && s[0] >= 'A' && s[0] <= 'Z') s[0] = static_cast<char>(s[0] - 'A' + 'a'); return s; };
        if (hi >= 0 && hiV >= 12) k.scoutLines.push_back("Elite " + lower(d.ratings[static_cast<std::size_t>(hi)].label));
        if (lo >= 0 && loV <= -12) k.scoutLines.push_back(d.ratings[static_cast<std::size_t>(lo)].label + " needs work");
        // style (#184 18: "Long and physical" stays, against his body group; "Pure speed" and "Sees the game early" are
        // replaced by the rating lines below)
        const double st = est[static_cast<std::size_t>(d.rating("strength"))];
        const std::string bg = truth.body.group.empty() ? d.body_group(truth.group, truth.position) : truth.body.group;
        const BodyDef& bd = d.body(bg);
        if (truth.body.armIn >= bd.arm.mean + bd.arm.sd && st >= 70) k.scoutLines.push_back("Long and physical");
        // #184 21: hands
        if (truth.body.handIn >= bd.hand.mean + fs.handsAt) k.scoutLines.push_back(fs.bigHands);
        else if (truth.body.handIn <= bd.hand.mean - fs.handsAt) k.scoutLines.push_back(fs.smallHands);
        // #184 rating lines (39, 41, 44, 48, 50, 54, 61, 63, 69, 72, 83, 87-89, 92, 93, 95-103, 105, 106, 108, 110, 112,
        // 113): his estimate against his position's typical (roll) or his group's league average, five bands
        {
            std::set<int> weighted;
            for (const auto& [i, wt] : role.weights) if (wt > 0) weighted.insert(i);
            std::vector<std::pair<double, std::string>> picks; // (distance, line)
            for (const auto& rl : fs.ratingLines) {
                const bool physical = d.ratings[static_cast<std::size_t>(rl.rating)].area == Area::Physical;
                if (!physical && !weighted.count(rl.rating)) continue;
                double base, elite;
                if (rl.roll) {
                    const RollDef* r = d.roll(rl.rating, bg);
                    if (!r) continue;
                    base = r->typical;
                    elite = r->elite;
                } else {
                    if (!ctx.refs) continue;
                    const auto it = ctx.refs->bySlot.find({truth.group, rl.rating});
                    if (it == ctx.refs->bySlot.end()) continue;
                    base = it->second.first;
                    elite = it->second.second;
                }
                const double v = est[static_cast<std::size_t>(rl.rating)], dv = v - base;
                int band = -1;
                if (v >= elite) band = 2;
                else if (dv >= fs.linePlus) band = 1;
                else if (dv >= fs.lineSolid) band = 0;
                else if (dv <= -fs.linePlus) band = 4;
                else if (dv <= -fs.lineSolid) band = 3;
                if (band >= 0) picks.push_back({std::fabs(dv) + (band == 2 ? 100.0 : 0.0), rl.bands[static_cast<std::size_t>(band)]});
            }
            std::stable_sort(picks.begin(), picks.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
            for (std::size_t i = 0; i < picks.size() && static_cast<int>(i) < fs.lineMax; ++i) k.scoutLines.push_back(picks[i].second);
        }
        // a hard read usually carries a visible reason once he's been watched enough
        if (!truth.readReason.empty() && pct >= 40) k.readReason = truth.readReason;
    }

    if (!ctx.full) return k;

    // #36 section 1: letters for everyone not on your team (prospects, other teams' players, free agents), the #36
    // share by %; your own players every rating as a number band (#25).
    const double reveal = own ? 1.0 : fs.letter_share(pct);
    const double ratingHalf = own ? (exact ? 0.0 : ctx.ownHalfWidth) : others_half_width(fs, pct) * widen;
    for (std::size_t i = 0; i < d.ratings.size(); ++i) {
        if (kn.unit(base + "v" + std::to_string(i)) >= reveal) continue;
        double half = ratingHalf;
        if (own)
            if (auto it = ctx.ownRatingWidth.find(static_cast<int>(i)); it != ctx.ownRatingWidth.end() && it->second > half) half = it->second;
        if (!own) {
            LetterGrade lg;
            lg.grade = fs.letter(est[i]);
            lg.confidence = std::round(clampd(fs.confBase + fs.confPerPct * pct / 100.0 + fs.confPerSkill * skill(d.ratings[i].area) / 20.0 +
                                                  kn.gauss(base + "c" + std::to_string(i)) * fs.confNoise, 0.05, 1.0) * 100.0) / 100.0;
            k.letters[static_cast<int>(i)] = lg;
        } else {
            const double v = half <= 0 ? truth.ratings[i] : est[i];
            k.bands[static_cast<int>(i)] = {clampi(roundi(v - half), 0, 99), clampi(roundi(v + half), 0, 99)};
        }
    }

    // Notes (F6, #36 section 2): hidden ratings and personality as words, each on its track from its %; wrong notes
    // possible. Stored (ctx.known): the notes this team has found, rolled week by week; otherwise rolled here.
    const int notes = fs.note_count();
    for (int i = 0; i < notes; ++i) {
        const NoteSpec ns = note_spec(fs, d, truth, i);
        if (ctx.known) {
            if (ctx.known->found >> i & 1ULL) k.notes.push_back({ns.text, ns.source, sc.staffId, !(ctx.known->wrong >> i & 1ULL)});
            continue;
        }
        const int tp = ns.track == TrFootball ? pct : ns.track == TrCharacter ? pctC : pctM;
        if (tp < ns.from) continue;
        const double sk = ns.track == TrMedical ? 12.0 : ns.track == TrCharacter ? clampd(sc.character, 1, 20) : skill(Area::Mental);
        const double chance = tp / 100.0 * (0.5 + sk / 40.0);
        const double u = kn.unit(base + "n" + std::to_string(i));
        if (ns.hit && u < chance) k.notes.push_back({ns.text, ns.source, sc.staffId, true});
        else if (!ns.hit && u > 1.0 - fs.falseNoteChance * tp / 100.0 * (fs.skillHigh - sk / 20.0 * fs.skillSpan)) k.notes.push_back({ns.text, ns.source, sc.staffId, false});
    }
    // strong tendencies from football 40 % (#36 section 2)
    if (pct >= fs.tendencyStrongAt)
        for (std::size_t i = 0; i < d.tendencies.size(); ++i) {
            if (d.tendencies[i].coachOnly) continue; // #95 T7: asleep in a player, hidden
            const int v = truth.tendencies[i];
            // #74: tendencies are 1-20; the threshold (0-99 points in the data) at the same share of the scale
            const int t20 = std::max(1, (fs.tendencyNoteThreshold + 2) / 5);
            const bool high = v >= 20 - t20, low = v <= 1 + t20;
            if (!high && !low) continue;
            if (kn.unit(base + "tn" + std::to_string(i)) < pct / 120.0) {
                std::string end = high ? d.tendencies[i].high : d.tendencies[i].low;
                if (!end.empty() && end[0] >= 'A' && end[0] <= 'Z') end[0] = static_cast<char>(end[0] - 'A' + 'a');
                k.notes.push_back({d.tendencies[i].label + ": " + end, "scout", sc.staffId, true});
            }
        }
    return k;
}

std::vector<BoardEntry> public_board(const FogSettings& fs, const PlayerDefs& d, const std::vector<const Player*>& prospects, std::uint64_t seed)
{
    const KeyedNoise kn{seed ^ Rng::hash("public-board")};
    std::vector<BoardEntry> out;
    for (const Player* p : prospects) {
        const double v = draft_value(d, *p, p->overall, p->potential(d)) + kn.gauss(p->id) * fs.publicBoardNoise;
        out.push_back({0, p->id, v});
    }
    std::stable_sort(out.begin(), out.end(), [](const BoardEntry& a, const BoardEntry& b) { return a.value != b.value ? a.value > b.value : a.playerId < b.playerId; });
    for (std::size_t i = 0; i < out.size(); ++i) out[i].rank = static_cast<int>(i) + 1;
    return out;
}

std::vector<BoardEntry> director_board(const std::vector<const Player*>& prospects, const std::map<std::string, const PlayerKnowledge*>& known,
                                       const std::vector<BoardEntry>& publicBoard)
{
    std::map<std::string, double> pub;
    for (const auto& e : publicBoard) pub[e.playerId] = e.value;
    std::vector<BoardEntry> out;
    for (const Player* p : prospects) {
        auto it = known.find(p->id);
        const double v = (it != known.end() && it->second && it->second->pctScouted > 0) ? it->second->draftValue : (pub.count(p->id) ? pub[p->id] : 0.0);
        out.push_back({0, p->id, v});
    }
    std::stable_sort(out.begin(), out.end(), [](const BoardEntry& a, const BoardEntry& b) { return a.value != b.value ? a.value > b.value : a.playerId < b.playerId; });
    for (std::size_t i = 0; i < out.size(); ++i) out[i].rank = static_cast<int>(i) + 1;
    return out;
}

} // namespace fmgmt
