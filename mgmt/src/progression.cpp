#include "footballmgmt/progression.h"

#include <algorithm>
#include <cmath>

namespace fmgmt {

namespace {

std::array<double, kColumns> col4(const Json& j)
{
    return {j.value("size", 0.0), j.value("speed", 0.0), j.value("technical", 0.0), j.value("mental", 0.0)};
}

std::map<int, double> rating_map(const PlayerDefs& d, const Json& j, Problems& p, const std::string& where)
{
    std::map<int, double> out;
    for (auto it = j.begin(); it != j.end(); ++it) {
        try { out[d.rating(it.key())] = it.value().get<double>(); } catch (const DataError& e) { p.add(where + ": " + e.what()); }
    }
    return out;
}

double lerp(double a, double b, double t) { return a + (b - a) * std::clamp(t, 0.0, 1.0); }

const std::string& role_of(const Player& p) { return p.bestRole.empty() ? p.position : p.bestRole; }

} // namespace

ProgSettings load_prog_settings(const DataDir& dir, const PlayerDefs& d)
{
    const Json j = dir.load("players/progression.json");
    Problems p("players/progression.json");
    ProgSettings s;
    const Json& G = j.at("generation");
    s.tails.wideShare = G.at("tails").at("wide")[0]; s.tails.wideMult = G.at("tails").at("wide")[1];
    s.tails.extremeShare = G.at("tails").at("extreme")[0]; s.tails.extremeMult = G.at("tails").at("extreme")[1];
    s.talentSd = G.at("talentSd"); s.prospectLevel = G.at("prospectLevel");
    const Json& R = G.at("room");
    s.roomMedian = R.at("median"); s.roomLogSdLow = R.at("logSdLow"); s.roomLogSdHigh = R.at("logSdHigh"); s.roomPerYearUnder22 = R.at("perYearUnder22"); s.roomMin = R.at("min"); s.roomMax = R.at("max");
    s.physicalLevelBonus = G.value("physicalLevelBonus", 0.0);
    if (G.contains("highSqueeze")) { s.squeezeFrom = G.at("highSqueeze").at("from"); s.squeezeFactor = G.at("highSqueeze").at("factor"); }
    s.ratingSd = G.at("ratingSd"); s.standoutShare = G.at("standout").at("share"); s.standoutMult = G.at("standout").at("mult");
    s.physicalPerTalent = G.at("physicalPerTalent"); s.irrelevantMean = G.at("irrelevantMean"); s.irrelevantSd = G.at("irrelevantSd");
    s.mentalBase = G.at("mentalBase"); s.mentalPerTalent = G.at("mentalPerTalent");
    s.columnRoom = col4(G.at("columnRoom"));
    s.potentialNoise = G.at("potentialNoise");
    s.overallPotentialCap = G.at("overallPotentialCap");
    for (const auto& x : G.at("bodyMaturity")) s.bodyMaturity.push_back({x[0].get<int>(), x[1].get<double>()});
    const Json& D = G.at("dials");
    s.timingSd = D.at("timingSd"); s.timingPerRoom = D.at("timingPerRoom"); s.timingPerYearYoung = D.at("timingPerYearYoung");
    s.peakStartSd = D.at("peakStartSd"); s.peakLengthSd = D.at("peakLengthSd"); s.declineLogSd = D.at("declineLogSd");
    s.physicalLength = D.at("physicalLength"); s.minPeak = D.at("minPeak");
    s.naturalShareMean = G.at("naturalShare")[0]; s.naturalShareSd = G.at("naturalShare")[1];
    const Json& B = G.at("body");
    s.lbPerInch = B.at("lbPerInch"); s.armPerInch = B.at("armPerInch"); s.limitSd = B.at("limitSd"); s.settledSd = B.at("settledSd");
    s.mismatchZ = B.at("mismatchZ"); s.fitsZ = B.at("fitsZ");
    s.per10lb = rating_map(d, B.at("per10lb"), p, "body.per10lb");
    s.perInch = rating_map(d, B.at("perInch"), p, "body.perInch");
    s.perArmInch = rating_map(d, B.at("perArmInch"), p, "body.perArmInch");
    for (auto it = B.at("neighbours").begin(); it != B.at("neighbours").end(); ++it) {
        if (!d.groups.count(it.key())) p.add("body.neighbours: unknown group " + it.key());
        for (const auto& g : it.value()) {
            if (!d.groups.count(g.get<std::string>())) p.add("body.neighbours." + it.key() + ": unknown group " + g.get<std::string>());
            s.neighbours[it.key()].push_back(g.get<std::string>());
        }
    }
    s.hiddenMean = G.at("hiddenMean"); s.hiddenSd = G.at("hiddenSd");
    const Json& W = j.at("weekly");
    s.practiceSeason = col4(W.at("practiceSeason"));
    s.gameSeason = col4(W.at("gameSeason"));
    s.preEndDecline = col4(W.at("preEndDecline"));
    s.postEndDecline = col4(W.at("postEndDecline"));
    s.cliffExtra = col4(W.at("cliffExtra"));
    s.offseasonWeek = col4(W.at("offseasonWeek"));
    s.unusedShare = W.at("unusedShare"); s.roomK = W.at("roomK"); s.levelTaper = W.at("levelTaper");
    s.softLimit = W.at("soft").at("limit"); s.softRate = W.at("soft").at("rate"); s.softCostExponent = W.at("soft").at("costExponent");
    s.naturalEnvLo = W.at("naturalEnv")[0]; s.naturalEnvHi = W.at("naturalEnv")[1];
    s.naturalEnvGradeLo = W.at("naturalEnvGrade")[0]; s.naturalEnvGradeHi = W.at("naturalEnvGrade")[1];
    s.postEndExponent = W.at("postEndExponent"); s.cliffGrowth = W.at("cliffGrowth");
    s.activitySlows = W.at("activitySlows"); s.benchSpeeds = W.at("benchSpeeds"); s.outOfLeague = W.at("outOfLeague");
    s.learningLo = W.at("learning")[0]; s.learningHi = W.at("learning")[1];
    s.sAndCLo = W.at("sAndC")[0]; s.sAndCHi = W.at("sAndC")[1];
    for (int k = 0; k < 3; ++k) s.stability[static_cast<std::size_t>(k)] = W.at("stability")[static_cast<std::size_t>(k)];
    s.summerShare = W.at("summerShare"); s.owedRecovery = W.at("owedRecovery");
    s.leadership = W.at("leadership");
    s.hustle = W.at("hustle");
    s.classes = j.at("classes");
    s.labels = j.at("labels");
    if (s.bodyMaturity.empty()) p.add("generation.bodyMaturity is empty");
    if (s.overallPotentialCap < 60 || s.overallPotentialCap > 99) p.add("generation.overallPotentialCap must be 60-99");
    p.throw_if_any();
    return s;
}

double tail_gauss(Rng& r, double sd, const Tails& t)
{
    const double u = r.unit();
    const double m = u < t.extremeShare ? t.extremeMult : u < t.extremeShare + t.wideShare ? t.wideMult : 1.0;
    return r.gauss(0, sd * m);
}

double body_maturity(const ProgSettings& s, double age)
{
    const auto& t = s.bodyMaturity;
    if (age <= t.front().first) return t.front().second;
    for (std::size_t k = 1; k < t.size(); ++k)
        if (age <= t[k].first) return lerp(t[k - 1].second, t[k].second, (age - t[k - 1].first) / (t[k].first - t[k - 1].first));
    return t.back().second;
}

double roll_body(const PlayerDefs& d, const ProgSettings& s, Player& p, Rng& rng)
{
    const GroupDef& gd = d.group(p.group);
    const double h = clampd(gd.heightMean + tail_gauss(rng, gd.heightSd, Tails{0.06, 1.6, 0.005, 2.2}), gd.heightMean - s.limitSd * gd.heightSd, gd.heightMean + s.limitSd * gd.heightSd);
    p.body.heightIn = roundi(h);
    const double wMean = gd.weightMean + s.lbPerInch * (h - gd.heightMean);
    const double w = clampd(wMean + tail_gauss(rng, gd.weightSd * 0.85, Tails{0.06, 1.8, 0.005, 2.6}), gd.weightMean - s.limitSd * gd.weightSd, gd.weightMean + s.limitSd * gd.weightSd);
    p.body.weightLb = roundi(w);
    p.body.armIn = round1(clampd(gd.armMean + s.armPerInch * (h - gd.heightMean) + rng.gauss(0, gd.armSd * 0.85), gd.armMean - s.limitSd * gd.armSd, gd.armMean + s.limitSd * gd.armSd));
    p.body.handIn = round1(clampd(gd.handMean + 0.3 * (h - gd.heightMean) / std::max(0.1, gd.heightSd) * gd.handSd + rng.gauss(0, gd.handSd), gd.handMean - s.limitSd * gd.handSd, gd.handMean + s.limitSd * gd.handSd));
    // settled weight: young bodies still move (filling out or slimming down); 25+ have settled
    const double young = clampd((25.0 - p.age) / 4.0, 0, 1);
    p.body.settledLb = roundi(clampd(w + young * rng.gauss(0.25 * s.settledSd, s.settledSd), gd.weightMean - s.limitSd * gd.weightSd, gd.weightMean + s.limitSd * gd.weightSd));
    return (w - gd.weightMean) / std::max(1.0, gd.weightSd);
}

void set_column_ages(const PlayerDefs& d, const ProgSettings& s, Player& p, Rng* rng)
{
    const GroupDef& gd = d.group(p.group);
    const auto roleIt = gd.roleAges.find(p.position);
    const auto& base = roleIt != gd.roleAges.end() ? roleIt->second.colAges : gd.colAges;
    const auto& cr = roleIt != gd.roleAges.end() ? roleIt->second.cliff : gd.cliff;
    for (int c = 0; c < kColumns; ++c) {
        const auto& b = base[static_cast<std::size_t>(c)];
        auto& a = p.colAges[static_cast<std::size_t>(c)];
        const double len = p.dials.peakLength * (hard_column(c) ? s.physicalLength : 1.0);
        a.peak = std::max(s.minPeak, roundi(b[0] + p.dials.peakStart));
        a.end = std::max(a.peak + 1, roundi(b[1] + p.dials.peakStart + len));
    }
    const int cliffBase = rng ? rng->range(cr[0], cr[1]) : (cr[0] + cr[1]) / 2;
    p.cliffAge = std::max(p.colAges[ColSpeed].end + 1, roundi(cliffBase + p.dials.peakStart + 0.75 * p.dials.peakLength));
}

void roll_development(const PlayerDefs& d, const ProgSettings& s, Player& p, const RollSpec& spec, Rng& rng)
{
    const GroupDef& gd = d.group(p.group);
    const RoleDef& role = d.role(p.position);
    p.talent = spec.talent;
    const double L = spec.level + spec.talent;
    std::vector<double> roleW(d.ratings.size(), 0), groupW(d.ratings.size(), 0);
    for (const auto& [i, w] : role.weights) roleW[static_cast<std::size_t>(i)] = w / 5.0;
    for (const auto& r : d.graded_roles(p.group))
        for (const auto& [i, w] : d.role(r).weights) groupW[static_cast<std::size_t>(i)] = std::max(groupW[static_cast<std::size_t>(i)], w / 5.0 * (r == p.position ? 1.0 : 0.8));
    const double dw = p.body.weightLb - gd.weightMean, dh = p.body.heightIn - gd.heightMean, da = p.body.armIn - gd.armMean;
    p.ratings.assign(d.ratings.size(), 0);
    for (std::size_t i = 0; i < d.ratings.size(); ++i) {
        const RatingDef& rd = d.ratings[i];
        const double rel = std::min(1.0, 0.7 * roleW[i] + 0.3 * groupW[i]);
        double mean, sd = s.ratingSd;
        if (rd.area == Area::Physical) {
            mean = (gd.physical.count(static_cast<int>(i)) ? gd.physical.at(static_cast<int>(i)) : 60.0) + (L + s.physicalLevelBonus - 75) * s.physicalPerTalent;
        } else if (rd.area == Area::Mental) {
            mean = s.mentalBase + (L - 50) * s.mentalPerTalent;
            if (rel > 0) mean += rel * (L + 2 - mean) * 0.6;
            mean += std::min(std::max(p.age - 22, 0), 8) * 0.8;
        } else if (rel > 0) {
            mean = s.irrelevantMean + (L + 2 - s.irrelevantMean) * (0.35 + 0.65 * rel) + spec.techniqueShift;
        } else {
            mean = s.irrelevantMean;
            sd = s.irrelevantSd;
        }
        // the body moves the centre of the physical (and body-linked) ratings: the only links between ratings
        const int ii = static_cast<int>(i);
        if (auto it = s.per10lb.find(ii); it != s.per10lb.end()) mean += it->second * dw / 10.0;
        if (auto it = s.perInch.find(ii); it != s.perInch.end()) mean += it->second * dh;
        if (auto it = s.perArmInch.find(ii); it != s.perArmInch.end()) mean += it->second * da;
        if (rng.chance(s.standoutShare)) sd *= s.standoutMult; // standouts and holes: what makes him lopsided
        double v = mean + rng.gauss(0, sd);
        if (v > s.squeezeFrom) v = s.squeezeFrom + (v - s.squeezeFrom) * s.squeezeFactor; // 95+ stays rare on a modest player
        p.ratings[i] = clampd(v, 1, 99);
    }
    // room: skewed (lognormal), more when younger, tails on top
    {
        const double z = tail_gauss(rng, 1.0, s.tails); // skewed: a wider low side (flat players) than high side
        double room = s.roomMedian * std::exp(z * (z < 0 ? s.roomLogSdLow : s.roomLogSdHigh));
        room += s.roomPerYearUnder22 * std::max(0, 22 - p.age) + spec.roomBonus;
        p.room = clampd(room, s.roomMin, s.roomMax);
    }
    const double maturity = std::clamp(body_maturity(s, p.age) / std::max(0.05, body_maturity(s, 22)), 0.3, 1.33);
    p.pot.assign(d.ratings.size(), 0);
    for (std::size_t i = 0; i < d.ratings.size(); ++i) {
        const int c = d.ratings[i].column;
        if (c == ColOutside) { p.pot[i] = p.ratings[i]; continue; }
        double r = p.room * s.columnRoom[static_cast<std::size_t>(c)] * (hard_column(c) ? maturity : 1.0) + rng.gauss(0, s.potentialNoise);
        p.pot[i] = std::min(99.0, p.ratings[i] + std::max(0.0, r));
    }
    p.natShare = clampd(rng.gauss(s.naturalShareMean, s.naturalShareSd), 0.35, 0.85);
    // the dials, each with its own tails
    p.dials.timing = clampd(1.0 + s.timingPerRoom * (p.room - s.roomMedian) + s.timingPerYearYoung * (22 - p.age) + spec.timingShift + tail_gauss(rng, s.timingSd, s.tails), 0.0, 2.0);
    p.dials.peakStart = tail_gauss(rng, s.peakStartSd, s.tails);
    p.dials.peakLength = tail_gauss(rng, s.peakLengthSd, s.tails);
    p.dials.decline = std::exp(tail_gauss(rng, s.declineLogSd, s.tails));
    set_column_ages(d, s, p, &rng);
    // hidden traits: independent 1-20 bell curves with tails (no link to talent)
    p.hidden.assign(d.hidden.size(), 10);
    for (auto& v : p.hidden) v = clampi(roundi(s.hiddenMean + tail_gauss(rng, s.hiddenSd, s.tails)), 1, 20);
    p.mark.assign(d.ratings.size(), -1.0);
}

void cap_overall_potential(const PlayerDefs& d, Player& p, int cap)
{
    // the cap holds at every role of his group (his best role can change as ratings move); a talent roll so far out
    // that he would already be past it comes down with his potentials (the cap holds when talent rolls past it)
    for (int it = 0; it < 6; ++it) {
        double now = 0;
        for (const auto& r : d.group(p.group).roles) now = std::max(now, role_overall(d, p, r));
        if (now <= cap - 1.5) break;
        const double drop = now - (cap - 2.0);
        for (std::size_t i = 0; i < p.ratings.size(); ++i) {
            if (d.ratings[i].column == ColOutside) continue;
            p.ratings[i] = std::max(1.0, p.ratings[i] - drop);
            if (i < p.pot.size()) p.pot[i] = std::max(p.ratings[i], p.pot[i] - drop);
        }
    }
    auto top = [&]() {
        double m = 0;
        for (const auto& r : d.group(p.group).roles) m = std::max(m, role_potential(d, p, r));
        return m;
    };
    if (top() <= cap + 0.49) { refresh(d, p); return; }
    const std::vector<double> full = p.pot;
    double lo = 0, hi = 1;
    for (int it = 0; it < 30; ++it) {
        const double f = (lo + hi) / 2;
        for (std::size_t i = 0; i < full.size(); ++i) p.pot[i] = p.ratings[i] + f * std::max(0.0, full[i] - p.ratings[i]);
        if (top() > cap + 0.49) hi = f; else lo = f;
    }
    for (std::size_t i = 0; i < full.size(); ++i) p.pot[i] = p.ratings[i] + lo * std::max(0.0, full[i] - p.ratings[i]);
    refresh(d, p);
}
double grade_factor(double g)
{
    static const double pts[][2] = {{30, 0.25}, {40, 0.45}, {50, 0.7}, {60, 1.0}, {70, 1.15}, {85, 1.3}};
    if (g <= 30) return 0.25;
    for (int k = 1; k < 6; ++k)
        if (g <= pts[k][0]) return lerp(pts[k - 1][1], pts[k][1], (g - pts[k - 1][0]) / (pts[k][0] - pts[k - 1][0]));
    return 1.3;
}

double natural_fraction(const Player& p, int c)
{
    const int start = p.bg.draftAge > 0 ? std::min(p.bg.draftAge, p.age) : std::min(21, p.age);
    const int peak = p.colAges[static_cast<std::size_t>(c)].peak;
    if (p.age >= peak) return 0.0;
    const int n = std::max(1, peak - start);
    const int k = std::clamp(p.age - start, 0, n - 1);
    const double g = (p.dials.timing - 1.0) * 3.0;
    auto w = [&](int j) { return std::exp(g * ((j + 0.5) / n - 0.5)); };
    double rest = 0;
    for (int j = k; j < n; ++j) rest += w(j);
    return rest > 0 ? w(k) / rest : 1.0;
}

void develop_weeks(const PlayerDefs& d, const ProgSettings& s, Player& p, const WeekInputs& in, double weeks, WeekResult* out)
{
    if (p.ratings.empty()) return;
    if (p.pot.size() != p.ratings.size()) p.pot = p.ratings;
    if (p.mark.size() != p.ratings.size()) p.mark.assign(p.ratings.size(), -1.0);
    const double yr = weeks / 52.0;
    const RoleDef& role = d.role(role_of(p));
    std::vector<double> share(d.ratings.size(), 0.0);
    for (const auto& [i, w] : role.weights) share[static_cast<std::size_t>(i)] = w / role.weightSum;
    const double learning = p.hidden.empty() ? 10.5 : p.trait_h(d, "learning");
    const double learnMult = lerp(s.learningLo, s.learningHi, (learning - 1.0) / 19.0);
    const double healing = p.hidden.empty() ? 10.5 : p.trait_h(d, "healing");
    const double recMult = 1.6 + 0.9 * healing / 20.0;
    const double envF = in.envGrade < 0 ? s.naturalEnvHi : lerp(s.naturalEnvLo, s.naturalEnvHi, (in.envGrade - s.naturalEnvGradeLo) / (s.naturalEnvGradeHi - s.naturalEnvGradeLo));
    const double gfP = grade_factor(in.practiceGrade < 0 ? 60 : in.practiceGrade);
    const double gfG = grade_factor(in.gameGrade < 0 ? 60 : in.gameGrade);
    const double groupDecline = d.group(p.group).declineMultiplier;
    const double maturity = body_maturity(s, p.age);
    const double act = std::clamp(in.activity, 0.0, 1.0);
    const double postMult = (1.0 - s.activitySlows * act + s.benchSpeeds * (1.0 - act)) * (in.outOfLeague ? s.outOfLeague : 1.0);
    std::array<double, kColumns> frac{};
    for (int c = 0; c < kColumns; ++c) frac[static_cast<std::size_t>(c)] = natural_fraction(p, c);
    WeekResult wr;
    for (std::size_t i = 0; i < d.ratings.size(); ++i) {
        const int c = d.ratings[i].column;
        if (c == ColOutside) continue;
        const auto ci = static_cast<std::size_t>(c);
        double& r = p.ratings[i];
        double& P = p.pot[i];
        double& mk = p.mark[i];
        const double r0 = r;
        const double owed = mk >= 0 ? std::max(0.0, mk - r) : 0.0;
        const double lf = (99.0 - r) / (99.0 - r + s.levelTaper);
        // natural: his timing's share of the remaining room this year, physical tapered by body maturity
        double nat = p.natShare * std::max(0.0, P - r) * frac[ci] * (hard_column(c) ? maturity : 1.0) * envF;
        double rec = owed > 0 ? s.owedRecovery * owed * recMult / 2.05 : 0.0; // owed points: natural room even past his peak
        nat = nat * lf * yr + rec * yr; // the body knows the level: owed points come back without the level cost
        // invested: practice and games, x grade factor, column multipliers, learning, the cost
        double inv = 0;
        if (!in.injured) {
            const double pr = in.practice.size() == d.ratings.size() ? in.practice[i] : 0.0;
            const double gm = in.game.size() == d.ratings.size() ? in.game[i] : 0.0;
            inv = (pr * s.practiceSeason[ci] * gfP + gm * s.gameSeason[ci] * gfG) * in.colMult[ci];
            if (c == ColTechnical || c == ColMental) inv *= learnMult;
            if (owed > 0) inv *= recMult;
        }
        double soft = 0;
        double g = nat;
        if (r < P) {
            const double room = P - r;
            g += inv * room / (room + s.roomK) * lf;
        } else if (!hard_column(c)) {
            const double over = r - P;
            if (over < s.softLimit) soft = inv * s.softRate * std::pow((s.softLimit - over) / s.softLimit, s.softCostExponent) * lf;
        }
        r += g + soft;
        if (hard_column(c)) r = std::min(r, std::max(P, r0)); // hard potentials stop growth there
        else r = std::min(r, std::max(P + s.softLimit, r0));
        // decline: small before the column's peak end (current only); after it on the rating and its ceiling
        const auto& ag = p.colAges[ci];
        double pre = 0, post = 0, cliff = 0;
        if (p.age <= ag.end) pre = s.preEndDecline[ci];
        else post = s.postEndDecline[ci] * std::pow(static_cast<double>(p.age - ag.end), s.postEndExponent) * p.dials.decline * groupDecline * postMult;
        if (p.cliffAge > 0 && p.age >= p.cliffAge) cliff = s.cliffExtra[ci] * (1.0 + s.cliffGrowth * (p.age - p.cliffAge)) * postMult;
        if (in.outOfLeague) pre *= s.outOfLeague;
        pre *= yr; post *= yr; cliff *= yr;
        r -= pre + post + cliff;
        P = std::max(0.0, P - post - cliff);
        if (mk >= 0) {
            mk -= pre + post + cliff; // the mark follows age (#33 section 3)
            if (mk > P) mk = P;
            if (r >= mk - 0.01) mk = -1.0;
        }
        r = clampd(r, 0, 99);
        const double sh = share[i];
        wr.natural += sh * (nat - rec * yr);
        wr.recovered += sh * rec * yr;
        const double invPart = g - nat;
        const double pr = in.practice.size() == d.ratings.size() ? in.practice[i] * s.practiceSeason[ci] * gfP : 0.0;
        const double gm = in.game.size() == d.ratings.size() ? in.game[i] * s.gameSeason[ci] * gfG : 0.0;
        const double tot = pr + gm;
        wr.practice += sh * (tot > 0 ? invPart * pr / tot : 0.0);
        wr.game += sh * (tot > 0 ? invPart * gm / tot : 0.0);
        wr.soft += sh * soft;
        wr.decline += sh * (pre + post);
        wr.cliff += sh * cliff;
    }
    refresh(d, p);
    if (out) {
        out->natural += wr.natural; out->practice += wr.practice; out->game += wr.game; out->soft += wr.soft;
        out->decline += wr.decline; out->cliff += wr.cliff; out->recovered += wr.recovered;
    }
}

void leadership_hustle_week(const PlayerDefs& d, const ProgSettings& s, Player& p, bool starter, double mood, double weeks)
{
    const auto tr = [&](const char* k) { return static_cast<double>(p.personality[static_cast<std::size_t>(d.trait(k))]); };
    const Json& L = s.leadership;
    const Json& H = s.hustle;
    {
        double target = L.value("base", 35.0) + L.value("perYear", 2.2) * std::min(p.yearsPro, L.value("maxYears", 12)) + L.value("professionalism", 1.2) * (tr("professionalism") - 10.5) +
                        (starter ? L.value("starter", 6.0) : 0.0);
        if (p.age > L.value("declineFrom", 34)) target -= 2.0 * (p.age - L.value("declineFrom", 34));
        double& v = p.ratings[static_cast<std::size_t>(d.rating("leadership"))];
        v = clampd(v + (clampd(target, 1, 99) - v) * std::min(1.0, L.value("drift", 0.04) * weeks), 1, 99);
        p.pot[static_cast<std::size_t>(d.rating("leadership"))] = v;
    }
    {
        double target = H.value("base", 45.0) + H.value("perTrait", 1.6) * (tr("work_ethic") + tr("competitiveness")) / 2.0 + H.value("mood", 0.3) * std::min(0.0, mood);
        if (p.age > H.value("declineFrom", 32)) target -= H.value("perYearOld", 1.5) * (p.age - H.value("declineFrom", 32));
        double& v = p.ratings[static_cast<std::size_t>(d.rating("hustle"))];
        v = clampd(v + (clampd(target, 1, 99) - v) * std::min(1.0, H.value("drift", 0.05) * weeks), 1, 99);
        p.pot[static_cast<std::size_t>(d.rating("hustle"))] = v;
    }
}

void develop_season_standard(const PlayerDefs& d, const ProgSettings& s, Player& p, double share, bool outOfLeague)
{
    WeekInputs in;
    in.practice.assign(d.ratings.size(), 0.0);
    in.game.assign(d.ratings.size(), 0.0);
    std::vector<bool> used(d.ratings.size(), false);
    refresh(d, p);
    const RoleDef& role = d.role(role_of(p));
    double maxW = 0;
    for (const auto& [i, w] : role.weights) maxW = std::max(maxW, w);
    for (const auto& [i, w] : role.weights) {
        used[static_cast<std::size_t>(i)] = true;
        if (!outOfLeague) in.game[static_cast<std::size_t>(i)] = share * w / std::max(1e-9, maxW) * 0.25;
    }
    if (!outOfLeague)
        for (std::size_t i = 0; i < d.ratings.size(); ++i) in.practice[i] = (used[i] ? 1.0 : s.unusedShare) * 0.25;
    in.activity = outOfLeague ? 0.0 : std::min(1.0, 0.5 + share);
    in.outOfLeague = outOfLeague;
    for (int q = 0; q < 4; ++q) develop_weeks(d, s, p, in, 13.0);
    leadership_hustle_week(d, s, p, share >= 0.5, 0.0, 52.0);
}

void age_forward(const PlayerDefs& d, const ProgSettings& s, Player& p, int toAge, double share)
{
    while (p.age < toAge) {
        develop_season_standard(d, s, p, share, false);
        p.age++;
        p.yearsPro++;
    }
    refresh(d, p);
}
std::string development_label(const PlayerDefs& d, const ProgSettings& s, const Player& p)
{
    for (double m : p.mark)
        if (m >= 0) return "Recovering from injury";
    const RoleDef& role = d.role(role_of(p));
    double peak = 0, end = 0, w = 0;
    for (const auto& [i, wt] : role.weights) {
        const int c = d.ratings[static_cast<std::size_t>(i)].column;
        if (c == ColOutside) continue;
        peak += wt * p.colAges[static_cast<std::size_t>(c)].peak;
        end += wt * p.colAges[static_cast<std::size_t>(c)].end;
        w += wt;
    }
    if (w > 0) { peak /= w; end /= w; }
    const int gap = p.overallPotential - p.overall;
    if (p.age < peak) return gap >= s.labels.value("roomToGrow", 4) ? "Room to grow" : "Nearing his ceiling";
    if (p.age <= end) return gap >= s.labels.value("roomToGrow", 4) ? "Room to grow" : "In his prime";
    if (p.age <= end + 2) return "Starting to decline";
    return "Declining";
}

std::string hindsight_words(const PlayerDefs& d, const Player& p)
{
    (void)d;
    std::vector<std::string> w;
    if (p.dials.timing < 0.6) w.push_back("arrived ready");
    else if (p.dials.timing > 1.4) w.push_back("late bloomer");
    if (p.dials.peakStart < -1.0) w.push_back("early peak");
    else if (p.dials.peakStart > 1.0) w.push_back("late peak");
    if (p.dials.peakLength > 1.5) w.push_back("long prime");
    else if (p.dials.peakLength < -1.5) w.push_back("short prime");
    if (p.dials.decline > 1.25) w.push_back("faded fast");
    else if (p.dials.decline < 0.8) w.push_back("aged slowly");
    if (p.room >= 18) w.push_back("a big ceiling");
    else if (p.room <= 4) w.push_back("what you saw was what you got");
    if (w.empty()) return "a steady career curve";
    std::string out;
    for (std::size_t k = 0; k < w.size() && k < 3; ++k) out += (k ? ", " : "") + w[k];
    return out;
}

void migrate_player(const PlayerDefs& d, const ProgSettings& s, Player& p, int legacyPotential, bool hidden99)
{
    if (hidden99) {
        if (p.hidden.size() == d.hidden.size() + 1) p.hidden.pop_back(); // the old list ended with "potential"
        for (auto& v : p.hidden) v = clampi(roundi(v / 5.0), 1, 20);
    }
    if (p.hidden.size() != d.hidden.size()) p.hidden.resize(d.hidden.size(), 10);
    refresh(d, p);
    const RoleDef& role = d.role(role_of(p));
    double fac = 0, w = 0;
    for (const auto& [i, wt] : role.weights) {
        const int c = d.ratings[static_cast<std::size_t>(i)].column;
        fac += wt * (c == ColOutside ? 0.0 : s.columnRoom[static_cast<std::size_t>(c)]);
        w += wt;
    }
    fac = w > 0 && fac > 0 ? fac / w : 1.0;
    const double overallRoom = legacyPotential >= 0 ? std::max(0, legacyPotential - p.overall) : 0.0;
    p.room = overallRoom / fac;
    p.dials = Dials{};
    p.natShare = s.naturalShareMean;
    if (p.bg.draftAge <= 0) p.bg.draftAge = std::max(20, p.age - p.yearsPro);
    set_column_ages(d, s, p, nullptr);
    p.pot.assign(d.ratings.size(), 0);
    for (std::size_t i = 0; i < d.ratings.size(); ++i) {
        const int c = d.ratings[i].column;
        const bool grown = c == ColOutside || (hard_column(c) && p.age >= p.colAges[static_cast<std::size_t>(c)].peak);
        p.pot[i] = grown ? p.ratings[i] : std::min(99.0, p.ratings[i] + p.room * s.columnRoom[static_cast<std::size_t>(c)]);
    }
    p.mark.assign(d.ratings.size(), -1.0);
    refresh(d, p);
}

} // namespace fmgmt
