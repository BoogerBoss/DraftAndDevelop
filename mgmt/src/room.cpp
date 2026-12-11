// #87 The room's measures (room.h).
#include "footballmgmt/camp_theme.h"
#include "footballmgmt/room.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/facilities.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

const Json& R(const World& w) { return w.roomData; }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}
int rating(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.rating(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.ratings.size() ? static_cast<int>(p.ratings[static_cast<std::size_t>(i)]) : 50;
}
std::string pkey(const std::string& a, const std::string& b) { return a < b ? a + "|" + b : b + "|" + a; }

const Staff* staff_in(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}
int staff_rating(const World& w, const Staff* s, const char* k)
{
    if (!s) return -1;
    const int i = w.sd.rating(k);
    return i >= 0 && static_cast<std::size_t>(i) < s->ratings.size() ? s->ratings[static_cast<std::size_t>(i)] : -1;
}

// the chart's groups (A3), by base-chart slot
struct GroupDef {
    const char* id;
    const char* label;
    const char* side;
    const char* pk;
    std::vector<std::string> slots;
    std::string hub; // pairs must include the hub slot (QB and receivers); "" = every pair
};
const std::vector<GroupDef>& group_defs()
{
    static const std::vector<GroupDef> d = {
        {"line", "Line", "offence", "base_off", {"LT", "LG", "C", "RG", "RT"}, ""},
        {"backfield", "Backfield", "offence", "base_off", {"QB", "RB", "C"}, ""},
        {"qb_receivers", "QB and receivers", "offence", "base_off", {"QB", "WR1", "WR2", "SLOT", "TE"}, "QB"},
        {"receivers", "Receivers", "offence", "base_off", {"WR1", "WR2", "SLOT", "TE"}, ""},
        {"front", "Front", "defence", "base_def", {"DE1", "DE2", "DT1", "DT2"}, ""},
        {"linebackers", "Linebackers", "defence", "base_def", {"MIKE", "WILL", "SAM", "DT1", "DT2"}, ""},
        {"secondary", "Secondary", "defence", "base_def", {"CB1", "CB2", "FS", "SS"}, ""},
        {"kicking", "Kicking", "special", "special", {"K", "P", "LS", "H"}, ""},
        {"coverage", "Coverage and returns", "special", "special", {"KR", "PR", "G1", "G2"}, ""},
    };
    return d;
}

// key connections (A2): QB with the centre and each receiver; adjacent linemen; corner and safety; the two
// safeties; linebackers with the tackles in front; snapper, holder and kicker
bool key_connection(const std::string& a, const std::string& b)
{
    auto is = [&](const char* x, const char* y) { return (a == x && b == y) || (a == y && b == x); };
    for (const char* r : {"WR1", "WR2", "SLOT", "TE", "C"})
        if (is("QB", r)) return true;
    if (is("LT", "LG") || is("LG", "C") || is("C", "RG") || is("RG", "RT")) return true;
    if (is("CB1", "FS") || is("CB2", "SS") || is("FS", "SS")) return true;
    if (is("MIKE", "DT1") || is("MIKE", "DT2") || is("WILL", "DT2") || is("SAM", "DT1")) return true;
    if (is("LS", "H") || is("H", "K") || is("LS", "P")) return true;
    return false;
}

// a pair's time together in seasons: practice since both joined (camp counts more) plus starts together
double pair_time(const World& w, const std::string& team, const std::string& a, const std::string& b)
{
    const Json& P = R(w).at("pairs");
    const LockerRoom& L = w.teams.at(team).locker;
    const auto sa = L.since.find(a), sb = L.since.find(b);
    double t = 0;
    int joined = w.today;
    if (sa != L.since.end() && sb != L.since.end()) {
        joined = std::max(sa->second, sb->second);
        const double shared = std::max(0.0, (w.today - joined) / 365.0);
        const double years = std::floor(shared), frac = shared - years;
        const double rate = num(P, "practicePerSeason", 0.2);
        t += rate * years;
        const int camp = w.year.day_of("camp");
        const bool campTogether = joined <= camp && w.today >= camp;
        // #127 Marathon not a race: this camp's share grows x chemistryMult
        const double campMult = campTogether && camp_theme_marathon_season(w, team) ? camp_theme_def(w, "marathon")->raw.value("chemistryMult", 1.5) : 1.0;
        t += campTogether ? rate * (num(P, "campShare", 0.75) * campMult + (1 - num(P, "campShare", 0.75)) * frac) : rate * frac;
        if (mentoring_pair(w, team, a, b)) t *= 2.0; // #8 M6: a mentor and his mentee: a double practice tick
        if (campTogether && L.bonded) t += num(P, "bondingCamp", 0.1); // team bonding: extra camp weeks for every pair
    }
    if (const auto it = w.pairGames.find(pkey(a, b)); it != w.pairGames.end()) {
        double g = it->second.starts * num(P, "perStart", 1.0 / 17.0);
        if (it->second.lastDay < joined) g *= num(P, "reunite", 0.5); // apart since: former teammates keep half
        t += g;
    }
    return t;
}

double curve(const World& w, double t)
{
    const Json& C = R(w).at("pairs").at("curve");
    if (t <= 0) return 0;
    double px = 0, py = 0;
    for (const auto& pt : C) {
        const double x = pt[0].get<double>(), y = pt[1].get<double>();
        if (t <= x) return x > px ? py + (y - py) * (t - px) / (x - px) : y;
        px = x;
        py = y;
    }
    return py;
}

// coaching (A5): the position coach speeds or slows his group's pairs, the coordinator the whole side (Relationships)
double coach_speed(const World& w, const std::string& team, const std::string& side)
{
    const Json& Co = R(w).at("pairs").at("coach");
    const std::string role = side == "offence" ? "Offensive coordinator" : side == "defence" ? "Defensive coordinator" : "Special teams coordinator";
    double m = 1.0;
    if (const int r = staff_rating(w, staff_in(w, team, role), "relationships"); r > 0) m += num(Co, "coordinator", 0.15) * (r - 10.5) / 9.5;
    double pos = -1;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Position coach") pos = std::max(pos, static_cast<double>(staff_rating(w, &s, "relationships")));
    if (pos > 0) m += num(Co, "position", 0.25) * 0.5 * (pos - 10.5) / 9.5; // (several groups share the room's position coaches)
    return std::max(0.5, m);
}

// who plays now: the depth index at a slot -> play weight (A2)
struct Seat {
    std::string slot, id;
    int depth = 0;
};
std::vector<Seat> seats(const World& w, const std::string& team, const GroupDef& g)
{
    std::vector<Seat> out;
    const auto& chart = w.teams.at(team).depth.chart;
    const auto it = chart.find(g.pk);
    if (it == chart.end()) return out;
    for (const auto& s : g.slots)
        if (const auto jt = it->second.find(s); jt != it->second.end())
            for (std::size_t d = 0; d < jt->second.size() && d < 3; ++d) {
                const Player* p = w.player(jt->second[d]);
                if (!p || p->teamId != team) continue;
                out.push_back({s, p->id, static_cast<int>(d)});
            }
    return out;
}
double play_weight(const World& w, int depth)
{
    const Json& W = R(w).at("pairs").at("playWeight");
    return depth < static_cast<int>(W.size()) ? W[static_cast<std::size_t>(depth)].get<double>() : W.back().get<double>();
}

ChemGroup measure_group(const World& w, const std::string& team, const GroupDef& g)
{
    ChemGroup out;
    out.id = g.id;
    out.label = g.label;
    out.side = g.side;
    const auto ss = seats(w, team, g);
    const double speed = coach_speed(w, team, g.side);
    const double keyX = num(R(w).at("pairs"), "keyConnection", 2.0);
    double sum = 0, wsum = 0, fresh = 0, starters = 0;
    int oldPairs = 0, starterPairs = 0;
    std::string newest;
    int newestSince = -1;
    for (std::size_t i = 0; i < ss.size(); ++i) {
        if (ss[i].depth == 0) {
            ++starters;
            const auto it = w.teams.at(team).locker.since.find(ss[i].id);
            const int since = it == w.teams.at(team).locker.since.end() ? w.today : it->second;
            if (w.today - since < 120) ++fresh;
            if (since > newestSince) { newestSince = since; newest = ss[i].slot; }
        }
        for (std::size_t j = i + 1; j < ss.size(); ++j) {
            if (ss[i].id == ss[j].id || ss[i].slot == ss[j].slot) continue;
            if (!g.hub.empty() && ss[i].slot != g.hub && ss[j].slot != g.hub) continue;
            double wt = play_weight(w, ss[i].depth) * play_weight(w, ss[j].depth);
            if (key_connection(ss[i].slot, ss[j].slot)) wt *= keyX;
            double s = curve(w, pair_time(w, team, ss[i].id, ss[j].id) * speed);
            if (hostile_with(w, ss[i].id, ss[j].id) && ss[i].depth == 0 && ss[j].depth == 0) s *= num(R(w).at("pairs"), "hostileStall", 0.5);
            sum += wt * s;
            wsum += wt;
            if (ss[i].depth == 0 && ss[j].depth == 0) {
                ++starterPairs;
                oldPairs += pair_time(w, team, ss[i].id, ss[j].id) >= 2.0;
            }
        }
    }
    out.share = wsum > 0 ? sum / wsum : 0.0;
    out.fresh = starters > 0 && fresh / starters > 0.5;
    if (starterPairs > 0) out.reasons.push_back(std::to_string(oldPairs) + " of " + std::to_string(starterPairs) + " starting pairs 2+ seasons together");
    if (!newest.empty() && newestSince >= 0 && w.today - newestSince < 200) {
        const int games = static_cast<int>((w.today - newestSince) / 7);
        out.reasons.push_back("new at " + newest + (games > 0 ? ", " + std::to_string(std::min(games, 17)) + " weeks" : ""));
    }
    const auto& H = w.teams.at(team).locker.groupHist;
    if (const auto it = H.find(g.id); it != H.end() && !it->second.empty()) out.before = it->second.front();
    return out;
}

bool is_starter(const World& w, const std::string& team, const std::string& id)
{
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def", "special"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty() && ids.front() == id) return true;
    return false;
}

// league rank at his position (an OT among OTs), for standing
std::string pos_of(const Player& p) { return p.group == "OL" ? (p.position == "LT" || p.position == "RT" ? std::string("OT") : std::string("IOL")) : p.group; }

const Staff* head_coach(const World& w, const std::string& team) { return staff_in(w, team, "Head coach"); }

// a standing reason on a tie: replaces the live one of that kind (no fade; refreshed weekly)
void tie_standing(World& w, const std::string& from, const std::string& to, const std::string& kind, double size, const std::string& cause)
{
    if (from.empty() || to.empty()) return;
    auto it = w.ties.find(from + "|" + to);
    if (it == w.ties.end()) {
        if (std::abs(size) < 0.5) return;
        tie_reason(w, from, to, kind, size, cause);
        return;
    }
    auto& L = it->second.lasting;
    L.erase(std::remove_if(L.begin(), L.end(), [&](const TieReason& r) { return r.kind == kind; }), L.end());
    if (std::abs(size) >= 0.5) tie_reason(w, from, to, kind, size, cause);
}

double win_share_now(const World& w, const std::string& team, int* games)
{
    int g = 0;
    double won = 0;
    for (const auto& r : w.season.results) {
        if (r.home != team && r.away != team) continue;
        ++g;
        const int m = r.home == team ? r.homeScore : r.awayScore, o = r.home == team ? r.awayScore : r.homeScore;
        won += m > o ? 1.0 : m == o ? 0.5 : 0.0;
    }
    if (games) *games = g;
    return g ? won / g : 0.5;
}

} // namespace

// ------------------------------------------------------------------ A chemistry
double pair_share(const World& w, const std::string& team, const std::string& a, const std::string& b)
{
    return curve(w, pair_time(w, team, a, b));
}

std::vector<ChemGroup> chemistry_groups(const World& w, const std::string& team)
{
    std::vector<ChemGroup> out;
    for (const auto& g : group_defs()) out.push_back(measure_group(w, team, g));
    return out;
}

double side_chemistry(const World& w, const std::string& team, const std::string& side)
{
    double s = 0, n = 0;
    for (const auto& g : group_defs())
        if (side == g.side) {
            const ChemGroup c = measure_group(w, team, g);
            s += c.share;
            ++n;
        }
    return n ? s / n : 0.0;
}

std::string chemistry_word(const World& w, double share, bool fresh)
{
    if (fresh) return "New";
    std::string word = "Poor";
    for (const auto& b : R(w).at("pairs").at("words"))
        if (share >= b[0].get<double>()) word = b[1].get<std::string>();
    return word;
}

double chemistry_rating_delta(const World& w, const std::string& team, const Player& p)
{
    const Json& Rt = R(w).at("pairs").at("ratings");
    double s = 0, n = 0;
    for (const auto& g : group_defs()) {
        bool in = false;
        for (const auto& st : seats(w, team, g)) in = in || st.id == p.id;
        if (!in) continue;
        s += measure_group(w, team, g).share;
        ++n;
    }
    if (n == 0) return 0;
    return num(Rt, "new", -5) + (num(Rt, "gelled", 3) - num(Rt, "new", -5)) * s / n;
}

double chemistry_points(const World& w, const std::string& team)
{
    const Json& Pt = R(w).at("pairs").at("points");
    double pts = 0;
    for (const char* side : {"offence", "defence", "special"}) {
        const Json& r = Pt.at(side);
        pts += r[0].get<double>() + (r[1].get<double>() - r[0].get<double>()) * side_chemistry(w, team, side);
    }
    return pts;
}

void chemistry_after_game(World& w, const std::string& team)
{
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def", "special"}) {
        const auto it = chart.find(pk);
        if (it == chart.end()) continue;
        std::vector<std::string> ids;
        for (const auto& [slot, list] : it->second)
            if (!list.empty())
                if (const Player* p = w.player(list.front()); p && p->teamId == team && !w.injured(*p)) ids.push_back(p->id);
        std::sort(ids.begin(), ids.end());
        ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
        for (std::size_t i = 0; i < ids.size(); ++i)
            for (std::size_t j = i + 1; j < ids.size(); ++j) {
                PairGames& g = w.pairGames[ids[i] + "|" + ids[j]];
                g.starts += camp_theme_chemistry_mult(w, team); // #127 Marathon: x1.5 through week 4
                g.lastDay = w.today;
            }
    }
}

void chemistry_week(World& w, const std::string& team)
{
    LockerRoom& L = w.teams.at(team).locker;
    std::set<std::string> now;
    for (const Status st : {Status::Roster, Status::PracticeSquad, Status::Reserve})
        for (const Player* p : w.on_team(team, st)) now.insert(p->id);
    for (auto it = L.since.begin(); it != L.since.end();) it = now.count(it->first) ? std::next(it) : L.since.erase(it);
    for (const auto& id : now) L.since.emplace(id, w.today);
    // the groups' history (trend arrows read four weeks back)
    for (const auto& g : chemistry_groups(w, team)) {
        auto& h = L.groupHist[g.id];
        h.push_back(g.share);
        while (h.size() > 5) h.erase(h.begin());
    }
}

void chemistry_seed(World& w)
{
    for (const auto& t : w.L.teams) {
        LockerRoom& L = w.teams.at(t.id).locker;
        for (const Status st : {Status::Roster, Status::PracticeSquad, Status::Reserve})
            for (const Player* p : w.on_team(t.id, st)) L.since[p->id] = w.today - 365 * p->yearsWithTeam - 30;
    }
    // starts together: years together x both starting (the generated rosters' history). No charts exist yet at league
    // creation, so the starters are the best at each group by the usual counts.
    const std::map<std::string, int> starters = {{"QB", 1}, {"RB", 1}, {"WR", 3}, {"TE", 1}, {"OL", 5}, {"DL", 2}, {"Edge", 2}, {"LB", 3}, {"CB", 2}, {"S", 2}, {"ST", 3}};
    for (const auto& t : w.L.teams) {
        std::map<std::string, std::vector<const Player*>> by;
        for (const Player* p : w.on_team(t.id, Status::Roster)) by[p->group].push_back(p);
        std::map<int, std::vector<const Player*>> side; // 0 offence, 1 defence, 2 special
        for (auto& [g, v] : by) {
            std::stable_sort(v.begin(), v.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
            const int n = starters.count(g) ? starters.at(g) : 0;
            const int sd = g == "ST" ? 2 : (g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL") ? 0 : 1;
            for (int k = 0; k < n && k < static_cast<int>(v.size()); ++k) side[sd].push_back(v[static_cast<std::size_t>(k)]);
        }
        for (auto& [sd, st] : side)
            for (std::size_t i = 0; i < st.size(); ++i)
                for (std::size_t j = i + 1; j < st.size(); ++j) {
                    const int years = std::min(st[i]->yearsWithTeam, st[j]->yearsWithTeam);
                    if (years <= 0) continue;
                    PairGames& g = w.pairGames[pkey(st[i]->id, st[j]->id)];
                    g.starts = std::max(g.starts, years * 17.0 * num(R(w).at("pairs"), "seedStartShare", 0.7));
                    g.lastDay = w.today;
                }
    }
}

void chemistry_new_league_year(World& w)
{
    for (auto it = w.pairGames.begin(); it != w.pairGames.end();) {
        const auto bar = it->first.find('|');
        const Player* a = w.player(it->first.substr(0, bar));
        const Player* b = w.player(it->first.substr(bar + 1));
        const bool gone = !a || !b || a->status == Status::Retired || b->status == Status::Retired;
        it = gone ? w.pairGames.erase(it) : std::next(it);
    }
}

// ------------------------------------------------------------------ B buy-in
double player_buy_in_score(const World& w, const Player& p)
{
    if (p.teamId.empty()) return 0;
    const Staff* hc = head_coach(w, p.teamId);
    const double coach = hc ? tie_score(w, p.id, hc->id) : 0.0;
    const double you = tie_score(w, p.id, decision_maker(w, p.teamId));
    return std::clamp(0.5 * coach + 0.5 * you, -100.0, 100.0);
}

double team_buy_in(const World& w, const std::string& team, double* coachLine, double* youLine)
{
    const Staff* hc = head_coach(w, team);
    const std::string dm = decision_maker(w, team);
    double c = 0, y = 0, ws = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const double v = voice_weight(w, team, p->id);
        c += v * (hc ? tie_score(w, p->id, hc->id) : 0.0);
        y += v * tie_score(w, p->id, dm);
        ws += v;
    }
    if (ws <= 0) return 0;
    if (coachLine) *coachLine = c / ws;
    if (youLine) *youLine = y / ws;
    return 0.5 * (c + y) / ws;
}

namespace {
double buy_in_mix(const World& w, const Player& p) { return p.teamId.empty() ? 0.0 : team_buy_in(w, p.teamId) * 0.5 + player_buy_in_score(w, p) * 0.5; }
}

double buy_in_rating_delta(const World& w, const Player& p)
{
    // #184 52, 66: scheme discipline only (toughness no longer; motor is a multiplier, below), -8 to +2
    const Json& B = R(w).at("buyIn").at("ratings").at("scheme_discipline");
    const double b = buy_in_mix(w, p);
    // -100 -> worst, +100 -> best, Neutral 0 -> 0
    return b >= 0 ? num(B, "best", 2) * b / 100.0 : num(B, "worst", -8) * (-b / 100.0);
}

double buy_in_motor_mult(const World& w, const Player& p)
{
    // #184 81: his motor on the day, x0.80 at the worst buy-in to x1.10 at the best (1.0 at Neutral)
    const Json& B = R(w).at("buyIn").at("ratings").at("motor");
    const double b = buy_in_mix(w, p);
    return b >= 0 ? 1.0 + (num(B, "best", 1.1) - 1.0) * b / 100.0 : 1.0 + (num(B, "worst", 0.8) - 1.0) * (-b / 100.0);
}

double buy_in_points(const World& w, const std::string& team)
{
    const Json& B = R(w).at("buyIn").at("points");
    const double b = team_buy_in(w, team);
    return b >= 0 ? num(B, "best", 1) * std::min(1.0, b / num(B, "fullAt", 60)) : num(B, "worst", -3) * std::min(1.0, -b / num(B, "fullAt", 60));
}

void buy_in_event(World& w, const std::string& team, double points, const std::string& cause)
{
    if (points == 0 || !w.teams.count(team)) return;
    const std::string dm = decision_maker(w, team);
    for (const Player* p : w.on_team(team, Status::Roster)) tie_reason(w, p->id, dm, "event", 2.0 * points, cause, {}, num(R(w).at("buyIn"), "eventSeasons", 0.5));
}

double coaching_buy_in_factor(const World& w, const Player& p)
{
    const Json& B = R(w).at("buyIn");
    return std::clamp(1.0 + player_buy_in_score(w, p) / num(B, "coachingPer", 150), num(B, "coachingMin", 0.4), num(B, "coachingMax", 1.4));
}

double loaf_odds(const World& w, const Player& p)
{
    return 100.0 * loaf_chance(w, p); // morale's levels (never at professionalism 14+)
}

// ------------------------------------------------------------------ C voices
double standing_points(const World& w, const std::string& team, const Player& p)
{
    const Json& S = R(w).at("standing");
    double pts = 0;
    // talent: rank at his position league-wide (all-league stand-in: top 2), else starter / rotation / backup
    int rank = 999;
    if (p.group != "ST") {
        rank = 1;
        const std::string me = pos_of(p);
        for (const auto& q : w.st.players)
            if (q.status == Status::Roster && !q.teamId.empty() && q.group != "ST" && q.overall > p.overall && pos_of(q) == me) ++rank;
    }
    const bool start = is_starter(w, team, p.id);
    const int teams = std::max<int>(1, static_cast<int>(w.L.teams.size()));
    if (rank <= num(S, "allLeagueRank", 2)) pts += num(S, "allLeague", 40);
    else if (rank <= num(S, "starRank", 5)) pts += num(S, "star", 30);
    else if (start && rank <= teams * num(S, "goodShare", 0.5) * (pos_of(p) == "WR" || pos_of(p) == "OT" || pos_of(p) == "IOL" || pos_of(p) == "CB" ? 2 : 1)) pts += num(S, "goodStarter", 18);
    else if (start) pts += num(S, "starter", 10);
    else {
        // a rotation player: second on a base chart
        bool rot = false;
        const auto& chart = w.teams.at(team).depth.chart;
        for (const char* pk : {"base_off", "base_def"})
            if (auto it = chart.find(pk); it != chart.end())
                for (const auto& [slot, ids] : it->second) rot = rot || (ids.size() > 1 && ids[1] == p.id);
        if (rot) pts += num(S, "rotation", 5);
    }
    pts += std::min(num(S, "tenureMax", 20), num(S, "tenure", 2) * p.yearsWithTeam);
    pts += std::min(num(S, "experienceMax", 10), num(S, "experience", 1) * p.yearsPro);
    if (p.group == "QB" && start) pts += num(S, "qb", 8);
    if (start && (p.position == "C" || p.position == "MLB" || p.position == "MIKE")) pts += num(S, "centre", 3);
    // achievements: titles with ring-mates (#5's title reasons), past captaincies
    int titles = 0;
    // #46: his ties are the keys starting "id|" (the map is sorted), read in the same order without scanning them all
    const std::string mine = p.id + "|";
    for (auto it = w.ties.lower_bound(mine); it != w.ties.end() && it->first.compare(0, mine.size(), mine) == 0; ++it)
        for (const auto& r : it->second.lasting) titles += r.kind == "title";
    const LockerRoom& L = w.teams.at(team).locker;
    const bool captain = std::find(L.captains.begin(), L.captains.end(), p.id) != L.captains.end();
    pts += std::min(num(S, "achievementsMax", 15), (titles > 0 ? 8.0 : 0.0) + (captain ? 5.0 : 0.0));
    // x leadership (about 0.6 .. 1.4), small parts for professionalism, ego, good ties
    const double lead = trait(w, p, "leadership"); // #184 77: a 1-20 trait; x0.6 at 5 or less to x1.4 at 19+
    pts *= num(S, "leadLow", 0.6) + (num(S, "leadHigh", 1.4) - num(S, "leadLow", 0.6)) * std::clamp((lead - 5.0) / 14.0, 0.0, 1.0);
    pts += num(S, "professionalism", 0.3) * (trait(w, p, "professionalism") - 10) + num(S, "ego", 0.2) * (trait(w, p, "ego") - 10);
    pts += num(S, "friend", 0.5) * std::min(4, friends_on_team(w, p.id, team));
    return pts;
}

double voice_weight(const World& w, const std::string& team, const std::string& playerId)
{
    const Json& V = R(w).at("tiers").at("weights");
    const std::string t = tier_of(w, team, playerId);
    return num(V, t.c_str(), 1.0);
}

std::string tier_label(const std::string& t)
{
    return t == "leader" ? "Team leaders" : t == "voice" ? "Locker room voices" : t == "core" ? "Core players" : "Low sway";
}

// ------------------------------------------------------------------ D the Room
double team_morale(const World& w, const std::string& team)
{
    double s = 0, ws = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const double v = voice_weight(w, team, p->id);
        s += v * mood_score(w, p->id);
        ws += v;
    }
    const double m = ws > 0 ? s / ws : 0.0;
    // mood score (about -20 .. +10) onto 0..100: Content's middle (about +1) -> 50
    const Json& D = R(w).at("room");
    return std::clamp(50.0 + num(D, "moralePerPoint", 5.0) * (m - num(D, "moraleMid", 1.0)), 0.0, 100.0);
}

void room_week(World& w, const std::string& team)
{
    LockerRoom& L = w.teams.at(team).locker;
    const Json& B = R(w).at("buyIn");
    const Staff* hc = head_coach(w, team);
    const std::string dm = decision_maker(w, team);
    // the season's expectation (what the roster projects, set at the first game)
    if (L.expectedSeason != w.year.season) {
        L.expectedSeason = w.year.season;
        L.expected = win_share_from_strength(w, strength_seen(w, team, roster_of(w, team)));
    }
    int games = 0;
    const double ws = win_share_now(w, team, &games);
    const double conf = std::min(1.0, games / num(B, "resultsGames", 6.0)); // early results count less
    const double raw = (ws - 0.5) * 2.0, vsExp = std::clamp((ws - L.expected) * 2.5, -1.0, 1.0);
    const double results = num(B, "results", 30) * conf * (0.5 * raw + 0.5 * vsExp);
    const std::string rline = games > 0 ? std::string("Results: ") + (raw >= 0 ? "winning" : "losing") + (vsExp >= 0.1 ? ", ahead of expectations" : vsExp <= -0.1 ? ", behind expectations" : "") : "";
    const int infl = staff_rating(w, hc, "influence");
    const double absorb = infl > 0 ? 1.0 - num(B, "influenceAbsorb", 0.3) * (infl - 10.5) / 9.5 : 1.0; // a strong head coach absorbs bad news
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const double r = results < 0 ? results * absorb : results;
        if (hc) tie_standing(w, p->id, hc->id, "results", r, rline);
        tie_standing(w, p->id, dm, "results", r, rline);
        // coach fit: his coaching-style preference against the head coach's traits (on his tie with the coach)
        if (hc) {
            int dir = 1;
            const int imp = preference_importance(*p, "coaching_style", &dir);
            const double fit = preference_fit(w, team, *p, "coaching_style", dir) * imp / 20.0;
            tie_standing(w, p->id, hc->id, "coach_fit", num(B, "coachFit", 25) * fit, fit >= 0 ? "His kind of coach" : "Not his kind of coach");
        }
    }
    // #87 F2 (new): his contract year weighs on him (sized by how much money matters to him)
    for (const Player* p : w.on_team(team, Status::Roster))
        if (const auto it = w.contracts.find(p->id); it != w.contracts.end() && !it->second.years.empty() && it->second.years.back().season == w.year.season &&
                                                      it->second.kind != "practice_squad" && it->second.kind != "futures")
            add_mood_reason(w, p->id, "contract_year", "playing for his next contract");
    // a new coach: a honeymoon from his reputation (the first time a player meets him)
    if (hc && L.coachId != hc->id) {
        L.coachId = hc->id;
        const double rep = hc->reputation >= 0 ? hc->reputation : hc->roleFit.count("Head coach") ? hc->roleFit.at("Head coach") : 10.0; // #13: his reputation
        for (const Player* p : w.on_team(team, Status::Roster))
            if (!w.ties.count(p->id + "|" + hc->id))
                tie_reason(w, p->id, hc->id, "honeymoon", num(B, "honeymoon", 12) * (rep - 6.0) / 10.0, "A new head coach (" + hc->name() + ")", {}, num(B, "honeymoonSeasons", 0.5));
    }
    L.buyIn = std::clamp(50.0 + team_buy_in(w, team) / 2.0 + facility_value(w, team, "cohesion"), 0.0, 100.0); // #78: the locker room

    // the Room: both measures past their extreme lines for weeks; sticky once there
    const Json& D = R(w).at("room");
    const double mor = team_morale(w, team), buy = L.buyIn;
    const double lo = num(D, "extremeLow", 20), hi = num(D, "extremeHigh", 80);
    const double outLo = num(D, "outLow", 35), outHi = num(D, "outHigh", 65);
    const int need = static_cast<int>(num(D, "buildWeeks", 6)), hold = static_cast<int>(num(D, "holdWeeks", 3));
    std::string word;
    if (L.atmosphere == "Toxic") {
        L.leaveWeeks = (mor > outLo || buy > outLo) ? L.leaveWeeks + 1 : 0;
        word = L.leaveWeeks >= hold ? "" : "Toxic";
    } else if (L.atmosphere == "Electric") {
        L.leaveWeeks = (mor < outHi || buy < outHi) ? L.leaveWeeks + 1 : 0;
        word = L.leaveWeeks >= hold ? "" : "Electric";
    }
    if (word.empty()) {
        L.leaveWeeks = 0;
        if (mor <= lo && buy <= lo) L.extremeWeeks = std::min(0, L.extremeWeeks) - 1;
        else if (mor >= hi && buy >= hi) L.extremeWeeks = std::max(0, L.extremeWeeks) + 1;
        else L.extremeWeeks = 0;
        if (L.extremeWeeks <= -need) word = "Toxic";
        else if (L.extremeWeeks >= need) word = "Electric";
        else {
            const double mid = 0.5 * (mor + buy);
            word = mid >= num(D, "positive", 58) ? "Positive" : mid <= num(D, "tense", 42) ? "Tense" : "Calm";
        }
    }
    if (word != L.atmosphere) {
        if (word == "Toxic" || word == "Electric") w.log_tx(team, "room_" + std::string(word == "Toxic" ? "toxic" : "electric"), "", "the room turns " + word);
        L.atmosphere = word;
    }
    L.roomHist.push_back(word);
    while (L.roomHist.size() > 5) L.roomHist.erase(L.roomHist.begin());
}

double room_points(const World& w, const std::string& team)
{
    const Json& D = R(w).at("room");
    const std::string& a = w.teams.at(team).locker.atmosphere;
    return a == "Toxic" ? num(D, "toxicPoints", -3.0) : a == "Electric" ? num(D, "electricPoints", 1.0) : 0.0;
}

double room_reason_scale(const World& w, const std::string& team, double size)
{
    if (team.empty() || !w.teams.count(team)) return 1.0;
    const std::string& a = w.teams.at(team).locker.atmosphere;
    if (a == "Toxic" && size < 0) return num(R(w).at("room"), "toxicBad", 2.0);
    if (a == "Electric" && size < 0) return num(R(w).at("room"), "electricBad", 0.5);
    return 1.0;
}

double room_strength(const World& w, const std::string& team)
{
    const double pps = std::max(0.05, w.placeholder.pointsPerStrength);
    return (chemistry_points(w, team) + buy_in_points(w, team) + room_points(w, team)) / pps;
}

} // namespace fmgmt
