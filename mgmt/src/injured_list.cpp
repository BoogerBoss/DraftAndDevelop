// #82 Injured-list choices (injured_list.h).
#include "footballmgmt/injured_list.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

namespace {

const Json& IL(const World& w) { return w.dir.cached("health/injured_list.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }

int window_days(const World& w) { return std::max(1, w.rules.roster.injuredReservePracticeWindowDays); }

bool playoffs(const World& w) { return w.part() == "playoffs"; }

int healthy_at(World& w, const std::string& team, const std::string& group)
{
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) n += p->group == group && !w.injured(*p);
    return n;
}

// a roster spot for a returning player: cut the team's weakest at his group if he's worth more
bool make_room(World& w, const std::string& team, const Player& p, const char* why)
{
    if (w.count(team, Status::Roster) < w.rules.roster.rosterSize) return true;
    Player* c = cut_candidate(w, team, p.group, true); // never the hurt (Rob 2026-12-08)
    if (!c || w.value(*c, team) >= w.value(p, team)) return false;
    return release_player(w, team, c->id, why).empty();
}

} // namespace

double doctor_expected(const PlayerFile& f)
{
    if (f.injuryGames <= 0) return 0;
    if (f.injuryHi <= 0) return f.injuryGames;
    return 0.5 * (f.injuryLo + f.injuryHi);
}

double ready_in_window(const World& w, const PlayerFile& f)
{
    if (f.injuryGames <= 0) return 1.0;
    const double games = window_days(w) / 7.0;
    if (f.injuryHi <= 0) return f.injuryGames <= games ? 1.0 : 0.0;
    const double lo = std::floor(f.injuryLo), hi = std::ceil(f.injuryHi);
    return std::clamp((std::floor(games) - lo + 1.0) / (hi - lo + 1.0), 0.0, 1.0);
}

int returns_left(const World& w, const std::string& team)
{
    const TeamFile& t = w.teams.at(team);
    return playoffs(w) ? w.rules.roster.injuredReservePlayoffReturns - t.irPlayoffReturnsUsed : w.rules.roster.injuredReserveReturns - t.irReturnsUsed;
}

IrAdvice ir_advice(const World& w, const std::string& team, const std::string& playerId)
{
    IrAdvice a;
    a.playerId = playerId;
    const auto it = w.files.find(playerId);
    if (it == w.files.end()) return a;
    const PlayerFile& f = it->second;
    a.lo = f.injuryLo;
    a.hi = f.injuryHi > 0 ? f.injuryHi : f.injuryGames;
    a.expected = doctor_expected(f);
    const int minG = w.rules.roster.injuredReserveMinGames;
    a.canGoOnIr = a.expected >= minG;
    a.suggest = a.canGoOnIr && a.expected >= w.policy.irWhenOutGames ? "ir" : "active";
    a.returnsLeft = returns_left(w, team);
    const int total = playoffs(w) ? w.rules.roster.injuredReservePlayoffReturns : w.rules.roster.injuredReserveReturns;
    a.cost = a.canGoOnIr ? "IR frees his spot for at least " + std::to_string(minG) + " games and uses a return designation if he's back this season; " +
                               std::to_string(a.returnsLeft) + " of " + std::to_string(total) + " left"
                         : "not hurt long enough for IR (the doctor expects " + std::to_string(static_cast<int>(std::lround(a.expected))) + " games)";
    return a;
}

std::string designate_for_return(World& w, const std::string& team, const std::string& playerId)
{
    Player* p = w.player(playerId);
    if (!p || p->teamId != team || p->status != Status::Reserve) return playerId + " is not on " + team + "'s reserve lists";
    PlayerFile& f = w.file(playerId);
    if (f.reserve != Reserve::IR) return p->name() + " is not on IR";
    if (f.irSeasonOver || !f.irDesignatedForReturn) return p->name() + " is out for the season";
    if (f.practiceWindowOpenedDay >= 0) return p->name() + "'s practice window is already open";
    if (w.today < f.irEarliestReturnDay) return p->name() + " can't be designated before " + date_label(f.irEarliestReturnDay);
    if (returns_left(w, team) <= 0) return team + " has no return designations left";
    if (f.irDesignations + 1 > w.rules.roster.injuredReserveReturnsPerPlayer) return p->name() + " has returned from IR the maximum times this season";
    TeamFile& t = w.teams[team];
    (playoffs(w) ? t.irPlayoffReturnsUsed : t.irReturnsUsed)++;
    f.irDesignations++;
    f.practiceWindowOpenedDay = w.today;
    ++w.irDesignationsMade;
    w.log_tx(team, "designated_to_return", playerId, "practice window opens (" + std::to_string(window_days(w)) + " days)");
    return "";
}

WindowState window_state(const World& w, const std::string& playerId)
{
    WindowState s;
    const auto it = w.files.find(playerId);
    if (it == w.files.end()) return s;
    const PlayerFile& f = it->second;
    s.length = window_days(w);
    s.open = f.reserve == Reserve::IR && f.practiceWindowOpenedDay >= 0;
    if (s.open) s.day = w.today - f.practiceWindowOpenedDay + 1;
    s.readyOdds = ready_in_window(w, f);
    if (s.open && f.injuryGames > 0) { // what's left of the window
        const double left = std::max(0, s.length - s.day + 1) / 7.0;
        const double lo = std::floor(f.injuryLo), hi = std::ceil(std::max(f.injuryHi, static_cast<double>(f.injuryGames)));
        s.readyOdds = std::clamp((std::floor(left) - lo + 1.0) / (hi - lo + 1.0), 0.0, 1.0);
    }
    s.readyWord = label_for(w, "likelihood", s.readyOdds, "0-1");
    return s;
}

std::string designation_warning(const World& w, const std::string& team)
{
    if (playoffs(w) || w.year.weekGames.empty()) return "";
    const int wk = w.current_week();
    if (wk <= 0) return "";
    const int total = w.rules.roster.injuredReserveReturns;
    const double used = static_cast<double>(w.teams.at(team).irReturnsUsed) / std::max(1, total);
    const double season = static_cast<double>(wk) / static_cast<double>(w.year.weekGames.size());
    if (used > season + num(IL(w), "warnAhead", 0.25) && total - w.teams.at(team).irReturnsUsed <= num(IL(w), "warnWhenLeft", 5))
        return "Return designations are going fast: " + std::to_string(total - w.teams.at(team).irReturnsUsed) + " of " + std::to_string(total) +
               " left in week " + std::to_string(wk);
    return "";
}

std::string camp_list_for(const World& w, const std::string& team, const Player& p)
{
    if (p.teamId != team) return "";
    const auto it = w.files.find(p.id);
    if (it == w.files.end() || it->second.injuryGames <= 0) return "";
    const PlayerFile& f = it->second;
    // hurt since before camp (or on its first day, a college injury carried in)
    if (f.injuryDay < 0 || f.injuryDay > w.year.day_of("camp")) return "";
    return f.injuryCollege ? "NFI" : "PUP";
}

void ai_cutdown_reserve(World& w, const std::string& team)
{
    const int minIr = w.rules.roster.injuredReserveMinGames;
    for (Player* p : w.on_team(team, Status::Roster)) {
        const PlayerFile& f = w.files.at(p->id);
        if (f.injuryGames <= 0) continue;
        const double exp = doctor_expected(f);
        // A3: a camp list keeps him off the 53 and costs no return designation
        const std::string camp = camp_list_for(w, team, *p);
        const int campMin = camp == "NFI" ? w.rules.roster.nfiMinGames : w.rules.roster.pupMinGames;
        if (!camp.empty() && exp >= campMin) {
            if (place_on_reserve(w, team, p->id, camp == "NFI" ? Reserve::NFI : Reserve::PUP).empty()) ++w.campListPlacements;
            continue;
        }
        // long injuries: IR now (season over unless one of the cut-down return designations)
        if (exp >= std::max<double>(minIr, w.policy.irWhenOutGames))
            place_on_reserve(w, team, p->id, Reserve::IR, exp <= num(IL(w), "cutdownBackWithin", 8) && w.teams[team].cutdownDesignationsUsed < w.rules.roster.cutdownReturnDesignations);
    }
}

std::string place_on_ir_now(World& w, const std::string& team, const std::string& playerId)
{
    const Player* p = w.player(playerId);
    if (!p || p->teamId != team || p->status != Status::Roster) return playerId + " isn't on the 53";
    const PlayerFile& f = w.files.at(playerId);
    if (f.injuryGames <= 0) return p->name() + " is healthy now";
    const int wk = w.current_week();
    const int remaining = wk == 0 ? 0 : static_cast<int>(w.year.weekGames.size()) - wk + 1;
    const bool back = doctor_expected(f) < remaining && returns_left(w, team) > 0;
    const std::string e = place_on_reserve(w, team, playerId, Reserve::IR, back);
    if (e.empty()) ++w.irPlacedInSeason;
    return e;
}

void injured_list_daily(World& w, const std::string& team, int remainingGames)
{
    const Json& S = IL(w);
    const int minIr = w.rules.roster.injuredReserveMinGames;
    // A2: a practice window that ran out without an activation: he stays on IR for the season (any team, yours too)
    for (Player* p : w.on_team(team, Status::Reserve)) {
        PlayerFile& f = w.file(p->id);
        if (f.reserve != Reserve::IR || f.practiceWindowOpenedDay < 0 || w.today < f.practiceWindowOpenedDay + window_days(w)) continue;
        f.practiceWindowOpenedDay = -1;
        f.irSeasonOver = true;
        f.irDesignatedForReturn = false;
        ++w.irWindowsExpired;
        w.log_tx(team, "window_expired", p->id, "practice window ran out: on IR for the season");
    }
    // A1: IR or keep active, by the doctor's read; a short group frees the spot sooner
    for (Player* p : w.on_team(team, Status::Roster)) {
        const PlayerFile& f = w.files.at(p->id);
        if (f.injuryGames <= 0) continue;
        const double exp = doctor_expected(f);
        if (exp < minIr) continue;
        const int minN = w.policy.minimumByGroup.count(p->group) ? w.policy.minimumByGroup.at(p->group) : 0;
        const bool shortThere = healthy_at(w, team, p->group) < minN;
        if (exp >= w.policy.irWhenOutGames || shortThere) {
            if (w.coverGate && w.coverGate(w, CoverMove{"ir", team, p->id, p->group, {}})) continue; // your call (a to-do)
            const bool back = exp < remainingGames && returns_left(w, team) > 0;
            if (place_on_reserve(w, team, p->id, Reserve::IR, back).empty()) ++w.irPlacedInSeason;
        }
    }
    // A2: designate when the doctor rates him ready inside the window, keeping returns back for later in the season;
    // activate him once he's healthy inside it; A3: camp lists come off once he's healthy and past the minimum
    const int wk = w.current_week();
    const int keepBack = wk > 0 && wk < static_cast<int>(num(S, "keepBackUntilWeek", 12)) ? static_cast<int>(num(S, "keepBack", 1)) : 0;
    // The staff pop-up (Rob 2026-12-12): yours, each is asked first. Left alone, a window isn't opened and a man isn't
    // activated (the NFL default: a window that runs out leaves him on IR for the season).
    const bool held = staff_hold(w, team, "injured_list");
    const bool full = w.count(team, Status::Roster) >= w.rules.roster.rosterSize; // (make_room would release one)
    for (Player* p : w.on_team(team, Status::Reserve)) {
        PlayerFile& f = w.file(p->id);
        const std::string who = p->position + " " + p->name();
        if (f.reserve == Reserve::IR) {
            if (f.practiceWindowOpenedDay < 0) {
                if (f.irSeasonOver || !f.irDesignatedForReturn || w.today < f.irEarliestReturnDay) continue;
                if (ready_in_window(w, f) < num(S, "aiDesignateOdds", 0.6) || returns_left(w, team) <= keepBack) continue;
                if (held) { staff_ask(w, team, "injured_list", "open " + who + "'s practice window (an IR return)"); continue; }
                designate_for_return(w, team, p->id);
                continue;
            }
            if (f.injuryGames > 0) continue;
            if (held) { staff_ask(w, team, "injured_list", "activate " + who + " from IR" + (full ? " (releasing a player to make room)" : "")); continue; }
            if (!make_room(w, team, *p, "made room for an IR return")) continue;
            activate_from_reserve(w, team, p->id);
        } else if (f.reserve == Reserve::PUP || f.reserve == Reserve::NFI) {
            if (f.injuryGames > 0 || w.today < f.irEarliestReturnDay) continue;
            if (held) { staff_ask(w, team, "injured_list", "activate " + who + " from " + (f.reserve == Reserve::PUP ? "PUP" : "NFI") + (full ? " (releasing a player to make room)" : "")); continue; }
            if (!make_room(w, team, *p, "made room for a camp-list return")) continue;
            activate_from_reserve(w, team, p->id);
        }
    }
}

} // namespace fmgmt
