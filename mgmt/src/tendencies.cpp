// #74 tendencies, the management side (proposals/74-qb-styles.md). Settings: data/players/tendencies.json. Every
// number is a placeholder to tune.
#include "footballmgmt/tendencies.h"
#include "footballmgmt/room.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/duties.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

namespace {

const Json& TD(const World& w) { return w.dir.cached("players/tendencies.json"); }

double unit_of(const std::string& k) { return static_cast<double>(Rng::hash(k) % 1000003) / 1000003.0; }

int trait_v(const PlayerDefs& d, const Player& p, const std::string& k)
{
    const int i = d.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}

// #184 12: against his body group's averages (person-bible Part 12; speed: the speed roll's typical)
double body_z(const PlayerDefs& d, const Json&, const Player& p, const std::string& what)
{
    const std::string bg = p.body.group.empty() ? d.body_group(p.group, p.position) : p.body.group;
    const BodyDef& b = d.body(bg);
    if (what == "speed") {
        const int si = d.rating("speed");
        const RollDef* r = d.roll(si, bg);
        return (p.ratings[static_cast<std::size_t>(si)] - (r ? r->typical : 75.0)) / 8.0;
    }
    if (what == "height") return (p.body.heightIn - b.height.mean) / 2.0;
    return (p.body.weightLb - b.weight.mean) / 20.0;
}

double share(double v, double at1) { return at1 + (1.0 - at1) * (std::clamp(v, 1.0, 20.0) - 1.0) / 19.0; }

bool defence_group(const std::string& g) { return g == "DL" || g == "Edge" || g == "LB" || g == "CB" || g == "S"; }

// #95 T4 / T7: per tendency, the blended value of his coaches he drifts toward (-1 = none). Shared tendencies
// (aggression, patience): head coach, side's coordinator, position coach (influenceBlend); asleep: run or pass and
// tempo the side's coordinator; trick plays the play-caller and head coach; coaching style head coach and position
// coach. A vacant coach's share goes to the others.
std::vector<double> coach_targets(const World& w, const Player& p)
{
    std::vector<double> out(w.pd.tendencies.size(), -1.0);
    if (p.teamId.empty() || !w.teams.count(p.teamId)) return out;
    const Json& T = TD(w);
    const Json& B = T.at("drift").at("influenceBlend");
    const bool def = defence_group(p.group);
    const Staff* hc = team_coach(w, p.teamId, "Head coach");
    const Staff* coord = team_coach(w, p.teamId, def ? "Defensive coordinator" : "Offensive coordinator");
    const Staff* caller = play_caller(w, p.teamId, !def);
    const auto pos = duty_holders(w, p.teamId, "group_" + std::string(p.group == "CB" || p.group == "S" ? "DB" : p.group));
    const Staff* poc = pos.empty() ? nullptr : pos.front();
    auto blend = [&](const std::vector<std::pair<double, const Staff*>>& parts, const std::string& key) {
        double ws = 0, v = 0;
        for (const auto& [wt, s] : parts)
            if (s && !s->tendencies.empty()) { ws += wt; v += wt * coach_tendency(w, s, key); }
        return ws > 0 ? v / ws : -1.0;
    };
    const double h = B.value("headCoach", 0.4), co = B.value("coordinator", 0.4), po = B.value("positionCoach", 0.2);
    for (std::size_t i = 0; i < out.size(); ++i) {
        const std::string& key = w.pd.tendencies[i].key;
        if (key == "aggression" || key == "patience") out[i] = blend({{h, hc}, {co, coord}, {po, poc}}, key);
        else if (key == "run_pass" || key == "tempo") out[i] = blend({{1.0, coord}}, key);
        else if (key == "trick_plays") out[i] = blend({{0.5, caller}, {0.5, hc}}, key);
        else if (key == "coaching_style") out[i] = blend({{0.6, hc}, {0.4, poc}}, key);
    }
    return out;
}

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
        // coaching: toward his team's schemes' wanted style. Pull = the blended Influence share (Rob 2026-11-23: head
        // coach, his side's coordinator, his position coach; a vacant role's share goes to the others in proportion) x
        // his coachability share x his buy-in (#87)
        const double coachShare = share(coach >= 0 ? p.personality[static_cast<std::size_t>(coach)] : 10, T.at("plan").value("shareAt1", 0.4));
        std::map<std::string, int> wants;
        double influenceShare = 0;
        if (!p.teamId.empty() && w.teams.count(p.teamId)) {
            const auto& tm = w.teams.at(p.teamId);
            for (const std::string& s : {tm.offScheme, tm.defFamily})
                if (T.at("schemeWants").contains(s))
                    for (auto it = T.at("schemeWants").at(s).begin(); it != T.at("schemeWants").at(s).end(); ++it) wants[it.key()] = it.value().get<int>();
            influenceShare = coaching_influence_share(w, p.teamId, p.group);
        }
        const double buyIn = player_buy_in(w, p);
        // #95 T4 / T7: his coaches' own values of the tendencies they share with him (-1 = no coach to pull toward)
        const std::vector<double> coachPull = coach_targets(w, p);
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
            if (wants.count(key)) push += wants.at(key) * D.value("coachingMax", 0.5) * influenceShare * coachShare * buyIn;
            if (tm && tm->dialGames > 0)
                for (auto u = T.at("plan").at("units").begin(); u != T.at("plan").at("units").end(); ++u)
                    if (u.value().contains(key)) {
                        const double mean = (tm->dialSum.count(u.key()) ? tm->dialSum.at(u.key()) : 0.0) / tm->dialGames;
                        push += std::clamp(mean * D.value("habitPer", 0.15) * u.value().at(key).get<int>(), -D.value("habitMax", 0.3), D.value("habitMax", 0.3));
                    }
            push += D.value("personalityPull", 0.1) * (tendency_lean(w.pd, T, p, static_cast<int>(i)) - p.tendencies[i]);
            if (i < coachPull.size() && coachPull[i] >= 0)
                push += T.at("coaches").value("playerPull", 0.4) * (coachPull[i] - p.tendencies[i]) / 9.5 * coachShare;
            if ((key == "scramble" || key == "bounce") && legGames >= D.value("legGames", 6) && r.chance(D.value("legChance", 0.5))) push -= 1.0;
            if ((key == "seeks_contact" || key == "over_the_middle") && headCount >= D.value("headCount", 2) && r.chance(D.value("headChance", 0.5))) push -= 1.0;
            push = std::clamp(push, -1.0, 1.0);
            if (r.chance(std::abs(push))) p.tendencies[i] = std::clamp(p.tendencies[i] + (push > 0 ? 1 : -1), 1, 20);
        }
    }
    for (auto& [id, t] : w.teams) { t.dialSum.clear(); t.dialGames = 0; }
    coach_tendencies_season_end(w);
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
    // #95 T5: each coordinator's aggression sets his unit's default (OC Take shots, DC Gamble, special teams Take
    // chances); the matchup moves it from there
    auto lean = [&](const char* role) { return static_cast<int>(std::lround(coach_effect(w, "dial", coach_tendency(w, team_coach(w, team, role), "aggression")))); };
    t.planDials.qb = std::clamp(lean("Offensive coordinator") + bold, -3, 3);
    t.planDials.defence = std::clamp(lean("Defensive coordinator") + bold, -3, 3);
    t.planDials.carriers = bold < 0 ? -1 : 0;
    t.planDials.returners = std::clamp(lean("Special teams coordinator") + (bold > 0 ? 1 : 0), -3, 3);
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
    // a proud, uncoachable player sometimes ignores the game plan (plays his own way; "freelancing" is #87's buy-in
    // effect, ignoring the play call)
    const int coach = trait_v(w.pd, p, "coachability");
    if (ignores_game_plan(w, p)) return own;
    // how far he follows (coachability) and how well the plan is installed (the game-plan coach's preparation)
    const bool offence = !(p.group == "DL" || p.group == "Edge" || p.group == "LB" || p.group == "CB" || p.group == "S");
    double prep = 10;
    for (const Staff* s : duty_holders(w, team, offence ? "plan_offence" : "plan_defence")) prep = std::max(prep, static_cast<double>(s->ratings[static_cast<std::size_t>(w.sd.rating("game_preparation"))]));
    const double at1 = PL.value("shareAt1", 0.4);
    const double moved = dial * dir * share(coach, at1) * share(prep, at1);
    return std::clamp(static_cast<int>(std::lround(own + moved)), 1, 20);
}

bool ignores_game_plan(const World& w, const Player& p)
{
    const Json& PL = TD(w).at("plan");
    return trait_v(w.pd, p, "ego") >= PL.value("egoFrom", 15) && trait_v(w.pd, p, "coachability") <= PL.value("coachTo", 7) &&
           unit_of("ignores-plan/" + p.id + "/" + std::to_string(w.today)) < PL.value("ignoresPlanChance", 0.25);
}

double coaching_influence_share(const World& w, const std::string& team, const std::string& group)
{
    // head coach 40 %, his side's coordinator 40 %, his position coach 20 % (data); vacant roles' shares go to the rest
    const Json& B = TD(w).at("drift").at("influenceBlend");
    const bool defence = group == "DL" || group == "Edge" || group == "LB" || group == "CB" || group == "S";
    const int inf = w.sd.rating("influence");
    auto rating_of = [&](const Staff* s) { return s ? static_cast<double>(s->ratings[static_cast<std::size_t>(inf)]) : -1.0; };
    const Staff* hc = nullptr;
    const Staff* coord = nullptr;
    for (const auto& s : w.st.staff) {
        if (s.teamId != team) continue;
        if (s.role == "Head coach") hc = &s;
        if (s.role == (defence ? "Defensive coordinator" : "Offensive coordinator")) coord = &s;
    }
    const std::string duty = "group_" + std::string(group == "CB" || group == "S" ? "DB" : group);
    const auto pos = duty_holders(w, team, duty);
    double posRating = -1;
    for (const Staff* s : pos) posRating = std::max(posRating, rating_of(s));
    const std::vector<std::pair<double, double>> parts = {{B.value("headCoach", 0.4), rating_of(hc)}, {B.value("coordinator", 0.4), rating_of(coord)}, {B.value("positionCoach", 0.2), posRating}};
    double wsum = 0, v = 0;
    for (const auto& [wt, r] : parts)
        if (r >= 0) { wsum += wt; v += wt * r; }
    if (wsum <= 0) return 0.0;
    return share(v / wsum, 0.4);
}

// #87 B: the player's buy-in (how far he buys into playing the coaches' way): 1.0 at Neutral.
double player_buy_in(const World& w, const Player& p) { return coaching_buy_in_factor(w, p); }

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


// ------------------------------------------------------------------ #95 coach tendencies
namespace {

const Json& CT(const World& w) { return TD(w).at("coaches"); }

std::string side_of(const Staff& s)
{
    if (s.role == "Offensive coordinator") return "offence";
    if (s.role == "Defensive coordinator") return "defence";
    return s.side;
}

// his best-known scheme family on one side ("" = none known)
std::string best_scheme(const Staff& s, const std::string& side)
{
    static const std::set<std::string> off = {"air_raid", "west_coast", "spread", "power_run", "zone_run"};
    std::string best;
    double top = -1;
    for (const auto& [fam, prof] : s.schemes) {
        if (side == "offence" && !off.count(fam)) continue;
        if (side == "defence" && off.count(fam)) continue;
        if (prof.value > top) { top = prof.value; best = fam; }
    }
    return best;
}

double coach_lean(const World& w, const Staff& s, const std::vector<int>& sofar, std::size_t idx)
{
    const Json& C = CT(w);
    const std::string& key = w.pd.tendencies[idx].key;
    const Json* src = C.at("sources").contains(key) ? &C.at("sources").at(key) : TD(w).at("sources").contains(key) ? &TD(w).at("sources").at(key) : nullptr;
    double lean = 0;
    if (src) {
        const std::string offBest = best_scheme(s, "offence"), defBest = best_scheme(s, "defence");
        for (auto it = src->begin(); it != src->end(); ++it) {
            const std::string k = it.key();
            const double wt = it.value().get<double>();
            double x = 0;
            if (k.rfind("scheme:", 0) == 0) x = (offBest == k.substr(7) || defBest == k.substr(7)) ? 1.0 : 0.0;
            else if (k.rfind("side:", 0) == 0) x = side_of(s) == k.substr(5) ? 1.0 : 0.0;
            else if (k.rfind("tendency:", 0) == 0) {
                const int j = w.pd.tendency(k.substr(9));
                x = j >= 0 && static_cast<std::size_t>(j) < idx ? (sofar[static_cast<std::size_t>(j)] - 10.0) / 4.5 : 0.0;
            } else {
                // a personality trait; body and background sources (a player's) don't apply to a coach
                for (std::size_t t = 0; t < w.pd.traits.size() && t < s.personality.size(); ++t)
                    if (w.pd.traits[t].key == k) x = (s.personality[t] - 10.5) / 4.5;
            }
            lean += wt * x;
        }
    }
    const double mx = C.value("leanMax", 5.0);
    const double base = C.value("base", 10.0) + (C.contains("baseBy") ? C.at("baseBy").value(key, 0.0) : 0.0);
    return base + std::clamp(lean, -mx, mx);
}

bool read_by_coaches(const World& w, const std::string& key)
{
    for (const auto& k : CT(w).at("read"))
        if (k.get<std::string>() == key) return true;
    return false;
}

} // namespace

void seed_coach_tendencies(World& w)
{
    const Json& C = CT(w);
    const std::size_t n = w.pd.tendencies.size();
    for (auto& s : w.st.staff) {
        if (s.tendencies.size() == n) continue;
        Rng r(w.seed ^ Rng::hash("coach-tendencies/" + s.id), 43);
        s.tendencies.assign(n, 10);
        for (std::size_t i = 0; i < n; ++i)
        {
            const std::string& key = w.pd.tendencies[i].key;
            const double sd = C.contains("rollSdBy") && C.at("rollSdBy").contains(key) ? C.at("rollSdBy").at(key).get<double>() : C.value("rollSd", 4.6);
            s.tendencies[i] = std::clamp(static_cast<int>(std::lround(coach_lean(w, s, s.tendencies, i) + r.gauss(0.0, sd))), 1, 20);
        }
    }
}

int coach_tendency(const World& w, const Staff* s, const std::string& key)
{
    if (!s) return 10;
    if (key == "aggression" && s->role == "General manager")
        if (const auto it = w.gmPhilosophy.find(s->id); it != w.gmPhilosophy.end()) return it->second.get("aggressive");
    const int i = w.pd.tendency(key);
    if (i < 0 || static_cast<std::size_t>(i) >= s->tendencies.size()) return 10;
    return s->tendencies[static_cast<std::size_t>(i)];
}

std::string coach_tendency_word(const World& w, const std::string& key, int value)
{
    const Json& C = CT(w);
    if (!C.at("words").contains(key)) return "";
    const auto& at = C.at("wordsAt");
    std::size_t k = 0;
    while (k < at.size() && value > at[k].get<int>()) ++k;
    return C.at("words").at(key)[k].get<std::string>();
}

std::pair<std::string, std::string> coach_tendency_ends(const World& w, const std::string& key, const std::string& role)
{
    const Json& E = CT(w).at("ends");
    if (E.contains(key) && E.at(key).contains(role)) return {E.at(key).at(role)[0].get<std::string>(), E.at(key).at(role)[1].get<std::string>()};
    const int i = w.pd.tendency(key);
    if (i < 0) return {"", ""};
    return {w.pd.tendencies[static_cast<std::size_t>(i)].low, w.pd.tendencies[static_cast<std::size_t>(i)].high};
}

double coach_effect(const World& w, const std::string& name, double value)
{
    const Json& e = CT(w).at("effects").at(name);
    const double v = std::clamp(value, 1.0, 20.0);
    return v >= 10 ? e[1].get<double>() * (v - 10) / 10.0 : e[0].get<double>() * (10 - v) / 9.0;
}

double coach_effect_mult(const World& w, const std::string& name, double value)
{
    const Json& e = CT(w).at("effects").at(name);
    const double v = std::clamp(value, 1.0, 20.0);
    return v >= 10 ? 1.0 + (e[1].get<double>() - 1.0) * (v - 10) / 10.0 : 1.0 + (e[0].get<double>() - 1.0) * (10 - v) / 9.0;
}

const Staff* team_coach(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

const Staff* play_caller(const World& w, const std::string& team, bool offence)
{
    // as the coaching record: the calls duty's holder, else the side's coordinator, else the head coach
    const auto h = duty_holders(w, team, offence ? "calls_offence" : "calls_defence");
    if (!h.empty()) return h.front();
    if (const Staff* c = team_coach(w, team, offence ? "Offensive coordinator" : "Defensive coordinator")) return c;
    return team_coach(w, team, "Head coach");
}

void coach_tendencies_season_end(World& w)
{
    seed_coach_tendencies(w);
    const Json& D = CT(w).at("drift");
    const int coach = w.pd.trait("coachability");
    const std::size_t n = w.pd.tendencies.size();
    for (auto& s : w.st.staff) {
        if (s.tendencies.size() != n || s.role == "General manager") continue; // a GM's aggression drifts as his philosophy (#44)
        Rng r(w.seed ^ Rng::hash("coach-tend-drift/" + s.id + "/" + std::to_string(w.year.season)), 47);
        // a young assistant leans toward his head coach (and his side's coordinator)
        const Staff* mentor = nullptr;
        if (!s.teamId.empty() && s.role != "Head coach" && s.age < D.value("youngTo", 40)) {
            mentor = team_coach(w, s.teamId, "Head coach");
            if (s.role == "Position coach") {
                const Staff* oc = team_coach(w, s.teamId, "Offensive coordinator");
                const Staff* dc = team_coach(w, s.teamId, "Defensive coordinator");
                mentor = s.side == "defence" && dc ? dc : s.side == "offence" && oc ? oc : mentor;
            }
        }
        const double coachShare = share(coach >= 0 && static_cast<std::size_t>(coach) < s.personality.size() ? s.personality[static_cast<std::size_t>(coach)] : 10, 0.4);
        for (std::size_t i = 0; i < n; ++i) {
            const std::string& key = w.pd.tendencies[i].key;
            if (!read_by_coaches(w, key)) continue; // his player-only tendencies stay frozen
            const int v = s.tendencies[i];
            double push = r.gauss(0.0, D.value("roll", 0.15));
            push += D.value("middle", 0.03) * (10 - v) / 4.75; // experience: a little toward the middle
            push += D.value("personalityPull", 0.1) * (coach_lean(w, s, s.tendencies, i) - v);
            if (mentor && mentor != &s && !mentor->tendencies.empty()) push += D.value("mentorPull", 0.04) * (coach_tendency(w, mentor, key) - v) * coachShare;
            push = std::clamp(push, -1.0, 1.0);
            if (r.chance(std::abs(push))) s.tendencies[i] = std::clamp(v + (push > 0 ? 1 : -1), 1, 20);
        }
    }
}

} // namespace fmgmt
