#include "footballmgmt/camp_theme.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/health.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/business.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/development.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/reports.h"

namespace fmgmt {

namespace {

const Json& H(const World& w) { return w.healthData; }

const Staff* staff_of(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

double srating(const World& w, const Staff* s, const char* key) { return s ? s->ratings[static_cast<std::size_t>(w.sd.rating(key))] : 10.0; }

int trait_val(const Player& p, const World& w, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

const Json* trait_def(const World& w, const std::string& id)
{
    for (const auto& t : w.traitData.at("traits"))
        if (t.at("id").get<std::string>() == id) return &t;
    return nullptr;
}

bool starter_of(const World& w, const std::string& team, const std::string& id)
{
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def", "special"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty() && ids.front() == id) return true;
    return false;
}

double games_played(const World& w, const std::string& team)
{
    int n = 0;
    for (const auto& g : w.season.results) n += g.home == team || g.away == team;
    return n;
}

} // namespace

// ------------------------------------------------------------------ injuries (#33)

namespace {

std::vector<int> rating_ids(const World& w, const Json& list)
{
    std::vector<int> out;
    for (const auto& x : list) out.push_back(w.pd.rating(x.get<std::string>()));
    return out;
}

int tier_rank(const std::string& t) { return t == "Minor" ? 0 : t == "Moderate" ? 1 : t == "Serious" ? 2 : t == "Severe" ? 3 : t == "Major" ? 4 : -1; }

double healing20(const World& w, const Player& p) { return p.hidden[static_cast<std::size_t>(w.pd.hidden_index("recovery"))]; }

// The physios' and the medical centre's part in a loss or a potential roll (#33 sections 3 and 6).
double physio_mult(const World& w, const std::string& team)
{
    const Staff* ph = staff_of(w, team, "Physio");
    if (!ph) ph = staff_of(w, team, "Head athletic trainer");
    return 1.1 - 0.2 * srating(w, ph, "treatment") / 20.0;
}

// #33 section 3: current-rating loss (owed, earned back through development) and section 6: the potential roll.
void rating_loss(World& w, Player& p, PlayerFile& f, const std::string& team, const std::string& type, const std::string& tier, Rng& r)
{
    const Json& T = H(w).at("injuryTypes").at(type);
    const Json& RL = H(w).at("ratingLoss");
    if (!RL.at("current").contains(tier)) return;
    if (p.mark.size() != p.ratings.size()) p.mark.assign(p.ratings.size(), -1.0);
    const double heal = healing20(w, p);
    const double physio = physio_mult(w, team);
    const double med = team.empty() ? 1.0 : medical_centre_mult(w, team);
    const double age = 1.0 + RL.value("agePerYear", 0.04) * std::max(0, p.age - RL.value("ageFrom", 27));
    const double mult = (1.3 - 0.6 * heal / 20.0) * age * physio * med;
    const auto& rng = RL.at("current").at(tier);
    const double base = r.uniform(rng[0].get<double>(), rng[1].get<double>());
    auto owe = [&](int i, double share) {
        const auto ii = static_cast<std::size_t>(i);
        double& v = p.ratings[ii];
        const double loss = base * share * mult;
        if (loss <= 0) return;
        if (p.mark[ii] < 0) p.mark[ii] = v; // the pre-injury mark: the gap to it is owed
        v = std::max(0.0, v - loss);
    };
    for (int i : rating_ids(w, T.at("primary"))) owe(i, 1.0);
    for (int i : rating_ids(w, T.at("secondary"))) owe(i, 0.5);
    // #25 section 2: a serious injury reopens the ratings it can lower, so the loss isn't shown exactly the day it happens
    if (std::find(w.fog.bands.injuryTiers.begin(), w.fog.bands.injuryTiers.end(), tier) != w.fog.bands.injuryTiers.end()) {
        std::vector<int> ids = rating_ids(w, T.at("primary"));
        for (int i : rating_ids(w, T.at("secondary"))) ids.push_back(i);
        band_injury_reopen(w, team, p, ids);
    }
    // the potential roll: tier base x the type x healing x a repeat on the same part x physios, capped
    const Json& PL = RL.at("potential");
    double chance = PL.at("chance").value(tier, 0.0) * T.value("potential", 1.0) * (1.5 - heal / 20.0) * physio;
    if (f.reinjuryPart == f.injuryPart && w.today <= f.reinjuryUntil + 3 * 365) chance *= PL.value("repeat", 1.5);
    if (r.chance(std::min(PL.value("cap", 0.9), chance))) {
        const auto& amt = PL.at("amount").at(tier);
        const double lose = r.uniform(amt[0].get<double>(), amt[1].get<double>());
        auto cut = [&](int i, double share) {
            const auto ii = static_cast<std::size_t>(i);
            if (p.pot.size() != p.ratings.size()) return;
            p.pot[ii] = std::max(0.0, p.pot[ii] - lose * share);
            if (hard_column(w.pd.ratings[ii].column) && p.ratings[ii] > p.pot[ii]) p.ratings[ii] = p.pot[ii]; // that part is gone for good
            if (p.mark[ii] > p.pot[ii]) p.mark[ii] = p.pot[ii];
        };
        for (int i : rating_ids(w, T.at("primary"))) cut(i, 1.0);
        for (int i : rating_ids(w, T.at("secondary"))) cut(i, 0.5);
        w.log_tx(team, "potential_loss", p.id, T.value("label", type) + " (" + tier + "): lasting damage");
    }
    refresh(w.pd, p);
}

// #33 section 5: concussions in a rolling 3-season window; the 2nd and later cost anticipation and play recognition
// (owed), the 3rd and later roll for lasting damage.
void concussion_loss(World& w, Player& p, PlayerFile& f, const std::string& team, Rng& r)
{
    const Json& C = H(w).at("ratingLoss").at("concussion");
    const int n = static_cast<int>(f.concussions.size());
    if (n < 2) return;
    if (p.mark.size() != p.ratings.size()) p.mark.assign(p.ratings.size(), -1.0);
    const auto& rng = n == 2 ? C.at("second") : C.at("third");
    const double heal = healing20(w, p);
    const double loss = r.uniform(rng[0].get<double>(), rng[1].get<double>()) * (1.3 - 0.6 * heal / 20.0);
    const double potChance = n == 2 ? 0.0 : n == 3 ? C.at("potentialChance")[0].get<double>() : C.at("potentialChance")[1].get<double>();
    const bool lasting = r.chance(potChance);
    for (const char* k : {"trigger", "reading_offense"}) {
        const auto i = static_cast<std::size_t>(w.pd.rating(k));
        if (p.mark[i] < 0) p.mark[i] = p.ratings[i];
        p.ratings[i] = std::max(0.0, p.ratings[i] - loss);
        if (lasting && p.pot.size() == p.ratings.size()) {
            p.pot[i] = std::max(0.0, p.pot[i] - loss);
            if (p.mark[i] > p.pot[i]) p.mark[i] = p.pot[i];
        }
    }
    w.log_tx(team, "concussion_effects", p.id, std::to_string(n) + " concussions in three seasons" + std::string(lasting ? ": lasting damage" : ""));
    refresh(w.pd, p);
}

// What happens when an injury reaches a tier (at the injury, or when aggravation pushes it up).
void reach_tier(World& w, const std::string& team, Player& p, PlayerFile& f, const std::string& from, const std::string& to, Rng& r)
{
    const int a = tier_rank(from), b = tier_rank(to);
    if (b <= a) return;
    const Json& IR = H(w).at("injuryRust");
    f.rust = std::min(1.0, f.rust + std::max(0.0, IR.value(to, 0.0) - (a >= 0 ? IR.value(from, 0.0) : 0.0)));
    const int lossFrom = tier_rank(H(w).value("ratingLossFromTier", std::string("Serious")));
    if (b >= lossFrom) rating_loss(w, p, f, team, f.injuryType, to, r); // aggravation into a worse tier costs its own share
    if (b >= 3 && a < 3) { // Severe or Major
        const Json& C = H(w).at("cliffForward");
        const double chance = C.value(to, 0.0) * (1.5 - healing20(w, p) / 20.0);
        if (p.cliffAge > 0 && f.cliffForwards < C.value("max", 2) && r.chance(std::clamp(chance, 0.0, 1.0))) {
            p.cliffAge = std::max(p.age + 1, p.cliffAge - 1);
            ++f.cliffForwards;
        }
        const Json& K = H(w).at("career");
        const int add = std::min(K.value("perSevere", 1), K.value("severeMax", 3) - f.pronenessFromInjuries);
        if (add > 0) {
            int& prone = p.hidden[static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"))];
            prone = std::min(20, prone + add);
            f.pronenessFromInjuries += add;
        }
    }
}

} // namespace

std::string injury_tier(const World& w, int games);

// #33 5b: a setback - #33's extra games (aggravateGames), the severity up with them, a worse tier reached (#93: also an
// injury aggravated in the game it happened).
static void aggravate_setback(World& w, const std::string& team, Player& p, PlayerFile& f, Rng& r, const std::string& why)
{
    const Json& PH = H(w).at("playingHurt");
    const int extra = r.range(PH.at("aggravateGames")[0].get<int>(), PH.at("aggravateGames")[1].get<int>());
    const std::string before = f.injuryTier;
    f.injuryGames += extra;
    f.injuryHi += extra;
    const int total = f.injurySeverity / std::max(1, H(w).value("severityPerGame", 9)) + extra; // games at the injury + the setback
    f.injurySeverity = std::clamp(total * H(w).value("severityPerGame", 9), 1, 99);
    const std::string now = injury_tier(w, total);
    if (tier_rank(now) > tier_rank(before)) { f.injuryTier = now; reach_tier(w, team, p, f, before, now, r); }
    f.playingThrough = false;
    f.hurtLimited = false;
    w.log_tx(team, "injury_aggravated", p.id, why + ": " + std::to_string(extra) + " more game(s) (" + f.injuryTier + ")");
}

std::string injury_tier(const World& w, int games)
{
    for (const auto& t : H(w).at("tiers"))
        if (games <= t.at("upTo").get<int>()) return t.at("tier").get<std::string>();
    return "Major";
}

double injury_pick_weight(const World& w, const Player& p, const PlayerFile& f)
{
    double x = injury_weight(w, f) * H(w).at("positionRates").value(p.group, 20.0) / 20.0;
    if (w.today <= f.reinjuryUntil && !f.reinjuryType.empty() && H(w).at("injuryTypes").contains(f.reinjuryType)) {
        const double m = H(w).at("injuryTypes").at(f.reinjuryType).value("reinjury", 1.0) * (f.reinjuryRushed ? H(w).at("reinjury").value("rushed", 1.5) : 1.0);
        x *= 1.0 + 0.5 * (m - 1.0); // the window raises his chance; the type draw leans to the same injury
    }
    return x + (f.playingThrough ? 1.0 : 0.0);
}

// #93: does `games` fall in the class the sim played it as (minor: up to 1 game, moderate: 2-3, serious: 4 and up; a
// concussion or no class: any)?
static bool in_class(int games, const std::string& cls)
{
    if (cls == "minor") return games <= 1;
    if (cls == "moderate") return games >= 2 && games <= 3;
    if (cls == "serious") return games >= 4;
    return true;
}

void inflict_injury(World& w, const std::string& team, const std::string& playerId, const std::string& source, Rng& r, const std::string& typeIn,
                    const std::string& tierClass)
{
    Player* p = w.player(playerId);
    if (!p) return;
    PlayerFile& f = w.file(playerId);
    const Json& TY = H(w).at("injuryTypes");
    std::string type = typeIn;
    if (type.empty() || !TY.contains(type)) {
        const Json& lean = H(w).at("leanings").contains(p->group) ? H(w).at("leanings").at(p->group) : Json::object();
        const bool window = w.today <= f.reinjuryUntil;
        std::vector<std::string> ids;
        std::vector<double> wts;
        for (auto it = TY.begin(); it != TY.end(); ++it) {
            double x = it.value().value("share", 1.0) * lean.value(it.key(), 1.0);
            if (window && it.key() == f.reinjuryType) x *= it.value().value("reinjury", 1.0) * (f.reinjuryRushed ? H(w).at("reinjury").value("rushed", 1.5) : 1.0);
            else if (window && it.value().value("part", std::string()) == f.reinjuryPart) x *= H(w).at("reinjury").value("samePart", 1.2);
            ids.push_back(it.key());
            wts.push_back(x);
        }
        type = ids[static_cast<std::size_t>(r.weighted(wts))];
    }
    const Json& T = TY.at(type);
    std::vector<double> gw;
    double inside = 0;
    for (const auto& o : T.at("games")) inside += in_class(o[0].get<int>(), tierClass) ? o[1].get<double>() : 0.0;
    for (const auto& o : T.at("games")) gw.push_back(inside > 0 && !in_class(o[0].get<int>(), tierClass) ? 0.0 : o[1].get<double>()); // #93
    const int drawn = T.at("games")[static_cast<std::size_t>(r.weighted(gw))][0].get<int>();
    const int seasonGames = 18;
    double games = drawn;
    if (drawn > 0 && drawn < seasonGames) {
        const int prone = camp_theme_proneness(w, *p, p->hidden[static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"))]); // #127 Conditioning
        games *= std::max(0.5, 1.0 + H(w).value("proneness", 0.6) * (prone - 10.5) / 9.5) * (1.0 + f.wear * H(w).value("wearFactor", 0.8));
    }
    const int g = std::max(0, static_cast<int>(std::lround(games)));
    const std::string label = T.value("label", type);
    if (type == "concussion") { f.concussions.push_back(w.year.season); concussion_loss(w, *p, f, team, r); } // #33 5
    if (g == 0) { // a knock: logged, no time lost
        w.log_tx(team, source == "injury" ? "knock" : source + "_knock", playerId, label + ", no time lost");
        return;
    }
    if (f.injuryGames > 0 && g <= f.injuryGames) { // already hurt worse: the new one adds nothing
        w.log_tx(team, source, playerId, label + ", " + std::to_string(g) + " game(s) (inside his current injury)");
        return;
    }
    const std::string before = f.injuryGames > 0 ? f.injuryTier : "";
    const std::string tier = injury_tier(w, g);
    f.injuryGames = g;
    f.injuryType = type;
    f.injuryPart = T.value("part", std::string());
    f.injuryTier = tier;
    f.injuryDay = w.today; // #82
    f.injuryCollege = false;
    f.injuryStartGames = g; // queue 20
    f.injuryNagExt = 0;
    f.injuryPlayedOn = false;
    f.injurySpellGames = 0;
    f.injuryNagging = roll_nagging(w, *p, type, tier, r);
    if (tier == "Minor" || tier == "Moderate") { ++w.minorModInjuries; w.nagRolled += f.injuryNagging; }
    f.seasonInjuries.push_back({f.injuryPart + "/" + type, g}); // #74 A4: the season's injuries (tendency drift)
    f.injurySeverity = std::clamp(g * H(w).value("severityPerGame", 9), 1, 99);
    f.injuryRushed = false;
    f.playingThrough = false;
    f.hurtLimited = false;
    // the range the team sees (the doctor's diagnosis)
    const double width = std::max(0.0, H(w).at("range").value("maxWidth", 4.0) * (1.0 - srating(w, staff_of(w, team, "Team doctor"), "diagnosis") / 20.0)) + 1.0;
    const double skew = r.gauss(0, width / 3.0);
    f.injuryLo = std::max(0.0, std::round(f.injuryGames + skew - width));
    f.injuryHi = std::round(f.injuryGames + skew + width);
    reach_tier(w, team, *p, f, before, tier, r);
    w.log_tx(team, source, playerId, label + " (" + tier + "), " + std::to_string(g) + " game(s) (team sees " + std::to_string(static_cast<int>(f.injuryLo)) + "-" + std::to_string(static_cast<int>(f.injuryHi)) + ")");
}

// Queue 20: a Minor or Moderate injury of a lingering kind is rolled nagging when it happens: the base chance raised by
// his injury proneness, lowered by his healing (both hidden, 1-20).
bool roll_nagging(const World& w, const Player& p, const std::string& type, const std::string& tier, Rng& r)
{
    if (!H(w).contains("nagging") || (tier != "Minor" && tier != "Moderate")) return false;
    const Json& N = H(w).at("nagging");
    bool lingering = false;
    for (const auto& t : N.at("types")) lingering = lingering || t.get<std::string>() == type;
    if (!lingering) return false;
    const double prone = camp_theme_proneness(w, p, p.hidden[static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"))]); // #127 Conditioning
    const double heal = healing20(w, p);
    const double up = std::max(0.2, 1.0 + N.value("pronePull", 0.5) * (prone - 10.5) / 9.5);
    const double down = std::max(0.2, 1.0 + N.value("healingPull", 0.5) * (heal - 10.5) / 9.5);
    return r.chance(std::clamp(N.value("chance", 0.3) * up / down, 0.0, N.value("maxChance", 0.9)));
}

std::string playing_hurt_eligibility(const World& w, const PlayerFile& f)
{
    if (f.injuryGames <= 0 || f.injuryTier.empty()) return "";
    // fix 2026-12-12: a concussion is never played through (the game sends every concussion out; he plays again
    // only once healed)
    if (f.injuryType == "concussion" || f.injuryPart == "head") return "";
    if (f.injuryTier == "Minor") return "free";
    if (f.injuryTier == "Moderate" && f.injuryGames <= H(w).at("playingHurt").value("moderateClearedAt", 1)) return "cleared";
    return "";
}

double playing_hurt_will(const World& w, const Player& p)
{
    const Json& PH = H(w).at("playingHurt");
    const double tough20 = 1.0 + 19.0 * p.ratings[static_cast<std::size_t>(w.pd.rating("toughness"))] / 99.0;
    const double base = (tough20 + trait_val(p, w, "resilience") + trait_val(p, w, "competitiveness")) / 3.0;
    const double nudge = PH.value("moodNudge", 2.0);
    return base + std::clamp(mood_score(w, p.id) / 30.0 * nudge, -nudge, nudge);
}

void apply_hurt_dip(const World& w, Player& p)
{
    const auto it = w.files.find(p.id);
    if (it == w.files.end() || !it->second.playingThrough || it->second.injuryType.empty()) return;
    const PlayerFile& f = it->second;
    const Json& PH = H(w).at("playingHurt");
    const Json& T = H(w).at("injuryTypes").at(f.injuryType);
    const double tough = p.ratings[static_cast<std::size_t>(w.pd.rating("toughness"))];
    const double dip = PH.at("dip").value(f.injuryTier, 0.0) * (1.25 - 0.75 * tough / 99.0);
    if (dip <= 0) return;
    for (const auto& x : T.at("primary")) { double& v = p.ratings[static_cast<std::size_t>(w.pd.rating(x.get<std::string>()))]; v = std::max(0.0, v - dip); }
    for (const auto& x : T.at("secondary")) { double& v = p.ratings[static_cast<std::size_t>(w.pd.rating(x.get<std::string>()))]; v = std::max(0.0, v - dip * PH.value("secondaryShare", 0.5)); }
    refresh(w.pd, p);
}

void health_new_league_year(World& w)
{
    const Json& K = H(w).at("career");
    const int step = K.value("ageStep", 1);
    for (auto& p : w.st.players) {
        if (p.status == Status::DraftProspect || p.status == Status::Retired) continue;
        const int pf = K.value("pronenessFromAge", 28), pe = std::max(1, K.value("pronenessEvery", 3));
        if (p.age >= pf && (p.age - pf) % pe == 0) { int& v = p.hidden[static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"))]; v = std::min(20, v + step); }
        const int hf = K.value("healingFromAge", 30), he = std::max(1, K.value("healingEvery", 3));
        if (p.age > hf && (p.age - hf) % he == 0) { int& v = p.hidden[static_cast<std::size_t>(w.pd.hidden_index("recovery"))]; v = std::max(1, v - step); }
        if (auto it = w.files.find(p.id); it != w.files.end()) {
            auto& c = it->second.concussions;
            c.erase(std::remove_if(c.begin(), c.end(), [&](int s) { return s < w.year.season - 2; }), c.end()); // the 3-season window
            it->second.injuryType.clear();
            it->second.injuryTier.clear();
            it->second.injuryPart.clear();
            it->second.injuryRushed = it->second.playingThrough = it->second.hurtLimited = false;
        }
    }
}

void roll_prospect_injuries(World& w)
{
    const Json& PR = H(w).at("prospects");
    const Json& TY = H(w).at("injuryTypes");
    std::vector<std::string> serious;
    std::vector<double> sw;
    for (auto it = TY.begin(); it != TY.end(); ++it) {
        int maxG = 0;
        for (const auto& o : it.value().at("games")) maxG = std::max(maxG, o[0].get<int>());
        if (maxG >= 9) { serious.push_back(it.key()); sw.push_back(it.value().value("share", 1.0)); }
    }
    for (auto& p : w.st.players) {
        if (p.status != Status::DraftProspect) continue;
        PlayerFile& f = w.file(p.id);
        if (f.medicalFlag || !f.collegeInjury.empty()) continue;
        Rng r(w.seed ^ Rng::hash("prospect-medical/" + p.id), 29);
        const double u = r.unit();
        if (u < PR.value("current", 0.02) && !serious.empty()) {
            const std::string type = serious[static_cast<std::size_t>(r.weighted(sw))];
            int g = 0;
            for (const auto& o : TY.at(type).at("games")) g = std::max(g, o[0].get<int>());
            f.collegeInjury = type;
            p.bg.collegeInjury = true; // #2 section 6: a background fact (scouts' projection difficulty reads it from here on)
            f.collegeInjuryGames = std::max(1, g / 2 + r.range(0, std::max(1, g / 2))); // part of it heals before camp
            f.medicalFlag = true;
        } else if (u < PR.value("current", 0.02) + PR.value("history", 0.06)) {
            const auto& hp = PR.at("historyProneness");
            int& v = p.hidden[static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"))];
            v = std::min(20, v + r.range(hp[0].get<int>(), hp[1].get<int>()));
            p.bg.collegeInjury = true;
            f.medicalFlag = true;
        } else if (u < PR.value("current", 0.02) + PR.value("history", 0.06) + PR.value("concussion", 0.01)) {
            f.concussions.push_back(w.year.season);
            f.medicalFlag = true;
        }
    }
}

void college_injuries_at_camp(World& w)
{
    for (auto& p : w.st.players) {
        if (p.teamId.empty() || p.status == Status::DraftProspect) continue;
        auto it = w.files.find(p.id);
        if (it == w.files.end() || it->second.collegeInjury.empty()) continue;
        PlayerFile& f = it->second;
        const std::string type = f.collegeInjury;
        const int g = f.collegeInjuryGames;
        f.collegeInjury.clear();
        f.collegeInjuryGames = 0;
        if (g <= 0 || !H(w).at("injuryTypes").contains(type)) continue;
        Rng r(w.seed ^ Rng::hash("college-injury/" + p.id), 31);
        const Json& T = H(w).at("injuryTypes").at(type);
        f.injuryGames = g;
        f.injuryType = type;
        f.injuryPart = T.value("part", std::string());
        f.injuryTier = injury_tier(w, g);
        f.injurySeverity = std::clamp(g * H(w).value("severityPerGame", 9), 1, 99);
        f.injuryLo = std::max(0, g - 2);
        f.injuryHi = g + 2;
        f.injuryDay = w.today; // #82: a college injury carried into camp (NFI)
        f.injuryCollege = true;
        f.injuryStartGames = g; // queue 20 (a college injury isn't rolled nagging)
        f.injuryNagging = false;
        f.injuryNagExt = 0;
        f.injuryPlayedOn = false;
        f.injurySpellGames = 0;
        reach_tier(w, p.teamId, p, f, "", f.injuryTier, r);
        w.log_tx(p.teamId, "college_injury", p.id, T.value("label", type) + " from his final college season: " + std::to_string(g) + " game(s)");
    }
}

namespace {

// the head coach's policy context: a winning record late in the season
bool late_contender(const World& w, const std::string& team, int week)
{
    int wins = 0, games = 0;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) {
            ++games;
            wins += (g.home == team ? g.homeScore > g.awayScore : g.awayScore > g.homeScore);
        }
    return week >= H(w).at("playingHurt").value("mustWinWeek", 12) && games > 0 && wins * 2 >= games;
}

bool wants_to_play_hurt(const World& w, const Player& p, bool lateContender)
{
    const Json& PH = H(w).at("playingHurt");
    double bar = PH.value("wantWill", 12.0);
    if (lateContender) bar -= PH.value("lateBoost", 2.0); // a contender in December leans on its hurt players
    return playing_hurt_will(w, p) >= bar;
}

// the head coach's play-hurt call for an eligible player: his policy, and (queue 20) a rest by chance once the doctor
// notes it may keep nagging (not in a late playoff race)
std::string head_coach_call(const World& w, const std::string& team, const Player& p, const PlayerFile& f, bool wants, bool lateContender, Rng& r)
{
    const std::string& pol = w.teams.at(team).hurtPolicy;
    const bool starter = starter_of(w, team, p.id);
    std::string call;
    if (pol == "always_sit" || (pol == "never_moderate" && f.injuryTier == "Moderate") || (pol == "must_win" && !lateContender)) call = "sit";
    else call = starter && wants ? (f.injuryTier == "Moderate" ? "limited" : "play") : "sit";
    if (call != "sit" && f.injuryNagging && f.injuryNagExt > 0 && !lateContender &&
        r.chance(H(w).contains("nagging") ? H(w).at("nagging").value("aiRestAfterNote", 0.5) : 0.0))
        call = "sit";
    return call;
}

} // namespace

std::vector<std::pair<std::string, std::string>> head_coach_rests(const World& w, const std::string& team, int week)
{
    std::vector<std::pair<std::string, std::string>> out;
    const bool lc = late_contender(w, team, week);
    Rng r = w.rng("hurt-calls/" + team);
    const TeamFile& tf = w.teams.at(team);
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const PlayerFile& f = w.files.at(p->id);
        if (tf.hurtCalls.count(p->id) || playing_hurt_eligibility(w, f).empty()) continue;
        const bool wants = wants_to_play_hurt(w, *p, lc);
        if (head_coach_call(w, team, *p, f, wants, lc, r) != "sit") continue;
        const std::string why = tf.hurtPolicy == "always_sit" ? "his policy: hurt players sit" : !wants ? "he'd rather sit" : !starter_of(w, team, p->id) ? "not a starter" : "the injury";
        out.push_back({p->id, why});
    }
    return out;
}

void rest_hurt_players(World& w, const std::string& team, int week)
{
    for (const auto& [id, why] : head_coach_rests(w, team, week)) {
        w.teams.at(team).hurtCalls[id] = "sit";
        w.log_tx(team, "hurt_rest", id, "rested this week (" + why + ")");
    }
}

void health_week(World& w, const std::string& team, int week)
{
    const Json& T = H(w).at("treatment");
    const Json& PH = H(w).at("playingHurt");
    Rng r = w.rng("health/" + team);
    const Staff* trainer = staff_of(w, team, "Head athletic trainer");
    const Staff* doctor = staff_of(w, team, "Team doctor");
    const double medical = facility_effect(w, team, "medical");
    TeamFile& tf = w.teams.at(team);
    InjuryReportWeek rep;
    rep.season = w.year.season;
    rep.week = week;
    const Json& RP = H(w).at("report");
    const int diag = static_cast<int>(std::lround(srating(w, doctor, "diagnosis")));
    const double readSd = std::max(RP.value("readSdMin", 0.02), RP.value("readSd", 0.18) + RP.value("readSdPerPoint", 0.014) * (10 - diag));
    const double qAt = RP.value("questionableAt", 0.5);
    int gamesLeftInSeason = 0;
    for (const auto& g : w.season.schedule.games)
        if (g.week >= week && (g.home == team || g.away == team)) ++gamesLeftInSeason;
    // the head coach's policy context: a winning record late in the season
    int wins = 0, games = 0;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) {
            ++games;
            wins += (g.home == team ? g.homeScore > g.awayScore : g.awayScore > g.homeScore);
        }
    const bool late = week >= PH.value("mustWinWeek", 12);
    const bool contending = games > 0 && wins * 2 >= games;
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        f.playingThrough = false;
        f.hurtLimited = false;
        f.hurtWish.clear();
        if (f.injuryGames <= 0) {
            if ((!f.injuryType.empty() || !f.injuryPart.empty()) && f.injuryDay >= 0) { // queue 20 soak: the spell, in his team's games
                const double spell = f.injurySpellGames;
                if (tier_rank(injury_tier(w, f.injuryStartGames)) <= 1) { ++w.minorModSpells; w.longestMinorModSpell = std::max(w.longestMinorModSpell, spell); }
                if (f.injuryNagging) {
                    if (f.injuryPlayedOn) { ++w.nagSpellsPlayed; w.nagGamesPlayed += spell; w.nagStartPlayed += f.injuryStartGames; }
                    else { ++w.nagSpellsRested; w.nagGamesRested += spell; w.nagStartRested += f.injuryStartGames; }
                }
            }
            f.injuryNagging = false;
            f.injuryNagExt = 0;
            f.injuryPlayedOn = false;
            f.injurySpellGames = 0;
            f.injuryDay = -1;
            if (!f.injuryType.empty() || !f.injuryPart.empty()) { // just back: a re-injury window for that type
                f.reinjuryType = f.injuryType;
                f.reinjuryPart = f.injuryPart;
                f.reinjuryRushed = f.injuryRushed;
                f.reinjuryUntil = w.today + 7 * (f.injuryTier == "Major" ? H(w).at("reinjury").value("majorWeeks", 8) : H(w).at("reinjury").value("weeks", 4));
                f.injuryType.clear();
                f.injuryTier.clear();
                f.injuryPart.clear();
                f.injurySeverity = 0;
                f.injuryRushed = false;
            }
            continue;
        }
        // treatment can take a game off; the range narrows (faster with a good doctor)
        const int healing = p->hidden[static_cast<std::size_t>(w.pd.hidden_index("recovery"))];
        const double chance = T.value("treatBase", 0.12) + T.value("treatPerPoint", 0.015) * (srating(w, trainer, "treatment") - 10) + T.value("healingPerPoint", 0.015) * (healing - 10.5) + medical;
        if (f.injuryGames > 1 && r.chance(std::clamp(chance, 0.0, 0.8))) f.injuryGames--;
        const double narrow = H(w).at("range").value("narrowPerWeek", 0.5) * (0.5 + srating(w, doctor, "diagnosis") / 20.0);
        f.injuryLo = std::min(static_cast<double>(f.injuryGames), f.injuryLo + narrow);
        f.injuryHi = std::max(static_cast<double>(f.injuryGames), f.injuryHi - narrow);
        // playing through (#33 7c): eligibility, his wish, the call (the user's, else the head coach's policy)
        InjuryReportLine line;
        const std::string elig = playing_hurt_eligibility(w, f);
        if (!elig.empty()) {
            const bool wants = wants_to_play_hurt(w, *p, late && contending);
            f.hurtWish = wants ? "wants_to_play" : "would_rather_sit";
            std::string call;
            if (auto c = tf.hurtCalls.find(p->id); c != tf.hurtCalls.end()) call = c->second;
            // the staff pop-up (Rob 2026-12-12): yours, and no rest called the day before: he plays if he's able
            else if (staff_hold(w, team, "hurt")) call = f.injuryTier == "Moderate" ? "limited" : "play";
            else call = head_coach_call(w, team, *p, f, wants, late && contending, r);
            if (call == "play" || call == "limited") {
                f.playingThrough = true;
                f.hurtLimited = call == "limited";
                line.wasRushed = f.injuryRushed; // #94: rushed only once the game-day roll says he's ready
            }
            line.call = call;
            if (starter_of(w, team, p->id) && ((call == "sit" && wants) || (call != "sit" && !wants)))
                w.log_tx(team, call == "sit" ? "hurt_sat" : "hurt_played", p->id, call == "sit" ? "sat while he wanted to play hurt" : "played hurt when he'd rather have sat");
        }
        // #94: the doctor's Injuries section, honest for every team
        line.playerId = p->id;
        line.bodyPart = f.injuryPart;
        line.type = f.injuryType;
        line.tier = f.injuryTier;
        line.nagging = f.injuryNagging; // queue 20: the tag, never the odds
        if (f.injuryNagging && f.injuryNagExt > 0) line.note = H(w).at("nagging").value("doctorNote", std::string("may keep nagging until you rest him"));
        // his real chance to play Sunday: only when he's eligible to play hurt and called to (a sit call, a Serious injury
        // or too many games left is Out); then his body's readiness from the games left and his healing (toughness
        // plays no part: it softens the dip and feeds his willingness)
        if (f.playingThrough) {
            const Json& byGames = RP.at("readyByGames");
            const int g = std::clamp(f.injuryGames, 1, static_cast<int>(byGames.size()));
            line.chance = byGames.at(static_cast<std::size_t>(g - 1)).get<double>() + (f.injuryTier == "Minor" ? RP.value("minorBonus", 0.05) : 0.0) +
                          RP.value("healingPerPoint", 0.01) * (healing - 10.5);
            line.chance = std::clamp(line.chance, RP.value("chanceMin", 0.05), RP.value("chanceMax", 0.95));
        } else if (f.injuryGames == 1 && (f.injuryTier == "Minor" || f.injuryTier == "Moderate")) {
            // one game left and not played through (sat by the call, or not willing): his body may still be ready by
            // Sunday; if so he plays, healed (no dip)
            line.chance = std::clamp(RP.value("healInTime", 0.25) + RP.value("healingPerPoint", 0.01) * (healing - 10.5), RP.value("chanceMin", 0.05), RP.value("chanceMax", 0.95));
        }
        line.diagnosis = diag;
        line.trueDesignation = line.chance <= 0 ? "Out" : line.chance >= qAt ? "Questionable" : "Doubtful";
        // the doctor's read after each practice, sharper by Friday (Out is a fact he knows; his error is Doubtful vs
        // Questionable)
        for (int d = 0; d < 3; ++d) {
            if (line.chance <= 0) { line.days[static_cast<std::size_t>(d)] = "Out"; continue; }
            const double read = line.chance + r.gauss(0.0, readSd * RP.at("readSdByDay").at(static_cast<std::size_t>(d)).get<double>());
            line.days[static_cast<std::size_t>(d)] = read >= qAt ? "Questionable" : "Doubtful";
        }
        line.designation = line.days[2];
        if (line.note.empty() && line.days[0] != line.days[2])
            line.note = RP.value(line.days[2] == "Questionable" ? "betterNote" : "setbackNote", std::string());
        // the public timeline word for a longer injury
        if (line.chance <= 0 && f.injuryGames >= 2) {
            if (f.injuryGames >= gamesLeftInSeason) line.timeline = RP.value("seasonEndingWord", std::string("Season-ending"));
            else if (f.injuryGames <= RP.value("weekToWeekMax", 3)) line.timeline = RP.value("weekToWeekWord", std::string("Week to week"));
            else line.timeline = "Out " + std::to_string(f.injuryGames) + "-" + std::to_string(f.injuryGames + RP.value("outRangeSpread", 2)) + " weeks";
        }
        rep.lines.push_back(line);
    }
    tf.hurtCalls.clear(); // the user's calls are for this week
    tf.injuryReports.push_back(rep);
}

void health_game_day(World& w, const std::string& team, int week)
{
    TeamFile& tf = w.teams.at(team);
    if (tf.injuryReports.empty() || tf.injuryReports.back().week != week || tf.injuryReports.back().season != w.year.season) return;
    Rng r = w.rng("health-ready/" + team);
    for (auto& l : tf.injuryReports.back().lines) {
        auto it = w.files.find(l.playerId);
        if (it == w.files.end()) continue;
        PlayerFile& f = it->second;
        if (l.designation == "Out" || l.chance <= 0) {
            if (f.playingThrough) { f.playingThrough = false; f.hurtLimited = false; f.injuryRushed = l.wasRushed; }
            continue;
        }
        const bool ready = r.chance(l.chance);
        if (ready && f.playingThrough) { // playing hurt, as called
            f.injuryRushed = true;
            l.played = true;
        } else if (ready) { // healed in time
            f.injuryGames = 0;
            l.played = true;
        } else if (f.playingThrough) {
            f.playingThrough = false;
            f.hurtLimited = false;
            f.injuryRushed = l.wasRushed;
            if (l.designation != "Out") w.log_tx(team, "hurt_not_ready", l.playerId, l.designation + ": not ready on game day");
        }
    }
}

void health_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares)
{
    const Json& WR = H(w).at("wear");
    const Json& PH = H(w).at("playingHurt");
    Rng r = w.rng("health-after/" + team);
    const auto& plans = w.teams.at(team).plans;
    const double prevention = prevention_mult(w, team);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        auto it = snapShares.find(p->id);
        const double share = it == snapShares.end() ? 0.0 : it->second;
        std::string rot = "normal";
        if (!plans.empty())
            if (auto ro = plans.back().rotation.find(p->group); ro != plans.back().rotation.end()) rot = ro->second;
        const double mult = H(w).at("rotation").contains(rot) ? H(w).at("rotation").at(rot).value("wear", 1.0) : 1.0;
        f.wear = std::min(1.0, f.wear + WR.at("game").value(p->group, 0.045) * share * mult * toughness_mult(w, *p) * prevention);
        f.seasonPeakWear = std::max(f.seasonPeakWear, f.wear);
        if (f.playingThrough && share > 0) {
            f.injuryPlayedOn = true; // queue 20
            const double chance = PH.at("aggravate").value(f.injuryTier, 0.2) * (f.hurtLimited ? PH.value("limitedAggravate", 0.7) : 1.0);
            if (r.chance(chance)) {
                w.nagAggravated += f.injuryNagging; // queue 20 soak: a nagging injury that turned into a setback
                aggravate_setback(w, team, *p, f, r, "played hurt");
            } else if (f.injuryNagging && H(w).contains("nagging") && r.chance(H(w).at("nagging").value("extendChance", 0.5))) {
                // queue 20: nagging only makes it linger (separate from aggravation): one more game, no cap
                const int add = H(w).at("nagging").value("extendGames", 1);
                f.injuryGames += add;
                f.injuryHi += add;
                ++f.injuryNagExt;
                ++w.nagExtensions;
                w.log_tx(team, "injury_nagging", p->id, "played on a nagging injury: " + std::to_string(add) + " more game(s)");
            }
        }
    }
}

// #93: the sim's body areas to #33's parts.
static bool part_in_area(const std::string& part, const std::string& area)
{
    if (part == area) return true;
    if (area == "arm") return part == "elbow";
    if (area == "torso") return part == "chest" || part == "abdomen";
    if (area == "back") return part == "spine";
    if (area == "foot") return part == "toe";
    return false;
}

void inflict_game_injury(World& w, const std::string& team, const GameInjuryReport& g, Rng& r)
{
    Player* p = w.player(g.playerId);
    if (!p) return;
    const Json& TY = H(w).at("injuryTypes");
    std::string type;
    if (g.cls == "concussion" && TY.contains("concussion")) type = "concussion";
    else {
        const Json& lean = H(w).at("leanings").contains(p->group) ? H(w).at("leanings").at(p->group) : Json::object();
        std::vector<std::string> ids;
        std::vector<double> wts;
        for (auto it = TY.begin(); it != TY.end(); ++it) {
            const std::string part = it.value().value("part", std::string());
            if (it.key() == "concussion" || part == "illness") continue;
            if (!part_in_area(part, g.part)) continue;
            // the class must be possible for the type
            bool can = false;
            for (const auto& o : it.value().at("games")) can = can || in_class(o[0].get<int>(), g.cls);
            if (!can) continue;
            ids.push_back(it.key());
            wts.push_back(it.value().value("share", 1.0) * lean.value(it.key(), 1.0));
        }
        if (!ids.empty()) type = ids[static_cast<std::size_t>(r.weighted(wts))];
    }
    inflict_injury(w, team, g.playerId, "injury", r, type, g.cls); // a game injury, contact or not (the log kind the tallies count)
    if (g.aggravated) {
        PlayerFile& f = w.file(g.playerId);
        if (f.injuryGames > 0) aggravate_setback(w, team, *p, f, r, "aggravated in the game");
    }
}

double in_game_injury_risk(const World& w, const Player& p, const PlayerFile& f, const std::string& team)
{
    double x = injury_weight(w, f) * prevention_mult(w, team);
    if (w.today <= f.reinjuryUntil && !f.reinjuryType.empty() && H(w).at("injuryTypes").contains(f.reinjuryType)) {
        const double m = H(w).at("injuryTypes").at(f.reinjuryType).value("reinjury", 1.0) * (f.reinjuryRushed ? H(w).at("reinjury").value("rushed", 1.5) : 1.0);
        x *= 1.0 + 0.5 * (m - 1.0);
    }
    x *= camp_theme_injury_mult(w, p); // #127 Conditioning, weeks 1-4
    return std::clamp(x, 0.2, 5.0);
}

double injury_weight(const World& w, const PlayerFile& f)
{
    const Json& I = H(w).at("injuryChance");
    return (1.0 + I.value("fatigue", 0.8) * f.fatigue) * (1.0 + I.value("wear", 0.6) * f.wear) * (1.0 + I.value("rust", 0.5) * f.rust);
}

double prevention_mult(const World& w, const std::string& team)
{
    const double prev = (srating(w, staff_of(w, team, "Head athletic trainer"), "prevention") + srating(w, staff_of(w, team, "Strength and conditioning coach"), "prevention")) / 2.0;
    return (1.1 - 0.2 * prev / 20.0) * std::max(0.0, 1.0 - facility_value(w, team, "injury")); // #78: the sports science lab
}

double toughness_mult(const World& w, const Player& p) { return 1.2 - 0.4 * p.ratings[static_cast<std::size_t>(w.pd.rating("toughness"))] / 99.0; }

double recovery_staff(const World& w, const std::string& team)
{
    const Json& S = H(w).at("fatigue").at("staff");
    double physio = 0;
    int n = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Physio") { physio += s.ratings[static_cast<std::size_t>(w.sd.rating("conditioning"))]; ++n; }
    physio = n ? physio / n : 10.0;
    return S.value("physio", 0.6) * physio + S.value("sc", 0.4) * srating(w, staff_of(w, team, "Strength and conditioning coach"), "conditioning");
}

double medical_centre_mult(const World& w, const std::string& team)
{
    const auto t = w.teams.find(team);
    int level = 3;
    if (t != w.teams.end())
        if (auto it = t->second.facilities.find("medical"); it != t->second.facilities.end()) level = std::clamp(it->second.level, 1, 5);
    return H(w).at("fatigue").at("medicalCentre")[static_cast<std::size_t>(level - 1)].get<double>();
}

void health_daily(World& w)
{
    // camp (practice_daily) and the season's weeks (practice_week) run their own days
    const int camp = w.year.day_of("camp");
    const int lastGame = w.year.weekGames.empty() ? camp : w.year.weekGames.back();
    if (w.today >= camp && w.today <= lastGame) return;
    const Json& FA = H(w).at("fatigue");
    const bool weekly = (w.today - w.year.start) % 7 == 0;
    const double wearClear = H(w).at("wear").value("offseasonWeekly", 0.04);
    const double rustAdd = w.practiceData.at("rust").value("offseasonWeekly", 0.22);
    for (auto& [id, f] : w.files) {
        if (f.fatigue > 0) f.fatigue *= 1.0 - FA.value("nightly", 0.08);
        if (weekly) {
            f.wear = std::max(0.0, f.wear - wearClear);
            f.rust = std::min(1.0, f.rust + rustAdd);
        }
    }
}

double travel_penalty(const World& w, const std::string& home, const std::string& away)
{
    const Json& T = H(w).at("travel");
    const City& h = w.L.city_of(home);
    const City& a = w.L.city_of(away);
    const double km = haversine_km(h.lat, h.lon, a.lat, a.lon);
    const TravelTier& tier = w.L.tier_for(km);
    double pen = T.at("tierPenalty").value(tier.id, 0.0);
    if (h.utcOffset - a.utcOffset >= T.value("eastHours", 2)) pen *= T.value("eastBound", 1.25);
    return pen * std::max(0.0, 1.0 - facility_value(w, away, "roadRest")); // #78: the team charter and road hotels
}

double travel_penalty(const World& w, const Game& g, const std::string& team)
{
    const TripLeg leg = trip_leg(w.L, w.season.schedule, g, team);
    if (!leg.travels) return 0.0;
    const Json& T = H(w).at("travel");
    const TravelTier& tier = w.L.tier_for(leg.km);
    double pen = T.at("tierPenalty").value(tier.id, 0.0);
    if (leg.toUtc - leg.fromUtc >= T.value("eastHours", 2)) pen *= T.value("eastBound", 1.25);
    return pen * std::max(0.0, 1.0 - facility_value(w, team, "roadRest")); // #78: the team charter and road hotels
}

double rotation_backup_share(const World& w, const std::string& team, const std::string& group)
{
    const auto& plans = w.teams.at(team).plans;
    if (plans.empty()) return 0;
    auto it = plans.back().rotation.find(group);
    if (it == plans.back().rotation.end() || !H(w).at("rotation").contains(it->second)) return 0;
    return H(w).at("rotation").at(it->second).value("backupShare", 0.0);
}

// ------------------------------------------------------------------ seasonal fog bands

std::pair<double, double> season_band(const World& w, const std::string& team, const Player& p)
{
    const Json& B = H(w).at("seasonBands");
    const auto f = w.files.find(p.id);
    double open = band_open_width(w, team, p), width = open;
    if (f != w.files.end() && f->second.bandTeam == team && f->second.bandWidth >= 0) {
        width = f->second.bandWidth;
        open = std::max(f->second.bandOpen, 1e-9);
    }
    if (width <= w.fog.bands.exactAt) return {static_cast<double>(p.overall), 0.0}; // exact
    const double left = std::clamp(width / open, 0.0, 1.0);
    // until it narrows, the centre leans toward last year's version (regression stays hidden), plus the
    // reader's centre error (#28: sd 0.5 + 2.5 x (1 - A / 20) while open)
    const double last = p.prevOverall > 0 ? p.prevOverall : p.overall;
    Rng r(w.seed ^ Rng::hash("band-centre/" + team + "/" + p.id + "/" + std::to_string(w.year.season)), 43);
    const double err = r.gauss(0, 1) * centre_error_sd(report_reader(w, team, p.group).judging());
    double centre = p.overall + B.value("lastYearLean", 1.0) * left * (last - p.overall) + err;
    centre = std::clamp(centre, p.overall - width, p.overall + width);
    return {centre, width};
}

double others_new_year_widen(const World& w)
{
    const Json& B = H(w).at("seasonBands");
    const std::string from = B.value("othersWidenFrom", std::string());
    if (!from.empty() && w.today < w.year.day_of(from)) return 0.0; // free agency's rush reads them unwidened
    return B.value("othersWiden", 0.5);
}

double others_new_year_open(const World& w, const std::string& team, const Player& p)
{
    const Json& B = H(w).at("seasonBands");
    const double reveal = B.value("othersRevealSnaps", 8.0);
    double seen = preseason_snaps(w, p);
    if (const auto f = w.files.find(p.id); f != w.files.end())
        for (const auto& l : f->second.seasons)
            if (l.season == w.year.season) seen += l.snaps; // every team he played for this season
    if (!team.empty())
        if (const Known* k = known_of(w, team, p.id); k && k->jointSeason == w.year.season) seen += k->jointSeen;
    return reveal <= 0 ? 0.0 : std::clamp(1.0 - seen / reveal, 0.0, 1.0);
}

// ------------------------------------------------------------------ coach traits

void assign_coach_traits(World& w)
{
    const Json& D = w.traitData;
    std::set<std::string> coachRoles;
    for (const auto& r : D.at("coachRoles")) coachRoles.insert(r.get<std::string>());
    for (auto& s : w.st.staff) {
        if (!coachRoles.count(s.role) || !s.traits.empty()) continue;
        Rng r(w.seed ^ Rng::hash("traits/" + s.id), 13);
        std::vector<const Json*> pool;
        std::vector<double> wts;
        for (const auto& t : D.at("traits")) {
            const auto& roles = t.at("roles");
            bool ok = roles.empty();
            for (const auto& x : roles) ok = ok || x.get<std::string>() == s.role;
            if (ok) { pool.push_back(&t); wts.push_back(t.value("weight", 1.0)); }
        }
        if (pool.empty()) continue;
        // #95: four traits became tendencies; traitChance keeps the rest as common as before (a coach may have none)
        const int n = !r.chance(D.value("traitChance", 1.0)) ? 0 : r.chance(D.value("secondTraitChance", 0.4)) ? 2 : 1;
        for (int k = 0; k < n; ++k) {
            const std::size_t i = static_cast<std::size_t>(r.weighted(wts));
            const std::string id = pool[i]->at("id").get<std::string>();
            // no repeats
            if (std::find(s.traits.begin(), s.traits.end(), id) != s.traits.end()) continue;
            s.traits.push_back(id);
            wts[i] = 0;
        }
    }
}

double trait_add(const World& w, const std::string& team, const std::string& field, const Player* p)
{
    double sum = 0;
    for (const auto& s : w.st.staff) {
        if (s.teamId != team) continue;
        for (const auto& id : s.traits) {
            const Json* t = trait_def(w, id);
            if (!t || !t->contains(field)) continue;
            if (p && t->contains("group") && t->at("group").get<std::string>() != p->group) continue;
            if (p && t->contains("maxAge") && p->age > t->at("maxAge").get<int>()) continue;
            sum += t->at(field).get<double>();
        }
    }
    return sum;
}

double trait_mult(const World& w, const std::string& team, const std::string& field)
{
    double m = 1.0;
    for (const auto& s : w.st.staff) {
        if (s.teamId != team) continue;
        for (const auto& id : s.traits)
            if (const Json* t = trait_def(w, id); t && t->contains(field)) m *= t->at(field).get<double>();
    }
    return m;
}

double coaching_input(const World& w, const std::string& team, const Player& p)
{
    const bool off = p.group == "QB" || p.group == "RB" || p.group == "FB" || p.group == "WR" || p.group == "TE" || p.group == "OL";
    const Staff* co = staff_of(w, team, p.group == "ST" ? "Special teams coordinator" : off ? "Offensive coordinator" : "Defensive coordinator");
    const double side = srating(w, co, p.group == "ST" ? "special_teams" : off ? "offence" : "defence");
    const double style = coach_effect(w, "devCoaching", coach_tendency(w, team_coach(w, team, "Head coach"), "coaching_style")); // #95 T5: growth lean
    return std::clamp(0.5 + 0.5 * (side / 20.0 - 0.5) + trait_add(w, team, "devCoaching", &p) + style + facility_effect(w, team, "training"), 0.0, 1.0);
}

} // namespace fmgmt
