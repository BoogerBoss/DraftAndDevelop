#include "footballmgmt/practice.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/health.h"

namespace fmgmt {

namespace {

const Json& P(const World& w) { return w.practiceData; }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }

const Staff* staff_of(const World& w, const std::string& team, const std::string& role, int index = 0)
{
    int k = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && k++ == index) return &s;
    return nullptr;
}

double rating(const World& w, const Staff* s, const char* key, double fallback = 10)
{
    return s ? s->ratings[static_cast<std::size_t>(w.sd.rating(key))] : fallback;
}

int poisson(Rng& r, double mean)
{
    int k = 0;
    double p = std::exp(-mean), s = p, u = r.unit();
    while (u > s && k < 50) { ++k; p *= mean / k; s += p; }
    return k;
}

std::vector<PracticeDay> week_from(const Json& rows)
{
    std::vector<PracticeDay> out;
    for (const auto& x : rows) out.push_back({x[0].get<std::string>(), x[1].get<std::string>(), x[2].get<std::string>()});
    return out;
}

std::vector<Player*> participants(World& w, const std::string& team)
{
    std::vector<Player*> out;
    for (Player* p : w.on_team(team, Status::Roster))
        if (!w.injured(*p)) out.push_back(p);
    for (Player* p : w.on_team(team, Status::PracticeSquad))
        if (!w.injured(*p)) out.push_back(p);
    return out;
}

void place_injury(World& w, const std::string& team, const std::vector<Player*>& pool, Rng& r, const char* kind)
{
    if (pool.empty()) return;
    // the tired and the worn are hurt more often (MG26: through the health model)
    std::vector<double> wts;
    for (const Player* p : pool) wts.push_back(1.0 + w.files.at(p->id).fatigue + w.files.at(p->id).wear);
    Player* p = pool[static_cast<std::size_t>(r.weighted(wts))];
    inflict_injury(w, team, p->id, kind, r);
}

} // namespace

std::string check_practice_plan(const World& w, const std::string& team, const std::vector<PracticeDay>& days, int week)
{
    const auto& types = P(w).at("dayTypes");
    int pads = 0;
    for (const auto& d : days) {
        if (!types.contains(d.type)) return "unknown day type " + d.type;
        if (!P(w).at("intensity").contains(d.intensity)) return "unknown intensity " + d.intensity;
        pads += d.type == "full_pads";
    }
    const TeamFile& tf = w.teams.at(team);
    const auto& R = w.rules.practice;
    if (tf.fullPadsUsed + pads > R.seasonFullPads) return team + " would pass the season's " + std::to_string(R.seasonFullPads) + " full-pads practices";
    // most of the full-pads days in the first half: the second half may use only what the first half left
    const int half = static_cast<int>(w.year.weekGames.size()) / 2;
    if (week > half && tf.fullPadsUsed + pads - tf.fullPadsFirstHalf > R.seasonFullPads - R.firstHalfFullPads) return "the second half allows only " + std::to_string(R.seasonFullPads - R.firstHalfFullPads) + " full-pads practices";
    return "";
}

std::vector<PracticeDay> plan_practice_week(const World& w, const std::string& team, int week)
{
    const Json& W = P(w).at("weeks");
    double fat = 0;
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) { fat += w.files.at(p->id).fatigue; ++n; }
    if (n && fat / n > W.value("tiredTeam", 0.42)) return week_from(W.at("recovery"));
    auto typical = week_from(W.at("typical"));
    if (check_practice_plan(w, team, typical, week).empty()) return typical;
    return week_from(W.at("noPads"));
}

void practice_week(World& w, const std::string& team, int week)
{
    const Json& T = P(w).at("dayTypes");
    const Json& I = P(w).at("intensity");
    const Json& F = P(w).at("focus");
    const Json& Fa = P(w).at("fatigue");
    const Json& Ru = P(w).at("rust");
    auto days = plan_practice_week(w, team, week);
    if (!check_practice_plan(w, team, days, week).empty()) days = week_from(P(w).at("weeks").at("noPads"));
    const std::string kind = [&] {
        for (const char* k : {"typical", "noPads", "recovery"}) {
            const auto x = week_from(P(w).at("weeks").at(k));
            bool same = x.size() == days.size();
            for (std::size_t i = 0; same && i < x.size(); ++i) same = x[i].type == days[i].type && x[i].intensity == days[i].intensity;
            if (same) return std::string(k);
        }
        return std::string("custom");
    }();
    auto people = participants(w, team);
    // last week's fatigue carries over in part; the injured gather rust
    for (auto& p : w.st.players)
        if (p.teamId == team) {
            PlayerFile& f = w.file(p.id);
            f.fatigue *= Fa.value("carryOver", 0.55);
            f.paddedThisWeek = false;
            if (w.injured(p)) f.rust = std::min(1.0, f.rust + Ru.value("perWeekInjured", 0.3));
        }
    double install = 0, injWeight = 0;
    int pads = 0;
    const double fatigueMult = trait_mult(w, team, "fatigue");      // MG26: Taskmaster / Player's coach
    const double profMult = trait_mult(w, team, "proficiency");      // MG26: Scheme guru
    const double filmMult = facility_effect(w, team, "film");        // MG26: film facilities
    for (const auto& d : days) {
        const Json& t = T.at(d.type);
        const Json& in = I.at(d.intensity);
        const std::string fk = d.focus.rfind("group:", 0) == 0 ? "group" : d.focus;
        const double fg = F.contains(fk) ? F.at(fk).value("growth", 1.0) : 1.0, fi = F.contains(fk) ? F.at(fk).value("install", 1.0) : 1.0;
        const std::string grp = d.focus.rfind("group:", 0) == 0 ? d.focus.substr(6) : "";
        install += t.value("install", 0.0) * in.value("install", 1.0) * fi * filmMult;
        injWeight += t.value("injury", 0.0) * in.value("injury", 1.0);
        pads += d.type == "full_pads";
        for (Player* p : people) {
            PlayerFile& f = w.file(p->id);
            f.fatigue = std::clamp(f.fatigue + t.value("fatigue", 0.0) * (t.value("fatigue", 0.0) > 0 ? in.value("fatigue", 1.0) * fatigueMult : 1.0), 0.0, 1.0);
            const Json& g = t.at("growth");
            double units = (g.value("physical", 0.0) + g.value("technical", 0.0) + g.value("mental", 0.0)) * in.value("growth", 1.0) * fg;
            if (!grp.empty() && p->group == grp) units *= F.at("group").value("groupGrowth", 2.0);
            f.practiceUnits += units;
            f.contactUnits += t.value("contact", 0.0);
            if (t.value("rust", 0.0) < 0) { f.rust = std::max(0.0, f.rust + t.value("rust", 0.0)); f.paddedThisWeek = true; }
            // retraining: reps at the new role
            if (!f.retrainRole.empty() && (d.type == "shells" || d.type == "full_pads" || d.type == "walkthrough")) {
                const Json& ind = P(w).at("individual");
                const int learning = p->hidden[static_cast<std::size_t>(w.pd.hidden_index("learning"))];
                const double gain = ind.value("retrainPerWeek", 3.0) / 3.0 * individual_quality(w, team, *p) * (0.5 + learning / 100.0) * profMult;
                auto& v = p->proficiency[f.retrainRole];
                v = std::min(100, v + static_cast<int>(std::lround(gain)));
            }
        }
    }
    // practice injuries (placeholder until the sim)
    int injuries = 0;
    if (w.rules.sliders.injuries) {
        Rng r = w.rng("practice-injury/" + team);
        injuries = poisson(r, P(w).value("practiceInjuriesPerDay", 0.12) * injWeight * w.rules.sliders.injuryRate);
        for (int k = 0; k < injuries; ++k) place_injury(w, team, people, r, "practice_injury");
    }
    TeamFile& tf = w.teams.at(team);
    tf.fullPadsUsed += pads;
    if (week <= static_cast<int>(w.year.weekGames.size()) / 2) tf.fullPadsFirstHalf += pads;
    PracticeWeekLog log;
    log.season = w.year.season;
    log.week = week;
    log.kind = kind;
    log.days = days;
    log.install = std::round(install * 100) / 100.0;
    log.injuries = injuries;
    log.fullPads = pads;
    double fs = 0, rs = 0;
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) { fs += w.files.at(p->id).fatigue; rs += w.files.at(p->id).rust; ++n; }
    log.meanFatigue = n ? std::round(fs / n * 1000) / 1000.0 : 0;
    log.meanRust = n ? std::round(rs / n * 1000) / 1000.0 : 0;
    tf.practiceLog.push_back(log);
}

void rust_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares)
{
    const Json& Ru = P(w).at("rust");
    const double gf = P(w).at("fatigue").value("gameFatigue", 0.25);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        auto it = snapShares.find(p->id);
        const double share = it == snapShares.end() ? 0.0 : it->second;
        if (share > 0) {
            f.rust = std::max(0.0, f.rust - Ru.value("gameClear", 0.7) * share);
            f.fatigue = std::min(1.0, f.fatigue + gf * share);
        } else if (!w.injured(*p) && !f.paddedThisWeek)
            f.rust = std::min(1.0, f.rust + Ru.value("perWeekIdle", 0.22));
    }
}

double install_edge(const World& w, const std::string& team)
{
    const auto& log = w.teams.at(team).practiceLog;
    if (log.empty()) return 0;
    const Json& I = P(w).at("install");
    const double e = I.value("edgePerPoint", 1.0) * (log.back().install / I.value("reference", 2.6) - 1.0);
    return std::clamp(e, -I.value("maxEdge", 0.6), I.value("maxEdge", 0.6));
}

double rust_penalty(const World& w, const std::string& team)
{
    const Json& Ru = P(w).at("rust");
    const auto& chart = w.teams.at(team).depth.chart;
    double sum = 0;
    int n = 0;
    for (const char* pk : {"base_off", "base_def"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty()) { sum += w.files.count(ids.front()) ? w.files.at(ids.front()).rust : 0.0; ++n; }
    // about 55 % of a role's weight is technical and 25 % mental
    return n ? sum / n * (0.55 * Ru.value("techDip", 4.0) + 0.25 * Ru.value("mentalDip", 3.0)) : 0.0;
}

double rusted_rating(const World& w, const Player& p, int i)
{
    const double base = p.ratings[static_cast<std::size_t>(i)];
    auto f = w.files.find(p.id);
    if (f == w.files.end() || f->second.rust <= 0) return base;
    const Area a = w.pd.ratings[static_cast<std::size_t>(i)].area;
    const Json& Ru = P(w).at("rust");
    if (a == Area::Technical) return base - Ru.value("techDip", 4.0) * f->second.rust;
    if (a == Area::Mental) return base - Ru.value("mentalDip", 3.0) * f->second.rust;
    return base;
}

double practice_quality(const World& w, const std::string& id)
{
    const Json& D = P(w).at("development");
    auto f = w.files.find(id);
    if (f == w.files.end()) return 1.0;
    return std::clamp(f->second.practiceUnits / D.value("reference", 34.0), D.value("min", 0.6), D.value("max", 1.4));
}

double individual_quality(const World& w, const std::string& team, const Player& p)
{
    const Json& ind = P(w).at("individual");
    const bool off = offence_group(p.group);
    const Staff* pc = staff_of(w, team, "Position coach", off ? 0 : 1);
    const double coach = pc ? (rating(w, pc, "co_technical") + rating(w, pc, "co_mental") + rating(w, pc, "co_physical")) / 3.0 : 10.0;
    const Staff* co = staff_of(w, team, p.group == "ST" ? "Special teams coordinator" : off ? "Offensive coordinator" : "Defensive coordinator");
    const double side = rating(w, co, p.group == "ST" ? "special_teams" : off ? "offence" : "defence");
    return std::clamp(ind.value("positionCoach", 0.6) * coach / 20.0 + ind.value("coordinator", 0.4) * side / 20.0, 0.0, 1.0);
}

void ai_individual_training(World& w)
{
    const Json& ind = P(w).at("individual");
    for (const auto& t : w.L.teams) {
        // clear last year's, then choose
        for (Player* p : w.on_team(t.id, Status::Roster)) { w.file(p->id).trainFocus.clear(); w.file(p->id).retrainRole.clear(); }
        std::vector<std::pair<double, Player*>> cands;
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            // retraining: another role of his group he'd grade better at with full proficiency
            std::string bestRole;
            double bestGain = ind.value("retrainGain", 2.0);
            for (const auto& r : w.pd.group(p->group).roles) {
                if (r == p->position || (p->proficiency.count(r) && p->proficiency.at(r) >= 95)) continue;
                Player full = *p;
                full.proficiency[r] = 100;
                const double gain = role_overall(w.pd, full, r) - p->overall;
                if (gain > bestGain) { bestGain = gain; bestRole = r; }
            }
            if (!bestRole.empty()) { cands.push_back({10.0 + bestGain, p}); w.file(p->id).retrainRole = bestRole; continue; }
            const int room = p->potential(w.pd) - p->overall;
            if (p->age <= ind.value("maxAge", 25) && room >= ind.value("minHeadroom", 4)) cands.push_back({static_cast<double>(room), p});
        }
        std::sort(cands.begin(), cands.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (std::size_t i = 0; i < cands.size(); ++i) {
            Player* p = cands[i].second;
            PlayerFile& f = w.file(p->id);
            if (static_cast<int>(i) >= ind.value("maxPerTeam", 8)) { f.retrainRole.clear(); continue; }
            if (!f.retrainRole.empty()) continue;
            // his weakest area relative to what his role asks for
            std::array<double, 3> s{area_score(w.pd, *p, Area::Physical), area_score(w.pd, *p, Area::Technical), area_score(w.pd, *p, Area::Mental)};
            const auto k = static_cast<std::size_t>(std::min_element(s.begin(), s.end()) - s.begin());
            f.trainFocus = k == 0 ? "physical" : k == 1 ? "technical" : "mental";
        }
    }
}

void offseason_programme_end(World& w)
{
    const Json& O = P(w).at("offseason");
    const Json& A = O.at("adherence");
    for (auto& p : w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        PlayerFile& f = w.file(p.id);
        const auto tr = [&](const char* k) { return static_cast<double>(p.personality[static_cast<std::size_t>(w.pd.trait(k))]); };
        // the AI's focus: rehab when hurt, strength for veterans, else the weakest area
        std::string focus;
        if (f.injuryGames > 0) focus = "rehab";
        else if (p.age >= 30) focus = "strength";
        else {
            const double ph = area_score(w.pd, p, Area::Physical), te = area_score(w.pd, p, Area::Technical), me = area_score(w.pd, p, Area::Mental);
            focus = ph <= te && ph <= me ? "speed" : te <= me ? "technique" : "film";
        }
        double adherence = A.value("base", 0.62) + A.value("work_ethic", 0.03) * (tr("work_ethic") - 10) + A.value("professionalism", 0.02) * (tr("professionalism") - 10) +
                           A.value("coachability", 0.015) * (tr("coachability") - 10);
        if (f.accrued >= O.value("vetAccrued", 4) && tr("professionalism") < O.value("skipBelow", 9)) adherence *= O.value("skipFactor", 0.6);
        adherence = std::clamp(adherence, 0.0, 1.0);
        const std::string area = O.at("focuses").value(focus, std::string("physical"));
        const Staff* sc = staff_of(w, p.teamId, "Strength and conditioning coach");
        const Staff* pc = staff_of(w, p.teamId, "Position coach", offence_group(p.group) ? 0 : 1);
        const double quality = area == "physical" ? (rating(w, sc, "co_physical") + rating(w, sc, "conditioning")) / 40.0 : (rating(w, pc, "co_technical") + rating(w, pc, "co_mental")) / 40.0;
        const double gain = O.value("gainMax", 1.2) * adherence * quality * (p.age <= O.value("youngAge", 26) ? 1.0 : O.value("olderFactor", 0.4));
        const Area a = area == "physical" ? Area::Physical : area == "technical" ? Area::Technical : Area::Mental;
        for (std::size_t i = 0; i < w.pd.ratings.size(); ++i)
            if (w.pd.ratings[i].area == a) p.ratings[i] = std::min(99.0, p.ratings[i] + gain);
        refresh(w.pd, p);
        f.offseasonFocus = focus;
        f.offseasonAdherence = std::round(adherence * 100) / 100.0;
        f.offseasonGain = std::round(gain * 100) / 100.0;
    }
}

void training_camp_end(World& w)
{
    const Json& C = P(w).at("camp");
    const int days = std::max(1, w.year.day_of("cutdown") - w.year.day_of("camp"));
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        const Json& prog = C.at("programmes").contains(tf.campProgramme) ? C.at("programmes").at(tf.campProgramme) : C.at("programmes").at(C.value("default", std::string("balanced")));
        Rng r = w.rng("camp/" + t.id);
        auto people = participants(w, t.id);
        // one padded practice a day at most (rules): camp growth for the young
        const double growth = prog.value("growth", 0.8) * days / 30.0 * std::min(1, w.rules.practice.campPaddedPerDay);
        for (Player* p : people) {
            PlayerFile& f = w.file(p->id);
            f.rust = 0; // camp's pads wear off any rust
            if (p->age > 25) continue;
            for (std::size_t i = 0; i < w.pd.ratings.size(); ++i)
                if (w.pd.ratings[i].area != Area::Physical) p->ratings[i] = std::min(99.0, p->ratings[i] + growth * 0.3);
            refresh(w.pd, *p);
        }
        const int injuries = w.rules.sliders.injuries ? poisson(r, C.value("injuriesPerDay", 0.08) * days * prog.value("injury", 1.0) * w.rules.sliders.injuryRate) : 0;
        for (int k = 0; k < injuries; ++k) place_injury(w, t.id, people, r, "camp_injury");
    }
}

void practice_new_league_year(World& w)
{
    for (auto& [id, tf] : w.teams) {
        tf.fullPadsUsed = tf.fullPadsFirstHalf = 0;
        tf.practiceLog.clear();
    }
    for (auto& [id, f] : w.files) {
        f.practiceUnits = f.contactUnits = 0;
        f.fatigue = 0;
    }
}

void apply_contact_growth(World& w, Player& p)
{
    const Json& C = P(w).at("contactGrowth");
    auto f = w.files.find(p.id);
    if (f == w.files.end() || p.age > C.value("maxAge", 29) || f->second.contactUnits <= 0) return;
    const double gain = std::min(C.value("max", 1.2), C.value("perUnit", 0.08) * f->second.contactUnits);
    for (const auto& k : C.at("ratings")) {
        const int i = w.pd.rating(k.get<std::string>());
        p.ratings[static_cast<std::size_t>(i)] = std::min(99.0, p.ratings[static_cast<std::size_t>(i)] + gain);
    }
}

} // namespace fmgmt
