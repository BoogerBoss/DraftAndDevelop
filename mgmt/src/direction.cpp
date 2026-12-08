// #80 Team direction (direction.h).
#include "footballmgmt/direction.h"
#include "footballmgmt/hot_seat.h"
#include "footballmgmt/owner.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

const Json& D(const World& w) { return w.dir.cached("ai/direction.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }

int index_of(const std::string& id)
{
    const auto& ids = direction_ids();
    const auto it = std::find(ids.begin(), ids.end(), id);
    return it == ids.end() ? -1 : static_cast<int>(it - ids.begin());
}

const Json* entry(const World& w, const std::string& id)
{
    for (const auto& d : D(w).at("directions"))
        if (d.value("id", std::string()) == id) return &d;
    return nullptr;
}

// the band a score falls in (0 win now .. 4 blow it up)
int band_of(const World& w, double score)
{
    const Json& B = D(w).at("pick").at("bands");
    if (score >= num(B, "winNow", 0.7)) return 0;
    if (score >= num(B, "contending", 0.25)) return 1;
    if (score >= num(B, "retool", -0.2)) return 2;
    if (score >= num(B, "rebuild", -0.7)) return 3;
    return 4;
}

double starters_age(const World& w, const std::string& team)
{
    std::vector<const Player*> ros = w.on_team(team, Status::Roster);
    std::stable_sort(ros.begin(), ros.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    double sum = 0;
    std::size_t n = 0;
    for (; n < ros.size() && n < 22; ++n) sum += ros[n]->age;
    return n ? sum / static_cast<double>(n) : 27.0;
}

bool patient(const World& w, const TeamFile& t)
{
    const Json& P = D(w).at("owner").at("patienceSeasons");
    return P.contains(t.direction) && w.year.season - t.directionSince < P.at(t.direction).get<int>();
}

bool in_list(const Json& list, const std::string& id)
{
    for (const auto& x : list)
        if (x.get<std::string>() == id) return true;
    return false;
}

} // namespace

const std::vector<std::string>& direction_ids()
{
    static const std::vector<std::string> ids = {"win_now", "contending", "retool", "rebuild", "blow_it_up"};
    return ids;
}

std::string direction_label(const World& w, const std::string& id)
{
    const Json* e = entry(w, id);
    return e ? e->value("label", id) : id;
}

bool is_direction(const World& w, const std::string& id) { return entry(w, id) != nullptr; }

std::array<double, 4> direction_weights(const World& w, const std::string& id)
{
    std::array<double, 4> wt{0.25, 0.25, 0.25, 0.25};
    if (const Json* e = entry(w, id))
        for (std::size_t y = 0; y < 4; ++y) wt[y] = e->at("weights")[y].get<double>();
    return wt;
}

DirectionSuggestion suggest_direction(const World& w, const std::string& team, bool deadline)
{
    const Json& P = D(w).at("pick");
    DirectionSuggestion s;
    // strength: the win share its roster's strength projects (0.1-0.9), at the deadline blended with the playoff odds
    const double share = win_share_from_strength(w, strength_seen(w, team, roster_of(w, team)));
    double st = (share - 0.5) / 0.4;
    if (deadline) st = 0.5 * st + 0.5 * (season_outlook(w, team).odds - 0.5) / 0.5;
    // age pushes an old roster toward the extremes (the window is closing either way)
    const double age = starters_age(w, team);
    const double old = std::max(0.0, age - num(P, "ageFrom", 27.0));
    const double agePush = num(P, "agePull", 0.25) * old * (st >= 0 ? 1.0 : -1.0);
    const double lean = num(P, "leanPull", 0.3) * (effective_lean(w, team) - 10.5) / 9.5;
    const int s1 = cap_season(w) + 1;
    const double cap = static_cast<double>(std::max<Money>(1, league_cap(w, s1)));
    const double room = static_cast<double>(next_cap_budget(w, team) - team_cap_used(w, team, s1)) / cap;
    const double capTerm = num(P, "capPull", 1.0) * (room - num(P, "capFrom", 0.08));
    s.score = num(P, "strengthPull", 1.0) * st + agePush + lean + capTerm;
    s.id = direction_ids()[static_cast<std::size_t>(band_of(w, s.score))];
    // the staff's one line
    const std::string roster = st >= 0.6 ? "a roster near the top" : st >= 0.2 ? "a good roster" : st >= -0.2 ? "a middling roster" : st >= -0.6 ? "a weak roster" : "a roster near the bottom";
    const std::string ageW = old >= 1.0 ? ", an old one" : age <= num(P, "ageFrom", 27.0) - 1.5 ? ", a young one" : "";
    const std::string capW = room >= 0.15 ? "; plenty of cap room next season" : room < 0.0 ? "; over next season's cap" : "";
    static const std::map<std::string, std::string> why = {
        {"win_now", "all in while the window's open"}, {"contending", "get better this year without mortgaging the future"},
        {"retool", "get younger and stay competitive"}, {"rebuild", "sell veterans and build around the young core"},
        {"blow_it_up", "sell, cut costs and collect future assets"}};
    s.reason = roster + ageW + capW + ": " + why.at(s.id);
    return s;
}

std::string set_direction(World& w, const std::string& team, const std::string& id, const std::string& by)
{
    if (!w.teams.count(team)) return team + " is not a team";
    if (!is_direction(w, id)) return id + " is not a direction";
    TeamFile& t = w.teams.at(team);
    if (t.direction == id) return "";
    const Json& J = D(w);
    const std::string before = t.direction;
    t.direction = id;
    if (id == "rebuild" || id == "blow_it_up") {
        if (before != "rebuild" && before != "blow_it_up") {
            t.directionSince = w.year.season; // the owner's patience starts
            t.directionPatience = rebuild_patience_share(w, team); // #125 Q6: declared under pressure it buys less (you too)
        }
    } else
        t.directionSince = w.year.season;
    // the media's read: yours is public; an AI team's is usually right
    t.directionRead = id;
    if (by != "you") {
        Rng r = w.rng("direction-read/" + team);
        if (r.chance(num(J, "readError", 0.15))) {
            const int k = index_of(id);
            const int n = static_cast<int>(direction_ids().size());
            const int to = k == 0 ? 1 : k == n - 1 ? n - 2 : (r.chance(0.5) ? k - 1 : k + 1);
            t.directionRead = direction_ids()[static_cast<std::size_t>(to)];
        }
    }
    t.directionHistory.push_back({w.today, id, by});
    const bool first = before.empty();
    // flip-flopping (more than flipsFree changes in a league year) is noticed
    if (!first) {
        if (t.directionChangeSeason != w.year.season) { t.directionChangeSeason = w.year.season; t.directionChanges = 0; }
        ++t.directionChanges;
        ++w.directionChangesMade;
        if (t.directionChanges > num(J, "flipsFree", 1)) {
            ++w.directionFlipFlops;
            owner_add_area(w, team, "goals", num(J, "flipOwner", -4.0), "Changed direction again"); // #15: the plan he agreed to
            for (auto& [k, v] : t.business.sat) v = std::clamp(v + num(J, "flipFans", -3.0), 0.0, 100.0);
            w.log_tx(team, "direction_flip", "", "changed direction again (" + direction_label(w, before) + " to " + direction_label(w, id) + "): no plan");
        }
    }
    w.log_tx(team, "direction", "", (first ? "direction: " : "new direction: ") + direction_label(w, id) + (by == "you" ? "" : " (the media's read: " + direction_label(w, t.directionRead) + ")"));
    if (first) return ""; // a starting direction is nobody's news
    // a declared Rebuild / Blow it up: the fans, the veterans and the young players
    if (const Json& F = J.at("fans").at("declareFans"); F.contains(id) && before != "rebuild" && before != "blow_it_up")
        for (auto& [k, v] : t.business.sat) v = std::clamp(v + F.at(id).get<double>(), 0.0, 100.0);
    if (id == "rebuild" || id == "blow_it_up") {
        const double vetScale = J.at("vetScale").value(id, 1.0);
        for (const Player* p : w.on_team(team, Status::Roster)) {
            if (p->age >= num(J, "vetAge", 28)) add_mood_reason(w, p->id, "direction_vet", direction_label(w, id), vetScale);
            else if (p->age <= num(J, "youngAge", 25)) add_mood_reason(w, p->id, "direction_young", direction_label(w, id));
        }
    }
    return "";
}

std::string direction_read(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    return it == w.teams.end() ? "" : it->second.directionRead;
}

namespace {

void ai_pick(World& w, bool deadline, bool onlyUnset)
{
    if (w.cleanRoom) return; // #62: the clean room keeps every team on Retool
    const Json& P = D(w).at("pick");
    const double hold = num(P, "hold", 0.15);
    struct Pick { std::string team; double score; int band; };
    std::vector<Pick> picks;
    for (const auto& t : w.L.teams) {
        if (t.id == w.userTeam) continue; // yours is yours (your staff only suggest)
        const TeamFile& tf = w.teams.at(t.id);
        if (onlyUnset && !tf.direction.empty()) continue;
        const DirectionSuggestion s = suggest_direction(w, t.id, deadline);
        int band = band_of(w, s.score);
        const int cur = index_of(tf.direction);
        // change only past the band's edge by `hold` (no flip-flopping on a close call)
        if (cur >= 0 && band != cur) {
            const int near = band < cur ? band_of(w, s.score - hold) : band_of(w, s.score + hold);
            if (near == cur) band = cur;
        }
        picks.push_back({t.id, s.score, band});
    }
    // the extremes are rare: at most maxExtreme AI teams on each (the strongest scores keep it, the rest step in)
    const int maxX = static_cast<int>(num(P, "maxExtreme", 3));
    auto cap_extreme = [&](int band, int stepTo, bool high) {
        int have = 0;
        for (const auto& t : w.L.teams)
            if (t.id != w.userTeam && index_of(w.teams.at(t.id).direction) == band &&
                std::none_of(picks.begin(), picks.end(), [&](const Pick& p) { return p.team == t.id; }))
                ++have; // teams not re-picked now keep theirs
        std::vector<Pick*> on;
        for (auto& p : picks)
            if (p.band == band) on.push_back(&p);
        std::stable_sort(on.begin(), on.end(), [&](const Pick* a, const Pick* b) { return high ? a->score > b->score : a->score < b->score; });
        for (std::size_t i = 0; i < on.size(); ++i)
            if (have + static_cast<int>(i) >= maxX) on[i]->band = stepTo;
    };
    cap_extreme(0, 1, true);
    cap_extreme(4, 3, false);
    for (const auto& p : picks) set_direction(w, p.team, direction_ids()[static_cast<std::size_t>(p.band)], deadline ? "ai-deadline" : "ai");
}

} // namespace

void directions_daily(World& w)
{
    ai_pick(w, false, true); // a team without one (the first day)
    const int before = w.tradeData.at("deadline").at("weeksBefore").get<int>();
    if (w.part() == "regular" && w.today == w.year.tradeDeadline - 7 * before) ai_pick(w, true, false); // a fading contender can turn seller
}

void directions_season_review(World& w)
{
    // the review starts a fresh count: a deadline turn and next season's pick aren't flip-flopping
    for (auto& [id, t] : w.teams) t.directionChanges = 0;
    ai_pick(w, false, false);
    for (auto& [id, t] : w.teams) t.directionChanges = 0;
}

double direction_young_bonus(const World& w, const std::string& team, const Player& p)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.direction.empty() || p.age > num(D(w), "youngAge", 25)) return 0;
    return D(w).at("youngBonus").value(it->second.direction, 0.0);
}

double direction_loss_scale(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.direction.empty()) return 1.0;
    const TeamFile& t = it->second;
    const std::string& d = t.direction;
    if ((d == "rebuild" || d == "blow_it_up") && !patient(w, t)) return 1.0; // the patience a rebuild bought has run out
    const double s = D(w).at("owner").at("lossScale").value(d, 1.0);
    // #125 Q6: a rebuild declared at Low counts half, at Very low a quarter
    if (d == "rebuild" || d == "blow_it_up") return 1.0 + (s - 1.0) * std::clamp(t.directionPatience, 0.0, 1.0);
    return s;
}

double direction_fan_shield(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || !patient(w, it->second)) return 1.0;
    return num(D(w).at("fans"), "patienceShield", 0.6);
}

bool direction_seller(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    return it != w.teams.end() && in_list(D(w).at("deadline").at("sellers"), it->second.direction);
}

bool direction_buyer(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    return it != w.teams.end() && in_list(D(w).at("deadline").at("buyers"), it->second.direction);
}

} // namespace fmgmt
