// #44 GM philosophy (proposals/44-gm-philosophy.md). Settings: data/ai/philosophies.json (seed, positional, themes,
// schemes, draft, drift). Every number is a placeholder to tune.
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/committee.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/audit.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

const Json& PH(const World& w) { return w.draftData.philosophy; }

int trait_of(const World& w, const std::vector<int>& personality, const std::string& key)
{
    const int i = w.pd.trait(key);
    return i >= 0 && static_cast<std::size_t>(i) < personality.size() ? personality[static_cast<std::size_t>(i)] : 10;
}

double z(double v) { return (v - 10.5) / 4.5; }

std::vector<std::string> families(const World& w, const std::string& side)
{
    std::vector<std::string> out;
    if (side == "offence")
        for (const auto& s : w.schemes.offence) out.push_back(s.id);
    else if (!w.schemes.families.empty())
        for (const auto& f : w.schemes.families) out.push_back(f.id);
    else
        for (const auto& s : w.schemes.defence) out.push_back(s.id);
    return out;
}

const Staff* role_holder(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

const Staff* staff_by_id(const World& w, const std::string& id)
{
    for (const auto& s : w.st.staff)
        if (s.id == id) return &s;
    return nullptr;
}

} // namespace

// ------------------------------------------------------------------ A1, A2, A4: seeding
Philosophy seed_philosophy(const World& w, const Staff& gm, const std::string& team, const Philosophy* mentor, const std::string& mentorId, Rng& r)
{
    const Json& J = PH(w);
    const Json& S = J.at("seed");
    Philosophy ph;
    // the stand-in background (#68)
    {
        std::vector<double> wts;
        for (const auto& b : S.at("backgrounds")) wts.push_back(b.at("weight").get<double>());
        ph.background = S.at("backgrounds")[static_cast<std::size_t>(r.weighted(wts))].at("id").get<std::string>();
        if (ph.background == "coaching") ph.coachingSide = r.chance(0.5) ? "offence" : "defence";
    }
    if (mentor) ph.mentor = mentorId;
    const bool firstTime = gm.age < S.value("firstTimeAge", 46);
    const auto* owner = w.teams.count(team) ? &w.teams.at(team).owner : nullptr;
    auto owner_scale = [&](const std::string& k) {
        if (!owner) return 10.0;
        auto it = owner->scales.find(k);
        return it == owner->scales.end() ? 10.0 : static_cast<double>(it->second);
    };
    // the scales, in order (later ones may read earlier ones)
    const double leanPts = S.value("leanPoints", 3.0), noise = S.value("noisePoints", 3.0), leanMax = S.value("leanMax", 1.6);
    const double pull = S.value("mentorPull", 0.4);
    for (const auto& keyJ : S.at("order")) {
        const std::string key = keyJ.get<std::string>();
        double lean = 0;
        if (S.at("scales").contains(key))
            for (auto it = S.at("scales").at(key).begin(); it != S.at("scales").at(key).end(); ++it) {
                const std::string src = it.key();
                const double wgt = it.value().get<double>();
                double x = 0;
                if (src == "age") x = (gm.age - 52) / 8.0;
                else if (src == "firstTime") x = firstTime ? 1.0 : 0.0;
                else if (src.rfind("bg:", 0) == 0) x = ph.background == src.substr(3) ? 1.0 : 0.0;
                else if (src.rfind("scale:", 0) == 0) x = z(ph.get(src.substr(6)));
                else if (src.rfind("owner:", 0) == 0) x = z(owner_scale(src.substr(6)));
                else x = z(trait_of(w, gm.personality, src));
                lean += wgt * x;
            }
        double v = 10.5 + leanPts * std::clamp(lean, -leanMax, leanMax) + r.gauss(0.0, noise);
        if (mentor) v += pull * (mentor->get(key) - v);
        ph.scale[key] = std::clamp(static_cast<int>(std::lround(v)), 1, 20);
    }
    // A4 scheme leans: most near 0; often one strong lean per side (ex-coaches of that side more often)
    const Json& SC = J.at("schemes");
    for (const std::string side : {"offence", "defence"}) {
        const auto fams = families(w, side);
        if (fams.empty()) continue;
        for (const auto& f : fams) ph.schemeLean[f] = r.gauss(0.0, SC.value("sd", 0.7));
        const bool coach = ph.background == "coaching" && ph.coachingSide == side;
        if (r.chance(coach ? SC.value("coachStrongShare", 0.8) : SC.value("strongShare", 0.45))) {
            std::vector<double> fw;
            for (const auto& f : fams) {
                double bw = 1.0;
                for (const auto& s : w.schemes.offence) if (s.id == f) bw = s.weight;
                for (const auto& s : w.schemes.families) if (s.id == f) bw = s.weight;
                fw.push_back(bw);
            }
            ph.schemeLean[fams[static_cast<std::size_t>(r.weighted(fw))]] += SC.value("strongLean", 2.5);
        }
        for (const auto& f : fams) {
            double& l = ph.schemeLean[f];
            if (mentor) l += pull * (mentor->lean(f) - l);
            const double mx = SC.value("max", 3.0);
            l = std::round(std::clamp(l, -mx, mx) * 10.0) / 10.0;
        }
    }
    // A2 positional sliders: background, his strongest scheme leans, mentor, noise; centred on his own average
    const Json& P = J.at("positional");
    std::map<std::string, double> sl;
    for (const auto& gJ : P.at("groups")) sl[gJ.get<std::string>()] = 0.0;
    const std::string bgKey = ph.background == "coaching" ? "coaching_" + ph.coachingSide : ph.background;
    if (P.at("background").contains(bgKey))
        for (auto it = P.at("background").at(bgKey).begin(); it != P.at("background").at(bgKey).end(); ++it)
            if (sl.count(it.key())) sl[it.key()] += it.value().get<double>();
    for (const auto& [fam, lean] : ph.schemeLean)
        if (lean > 0 && P.at("schemes").contains(fam))
            for (auto it = P.at("schemes").at(fam).begin(); it != P.at("schemes").at(fam).end(); ++it)
                if (sl.count(it.key())) sl[it.key()] += it.value().get<double>() * lean / 3.0;
    for (auto& [g, v] : sl) {
        v += r.gauss(0.0, P.value("noise", 0.6));
        if (mentor) v += pull * (mentor->pos(g) - v);
    }
    double mean = 0;
    for (const auto& [g, v] : sl) mean += v;
    mean /= std::max<std::size_t>(1, sl.size());
    const double mx = P.value("max", 2.0);
    for (const auto& [g, v] : sl) ph.positionalValue[g] = std::round(std::clamp(v - mean, -mx, mx) * 10.0) / 10.0;
    label_philosophy(w, ph);
    return ph;
}

Philosophy roll_philosophy(const World& w, const Staff& gm, const std::string& team, Rng& r)
{
    // a mentor among the GMs already in the league (a stand-in for #67's front-office trees)
    const Json& S = PH(w).at("seed");
    std::vector<std::pair<std::string, const Philosophy*>> gms;
    for (const auto& [id, ph] : w.gmPhilosophy)
        if (id != gm.id) gms.push_back({id, &ph});
    if (!gms.empty() && r.chance(S.value("mentorShare", 0.4))) {
        const auto& m = gms[static_cast<std::size_t>(r.below(static_cast<int>(gms.size())))];
        return seed_philosophy(w, gm, team, m.second, m.first, r);
    }
    return seed_philosophy(w, gm, team, nullptr, "", r);
}

// ------------------------------------------------------------------ A5 labels, A2 themes
void label_philosophy(const World& w, Philosophy& ph)
{
    const Json& J = PH(w);
    std::vector<std::pair<double, std::string>> found;
    for (const auto& l : J.at("labels")) {
        bool ok = true;
        double strength = 0;
        for (auto it = l.at("when").begin(); it != l.at("when").end(); ++it) {
            const std::string k = it.key();
            const int v = it.value();
            const bool low = k[0] == '-';
            const int have = ph.get(low ? k.substr(1) : k);
            ok = ok && (low ? have <= v : have >= v);
            strength += 1.0 + (low ? v - have : have - v);
        }
        if (ok) found.push_back({strength, l.at("label").get<std::string>()});
    }
    // the theme: the strongest slider pattern past its threshold
    ph.theme.clear();
    double bestTheme = 0;
    for (const auto& t : J.at("themes")) {
        double in = 0, out = 0;
        int nIn = 0, nOut = 0;
        std::set<std::string> gs;
        for (const auto& g : t.at("groups")) gs.insert(g.get<std::string>());
        for (const auto& gJ : J.at("positional").at("groups")) {
            const std::string g = gJ.get<std::string>();
            if (gs.count(g)) { in += ph.pos(g); ++nIn; }
            else { out += ph.pos(g); ++nOut; }
        }
        const double gap = (nIn ? in / nIn : 0.0) - (nOut ? out / nOut : 0.0);
        const double above = t.value("above", 1.0);
        if (gap >= above && gap / above > bestTheme) { bestTheme = gap / above; ph.theme = t.at("label").get<std::string>(); }
    }
    if (!ph.theme.empty()) found.push_back({1.0 + 2.0 * (bestTheme - 1.0), ph.theme});
    std::stable_sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    ph.labels.clear();
    for (std::size_t i = 0; i < found.size() && static_cast<int>(i) < J.value("maxLabels", 2); ++i) ph.labels.push_back(found[i].second);
}

// ------------------------------------------------------------------ A2 money
double gm_price_factor(const World& w, const std::string& team, const std::string& group)
{
    if (!w.teams.count(team)) return 1.0;
    const Json& P = PH(w).at("positional");
    const double mx = P.value("priceMax", 0.08);
    return 1.0 + std::clamp(P.value("pricePerPoint", 0.04) * w.teams.at(team).philosophy.pos(group), -mx, mx);
}

// ------------------------------------------------------------------ A4 schemes
std::string scheme_preference(const World& w, const Philosophy& ph, const std::string& side)
{
    std::string best;
    double top = PH(w).at("schemes").value("strongFrom", 2.0) - 1e-9;
    for (const auto& f : families(w, side))
        if (ph.lean(f) > top) { top = ph.lean(f); best = f; }
    return best;
}

double gm_fit_weight(const World& w, const std::string& team)
{
    if (!w.teams.count(team)) return 1.0;
    const auto& ph = w.teams.at(team).philosophy;
    double top = 0;
    for (const auto& [f, l] : ph.schemeLean) top = std::max(top, l);
    return 1.0 + PH(w).at("schemes").value("fitPerLean", 0.1) * top;
}

double scheme_pick_weight(const World& w, const std::string& team, const std::string& family, double baseWeight)
{
    if (!w.teams.count(team)) return baseWeight;
    return baseWeight * std::exp(PH(w).at("schemes").value("pickPerLean", 0.8) * w.teams.at(team).philosophy.lean(family));
}

void pick_schemes_for_head_coach(World& w, const std::string& team)
{
    const Staff* hc = role_holder(w, team, "Head coach");
    Rng r(w.seed ^ Rng::hash("scheme/hire/" + team + "/" + (hc ? hc->id : "") + "/" + std::to_string(w.year.season)), 13);
    std::vector<double> ow;
    for (const auto& s : w.schemes.offence) ow.push_back(scheme_pick_weight(w, team, s.id, s.weight) * scheme_trend_mult(w, s.id)); // #18 trends
    const std::string off = w.schemes.offence.empty() ? std::string() : w.schemes.offence[static_cast<std::size_t>(r.weighted(ow))].id;
    if (!w.schemes.families.empty()) {
        std::vector<double> fw;
        for (const auto& f : w.schemes.families) fw.push_back(scheme_pick_weight(w, team, f.id, f.weight) * scheme_trend_mult(w, f.id)); // #18: trends, counters
        const DefFamily& f = w.schemes.families[static_cast<std::size_t>(r.weighted(fw))];
        w.teams.at(team).defFamily = f.id;
        set_team_schemes(w, team, off, f.front, f.coverage);
    }
    else set_team_schemes(w, team, off, w.teams.at(team).defScheme, w.teams.at(team).coverage);
    w.log_tx(team, "schemes_set", "", "New head coach's schemes: " + off + " / " + w.teams.at(team).defFamily);
}

// ------------------------------------------------------------------ A3 draft method
double draft_need_bonus(const World& w, const std::string& team, const Player& p)
{
    // the audit's need at his group (this season and later at their weights), at the GM's horizon: a win-now GM
    // counts this year's hole more, a patient one takes the best player
    const double missing = need_level(w, team, p.group);
    const auto hw = horizon_weights(w, team);
    return missing * PH(w).at("draft").value("needScale", 2.2) * (0.5 + hw[0]);
}

double draft_character_cost(const World& w, const std::string& team, const Player& p)
{
    if (!w.teams.count(team)) return 0;
    const Json& D = PH(w).at("draft");
    // his professionalism as the team's character work reads it (toward neutral when they know little)
    const double known = known_pct(w, team, p, TrCharacter) / 100.0;
    const double seen = 10.0 + (trait_of(w, p.personality, "professionalism") - 10.0) * known;
    const double from = D.value("characterFrom", 8);
    if (seen >= from) return 0;
    // the GM's intolerance: his own professionalism and caution, less his ego's tolerance for a gamble
    const Staff* gm = staff_by_id(w, gm_of(w, team));
    const auto& ph = w.teams.at(team).philosophy;
    double intol = 1.0;
    if (gm) intol += (trait_of(w, gm->personality, "professionalism") - 10.0) / 10.0 - (trait_of(w, gm->personality, "ego") - 10.0) / 20.0;
    intol += (10.0 - ph.get("aggressive")) / 20.0;
    return D.value("characterPoints", 1.2) * (from - seen) / from * std::max(0.0, intol) * 3.0;
}

double draft_small_school_cost(const World& w, const std::string& team, const Player& p)
{
    if (!w.teams.count(team) || p.bg.school != "Small") return 0;
    return PH(w).at("draft").value("smallSchoolPoints", 0.6) * (10.0 - w.teams.at(team).philosophy.get("analytics")) / 10.0;
}

// ------------------------------------------------------------------ A7 drift
double gm_bets_push(const World& w, const std::string& gmId)
{
    auto it = w.gmBets.find(gmId);
    return it == w.gmBets.end() ? 0.0 : std::clamp(it->second, -1.0, 1.0);
}

void gm_philosophy_season_end(World& w)
{
    if (w.history.empty() || w.cleanRoom) return; // #62: no drift in the clean room
    const Json& D = PH(w).at("drift");
    const SeasonResult& sr = w.history.back();
    const int n = static_cast<int>(w.L.teams.size());
    // expected rank (the season's roster strength) and the final rank (win share)
    std::vector<std::pair<double, std::string>> byStrength, byPct;
    for (const auto& t : w.L.teams) {
        byStrength.push_back({sr.strength.count(t.id) ? sr.strength.at(t.id) : 0.0, t.id});
        byPct.push_back({sr.standings.of(t.id).pct(), t.id});
    }
    std::stable_sort(byStrength.begin(), byStrength.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::stable_sort(byPct.begin(), byPct.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::map<std::string, int> expRank, finRank;
    for (int i = 0; i < n; ++i) { expRank[byStrength[static_cast<std::size_t>(i)].second] = i; finRank[byPct[static_cast<std::size_t>(i)].second] = i; }
    for (const auto& t : w.L.teams) {
        const std::string gmId = gm_of(w, t.id);
        if (gmId.empty() || !w.gmPhilosophy.count(gmId)) continue;
        Philosophy& ph = w.gmPhilosophy.at(gmId);
        const Staff* gm = staff_by_id(w, gmId);
        Rng r(w.seed ^ Rng::hash("gm-drift/" + gmId + "/" + std::to_string(w.year.season)), 17);
        const double coach = gm ? (trait_of(w, gm->personality, "coachability") + 5.0) / 15.0 : 1.0;
        const bool proud = gm && trait_of(w, gm->personality, "ego") >= 15;
        const auto& owner = w.teams.at(t.id).owner;
        auto os = [&](const char* k) { auto it = owner.scales.find(k); return it == owner.scales.end() ? 10.0 : static_cast<double>(it->second); };
        std::map<std::string, double> push;
        std::map<std::string, std::string> why;
        auto add = [&](const std::string& k, double v, const char* reason) {
            push[k] += v;
            if (std::abs(v) > 1e-9 && (why[k].empty() || std::abs(v) > 0.2)) why[k] = reason;
        };
        // results against expectations
        const double res = static_cast<double>(expRank[t.id] - finRank[t.id]) / std::max(1, n);
        add("win_now", D.value("results", 1.2) * res, "results");
        bool missed = false;
        for (const auto& g : owner.lastGoalsSeason >= 0 ? owner.lastGoals : owner.goals) missed = missed || (g.tier == "primary" && g.met == 0); // #15: the judged goals
        if (missed) add("win_now", D.value("ownerMiss", 0.3) * ((21.0 - os("horizon")) > ph.get("win_now") ? 1.0 : -1.0), "owner");
        // the owner's pull
        add("fa_spender", D.value("ownerPull", 0.03) * (os("spending") - ph.get("fa_spender")), "owner");
        add("win_now", D.value("ownerPull", 0.03) * ((21.0 - os("horizon")) - ph.get("win_now")), "owner");
        // his own bets (#72's hindsight)
        const double bets = gm_bets_push(w, gmId);
        add("aggressive", D.value("bets", 0.5) * bets, "his bets");
        add("fa_spender", D.value("bets", 0.5) * bets * 0.5, "his bets");
        // age
        if (gm && gm->age >= D.value("ageFrom", 58)) { add("win_now", D.value("aging", 0.15), "age"); add("aggressive", -D.value("aging", 0.15), "age"); }
        // a bad season: high ego resists any change
        const double resist = (proud && res < 0) ? D.value("egoResist", 0.5) : 1.0;
        for (auto& [k, v] : push) {
            const double chance = std::min(1.0, std::abs(v) * coach * resist);
            if (!r.chance(chance)) continue;
            const int step = v > 0 ? 1 : -1;
            const int before = ph.get(k);
            ph.scale[k] = std::clamp(before + step, 1, 20);
            if (ph.scale[k] != before) ph.driftLog.push_back(std::to_string(w.year.season) + ": " + k + (step > 0 ? " +1 (" : " -1 (") + why[k] + ")");
        }
        // the head coach's schemes: leans move toward what his team runs
        const auto& tm = w.teams.at(t.id);
        for (auto& [f, l] : ph.schemeLean) {
            const bool runs = f == tm.offScheme || f == tm.defFamily;
            const double target = runs ? 3.0 : 0.0;
            if (r.chance(D.value("coachPull", 0.3) * coach)) l = std::round((l + std::clamp(target - l, -0.5, 0.5)) * 10.0) / 10.0;
        }
        // positions: his last three classes' picks that became starters (or busted)
        std::map<std::string, double> posPush;
        for (const auto& pk : w.picks) {
            if (pk.owner != t.id || pk.usedOn.empty() || pk.year < w.year.season - 3 || pk.year > w.year.season - 1 || pk.round > 3) continue;
            const Player* p = w.player(pk.usedOn);
            if (!p) continue;
            const auto fl = w.files.find(p->id);
            const SeasonLine* l = fl == w.files.end() ? nullptr : fl->second.line_of(w.year.season);
            const double share = l && l->gamesActive > 0 ? l->snaps / l->gamesActive : 0.0;
            if (share >= 0.6) posPush[p->group] += D.value("positionPerHit", 0.15);
            else if (p->teamId.empty() || (pk.year <= w.year.season - 2 && share < 0.1)) posPush[p->group] -= D.value("positionPerHit", 0.15);
        }
        for (const auto& [g, v] : posPush) {
            if (!ph.positionalValue.count(g) || !r.chance(std::min(1.0, std::abs(v) * coach * resist))) continue;
            const double before = ph.positionalValue[g];
            ph.positionalValue[g] = std::round(std::clamp(before + (v > 0 ? 0.5 : -0.5), -2.0, 2.0) * 10.0) / 10.0;
            if (ph.positionalValue[g] != before) ph.driftLog.push_back(std::to_string(w.year.season) + ": " + g + (v > 0 ? " up (picks hit)" : " down (picks missed)"));
        }
        const auto oldLabels = ph.labels;
        label_philosophy(w, ph);
        if (ph.labels != oldLabels) {
            ++w.gmLabelChanges[w.year.season];
            std::string from, to;
            for (const auto& s : oldLabels) from += (from.empty() ? "" : ", ") + s;
            for (const auto& s : ph.labels) to += (to.empty() ? "" : ", ") + s;
            ph.driftLog.push_back(std::to_string(w.year.season) + ": labels " + (from.empty() ? "Balanced" : from) + " -> " + (to.empty() ? "Balanced" : to));
        }
        sync_team_philosophy(w, t.id);
    }
}

std::string scale_word(const World& w, const std::string& scale, int value)
{
    for (const auto& s : PH(w).at("scales"))
        if (s.at("key").get<std::string>() == scale) {
            if (value >= 17) return "Very " + s.at("high").get<std::string>();
            if (value >= 13) return s.at("high").get<std::string>();
            if (value <= 4) return "Very " + s.at("low").get<std::string>();
            if (value <= 8) return s.at("low").get<std::string>();
            return "Balanced";
        }
    return "";
}

bool philosophy_seen(const World& w, const std::string& gmId, const std::string& viewer)
{
    if (!viewer.empty())
        for (const auto& s : w.st.staff)
            if (s.id == gmId) { if (s.teamId == viewer) return true; break; }
    if (!viewer.empty() && w.teams.count(viewer) && gm_of(w, viewer) == gmId) return true;
    const int reveal = PH(w).contains("publicRead") ? PH(w).at("publicRead").value("revealDeals", 8) : 8;
    return gm_record(w, gmId).deals >= reveal;
}

} // namespace fmgmt
