// #7 Promises with conditions (promises.h).
#include "footballmgmt/promises.h"
#include "footballmgmt/seat.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/agents.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/talks.h"

namespace fmgmt {

namespace {

const Json& PV(const World& w) { return w.negotiationData.at("promises"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }
int trait(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}

bool start_like(const std::string& k) { return k == "start" || k == "role" || k == "snap_share" || k == "start_next_season" || k == "start_when"; }

// the base chart slot he starts at ("" = none)
std::string starting_slot(const World& w, const std::string& team, const std::string& id)
{
    const auto& chart = w.teams.at(team).depth.chart;
    for (const char* pk : {"base_off", "base_def", "special"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty() && ids.front() == id) return slot;
    return "";
}

const SeasonLine* line(const World& w, const std::string& id)
{
    const auto it = w.files.find(id);
    return it == w.files.end() ? nullptr : it->second.line_of(w.year.season);
}

void begin_judging(World& w, Promise& p)
{
    p.active = true;
    const SeasonLine* l = line(w, p.playerId);
    p.baseActive = l ? l->gamesActive : 0;
    p.baseStarted = l ? l->gamesStarted : 0;
    p.baseSnaps = l ? l->snaps : 0.0;
}

double recent_grade(const World& w, const std::string& id, int n)
{
    const auto it = w.files.find(id);
    if (it == w.files.end() || it->second.gameGrades.empty()) {
        const Player* p = w.player(id);
        return p ? std::clamp(55.0 + (p->overall - 70.0), 20.0, 95.0) : 50.0; // no games yet: what his level suggests
    }
    const auto& g = it->second.gameGrades;
    double s = 0;
    int k = 0;
    for (auto r = g.rbegin(); r != g.rend() && k < n; ++r, ++k) s += r->second;
    return k ? s / k : 50.0;
}

// what the outcome does (R5): his tie with you, morale, credibility, the reputation pattern, his agent
void outcome(World& w, Promise& p, const std::string& status, double scale = 1.0)
{
    p.status = status;
    p.resolved = true;
    p.kept = status == "kept";
    p.partial = status == "broken" || status == "broken_met" ? scale : 0.0;
    Reputation& rep = w.teams[p.team].reputation;
    const Json& V = PV(w);
    const std::string what = p.kind + (p.measure.empty() ? "" : " (if " + p.measure + ")");
    if (status == "kept") {
        rep.credibility = std::min(100, rep.credibility + static_cast<int>(num(V, "keptGain", 4)));
        rep_event(w, p.team, "keeps_word");
        agent_event(w, p.playerId, p.team, "promise_kept");
        you_reason(w, p.team, p.playerId, "promise_kept");
        w.log_tx(p.team, "promise_kept", p.playerId, what); // (morale: mood_scan_log)
    } else if (status == "broken" || status == "broken_met") {
        const bool met = status == "broken_met";
        // #16 section 7: the old regime's promise, broken in the new regime's first season, costs half
        const double loss = num(V, "brokenLoss", 12) * (met ? num(V, "metMultiplier", 1.5) : 1.0) * scale * inherited_promise_scale(w, p.team, p.madeDay);
        rep.credibility = std::max(0, rep.credibility - static_cast<int>(std::lround(loss)));
        rep_event(w, p.team, "breaks_promises", scale);
        if (scale >= 0.5) agent_event(w, p.playerId, p.team, "promise_broken");
        you_reason(w, p.team, p.playerId, met ? "promise_broken_met" : "promise_broken", "", scale);
        w.teams[p.team].brokenPromises += 3;
        // #15 O2: a broken promise moves the owner's Culture area
        owner_add_area(w, p.team, "culture", w.ownerData.at("areas").at("culture").value("brokenPromise", -3.0) * scale * (met ? 1.5 : 1.0), "Broke a promise");
        if (scale >= 0.999) w.log_tx(p.team, met ? "promise_broken_met" : "promise_broken", p.playerId, what);
        else {
            add_mood_reason(w, p.playerId, "promise_broken", "a promise only partly kept", scale);
            w.log_tx(p.team, "promise_partly_broken", p.playerId, what + " (" + std::to_string(static_cast<int>(std::lround(scale * 100))) + " % of a break)");
        }
    } else if (status == "missed") {
        if (const Player* pl = w.player(p.playerId); pl && trait(w, *pl, "ego") >= num(V, "fellShortEgo", 14)) add_mood_reason(w, p.playerId, "fell_short", "fell short of the target");
        w.log_tx(p.team, "promise_missed", p.playerId, what);
    } else {
        w.log_tx(p.team, "promise_void", p.playerId, what);
    }
}

// a start-like commitment judged over its window: kept, a partial break or a full one (R4, R9)
void judge_window(World& w, Promise& p, bool met)
{
    const SeasonLine* l = line(w, p.playerId);
    const int avail = (l ? l->gamesActive : 0) - p.baseActive;
    if (avail <= 0) { outcome(w, p, "void"); return; } // hurt or gone all window: injuries never decide it
    double rate = 0, need = num(PV(w), "startRate", 0.85);
    if (p.kind == "snap_share") {
        rate = ((l ? l->snaps : 0.0) - p.baseSnaps) / avail;
        need = std::max(0.05, p.share);
    } else {
        rate = static_cast<double>((l ? l->gamesStarted : 0) - p.baseStarted) / avail;
    }
    const double shortfall = std::max(0.0, need - rate) / need;
    const double tol = promise_tolerance(w, p);
    if (shortfall <= tol) { outcome(w, p, "kept"); return; }
    const double full = num(PV(w), "fullBreakShort", 0.25);
    const double scale = std::clamp((shortfall - tol) / std::max(0.01, full - tol), 0.2, 1.0);
    outcome(w, p, met ? "broken_met" : "broken", scale);
}

bool fined_since(const World& w, const std::string& id, int day)
{
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= day; ++it)
        if (it->playerId == id && (it->kind == "conduct_fine" || it->kind == "flagrant_fine")) return true;
    return false;
}

bool offered_since(const World& w, const std::string& team, const std::string& id, int day)
{
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= day; ++it)
        if (it->playerId == id && it->teamId == team && (it->kind == "negotiation" || it->kind == "extension" || it->kind == "extended")) return true;
    return false;
}

} // namespace

double promise_form(const World& w, const std::string& id, int n) { return recent_grade(w, id, n); }

// ------------------------------------------------------------------ making one
std::string make_promise(World& w, const std::string& team, const std::string& id, const PromiseSpec& s)
{
    static const char* kinds[] = {"start", "role", "snap_share", "start_next_season", "start_when", "extension_talks", "extension", "no_trade", "keep_teammate"};
    if (std::find(std::begin(kinds), std::end(kinds), s.commitment) == std::end(kinds)) return "unknown promise " + s.commitment;
    const Player* p = w.player(id);
    if (!p || p->teamId != team) return id + " is not on " + team;
    if (!s.measure.empty() && s.measure != "grade" && s.measure != "conduct") return "conditions use visible measures only (game grades, conduct)";
    if ((s.commitment == "start_when" || s.commitment == "keep_teammate") && !w.player(s.param)) return "who?";
    Promise pr;
    pr.team = team;
    pr.playerId = id;
    pr.kind = s.commitment;
    pr.madeDay = w.today;
    pr.dueSeason = s.dueSeason > 0 ? s.dueSeason : w.year.season + (s.commitment == "start_next_season" ? 1 : 0);
    pr.param = s.param;
    pr.share = s.share;
    pr.measure = s.measure;
    pr.target = s.target;
    pr.windowGames = s.measure.empty() ? 0 : std::max(1, s.windowGames > 0 ? s.windowGames : 4);
    // unconditional start-like promises for this season are judged from now (the next season's from its start)
    if (start_like(pr.kind) && pr.measure.empty() && pr.kind != "start_when" && pr.dueSeason == w.year.season) begin_judging(w, pr);
    w.promises.push_back(pr);
    w.log_tx(team, "promise", id, pr.kind + (pr.measure.empty() ? "" : " if " + pr.measure) + " (by " + std::to_string(pr.dueSeason) + ")");
    return "";
}

// ------------------------------------------------------------------ the week
void record_game_grades(World& w, const std::string& team)
{
    const auto& chart = w.teams.at(team).depth.chart;
    std::map<std::string, double> played; // id -> play share (starter 1, second on a base chart 0.35)
    for (const char* pk : {"base_off", "base_def", "special"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                for (std::size_t d = 0; d < ids.size() && d < 2; ++d) {
                    double& v = played[ids[d]];
                    v = std::max(v, d == 0 ? 1.0 : 0.35);
                }
    const Json& G = PV(w).at("grades");
    for (const auto& [id, share] : played) {
        const Player* p = w.player(id);
        if (!p || p->teamId != team || w.injured(*p) || share < num(G, "minShare", 0.2)) continue;
        Rng r = w.rng("grade/" + id + "/" + std::to_string(w.today));
        const double g = std::clamp(num(G, "mean", 55) + num(G, "perOverall", 1.0) * (p->overall - 70.0) + r.gauss(0.0, num(G, "sd", 9)), 15.0, 99.0);
        auto& v = w.file(id).gameGrades;
        v.push_back({w.today, std::round(g * 10) / 10});
        if (v.size() > 40) v.erase(v.begin());
    }
}

void promises_week(World& w, const std::string& team)
{
    for (auto& pr : w.promises) {
        if (pr.resolved || pr.team != team) continue;
        const Player* p = w.player(pr.playerId);
        if (!p || p->status == Status::Retired || (p->teamId != team && pr.kind != "no_trade")) { outcome(w, pr, "void"); continue; } // he left (a release isn't a trade)
        if (pr.dueSeason < w.year.season) continue; // (closed at season end)
        if (start_like(pr.kind) && pr.measure.empty() && !pr.active && pr.kind != "start_when" && pr.dueSeason == w.year.season) begin_judging(w, pr);
        // the condition (only visible measures)
        if (pr.status == "open" && !pr.measure.empty() && pr.dueSeason == w.year.season) {
            const auto& g = w.file(pr.playerId).gameGrades;
            if (w.injured(*p)) ++pr.hurtGames;
            else if (pr.measure == "grade" && !g.empty() && g.back().first == w.today) { ++pr.condGames; pr.condSum += g.back().second; }
            else if (pr.measure == "conduct") ++pr.condGames;
            if (pr.measure == "conduct" && fined_since(w, pr.playerId, pr.madeDay)) { outcome(w, pr, "missed"); continue; }
            if (pr.condGames >= pr.windowGames) {
                if (pr.measure == "conduct" || pr.condSum / pr.condGames >= pr.target) {
                    pr.status = "met";
                    pr.metDay = w.today;
                    pr.deliverBy = pr.kind == "extension_talks" ? w.today + static_cast<int>(num(PV(w), "talksDays", 21)) : start_like(pr.kind) ? w.today + 8 : w.year.day_of("season_end");
                    if (start_like(pr.kind) && pr.kind != "start_when") begin_judging(w, pr);
                    w.log_tx(team, "promise_met", pr.playerId, pr.kind + ": he met the condition");
                } else
                    outcome(w, pr, "missed");
                continue;
            }
            if (pr.condGames + pr.hurtGames >= 2 * pr.windowGames) { outcome(w, pr, pr.condGames == 0 ? "void" : "missed"); continue; } // the window can stretch to double
            add_mood_reason(w, pr.playerId, "promise_open", "promised a chance");
            continue;
        }
        // start when X leaves: active once he's gone
        if (pr.kind == "start_when" && !pr.active) {
            const Player* x = w.player(pr.param);
            if (!x || x->teamId != team) begin_judging(w, pr);
        }
        // keep a teammate: broken when you let him go
        if (pr.kind == "keep_teammate") {
            const Player* x = w.player(pr.param);
            if (!x || x->status == Status::Retired) { outcome(w, pr, "void"); continue; }
            if (x->teamId != team) { outcome(w, pr, pr.status == "met" ? "broken_met" : "broken"); continue; }
        }
        // met: deliver on time (start-like: he starts the next game he's healthy for)
        if (pr.status == "met" && pr.deliverBy >= 0 && w.today > pr.deliverBy) {
            if (start_like(pr.kind) && !w.injured(*p) && starting_slot(w, team, pr.playerId).empty()) { outcome(w, pr, "broken_met"); continue; }
            if (pr.kind == "extension_talks") {
                outcome(w, pr, offered_since(w, team, pr.playerId, pr.metDay) ? "kept" : "broken_met");
                continue;
            }
            pr.deliverBy = -1; // delivered: the window judges the rest
        }
        if (pr.status == "open" && pr.measure.empty() && pr.kind == "extension_talks" && offered_since(w, team, pr.playerId, pr.madeDay)) { outcome(w, pr, "kept"); continue; }
        if (pr.status == "open" && pr.kind == "extension") {
            const auto c = w.contracts.find(pr.playerId);
            if (c != w.contracts.end() && c->second.teamId == team && c->second.last_real_season() > pr.dueSeason) { outcome(w, pr, "kept"); continue; } // keeping it early pays at once
        }
        if (!pr.resolved && (pr.status == "open" || pr.status == "met")) add_mood_reason(w, pr.playerId, "promise_open", "promised: " + pr.kind);
    }
}

// season end: every promise due this season is judged (the old resolve_promises)
void resolve_promises(World& w)
{
    const int s = w.year.season;
    // AI teams (and a delegated GM) keep their extension-talks promises: they open talks before the deadline
    for (std::size_t k = 0; k < w.promises.size(); ++k) {
        Promise pr = w.promises[k];
        if (pr.resolved || pr.dueSeason > s || pr.kind != "extension_talks" || pr.team == w.userTeam) continue;
        if (offered_since(w, pr.team, pr.playerId, pr.madeDay)) continue;
        const Player* p = w.player(pr.playerId);
        if (!p || p->teamId != pr.team) continue;
        w.log_tx(pr.team, "negotiation", pr.playerId, "extension talks, as promised");
        ai_extend(w, pr.team, pr.playerId, 3, static_cast<Money>(static_cast<double>(market_apy(w, *p, s + 1)) * 1.05));
    }
    for (auto& pr : w.promises) {
        if (pr.resolved || pr.dueSeason > s) continue;
        const Player* p = w.player(pr.playerId);
        const bool met = pr.status == "met";
        if (!pr.measure.empty() && pr.status == "open") { outcome(w, pr, pr.condGames == 0 ? "void" : "missed"); continue; } // never met in the season
        if (start_like(pr.kind)) {
            if (!pr.active) {
                if (pr.kind == "start_when") outcome(w, pr, "void"); // he never left
                else if (!p || p->teamId != pr.team) outcome(w, pr, "void");
                else { begin_judging(w, pr); pr.baseActive = pr.baseStarted = 0; pr.baseSnaps = 0; judge_window(w, pr, met); } // (made before the season: the whole season)
            } else
                judge_window(w, pr, met);
        } else if (pr.kind == "no_trade") {
            const bool kept = !p || p->teamId == pr.team || w.files.at(pr.playerId).lastTeam == pr.team; // released is not a trade
            outcome(w, pr, kept ? "kept" : met ? "broken_met" : "broken");
        } else if (pr.kind == "extension") {
            const auto c = w.contracts.find(pr.playerId);
            const bool kept = !p || (c != w.contracts.end() && c->second.teamId == pr.team && c->second.last_real_season() > s);
            outcome(w, pr, kept ? "kept" : met ? "broken_met" : "broken");
        } else if (pr.kind == "extension_talks") {
            outcome(w, pr, offered_since(w, pr.team, pr.playerId, pr.madeDay) ? "kept" : met ? "broken_met" : "broken");
        } else if (pr.kind == "keep_teammate") {
            outcome(w, pr, "kept");
        }
    }
}

void promise_traded(World& w, const std::string& from, const std::string& id)
{
    for (auto& pr : w.promises)
        if (!pr.resolved && pr.team == from && pr.playerId == id) outcome(w, pr, pr.kind == "no_trade" ? (pr.status == "met" ? "broken_met" : "broken") : "void");
}

// ------------------------------------------------------------------ the depth chart and the warning
bool promised_start(const World& w, const std::string& team, const std::string& id)
{
    for (const auto& pr : w.promises)
        if (!pr.resolved && pr.team == team && pr.playerId == id && pr.active && pr.dueSeason == w.year.season && (pr.kind == "start" || pr.kind == "role" || pr.kind == "start_next_season" || pr.kind == "start_when"))
            return true;
    return false;
}

std::string promise_warning(const World& w, const std::string& team, const std::string& id)
{
    for (const auto& pr : w.promises)
        if (!pr.resolved && pr.team == team && pr.playerId == id && pr.active && start_like(pr.kind)) {
            const Player* p = w.player(id);
            const int loss = static_cast<int>(std::lround(num(PV(w), "brokenLoss", 12) * (pr.status == "met" ? num(PV(w), "metMultiplier", 1.5) : 1.0)));
            return "Benching " + (p ? p->name() : id) + " counts against your promise to him (credibility -" + std::to_string(loss) + " if it breaks). Bench anyway?";
        }
    return "";
}

// ------------------------------------------------------------------ worth in talks
double promise_belief(const World& w, const std::string& team, const std::string& id, const PromiseSpec& s)
{
    const Json& B = PV(w).at("belief");
    const Player* p = w.player(id);
    double b = 1.0;
    if (s.measure == "grade" && p) {
        b = 0.5 + (recent_grade(w, id, 4) - s.target) / num(B, "gradeSpread", 20);
        b *= 1.0 + num(B, "ego", 0.03) * (trait(w, *p, "ego") - 10); // egos overrate themselves
    } else if (s.measure == "conduct" && p)
        b = 0.6 + 0.03 * (trait(w, *p, "professionalism") - 10);
    // R6: belief falls as you promise more (the same job, and the team's open total)
    int same = 0, open = 0;
    for (const auto& pr : w.promises) {
        if (pr.resolved || pr.team != team) continue;
        ++open;
        if (start_like(s.commitment) && start_like(pr.kind) && pr.playerId != id)
            if (const Player* q = w.player(pr.playerId); q && p && q->group == p->group) ++same;
    }
    b /= 1.0 + num(B, "sameJob", 0.5) * same;
    b *= std::max(num(B, "crowdFloor", 0.4), 1.0 - num(B, "perOpen", 0.04) * std::max(0, open - static_cast<int>(num(B, "freeOpen", 6))));
    return std::clamp(b, 0.1, 1.0);
}

double promise_value(const World& w, const std::string& team, const std::string& id, const PromiseSpec& s)
{
    const Json& base = PV(w).contains("base") ? PV(w).at("base") : PV(w);
    if (!base.contains(s.commitment)) return 0;
    return base.at(s.commitment).get<double>() * credibility(w, team) / 100.0 * promise_belief(w, team, id, s);
}

// ------------------------------------------------------------------ words
double promise_tolerance(const World& w, const Promise& p)
{
    const Json& T = PV(w).at("tolerance");
    const Player* pl = w.player(p.playerId);
    if (!pl) return num(T, "base", 0.05);
    double t = num(T, "base", 0.05);
    const std::string lvl = morale_level(w, p.playerId).at("id").get<std::string>();
    if (T.contains("morale") && T.at("morale").contains(lvl)) t += T.at("morale").at(lvl).get<double>();
    t += num(T, "professionalism", 0.004) * (trait(w, *pl, "professionalism") - 10) + num(T, "loyalty", 0.004) * (trait(w, *pl, "loyalty") - 10) -
         num(T, "ego", 0.005) * (trait(w, *pl, "ego") - 10);
    // winning (and he values it)
    int wins = 0, games = 0;
    for (const auto& r : w.season.results)
        if (r.home == p.team || r.away == p.team) {
            ++games;
            wins += (r.home == p.team ? r.homeScore > r.awayScore : r.awayScore > r.homeScore);
        }
    if (games >= 4 && wins * 2 > games) t += num(T, "winning", 0.03) * preference_importance(*pl, "winning") / 20.0;
    if (const auto c = w.contracts.find(p.playerId); c != w.contracts.end() && !c->second.years.empty() && c->second.years.back().season == w.year.season) t -= num(T, "contractYear", 0.03);
    if (p.status == "met") t -= num(T, "met", 0.03);
    if (told_first(w, p.team, p.playerId)) t += num(T, "toldFirst", 0.05); // #88: you told him first
    return std::clamp(t, 0.0, 0.2);
}

std::string promise_status_word(const World& w, const Promise& p)
{
    if (p.status == "kept") return "Kept";
    if (p.status == "broken") return p.partial < 0.999 ? "Partly broken" : "Broken";
    if (p.status == "broken_met") return "Broken after he met it";
    if (p.status == "missed") return "Missed";
    if (p.status == "void") return "Void";
    if (p.status == "met") return p.deliverBy >= 0 ? "Met - deliver by " + iso_date(p.deliverBy) : "Met";
    if (!p.measure.empty() && p.measure == "grade" && p.condGames > 0) return p.condSum / p.condGames >= p.target ? "On track" : "Behind";
    if (p.active && start_like(p.kind)) {
        const SeasonLine* l = line(w, p.playerId);
        const int avail = (l ? l->gamesActive : 0) - p.baseActive;
        if (avail <= 0) return "On track";
        const double rate = static_cast<double>((l ? l->gamesStarted : 0) - p.baseStarted) / avail;
        if (rate >= num(PV(w), "startRate", 0.85)) return "On track";
        return promise_tolerance(w, p) >= 0.08 ? "Behind, but he's fine with it" : "Behind, and he'll take it badly";
    }
    return "On track";
}

std::string promise_progress(const World& w, const Promise& p)
{
    char buf[160];
    if (p.measure == "grade") {
        std::snprintf(buf, sizeof buf, "avg grade %.1f over %d of %d games (target %.0f)", p.condGames ? p.condSum / p.condGames : 0.0, p.condGames, p.windowGames, p.target);
        return buf;
    }
    if (p.measure == "conduct") {
        std::snprintf(buf, sizeof buf, "%d of %d weeks without a fine", p.condGames, p.windowGames);
        return buf;
    }
    if (p.active && start_like(p.kind)) {
        const SeasonLine* l = line(w, p.playerId);
        const int avail = (l ? l->gamesActive : 0) - p.baseActive, st = (l ? l->gamesStarted : 0) - p.baseStarted;
        if (p.kind == "snap_share") std::snprintf(buf, sizeof buf, "%.0f %% of snaps over %d games (promised %.0f %%)", avail > 0 ? 100.0 * ((l ? l->snaps : 0.0) - p.baseSnaps) / avail : 0.0, avail, 100 * p.share);
        else std::snprintf(buf, sizeof buf, "started %d of %d games he was available for", st, avail);
        return buf;
    }
    return "";
}

} // namespace fmgmt
