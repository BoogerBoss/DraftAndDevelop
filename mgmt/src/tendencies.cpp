// #74 tendencies, the management side (proposals/74-qb-styles.md). Settings: data/players/tendencies.json. Every
// number is a placeholder to tune.
#include "footballmgmt/tendencies.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/duties.h"
#include "footballmgmt/knowledge.h"

namespace fmgmt {

namespace {

const Json& TD(const World& w) { return w.dir.cached("players/tendencies.json"); }

double unit_of(const std::string& k) { return static_cast<double>(Rng::hash(k) % 1000003) / 1000003.0; }

int trait_v(const PlayerDefs& d, const Player& p, const std::string& k)
{
    const int i = d.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}

double body_z(const PlayerDefs& d, const Json& T, const Player& p, const std::string& what)
{
    const Json& B = T.at("body").at(what);
    const std::string g = B.contains(p.group) ? p.group : "ST";
    const double mean = B.value(g, 0.0);
    if (what == "speed") return (p.ratings[static_cast<std::size_t>(d.rating("speed"))] - mean) / 8.0;
    if (what == "height") return (p.body.heightIn - mean) / 2.0;
    return (p.body.weightLb - mean) / 20.0;
}

double share(double v, double at1) { return at1 + (1.0 - at1) * (std::clamp(v, 1.0, 20.0) - 1.0) / 19.0; }

bool relevant(const Json& T, const std::string& group, const std::string& key)
{
    if (!T.at("relevant").contains(group)) return false;
    for (const auto& k : T.at("relevant").at(group))
        if (k.get<std::string>() == key) return true;
    return false;
}

} // namespace

// ------------------------------------------------------------------ A3 seeding
double tendency_lean(const PlayerDefs& d, const Json& T, const Player& p, int idx)
{
    const std::string key = d.tendencies[static_cast<std::size_t>(idx)].key;
    double lean = 0;
    if (T.at("sources").contains(key))
        for (auto it = T.at("sources").at(key).begin(); it != T.at("sources").at(key).end(); ++it) {
            const std::string src = it.key();
            const double wt = it.value().get<double>();
            double x = 0;
            if (src == "speed" || src == "height" || src == "weight") x = body_z(d, T, p, src);
            else if (src.rfind("bg:", 0) == 0) x = p.bg.collegeScheme == src.substr(3) ? 1.0 : 0.0;
            else x = (trait_v(d, p, src) - 10.5) / 4.5;
            lean += wt * x;
        }
    const double mx = T.value("leanMax", 5.0);
    return 10.0 + std::clamp(lean, -mx, mx);
}

void seed_tendencies(const PlayerDefs& d, const Json& T, Player& p)
{
    Rng r(Rng::hash("tendencies/" + p.id), 37);
    if (p.bg.collegeScheme.empty()) {
        std::vector<double> wts;
        for (const auto& c : T.at("collegeSchemes")) wts.push_back(c.at("weight").get<double>());
        p.bg.collegeScheme = T.at("collegeSchemes")[static_cast<std::size_t>(r.weighted(wts))].at("id").get<std::string>();
    }
    p.tendencies.assign(d.tendencies.size(), 10);
    for (std::size_t i = 0; i < d.tendencies.size(); ++i)
        p.tendencies[i] = std::clamp(static_cast<int>(std::lround(tendency_lean(d, T, p, static_cast<int>(i)) + r.gauss(0.0, T.value("rollSd", 3.0)))), 1, 20);
}

bool against_type(const PlayerDefs& d, const Json& T, const Player& p)
{
    for (std::size_t i = 0; i < d.tendencies.size() && i < p.tendencies.size(); ++i)
        if (relevant(T, p.group, d.tendencies[i].key) && std::abs(p.tendencies[i] - tendency_lean(d, T, p, static_cast<int>(i))) >= T.value("againstBy", 6.0)) return true;
    return false;
}

// ------------------------------------------------------------------ A6 style labels
std::string style_label(const PlayerDefs& d, const Json& T, const std::string& group, const std::vector<int>& t)
{
    if (!T.at("styles").contains(group)) return "";
    const Json& S = T.at("styles").at(group);
    std::string best = S.value("default", std::string());
    double top = S.value("from", 6.0) - 1e-9;
    for (const auto& l : S.at("list")) {
        double s = 0;
        for (auto it = l.at("w").begin(); it != l.at("w").end(); ++it) {
            const int i = d.tendency(it.key());
            if (i >= 0 && static_cast<std::size_t>(i) < t.size()) s += it.value().get<double>() * (t[static_cast<std::size_t>(i)] - 10);
        }
        if (s > top) { top = s; best = l.at("label").get<std::string>(); }
    }
    return best;
}

std::string style_of(const World& w, const Player& p) { return style_label(w.pd, TD(w), p.group, p.tendencies); }

// ------------------------------------------------------------------ A4 drift
void tendencies_season_end(World& w)
{
    const Json& T = TD(w);
    const Json& D = T.at("drift");
    const int speed = w.pd.rating("speed");
    const int coach = w.pd.trait("coachability");
    for (auto& p : w.st.players) {
        if (p.status == Status::Retired || p.status == Status::DraftProspect || p.tendencies.size() != w.pd.tendencies.size()) continue;
        Rng r(w.seed ^ Rng::hash("tend-drift/" + p.id + "/" + std::to_string(w.year.season)), 41);
        PlayerFile& f = w.file(p.id);
        const double spd = p.ratings[static_cast<std::size_t>(speed)];
        const double speedChange = f.speedAtSeasonStart < 0 ? 0.0 : spd - f.speedAtSeasonStart;
        f.speedAtSeasonStart = spd;
        // experience by age
        double exp = 0;
        for (const auto& e : D.at("experience"))
            if (p.age <= e.at("to").get<int>()) { exp = e.at("push").get<double>(); break; }
        // coaching: toward his team's schemes' wanted style, by his coachability and the coordinator's influence
        const double coachShare = share(coach >= 0 ? p.personality[static_cast<std::size_t>(coach)] : 10, T.at("plan").value("shareAt1", 0.4));
        std::map<std::string, int> wants;
        double influence = 10;
        if (!p.teamId.empty() && w.teams.count(p.teamId)) {
            const auto& tm = w.teams.at(p.teamId);
            for (const std::string& s : {tm.offScheme, tm.defFamily})
                if (T.at("schemeWants").contains(s))
                    for (auto it = T.at("schemeWants").at(s).begin(); it != T.at("schemeWants").at(s).end(); ++it) wants[it.key()] = it.value().get<int>();
            for (const auto& st : w.st.staff)
                if (st.teamId == p.teamId && (st.role == "Offensive coordinator" || st.role == "Defensive coordinator"))
                    influence = std::max(influence, static_cast<double>(st.ratings[static_cast<std::size_t>(w.sd.rating("influence"))]));
        }
        // injuries this season
        int legGames = 0, headCount = 0;
        for (const auto& [part, games] : f.seasonInjuries) {
            if (part.find("knee") != std::string::npos || part.find("ankle") != std::string::npos || part.find("leg") != std::string::npos ||
                part.find("hamstring") != std::string::npos || part.find("foot") != std::string::npos || part.find("achilles") != std::string::npos)
                legGames = std::max(legGames, games);
            if (part.find("head") != std::string::npos || part.find("concussion") != std::string::npos || part.find("rib") != std::string::npos) ++headCount;
        }
        f.seasonInjuries.clear();
        const auto* tm = !p.teamId.empty() && w.teams.count(p.teamId) ? &w.teams.at(p.teamId) : nullptr;
        for (std::size_t i = 0; i < p.tendencies.size(); ++i) {
            const std::string key = w.pd.tendencies[i].key;
            double push = r.gauss(0.0, D.value("roll", 0.15));
            if (D.at("disciplined").contains(key)) push += exp * D.at("disciplined").at(key).get<int>();
            if (key == "scramble" || key == "bounce") push += D.value("speedPer", 0.15) * speedChange;
            if (wants.count(key)) push += wants.at(key) * D.value("coachingMax", 0.5) * coachShare * share(influence, 0.4);
            if (tm && tm->dialGames > 0)
                for (auto u = T.at("plan").at("units").begin(); u != T.at("plan").at("units").end(); ++u)
                    if (u.value().contains(key)) {
                        const double mean = (tm->dialSum.count(u.key()) ? tm->dialSum.at(u.key()) : 0.0) / tm->dialGames;
                        push += std::clamp(mean * D.value("habitPer", 0.15) * u.value().at(key).get<int>(), -D.value("habitMax", 0.3), D.value("habitMax", 0.3));
                    }
            push += D.value("personalityPull", 0.1) * (tendency_lean(w.pd, T, p, static_cast<int>(i)) - p.tendencies[i]);
            if ((key == "scramble" || key == "bounce") && legGames >= D.value("legGames", 6) && r.chance(D.value("legChance", 0.5))) push -= 1.0;
            if ((key == "seeks_contact" || key == "over_the_middle") && headCount >= D.value("headCount", 2) && r.chance(D.value("headChance", 0.5))) push -= 1.0;
            push = std::clamp(push, -1.0, 1.0);
            if (r.chance(std::abs(push))) p.tendencies[i] = std::clamp(p.tendencies[i] + (push > 0 ? 1 : -1), 1, 20);
        }
    }
    for (auto& [id, t] : w.teams) { t.dialSum.clear(); t.dialGames = 0; }
}

// ------------------------------------------------------------------ A5 game plan
void ai_game_plan_dials(World& w, const std::string& team, const std::string& opponent, double strengthGap)
{
    (void)opponent;
    if (!w.teams.count(team)) return;
    const Json& A = TD(w).at("plan").at("ai");
    auto& t = w.teams.at(team);
    // strengthGap = their strength - ours: an underdog takes shots and gambles; a favourite plays it safe
    int bold = 0;
    if (strengthGap > A.value("bigGap", 8.0)) bold = 2;
    else if (strengthGap > A.value("underdogGap", 3.0)) bold = 1;
    else if (strengthGap < -A.value("underdogGap", 3.0)) bold = -1;
    t.planDials.qb = bold;
    t.planDials.defence = bold;
    t.planDials.carriers = bold < 0 ? -1 : 0;
    t.planDials.returners = bold > 0 ? 1 : 0;
    t.dialSum["qb"] += t.planDials.qb;
    t.dialSum["defence"] += t.planDials.defence;
    t.dialSum["carriers"] += t.planDials.carriers;
    t.dialSum["returners"] += t.planDials.returners;
    ++t.dialGames;
}

int effective_tendency(const World& w, const std::string& team, const Player& p, const std::string& key)
{
    const int i = w.pd.tendency(key);
    if (i < 0 || static_cast<std::size_t>(i) >= p.tendencies.size()) return 10;
    const int own = p.tendencies[static_cast<std::size_t>(i)];
    if (!w.teams.count(team)) return own;
    const Json& PL = TD(w).at("plan");
    const auto& t = w.teams.at(team);
    int dial = 0, dir = 0;
    for (auto u = PL.at("units").begin(); u != PL.at("units").end(); ++u) {
        if (!u.value().contains(key)) continue;
        const std::string unit = u.key();
        const int d = unit == "qb" ? t.planDials.qb : unit == "defence" ? t.planDials.defence : unit == "carriers" ? t.planDials.carriers : t.planDials.returners;
        // the dial applies to the unit it names: the QB's to quarterbacks, the defence's to defenders, carriers' and
        // returners' to everyone who carries or returns
        const bool inUnit = unit == "qb" ? p.group == "QB" : unit == "defence" ? (p.group == "DL" || p.group == "Edge" || p.group == "LB" || p.group == "CB" || p.group == "S") : true;
        if (!inUnit || d == 0) continue;
        dial = d;
        dir = u.value().at(key).get<int>();
        break;
    }
    if (dial == 0) return own;
    // a proud, uncoachable player sometimes freelances back to his own game
    const int ego = trait_v(w.pd, p, "ego"), coach = trait_v(w.pd, p, "coachability");
    if (ego >= PL.value("egoFrom", 15) && coach <= PL.value("coachTo", 7) && unit_of("freelance/" + p.id + "/" + std::to_string(w.today)) < PL.value("freelanceChance", 0.25)) return own;
    // how far he follows (coachability) and how well the plan is installed (the game-plan coach's preparation)
    const bool offence = !(p.group == "DL" || p.group == "Edge" || p.group == "LB" || p.group == "CB" || p.group == "S");
    double prep = 10;
    for (const Staff* s : duty_holders(w, team, offence ? "plan_offence" : "plan_defence")) prep = std::max(prep, static_cast<double>(s->ratings[static_cast<std::size_t>(w.sd.rating("game_preparation"))]));
    const double at1 = PL.value("shareAt1", 0.4);
    const double moved = dial * dir * share(coach, at1) * share(prep, at1);
    return std::clamp(static_cast<int>(std::lround(own + moved)), 1, 20);
}

// ------------------------------------------------------------------ A7 scheme fit by style
double believed_tendency(const World& w, const std::string& team, const Player& p, int idx)
{
    const double v = idx >= 0 && static_cast<std::size_t>(idx) < p.tendencies.size() ? p.tendencies[static_cast<std::size_t>(idx)] : 10;
    if (p.teamId == team) return v;
    return 10.0 + (v - 10.0) * std::clamp(known_pct(w, team, p, TrFootball) / 100.0, 0.0, 1.0);
}

double style_fit_points(const World& w, const std::string& team, const Player& p)
{
    if (!w.teams.count(team)) return 0;
    const Json& T = TD(w);
    const auto& tm = w.teams.at(team);
    double sum = 0;
    int n = 0;
    for (const std::string& s : {tm.offScheme, tm.defFamily}) {
        if (!T.at("schemeWants").contains(s)) continue;
        for (auto it = T.at("schemeWants").at(s).begin(); it != T.at("schemeWants").at(s).end(); ++it) {
            if (!relevant(T, p.group, it.key())) continue;
            sum += it.value().get<int>() * (believed_tendency(w, team, p, w.pd.tendency(it.key())) - 10.0) / 10.0;
            ++n;
        }
    }
    return n ? T.value("fitPoints", 1.5) * std::clamp(sum / n, -1.0, 1.0) : 0.0;
}

} // namespace fmgmt
