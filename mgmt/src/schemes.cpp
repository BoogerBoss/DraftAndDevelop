#include "footballmgmt/staff_career.h"
#include "footballmgmt/camp_theme.h"
#include "footballmgmt/committee.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/gm_philosophy.h"

#include "footballmgmt/duties.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/health.h"

#include <algorithm>
#include <cmath>

namespace fmgmt {

namespace {

Scheme read_scheme(const Json& x, const std::string& side, Problems& p)
{
    Scheme s;
    s.id = get_str(x, "id", p);
    s.label = get_str(x, "label", p);
    s.side = side;
    s.weight = x.value("weight", 1.0);
    s.manRate = x.value("manRate", 0.0);
    const Json pk = x.value("packages", Json::object());
    for (auto it = pk.begin(); it != pk.end(); ++it) s.packages[it.key()] = it.value().get<double>();
    const Json ro = x.value("roleOverrides", Json::object());
    for (auto it = ro.begin(); it != ro.end(); ++it) s.roleOverrides[it.key()] = it.value().get<std::string>();
    const Json td = x.value("tendencies", Json::object());
    for (auto it = td.begin(); it != td.end(); ++it) s.tendencies[it.key()] = it.value().get<double>();
    for (const auto& y : x.value("playbook", Json::array())) {
        Play pl;
        pl.name = get_str(y, "name", p);
        pl.idea = get_str(y, "concept", p);
        pl.kind = get_str(y, "kind", p);
        pl.package = get_str(y, "package", p);
        for (const auto& s2 : y.value("situations", Json::array())) pl.situations.push_back(s2.get<std::string>());
        s.playbook.push_back(pl);
    }
    return s;
}

double tend(const Scheme* s, const char* key, double fallback)
{
    if (!s) return fallback;
    auto it = s->tendencies.find(key);
    return it == s->tendencies.end() ? fallback : it->second;
}

const Staff* staff_in(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

const Scheme* pick(const std::vector<Scheme>& list, Rng& r)
{
    if (list.empty()) return nullptr;
    std::vector<double> wts;
    for (const auto& s : list) wts.push_back(s.weight);
    return &list[static_cast<std::size_t>(r.weighted(wts))];
}

// Mean grade of the starters of a team's most-used package on a side, for the groups given.
double unit_grade(const World& w, const std::string& team, const std::string& side, const std::vector<std::string>& groups)
{
    const DepthPackage* best = nullptr;
    for (const auto& pk : team_packages(w, team))
        if (pk.side == side && (!best || pk.share > best->share)) best = &pk;
    if (!best) return 60;
    const auto& chart = w.teams.at(team).depth.chart;
    auto it = chart.find(best->id);
    double sum = 0;
    int n = 0;
    for (const auto& sl : best->slots) {
        const std::string& g = w.pd.role(sl.role).group;
        if (std::find(groups.begin(), groups.end(), g) == groups.end()) continue;
        const Player* p = nullptr;
        if (it != chart.end())
            if (auto s = it->second.find(sl.id); s != it->second.end() && !s->second.empty()) p = w.player(s->second[0]);
        sum += p ? role_overall(w.pd, *p, sl.role) : 45.0;
        ++n;
    }
    return n ? sum / n : 60;
}

double stdev(const std::vector<double>& v)
{
    if (v.size() < 2) return 1.0;
    double m = 0;
    for (double x : v) m += x;
    m /= static_cast<double>(v.size());
    double s = 0;
    for (double x : v) s += (x - m) * (x - m);
    return std::sqrt(s / static_cast<double>(v.size()));
}

} // namespace

double SchemeData::similar(const std::string& a, const std::string& b) const
{
    if (a == b) return 1.0;
    auto it = similarity.find(a + "/" + b);
    return it == similarity.end() ? 0.0 : it->second;
}

const DefFamily* SchemeData::family(const std::string& id) const
{
    for (const auto& f : families)
        if (f.id == id) return &f;
    return nullptr;
}

const Scheme* SchemeData::find(const std::string& id) const
{
    for (const auto* list : {&offence, &defence, &coverage})
        for (const auto& s : *list)
            if (s.id == id) return &s;
    return nullptr;
}

SchemeData load_scheme_data(const DataDir& dir)
{
    Problems p("data/schemes/schemes.json");
    const Json j = dir.load("schemes/schemes.json");
    SchemeData d;
    for (const auto& x : j.at("offence")) d.offence.push_back(read_scheme(x, "offence", p));
    for (const auto& x : j.at("defence")) d.defence.push_back(read_scheme(x, "defence", p));
    for (const auto& x : j.at("coverage")) d.coverage.push_back(read_scheme(x, "coverage", p));
    d.fitWeight = j.at("fit").value("weight", 0.6);
    d.unusedGroupPenalty = j.at("fit").value("unusedGroupPenalty", 6.0);
    d.fullShare = j.at("fit").value("fullShare", 0.25);
    d.gamePlan = j.at("gamePlan");
    for (const auto& x : j.value("defensiveFamilies", Json::array()))
        d.families.push_back({x.at("id").get<std::string>(), x.at("label").get<std::string>(), x.at("front").get<std::string>(), x.at("coverage").get<std::string>(), x.value("weight", 1.0)});
    for (const char* side : {"offence", "defence"})
        if (j.contains("similarity"))
            for (auto it = j.at("similarity").at(side).begin(); it != j.at("similarity").at(side).end(); ++it) {
                const auto slash = it.key().find('/');
                const std::string a = it.key().substr(0, slash), b = it.key().substr(slash + 1);
                d.similarity[a + "/" + b] = d.similarity[b + "/" + a] = it.value().get<double>();
            }
    d.knowledge = j.value("knowledge", Json::object());
    for (const auto& f : d.families) {
        const Scheme* fr = d.find(f.front);
        const Scheme* cv = d.find(f.coverage);
        if (!fr || fr->side != "defence") p.add("family " + f.id + ": unknown front " + f.front);
        if (!cv || cv->side != "coverage") p.add("family " + f.id + ": unknown coverage " + f.coverage);
    }
    for (const auto* list : {&d.offence, &d.defence})
        for (const auto& s : *list) {
            double sum = 0;
            for (const auto& [k, v] : s.packages) sum += v;
            if (std::abs(sum - 1.0) > 0.011) p.add(s.id + ": package shares sum to " + std::to_string(sum) + ", not 1");
            for (const auto& pl : s.playbook)
                if (!s.packages.count(pl.package)) p.add(s.id + ": play " + pl.name + " uses package " + pl.package + " the scheme doesn't use");
        }
    p.throw_if_any();
    return d;
}

std::string set_team_schemes(World& w, const std::string& team, const std::string& offence, const std::string& defence, const std::string& coverage)
{
    const Scheme* o = w.schemes.find(offence);
    const Scheme* d = w.schemes.find(defence);
    const Scheme* c = w.schemes.find(coverage);
    if (!o || o->side != "offence") return "unknown offence " + offence;
    if (!d || d->side != "defence") return "unknown defence " + defence;
    if (!c || c->side != "coverage") return "unknown coverage " + coverage;
    TeamFile& tf = w.teams.at(team);
    tf.offScheme = offence;
    tf.defScheme = defence;
    tf.coverage = coverage;
    // #3: the defensive family whose bases these are (a mix of parts is "multiple"); kept when it still matches
    if (const DefFamily* cur = w.schemes.family(tf.defFamily); !cur || cur->front != defence || cur->coverage != coverage) {
        tf.defFamily = "multiple";
        for (const auto& f : w.schemes.families)
            if (f.front == defence && f.coverage == coverage) { tf.defFamily = f.id; break; }
    }
    tf.packages.clear();
    tf.roleSnaps.clear();
    for (const auto& base : w.depthData.packages) {
        DepthPackage pk = base;
        if (pk.side != "special") {
            const Scheme* s = pk.side == "offence" ? o : d;
            auto it = s->packages.find(pk.id);
            if (it == s->packages.end() || it->second <= 0) continue; // the scheme doesn't use it
            pk.share = it->second;
            for (auto& sl : pk.slots)
                if (auto r = s->roleOverrides.find(pk.id + "/" + sl.id); r != s->roleOverrides.end()) sl.role = r->second;
            for (const auto& sl : pk.slots) tf.roleSnaps[sl.role] += pk.share;
        }
        tf.packages.push_back(pk);
    }
    for (auto& [r, v] : tf.roleSnaps) v = std::min(1.0, v);
    return "";
}

void assign_schemes(World& w)
{
    for (const auto& t : w.L.teams) {
        const Staff* oc = staff_in(w, t.id, "Offensive coordinator");
        const Staff* dc = staff_in(w, t.id, "Defensive coordinator");
        Rng ro(w.seed ^ Rng::hash("scheme/off/" + t.id + "/" + (oc ? oc->id : "")), 7);
        Rng rd(w.seed ^ Rng::hash("scheme/def/" + t.id + "/" + (dc ? dc->id : "")), 11);
        // #44 A4: the staff the GM hired lean his way (weight x exp(lean))
        std::vector<double> ow;
        for (const auto& s : w.schemes.offence) ow.push_back(scheme_pick_weight(w, t.id, s.id, s.weight));
        const Scheme* o = w.schemes.offence.empty() ? nullptr : &w.schemes.offence[static_cast<std::size_t>(ro.weighted(ow))];
        if (!w.schemes.families.empty()) { // #3: the defensive coordinator brings a family (front base + coverage base)
            std::vector<double> fw;
            for (const auto& f : w.schemes.families) fw.push_back(scheme_pick_weight(w, t.id, f.id, f.weight));
            const DefFamily& f = w.schemes.families[static_cast<std::size_t>(rd.weighted(fw))];
            w.teams.at(t.id).defFamily = f.id;
            set_team_schemes(w, t.id, o ? o->id : "", f.front, f.coverage);
            continue;
        }
        const Scheme* d = pick(w.schemes.defence, rd);
        const Scheme* c = pick(w.schemes.coverage, rd);
        set_team_schemes(w, t.id, o ? o->id : "", d ? d->id : "", c ? c->id : "");
    }
}

const std::vector<DepthPackage>& team_packages(const World& w, const std::string& team)
{
    auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.packages.empty()) return w.depthData.packages;
    return it->second.packages;
}

double scheme_fit(const World& w, const std::string& team, const Player& p)
{
    auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.roleSnaps.empty() || p.group == "ST") return p.overall;
    double best = -1e9;
    for (const auto& r : w.pd.graded_roles(p.group))
        if (auto snap = it->second.roleSnaps.find(r); snap != it->second.roleSnaps.end()) {
            auto ro = p.roleOverall.find(r);
            if (ro == p.roleOverall.end()) continue;
            const double used = std::min(1.0, snap->second / std::max(0.01, w.schemes.fullShare));
            best = std::max(best, ro->second - w.schemes.unusedGroupPenalty * (1.0 - used));
        }
    return best < -1e8 ? p.overall - w.schemes.unusedGroupPenalty : best;
}

double predictability(const World& w, const std::string& team)
{
    const auto& plans = w.teams.at(team).plans;
    const int window = w.schemes.gamePlan.value("readWindow", 4);
    if (static_cast<int>(plans.size()) < 2) return 0;
    std::vector<double> pass, blitz;
    for (std::size_t i = plans.size() - std::min(plans.size(), static_cast<std::size_t>(window)); i < plans.size(); ++i) {
        pass.push_back(plans[i].passRate);
        blitz.push_back(plans[i].blitzRate);
    }
    const double spread = std::max(stdev(pass), stdev(blitz));
    const double ps = w.schemes.gamePlan.value("predictableSpread", 0.04);
    return std::clamp(1.0 - spread / (2.0 * ps), 0.0, 1.0);
}

double tendency_read(const World& w, const std::string& reader, const std::string& team)
{
    const Staff* dc = staff_in(w, reader, "Defensive coordinator");
    const double prep = dc ? dc->ratings[static_cast<std::size_t>(w.sd.rating("game_preparation"))] / 20.0 : 0.5;
    return predictability(w, team) * prep * trait_mult(w, team, "readTaken"); // MG26: Innovators are harder to read
}

GamePlan suggest_game_plan(const World& w, const std::string& team, const std::string& opponent, int week)
{
    const Json& G = w.schemes.gamePlan;
    const TeamFile& tf = w.teams.at(team);
    const Scheme* o = w.schemes.find(tf.offScheme);
    const Scheme* d = w.schemes.find(tf.defScheme);
    const Scheme* c = w.schemes.find(tf.coverage);
    const KeyedNoise kn{w.seed ^ Rng::hash("plan/" + team + "/" + std::to_string(w.year.season) + "/" + std::to_string(week))};
    const double noise = G.value("planNoise", 0.03);
    GamePlan g;
    g.season = w.year.season;
    g.week = week;
    g.opponent = opponent;
    // attack the weaker unit
    const double runDef = unit_grade(w, opponent, "defence", {"DL", "Edge", "LB"});
    const double passDef = unit_grade(w, opponent, "defence", {"CB", "S"});
    g.target = passDef - runDef; // + = their run defence is the weaker one: run more
    const double maxTilt = G.value("maxTilt", 0.08);
    g.tilt = -std::clamp(g.target * G.value("tiltPerPoint", 0.008), -maxTilt, maxTilt);
    // (#95's play-caller lean is no longer added here: since M2 the sim adds his own run <-> pass lean to the plan in the
    // game, Rob 2026-12-12, so the plan is the club's call and his lean fights it or adds to it)
    g.passRate = std::clamp(tend(o, "passRate", 0.55) + g.tilt + kn.gauss("pass") * noise + trait_add(w, team, "pass"), 0.3, 0.8);
    g.playAction = tend(o, "playAction", 0.2);
    // pressure young quarterbacks; respect elite receivers
    const Player* qb = nullptr;
    int bestWr = 0;
    for (const Player* p : w.on_team(opponent, Status::Roster)) {
        if (p->group == "QB" && (!qb || p->overall > qb->overall)) qb = p;
        if (p->group == "WR") bestWr = std::max(bestWr, p->overall);
    }
    g.blitzRate = std::clamp(tend(d, "blitzRate", 0.25) + (qb && qb->yearsPro < 2 ? G.value("blitzVsYoungQb", 0.06) : 0.0) + kn.gauss("blitz") * noise + trait_add(w, team, "blitz") +
                                         coach_effect(w, "blitz", coach_tendency(w, play_caller(w, team, false), "aggression")), 0.05, 0.6); // #95
    g.manRate = std::clamp((c ? c->manRate : 0.3) - (bestWr >= 85 ? G.value("manVsElite", 0.1) : 0.0) + kn.gauss("man") * noise, 0.05, 0.8);
    // featured: the best skill players among the base package's starters
    std::vector<std::pair<double, std::string>> skill;
    for (const auto& pk : team_packages(w, team)) {
        if (pk.side != "offence") continue;
        auto it = tf.depth.chart.find(pk.id);
        if (it == tf.depth.chart.end()) continue;
        for (const auto& sl : pk.slots) {
            const std::string& grp = w.pd.role(sl.role).group;
            if (grp != "WR" && grp != "TE" && grp != "RB") continue;
            auto s = it->second.find(sl.id);
            if (s == it->second.end() || s->second.empty()) continue;
            if (const Player* p = w.player(s->second[0]))
                if (std::none_of(skill.begin(), skill.end(), [&](const auto& x) { return x.second == p->id; })) skill.push_back({role_overall(w.pd, *p, sl.role), p->id});
        }
        break; // the first offensive package is the base one
    }
    std::sort(skill.rbegin(), skill.rend());
    for (std::size_t i = 0; i < skill.size() && i < 2; ++i) g.featured.push_back(skill[i].second);
    // rotation (MG26): keep a worn group fresh
    for (const auto& grp : w.pd.groupOrder) {
        double wear = 0;
        int n = 0;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->group == grp) { wear += w.files.at(p->id).wear; ++n; }
        g.rotation[grp] = n && wear / n > w.healthData.at("rotation").value("aiFreshAboveWear", 0.45) ? "keep_fresh" : G.value("rotationDefault", std::string("normal"));
    }
    g.readOfUs = tendency_read(w, opponent, team);
    // #3: the play-callers' scheme knowledge scales the plan; the players' knowledge is a learning period on the field
    // (placeholder results: the team's mean mental offset x the mental share of an overall)
    if (!w.schemes.families.empty()) {
        g.callerFactor = (caller_factor(w, team, true) + caller_factor(w, team, false)) / 2.0;
        const double mentalShare = G.value("mentalShare", 0.15);
        g.knowledgeEdge = mentalShare * (scheme_mental_offset(team_scheme_proficiency(w, team, true)) + scheme_mental_offset(team_scheme_proficiency(w, team, false))) / 2.0;
    }
    return g;
}

double game_plan_edge(const GamePlan& mine, const GamePlan& /*theirs*/, const World& w)
{
    const Json& G = w.schemes.gamePlan;
    return G.value("matchupEdge", 12.0) * std::abs(mine.tilt) * mine.callerFactor - G.value("readPenalty", 1.2) * mine.readOfUs + mine.knowledgeEdge;
}

void make_game_plans(World& w, int week)
{
    for (const auto& g : w.season.schedule.games) {
        if (g.week != week) continue;
        GamePlan h = suggest_game_plan(w, g.home, g.away, week);
        GamePlan a = suggest_game_plan(w, g.away, g.home, week);
        h.edge = game_plan_edge(h, a, w);
        a.edge = game_plan_edge(a, h, w);
        w.teams.at(g.home).plans.push_back(h);
        w.teams.at(g.away).plans.push_back(a);
    }
}

std::string situation_tag(const PlaySituation& s)
{
    const int toGoal = 100 - s.yardLine;
    if (toGoal <= 3) return "goal_line";
    if ((s.quarter == 2 || s.quarter == 4) && s.secondsLeft <= 120) return "two_minute";
    if (s.down >= 3) return s.distance <= 2 ? "third_short" : s.distance <= 6 ? "third_medium" : "third_long";
    if (toGoal <= 20) return "red_zone";
    return "any";
}

const Play* recommend_play(const World& w, const std::string& team, const std::string& side, const PlaySituation& s, Rng& rng)
{
    const TeamFile& tf = w.teams.at(team);
    const Scheme* sc = w.schemes.find(side == "offence" ? tf.offScheme : tf.defScheme);
    if (!sc || sc->playbook.empty()) return nullptr;
    GamePlan plan;
    if (!tf.plans.empty()) plan = tf.plans.back();
    else {
        plan.passRate = tend(w.schemes.find(tf.offScheme), "passRate", 0.55);
        plan.blitzRate = tend(sc, "blitzRate", 0.25);
    }
    const std::string tag = situation_tag(s);
    std::vector<const Play*> fits;
    for (const auto& p : sc->playbook)
        if (std::find(p.situations.begin(), p.situations.end(), tag) != p.situations.end()) fits.push_back(&p);
    if (fits.empty())
        for (const auto& p : sc->playbook)
            if (std::find(p.situations.begin(), p.situations.end(), "any") != p.situations.end()) fits.push_back(&p);
    if (fits.empty()) return &sc->playbook.front();
    std::vector<double> wts;
    for (const Play* p : fits) {
        double x = 1.0;
        if (p->kind == "pass") x = plan.passRate * (p->idea.find("play action") != std::string::npos ? 1.0 + plan.playAction * 2.0 : 1.0);
        else if (p->kind == "run") x = 1.0 - plan.passRate;
        else if (p->kind == "pressure") x = plan.blitzRate;
        else if (p->kind == "coverage") x = (1.0 - plan.blitzRate) * (p->idea.find("man") != std::string::npos ? plan.manRate * 2.0 : 1.0 - plan.manRate);
        wts.push_back(std::max(0.01, x));
    }
    return fits[static_cast<std::size_t>(rng.weighted(wts))];
}

// ------------------------------------------------------------------ #3 scheme knowledge

namespace {

const Json& K(const World& w) { return w.schemes.knowledge; }

bool offence_side(const std::string& group) { return group == "QB" || group == "RB" || group == "FB" || group == "WR" || group == "TE" || group == "OL"; }

std::vector<std::string> side_schemes(const World& w, bool off)
{
    std::vector<std::string> out;
    if (off) for (const auto& s : w.schemes.offence) out.push_back(s.id);
    else for (const auto& f : w.schemes.families) out.push_back(f.id);
    return out;
}

double room_factor(const World& w, double P)
{
    const Json& R = K(w).at("room");
    double r = std::max(0.0, 20.0 - P) / std::max(0.5, 23.0 - P);
    if (P >= R.value("topFrom", 17.0)) r *= R.value("top", 0.25);
    else if (P >= R.value("midFrom", 14.0)) r *= R.value("mid", 0.4);
    return r;
}

double lerp3(const Json& range, double t) { return range[0].get<double>() + (range[1].get<double>() - range[0].get<double>()) * std::clamp(t, 0.0, 1.0); }

// One season's worth of growth in a scheme with a given yearly activity (activity-weeks), for the start-of-league history.
double grow_seasons_impl(const World& w, double P, double seasons, double base, double actWeeks, double mult, double cap)
{
    for (int k = 0; k < static_cast<int>(std::ceil(seasons * 4)); ++k) {
        const double part = std::min(0.25, seasons - k * 0.25);
        if (part <= 0) break;
        P = std::min(cap, P + base * actWeeks * part * mult * room_factor(w, P));
    }
    return P;
}

bool side_coach(const Staff& s, bool off)
{
    if (s.role == "Head coach") return true;
    if (s.role == "Offensive coordinator") return off;
    if (s.role == "Defensive coordinator") return !off;
    return false;
}

const Staff* staff_on(const World& w, const std::string& team, const std::string& role, int index = 0)
{
    int k = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && k++ == index) return &s;
    return nullptr;
}

double grow_seasons(const World& w, double P, double seasons, double base, double actWeeks, double mult, double cap) { return grow_seasons_impl(w, P, seasons, base, actWeeks, mult, cap); }

} // namespace

double scheme_growth_seasons(const World& w, bool coach, double P, double seasons, double mult, double cap)
{
    const Json& A = K(w).at("activity");
    const double weeks = coach ? 52 * A.value("coach", 0.5) : 18 * A.value("season", 1.0) + 3 * A.value("phase2", 1.0) + 4 * A.value("phase3", 3.0) + 5 * A.value("camp", 3.0);
    return grow_seasons(w, P, seasons, K(w).at("base").value(coach ? "coach" : "player", 0.12), weeks, mult, cap);
}

std::string team_scheme(const World& w, const std::string& team, bool offence)
{
    auto it = w.teams.find(team);
    if (it == w.teams.end()) return "";
    return offence ? it->second.offScheme : it->second.defFamily;
}

double effective_scheme(const World& w, const std::map<std::string, SchemeProf>& known, const std::string& scheme)
{
    if (scheme.empty()) return 10.0;
    double best = 1.0;
    for (const auto& [id, sp] : known) best = std::max(best, id == scheme ? sp.value : w.schemes.similar(scheme, id) * sp.value);
    return best;
}

std::string scheme_word(const World& w, double P)
{
    for (const auto& x : K(w).at("words"))
        if (P <= x[1].get<double>() + 0.4999) return x[0].get<std::string>();
    return "Expert";
}

double scheme_grade_term(const World& w, const std::string& team, const Player& p)
{
    if (p.group == "ST" || team.empty() || !K(w).contains("practiceGrade")) return 0.0;
    const double P = effective_scheme(w, p.schemes, team_scheme(w, team, offence_side(p.group)));
    return K(w).at("practiceGrade").value(scheme_word(w, P), 0.0);
}

double scheme_learning_discipline(const World& w, const std::string& team, const Player& p)
{
    if (p.group == "ST" || team.empty() || !K(w).contains("learningDiscipline")) return 0.0;
    const Json& L = K(w).at("learningDiscipline");
    const double worst = L.value("worst", -6.0), fullAt = L.value("fullAt", 15.0);
    const double P = effective_scheme(w, p.schemes, team_scheme(w, team, offence_side(p.group)));
    if (P >= fullAt) return 0.0;
    return worst * (fullAt - std::max(1.0, P)) / (fullAt - 1.0);
}

double scheme_mental_offset(double P)
{
    if (P < 14) return std::max(-12.0, P - 14.0);
    if (P <= 16) return 0.0;
    return (P - 16.0) / 2.0;
}

double team_scheme_proficiency(const World& w, const std::string& team, bool offence)
{
    const std::string scheme = team_scheme(w, team, offence);
    double sum = 0, wt = 0;
    for (const auto& [id, sh] : snap_shares(w, team)) {
        const Player* p = w.player(id);
        if (!p || p->group == "ST" || offence_side(p->group) != offence) continue;
        sum += sh * effective_scheme(w, p->schemes, scheme);
        wt += sh;
    }
    const double players = wt > 0 ? sum / wt : 10.0;
    double staff = 0;
    int n = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && side_coach(s, offence)) { staff += effective_scheme(w, s.schemes, scheme); ++n; }
    const double pw = K(w).value("teamPlayers", 0.8);
    return pw * players + (1.0 - pw) * (n ? staff / n : players);
}

double caller_factor(const World& w, const std::string& team, bool offence)
{
    const auto callers = duty_holders(w, team, offence ? "calls_offence" : "calls_defence"); // whoever calls that side (04 A4)
    const Staff* caller = callers.empty() ? staff_on(w, team, offence ? "Offensive coordinator" : "Defensive coordinator") : callers.front();
    if (!caller) caller = staff_on(w, team, "Head coach");
    if (!caller) return 1.0;
    const double P = effective_scheme(w, caller->schemes, team_scheme(w, team, offence));
    const double cap = K(w).value("callerAt", 17.0), base = K(w).value("callerBase", 0.7);
    return base + (1.0 - base) * P / cap; // rises past 17 too: 18 x1.02, 19 x1.04, 20 x1.05 (Rob 2026-11-19)
}

void init_scheme_knowledge(World& w)
{
    if (w.schemes.families.empty()) return;
    const Json& B = K(w).at("base");
    const Json& A = K(w).at("activity");
    const double playerYear = B.value("player", 0.12), coachYear = B.value("coach", 0.16);
    const double playerWeeks = 18 * A.value("season", 1.0) + 3 * A.value("phase2", 1.0) + 4 * A.value("phase3", 3.0) + 5 * A.value("camp", 3.0);
    const double coachWeeks = 52 * A.value("coach", 0.5);
    const auto& col = K(w).at("college");
    const auto& els = K(w).at("elsewhere");
    for (auto& p : w.st.players) {
        if (!p.schemes.empty() || p.group == "ST") continue;
        const bool off = offence_side(p.group);
        const auto list = side_schemes(w, off);
        if (list.empty()) continue;
        Rng r(w.seed ^ Rng::hash("scheme-start/" + p.id), 41);
        for (const auto& s : list) p.schemes[s] = {static_cast<double>(r.range(els[0].get<int>(), els[1].get<int>())), 0, 0, 0};
        // college: the nearest pro family at 4-9
        const std::string college = list[static_cast<std::size_t>(r.below(static_cast<int>(list.size())))];
        auto& c = p.schemes[college];
        c.value = r.range(col[0].get<int>(), col[1].get<int>());
        if (p.status != Status::DraftProspect) {
            // a short pro history: his years with this team in its scheme, the rest in another
            const double learn = 0.8 + 0.4 * (p.trait_h(w.pd, "learning") - 1.0) / 19.0;
            const std::string now = p.teamId.empty() ? college : team_scheme(w, p.teamId, off);
            const std::string before = list[static_cast<std::size_t>(r.below(static_cast<int>(list.size())))];
            const int withTeam = std::min(p.yearsWithTeam, p.yearsPro), elsewhere = std::max(0, p.yearsPro - withTeam);
            if (elsewhere > 0 && !before.empty()) {
                auto& b = p.schemes[before];
                b.value = grow_seasons(w, b.value, elsewhere, playerYear, playerWeeks, learn, 20.0);
                b.years = elsewhere;
                b.lastSeason = w.year.season - 1 - withTeam;
            }
            if (!now.empty()) {
                auto& n = p.schemes[now];
                n.value = grow_seasons(w, std::max(n.value, effective_scheme(w, p.schemes, now)), std::max(0.5, static_cast<double>(withTeam)), playerYear, playerWeeks, learn, 20.0);
                n.years = withTeam;
                n.lastSeason = w.year.season - 1;
            }
        }
        for (auto& [id, sp] : p.schemes) sp.peak = sp.value;
    }
    for (auto& s : w.st.staff) {
        if (!s.schemes.empty()) continue;
        const bool hc = s.role == "Head coach";
        const bool oc = s.role == "Offensive coordinator", dc = s.role == "Defensive coordinator";
        const bool pc = s.role == "Position coach";
        if (!hc && !oc && !dc && !pc) continue;
        Rng r(w.seed ^ Rng::hash("scheme-start/" + s.id), 43);
        const double learn = 0.8 + 0.4 * (s.mind_of("learning") - 1.0) / 19.0;
        const double years = std::clamp(s.age - 30.0, 2.0, 25.0);
        for (const bool off : {true, false}) {
            const auto list = side_schemes(w, off);
            const double know = s.ratings[static_cast<std::size_t>(w.sd.rating(off ? "offence" : "defence"))];
            for (const auto& id : list) s.schemes[id] = {static_cast<double>(r.range(els[0].get<int>(), els[1].get<int>())), 0, 0, 0};
            const bool mine = hc || (oc && off) || (dc && !off) || pc;
            if (!mine) continue;
            // his main family (the one his team runs if he calls it) and one he ran before
            std::string main;
            if (!s.teamId.empty() && (hc || (oc && off) || (dc && !off))) main = team_scheme(w, s.teamId, off);
            else if (!list.empty()) { // #18: newcomers learned what wins (the trends' weights; even before any trend)
                std::vector<double> wt;
                for (const auto& id : list) wt.push_back(scheme_trend_mult(w, id));
                main = list[static_cast<std::size_t>(r.weighted(wt))];
            }
            const std::string other = list[static_cast<std::size_t>(r.below(static_cast<int>(list.size())))];
            if (!other.empty() && other != main) s.schemes[other].value = grow_seasons(w, s.schemes[other].value, years * 0.35, coachYear, coachWeeks, learn, know);
            if (!main.empty()) {
                auto& m = s.schemes[main];
                m.value = grow_seasons(w, std::max(m.value, effective_scheme(w, s.schemes, main)), years * 0.65, coachYear, coachWeeks, learn, know);
                m.years = static_cast<int>(years * 0.65);
                m.lastSeason = w.year.season - 1;
            }
        }
        for (auto& [id, sp] : s.schemes) sp.peak = sp.value;
    }
}

void scheme_knowledge_week(World& w)
{
    if (w.schemes.families.empty()) return;
    init_scheme_knowledge(w); // newcomers (a new class, a new hire) get their starting knowledge
    const Json& A = K(w).at("activity");
    const Json& B = K(w).at("base");
    const Json& F = K(w).at("fade");
    const int season = w.year.season;
    // the week's activity for players (#3 section 4): the season, the offseason programme's phases, camp
    const Json& O = w.practiceData.at("offseason");
    const int progStart = w.year.start + O.value("startDays", 35);
    std::vector<int> phase;
    for (const auto& x : O.at("phaseWeeks")) phase.push_back(x.get<int>());
    double act = A.value("summer", 0.0);
    const int camp = w.year.day_of("camp"), firstGame = w.year.weekGames.empty() ? camp + 40 : w.year.weekGames.front();
    if (w.today >= firstGame && w.today < w.year.day_of("season_end")) act = A.value("season", 1.0);
    else if (w.today >= camp && w.today < firstGame) act = A.value("camp", 3.0);
    else {
        int d = progStart;
        const char* keys[3] = {"phase1", "phase2", "phase3"};
        for (std::size_t k = 0; k < phase.size() && k < 3; ++k) {
            if (w.today >= d && w.today < d + 7 * phase[k]) act = A.value(keys[k], 0.0);
            d += 7 * phase[k];
        }
    }
    const double guru = K(w).value("schemeGuru", 1.2);
    auto fade_week = [&](std::map<std::string, SchemeProf>& known, const std::string& running, double mult) {
        for (auto& [id, sp] : known) {
            if (id == running || season - sp.lastSeason <= F.value("graceSeasons", 1)) continue;
            double perSeason = (sp.value > 12 ? F.value("above12", 1.0) : F.value("below12", 0.5)) * mult * (1.0 - w.schemes.similar(id, running));
            if (sp.years >= F.value("longYears", 8)) perSeason *= 0.5;
            sp.value = std::max(sp.peak / 2.0, sp.value - perSeason / 52.0);
        }
    };
    // players
    for (auto& p : w.st.players) {
        if (p.group == "ST" || p.schemes.empty() || p.status == Status::DraftProspect) continue;
        const bool off = offence_side(p.group);
        const std::string scheme = p.teamId.empty() ? "" : team_scheme(w, p.teamId, off);
        if (!scheme.empty() && act > 0) {
            double a = act;
            if (p.status == Status::PracticeSquad) a *= A.value("practiceSquad", 0.6) / A.value("season", 1.0);
            if (w.injured(p)) a *= A.value("injured", 0.4);
            // the cap: the higher of his head coach's and his side's coordinator's knowledge
            const Staff* hc = staff_on(w, p.teamId, "Head coach");
            const Staff* co = staff_on(w, p.teamId, off ? "Offensive coordinator" : "Defensive coordinator");
            const double cap = std::max(hc ? effective_scheme(w, hc->schemes, scheme) : 10.0, co ? effective_scheme(w, co->schemes, scheme) : 10.0);
            auto& sp = p.schemes[scheme];
            const double now = std::max(sp.value, effective_scheme(w, p.schemes, scheme));
            if (now < cap) {
                const Staff* pc = staff_on(w, p.teamId, "Position coach", off ? 0 : 1);
                const double mental = pc ? group_teaching_factor(w, pc, p.group) * pc->ratings[static_cast<std::size_t>(w.sd.rating("co_mental"))] : 10.0; // #13: his group slider
                const double teach = lerp3(K(w).at("teaching"), 0.5 * mental / 20.0 + 0.5 * cap / 20.0);
                const double learn = lerp3(K(w).at("learning"), (p.trait_h(w.pd, "learning") - 1.0) / 19.0);
                const double coach = lerp3(K(w).at("coachability"), (p.personality[static_cast<std::size_t>(w.pd.trait("coachability"))] - 1.0) / 19.0);
                const bool hasGuru = (hc && std::count(hc->traits.begin(), hc->traits.end(), "scheme_guru")) || (co && std::count(co->traits.begin(), co->traits.end(), "scheme_guru"));
                const double relearn = now < sp.peak ? K(w).value("relearning", 2.0) : 1.0;
                const double gain = B.value("player", 0.12) * a * learn * teach * coach * room_factor(w, now) * relearn * (hasGuru ? guru : 1.0) *
                                    camp_theme_learning_mult(w, p); // #127 Install
                sp.value = std::min({cap, 20.0, now + gain});
                sp.peak = std::max(sp.peak, sp.value);
            }
            if (sp.lastSeason != season && w.today >= camp) { sp.lastSeason = season; ++sp.years; }
        }
        fade_week(p.schemes, scheme, F.value("playerMult", 1.5));
    }
    // coaches: 0.5 every week on a staff whose side runs the scheme (the head coach both sides)
    for (auto& s : w.st.staff) {
        if (s.schemes.empty() || s.teamId.empty()) continue;
        for (const bool off : {true, false}) {
            const bool onSide = side_coach(s, off) || (s.role == "Position coach" && ((off && staff_on(w, s.teamId, "Position coach", 0) == &s) || (!off && staff_on(w, s.teamId, "Position coach", 1) == &s)));
            if (!onSide) continue;
            const std::string scheme = team_scheme(w, s.teamId, off);
            if (scheme.empty()) continue;
            auto& sp = s.schemes[scheme];
            const double now = std::max(sp.value, effective_scheme(w, s.schemes, scheme));
            const double cap = s.ratings[static_cast<std::size_t>(w.sd.rating(off ? "offence" : "defence"))];
            if (now < cap) {
                const Staff* caller = staff_on(w, s.teamId, off ? "Offensive coordinator" : "Defensive coordinator");
                const double callerP = caller && caller != &s ? effective_scheme(w, caller->schemes, scheme) : now;
                const double teach = std::clamp(0.85 + 0.045 * (callerP - now), 0.7, 1.3); // learning under a better play-caller
                const double learn = lerp3(K(w).at("learning"), (s.mind_of("learning") - 1.0) / 19.0);
                const bool hasGuru = std::count(s.traits.begin(), s.traits.end(), "scheme_guru") > 0;
                const double relearn = now < sp.peak ? K(w).value("relearning", 2.0) : 1.0;
                sp.value = std::min({cap, 20.0, now + B.value("coach", 0.16) * A.value("coach", 0.5) * learn * teach * room_factor(w, now) * relearn * (hasGuru ? guru : 1.0)});
                sp.peak = std::max(sp.peak, sp.value);
            }
            if (sp.lastSeason != season && w.today >= camp) { sp.lastSeason = season; ++sp.years; }
            fade_week(s.schemes, scheme, 1.0);
        }
    }
}


} // namespace fmgmt
