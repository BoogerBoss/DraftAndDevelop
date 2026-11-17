#include "footballmgmt/schemes.h"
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
        const Scheme* o = pick(w.schemes.offence, ro);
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
    g.passRate = std::clamp(tend(o, "passRate", 0.55) + g.tilt + kn.gauss("pass") * noise + trait_add(w, team, "pass"), 0.3, 0.8);
    g.playAction = tend(o, "playAction", 0.2);
    // pressure young quarterbacks; respect elite receivers
    const Player* qb = nullptr;
    int bestWr = 0;
    for (const Player* p : w.on_team(opponent, Status::Roster)) {
        if (p->group == "QB" && (!qb || p->overall > qb->overall)) qb = p;
        if (p->group == "WR") bestWr = std::max(bestWr, p->overall);
    }
    g.blitzRate = std::clamp(tend(d, "blitzRate", 0.25) + (qb && qb->yearsPro < 2 ? G.value("blitzVsYoungQb", 0.06) : 0.0) + kn.gauss("blitz") * noise + trait_add(w, team, "blitz"), 0.05, 0.6);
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
    return g;
}

double game_plan_edge(const GamePlan& mine, const GamePlan& /*theirs*/, const World& w)
{
    const Json& G = w.schemes.gamePlan;
    return G.value("matchupEdge", 12.0) * std::abs(mine.tilt) - G.value("readPenalty", 1.2) * mine.readOfUs;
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

} // namespace fmgmt
