#include "footballmgmt/health.h"
#include "footballmgmt/business.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/development.h"
#include "footballmgmt/owner.h"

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

// ------------------------------------------------------------------ injuries

void inflict_injury(World& w, const std::string& team, const std::string& playerId, const std::string& source, Rng& r, const std::string& bodyPart)
{
    Player* p = w.player(playerId);
    if (!p) return;
    PlayerFile& f = w.file(playerId);
    std::string part = bodyPart;
    if (part.empty()) {
        std::vector<std::string> parts;
        std::vector<double> wts;
        for (auto it = H(w).at("bodyParts").begin(); it != H(w).at("bodyParts").end(); ++it) {
            parts.push_back(it.key());
            wts.push_back(it.value().get<double>() * (f.reinjuryPart == it.key() && w.today <= f.reinjuryUntil ? H(w).at("reinjury").value("mult", 3.0) : 1.0));
        }
        part = parts[static_cast<std::size_t>(r.weighted(wts))];
    }
    std::vector<double> gw;
    for (const auto& h : w.policy.injuryGamesOut) gw.push_back(h.second);
    double games = w.policy.injuryGamesOut[static_cast<std::size_t>(r.weighted(gw))].first;
    const int prone = p->hidden[static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"))];
    games *= std::max(0.5, 1.0 + H(w).value("proneness", 0.6) * (prone - 50) / 50.0) * (1.0 + f.wear * H(w).value("wearFactor", 0.8));
    const int g = std::max(1, static_cast<int>(std::lround(games)));
    const int severity = std::clamp(g * H(w).value("severityPerGame", 9), 1, 99);
    f.injuryGames = std::max(f.injuryGames, g);
    f.injuryPart = part;
    f.injurySeverity = std::max(f.injurySeverity, severity);
    f.playingThrough = false;
    // the range the team sees (the doctor's diagnosis)
    const double width = std::max(0.0, H(w).at("range").value("maxWidth", 4.0) * (1.0 - srating(w, staff_of(w, team, "Team doctor"), "diagnosis") / 20.0)) + 1.0;
    const double skew = r.gauss(0, width / 3.0);
    f.injuryLo = std::max(0.0, std::round(f.injuryGames + skew - width));
    f.injuryHi = std::round(f.injuryGames + skew + width);
    if (severity >= H(w).value("permanentFrom", 60)) {
        apply_injury(w.pd, w.dev, *p, part, severity);
        refresh(w.pd, *p);
    }
    w.log_tx(team, source, playerId, part + ", " + std::to_string(g) + " game(s) (team sees " + std::to_string(static_cast<int>(f.injuryLo)) + "-" + std::to_string(static_cast<int>(f.injuryHi)) + ")");
}

void health_week(World& w, const std::string& team, int week)
{
    const Json& T = H(w).at("treatment");
    const Json& PH = H(w).at("playingHurt");
    Rng r = w.rng("health/" + team);
    const Staff* trainer = staff_of(w, team, "Head athletic trainer");
    const Staff* doctor = staff_of(w, team, "Team doctor");
    const double medical = facility_effect(w, team, "medical");
    InjuryReportWeek rep;
    rep.season = w.year.season;
    rep.week = week;
    const double bend = H(w).at("report").value("bendBase", 0.08) + H(w).at("report").value("bendPerAggressive", 0.015) * (w.teams.at(team).philosophy.get("aggressive") - 10);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        f.playingThrough = false;
        if (f.injuryGames <= 0) {
            if (!f.injuryPart.empty()) { // just back: a re-injury window for that body part
                f.reinjuryPart = f.injuryPart;
                f.reinjuryUntil = w.today + 7 * H(w).at("reinjury").value("weeks", 4);
                f.injuryPart.clear();
                f.injurySeverity = 0;
            }
            continue;
        }
        // treatment can take a game off; the range narrows (faster with a good doctor)
        const int healing = p->hidden[static_cast<std::size_t>(w.pd.hidden_index("healing"))];
        const double chance = T.value("treatBase", 0.12) + T.value("treatPerPoint", 0.015) * (srating(w, trainer, "treatment") - 10) + T.value("healingPerPoint", 0.003) * (healing - 50) + medical;
        if (f.injuryGames > 1 && r.chance(std::clamp(chance, 0.0, 0.8))) f.injuryGames--;
        const double narrow = H(w).at("range").value("narrowPerWeek", 0.5) * (0.5 + srating(w, doctor, "diagnosis") / 20.0);
        f.injuryLo = std::min(static_cast<double>(f.injuryGames), f.injuryLo + narrow);
        f.injuryHi = std::max(static_cast<double>(f.injuryGames), f.injuryHi - narrow);
        // playing through a minor injury: the medical staff say rest; a willing starter plays
        const double will = (trait_val(*p, w, "resilience") + trait_val(*p, w, "competitiveness")) / 2.0;
        if (f.injuryGames <= PH.value("maxGames", 1) && will >= PH.value("minWill", 12) && starter_of(w, team, p->id)) f.playingThrough = true;
        // the Wednesday report: the truth, and what the team lists
        InjuryReportLine line;
        line.playerId = p->id;
        line.bodyPart = f.injuryPart;
        line.truth = f.playingThrough ? "Questionable" : f.injuryGames >= 2 ? "Out" : "Doubtful";
        line.reported = line.truth;
        if (r.chance(std::clamp(bend, 0.0, 0.5))) {
            line.reported = line.truth == "Out" ? "Questionable" : line.truth == "Questionable" ? "" : "Questionable";
            rep.bent = true;
        }
        rep.lines.push_back(line);
    }
    // the league finds a misleading report now and then
    if (rep.bent && r.chance(H(w).at("report").value("catchChance", 0.15))) {
        rep.fined = true;
        w.teams.at(team).cap.cash[cap_season(w)] -= static_cast<Money>(H(w).at("report").value("fine", 100000.0));
        w.log_tx(team, "report_fine", "", "fined for a misleading injury report");
    }
    // player reactions for the mood model (MG27): left off while hurt, or labelled while he expects to play
    for (const auto& l : rep.lines)
        if (l.reported != l.truth) w.log_tx(team, "report_reaction", l.playerId, l.reported.empty() ? "left off the report while hurt" : "listed " + l.reported + " (truth: " + l.truth + ")");
    w.teams.at(team).injuryReports.push_back(rep);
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
        if (f.playingThrough && share > 0 && r.chance(PH.value("aggravate", 0.2))) {
            const int extra = r.range(PH.at("aggravateGames")[0].get<int>(), PH.at("aggravateGames")[1].get<int>());
            f.injuryGames += extra;
            f.injuryHi += extra;
            f.playingThrough = false;
            w.log_tx(team, "injury_aggravated", p->id, "played hurt: " + std::to_string(extra) + " more game(s)");
        }
    }
}

double injury_weight(const World& w, const PlayerFile& f)
{
    const Json& I = H(w).at("injuryChance");
    return (1.0 + I.value("fatigue", 0.8) * f.fatigue) * (1.0 + I.value("wear", 0.6) * f.wear) * (1.0 + I.value("rust", 0.5) * f.rust);
}

double prevention_mult(const World& w, const std::string& team)
{
    const double prev = (srating(w, staff_of(w, team, "Head athletic trainer"), "prevention") + srating(w, staff_of(w, team, "Strength and conditioning coach"), "prevention")) / 2.0;
    return 1.1 - 0.2 * prev / 20.0;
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
    return pen;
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
    const int years = p.yearsPro;
    const Json& open = B.at("open");
    double width = years == 0 ? open[0].get<double>() : years <= 4 ? open[1].get<double>() : open[2].get<double>();
    width = std::max(1.0, width - B.value("teamYear", 0.5) * std::max(0, p.yearsWithTeam));
    const double watched = games_played(w, team);
    const double shrink = B.value("shrinkPerWeek", 0.07) * trait_mult(w, team, "bandShrink") * facility_effect(w, team, "film");
    const double left = std::max(0.0, 1.0 - shrink * watched);
    if (years >= 5 && watched >= B.value("exactWeeks", 9)) return {static_cast<double>(p.overall), 0.0};
    width *= left;
    // until it narrows, the centre leans toward last year's version (regression stays hidden)
    const double last = p.prevOverall > 0 ? p.prevOverall : p.overall;
    double centre = p.overall + B.value("lastYearLean", 1.0) * left * (last - p.overall);
    centre = std::clamp(centre, p.overall - width, p.overall + width);
    (void)f;
    return {centre, width};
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
        const int n = r.chance(D.value("secondTraitChance", 0.4)) ? 2 : 1;
        for (int k = 0; k < n; ++k) {
            const std::size_t i = static_cast<std::size_t>(r.weighted(wts));
            const std::string id = pool[i]->at("id").get<std::string>();
            // no contradictions (aggressive and conservative) and no repeats
            if (std::find(s.traits.begin(), s.traits.end(), id) != s.traits.end()) continue;
            if ((id == "aggressive" && std::count(s.traits.begin(), s.traits.end(), "conservative")) || (id == "conservative" && std::count(s.traits.begin(), s.traits.end(), "aggressive"))) continue;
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
    return std::clamp(0.5 + 0.5 * (side / 20.0 - 0.5) + trait_add(w, team, "devCoaching", &p) + facility_effect(w, team, "training"), 0.0, 1.0);
}

// ------------------------------------------------------------------ facilities

void init_facilities(World& w)
{
    const Json& F = w.facilityData;
    for (const auto& t : w.L.teams) {
        Rng r(w.seed ^ Rng::hash("facilities/" + t.id), 19);
        auto& fs = w.teams.at(t.id).facilities;
        for (auto it = F.at("types").begin(); it != F.at("types").end(); ++it) {
            Facility f;
            f.level = r.range(F.at("startLevel")[0].get<int>(), F.at("startLevel")[1].get<int>());
            f.condition = 0.5 + 0.5 * r.unit();
            fs[it.key()] = f;
        }
    }
}

double facility_effect(const World& w, const std::string& team, const std::string& type)
{
    const Json& F = w.facilityData;
    const auto t = w.teams.find(team);
    const bool mult = type == "film" || type == "strength";
    if (t == w.teams.end() || !F.at("types").contains(type)) return mult ? 1.0 : 0.0;
    auto it = t->second.facilities.find(type);
    const int level = it == t->second.facilities.end() ? 3 : std::clamp(it->second.level, 1, 5);
    return F.at("types").at(type).at("effects")[static_cast<std::size_t>(level - 1)].get<double>();
}

std::string buy_facility_level(World& w, const std::string& team, const std::string& type, int level)
{
    const Json& F = w.facilityData;
    if (!F.at("types").contains(type)) return "unknown facility " + type;
    Facility& f = w.teams.at(team).facilities[type];
    if (level <= f.level || level > 5) return "level must be above the current one and at most 5";
    if (f.target > 0) return "already building";
    const double cost = facility_cost_mult(w, team) * (F.value("cost", 12.0) * std::pow(static_cast<double>(level), F.value("costExponent", 1.6)) - F.value("cost", 12.0) * std::pow(static_cast<double>(f.level), F.value("costExponent", 1.6)));
    f.target = level;
    f.readyDay = w.today + 7 * F.value("buildWeeks", 10) * (level - f.level);
    f.spentM += cost;
    char buf[96];
    std::snprintf(buf, sizeof buf, "%s to level %d ($%.0fM, ready %s)", type.c_str(), level, cost, iso_date(f.readyDay).c_str());
    w.log_tx(team, "facility_order", "", buf);
    return "";
}

void facilities_daily(World& w)
{
    for (auto& [id, tf] : w.teams)
        for (auto& [type, f] : tf.facilities)
            if (f.target > 0 && w.today >= f.readyDay) {
                f.level = f.target;
                f.target = 0;
                f.condition = 1.0;
                w.log_tx(id, "facility_ready", "", type + " now level " + std::to_string(f.level));
            }
}

void facilities_new_league_year(World& w)
{
    const Json& F = w.facilityData;
    for (const auto& t : w.L.teams) {
        auto& fs = w.teams.at(t.id).facilities;
        double budget = facilities_budget(w, t.id); // MG32: the facilities area of the budget (with an accepted pitch, MG31)
        // upkeep, best first, else decline
        for (auto& [type, f] : fs) {
            f.spentM = 0;
            const double up = F.value("upkeep", 1.5) * f.level;
            if (budget >= up) { budget -= up; f.spentM += up; f.condition = std::min(1.0, f.condition + 0.1); }
            else f.condition -= F.value("declinePerYear", 0.25);
            if (f.condition <= 0 && f.level > 1) { f.level--; f.condition = 0.6; w.log_tx(t.id, "facility_decline", "", type + " fell to level " + std::to_string(f.level)); }
        }
        // the AI upgrades its weakest facility one level when what's left covers it
        std::string weakest;
        int lowest = 6;
        for (const auto& [type, f] : fs)
            if (f.target == 0 && f.level < lowest) { lowest = f.level; weakest = type; }
        if (weakest.empty() || lowest >= 5) continue;
        const double cost = facility_cost_mult(w, t.id) * F.value("cost", 12.0) * (std::pow(lowest + 1.0, F.value("costExponent", 1.6)) - std::pow(static_cast<double>(lowest), F.value("costExponent", 1.6)));
        if (budget >= cost) buy_facility_level(w, t.id, weakest, lowest + 1);
        else if (budget >= cost * 0.5) { // MG31: a facility opportunity - a one-off talk with the owner
            const std::string ans = owner_talk(w, t.id, "a facility opportunity (" + weakest + ")");
            if (ans == "yes" || ans.rfind("yes_if", 0) == 0) buy_facility_level(w, t.id, weakest, lowest + 1);
        }
    }
}

} // namespace fmgmt
