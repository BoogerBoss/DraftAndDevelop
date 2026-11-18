#include "footballmgmt/culture.h"
#include "footballmgmt/business.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"

namespace fmgmt {

namespace {

const Json& C(const World& w) { return w.cultureData; }

double trait_of(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

double prof_factor(const World& w, const Player& p, double lowProf)
{
    const double prof = trait_of(w, p, "professionalism");
    return 1.0 + (prof < 10 ? lowProf * (10 - prof) : 0.0);
}

double win_share(const World& w, const std::string& team)
{
    int g = 0;
    double won = 0;
    for (const auto& r : w.season.results) {
        if (r.home != team && r.away != team) continue;
        ++g;
        const int m = r.home == team ? r.homeScore : r.awayScore, o = r.home == team ? r.awayScore : r.homeScore;
        won += m > o ? 1.0 : m == o ? 0.5 : 0.0;
    }
    if (g == 0) return w.history.empty() ? 0.5 : w.history.back().standings.of(team).pct();
    return won / g;
}

std::string pair_key(const std::string& a, const std::string& b) { return a < b ? a + "|" + b : b + "|" + a; }

void bump(World& w, const std::string& a, const std::string& b, double by)
{
    if (a == b || a.empty() || b.empty()) return;
    double& v = w.rivalries[pair_key(a, b)];
    v = std::min(100.0, v + by);
}

} // namespace

// ------------------------------------------------------------------ discipline

void conduct_week(World& w, const std::string& team)
{
    const Json& K = C(w).at("conduct");
    Rng r = w.rng("conduct/" + team);
    const bool strict = trait_add(w, team, "discipline") > 0;
    for (Player* p : w.on_team(team, Status::Roster)) {
        if (!r.chance(K.value("perWeek", 0.003) * prof_factor(w, *p, K.value("lowProf", 0.35)))) continue;
        std::vector<std::string> kinds;
        std::vector<double> fines;
        for (auto it = K.at("kinds").begin(); it != K.at("kinds").end(); ++it) { kinds.push_back(it.key()); fines.push_back(it.value().get<double>()); }
        const std::size_t k = static_cast<std::size_t>(r.below(static_cast<int>(kinds.size())));
        const double fine = fines[k] * (strict ? K.value("strictMult", 1.5) : 1.0);
        w.log_tx(team, "conduct_fine", p->id, kinds[k] + ": fined $" + std::to_string(static_cast<long long>(fine)));
        // a strict coach irritates high-ego players more
        add_mood_reason(w, p->id, "fined", kinds[k], strict && trait_of(w, *p, "ego") >= 14 ? 1.5 : 1.0);
        w.teams.at(team).incidentsThisSeason++;
    }
}

void league_discipline_week(World& w, const std::string& team)
{
    const Json& L = C(w).at("league");
    if (!L.value("enabled", true)) return;
    Rng r = w.rng("league-discipline/" + team);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        if (!f.pendingIncident.empty()) continue;
        const double pf = prof_factor(w, *p, L.value("lowProf", 0.3));
        std::string kind;
        if (r.chance(L.value("conductPerWeek", 0.00025) * pf)) kind = "conduct";
        else if (r.chance(L.value("recreationalPerWeek", 0.0004) * pf)) kind = "recreational";
        else if (r.chance(L.value("pedPerWeek", 0.00015) * pf)) kind = "ped";
        if (kind.empty()) continue;
        f.pendingIncident = kind;
        f.rulingDay = w.today + L.value("investigationDays", 14);
        w.log_tx(team, "league_incident", p->id, kind == "conduct" ? "a minor arrest: the league investigates" : kind == "ped" ? "a failed test (performance-enhancing): the league investigates" : "a failed test (recreational): the league investigates");
        w.teams.at(team).incidentsThisSeason++;
    }
}

void league_discipline_daily(World& w)
{
    const Json& L = C(w).at("league");
    for (auto& [id, f] : w.files) {
        if (f.pendingIncident.empty() || w.today < f.rulingDay) continue;
        Player* p = w.player(id);
        const std::string kind = f.pendingIncident;
        f.pendingIncident.clear();
        f.rulingDay = -1;
        if (!p) continue;
        Rng r = w.rng("ruling/" + id);
        int games = 0;
        std::string detail;
        if (kind == "conduct") games = r.range(L.at("conductGames")[0].get<int>(), L.at("conductGames")[1].get<int>());
        else if (kind == "ped") {
            const auto& ladder = L.at("pedLadder");
            games = ladder[static_cast<std::size_t>(std::min<int>(f.pedOffences, static_cast<int>(ladder.size()) - 1))].get<int>();
            f.pedOffences++;
        } else detail = "treatment programme and a $" + std::to_string(static_cast<long long>(L.value("recreationalFine", 50000.0))) + " fine";
        if (games > 0 && r.chance(L.value("appealChance", 0.3))) games = std::max(0, games - L.value("appealCut", 1));
        if (games > 0) {
            f.suspendedGames = games;
            detail = std::to_string(games) + "-game suspension";
            add_mood_reason(w, id, "suspended", detail);
        }
        w.log_tx(p->teamId, "league_ruling", id, kind + ": " + detail);
    }
}

void flagrant_fouls(World& w, const std::string& team)
{
    const Json& L = C(w).at("league");
    Rng r = w.rng("flagrant/" + team);
    if (!r.chance(L.value("flagrantPerGame", 0.25))) return;
    auto roster = w.on_team(team, Status::Roster);
    if (roster.empty()) return;
    std::vector<double> wts;
    for (const Player* p : roster) wts.push_back(std::max(0.1, 20.0 - trait_of(w, *p, "professionalism")));
    Player* p = roster[static_cast<std::size_t>(r.weighted(wts))];
    PlayerFile& f = w.file(p->id);
    const double fine = L.value("flagrantFine", 15000.0) * std::pow(2.0, f.flagrants);
    f.flagrants++;
    w.log_tx(team, "flagrant_fine", p->id, "league fine $" + std::to_string(static_cast<long long>(fine)) + (f.flagrants > 1 ? " (repeat: doubled)" : ""));
}

// ------------------------------------------------------------------ meetings

void camp_opening_meetings(World& w)
{
    const Json& M = C(w).at("meetings");
    for (const auto& t : w.L.teams) {
        const double ws = w.history.empty() ? 0.5 : w.history.back().standings.of(t.id).pct();
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        std::string tone = "earn_your_spot";
        if (ws >= M.value("contenderWinShare", 0.6) || ph.get("win_now") >= 15) tone = "championship_or_bust";
        else if (ws <= M.value("rebuildWinShare", 0.4) && ph.get("win_now") <= 9) tone = "development_year";
        w.teams.at(t.id).campTone = tone;
        w.log_tx(t.id, "meeting", "", "camp opening: \"" + M.at("camp").at(tone).value("label", tone) + "\"");
    }
}

double tone_mult(const World& w, const std::string& team, bool win)
{
    const auto& tone = w.teams.at(team).campTone;
    if (tone.empty() || !C(w).at("meetings").at("camp").contains(tone)) return 1.0;
    return C(w).at("meetings").at("camp").at(tone).value(win ? "winMult" : "lossMult", 1.0);
}

void post_game_meeting(World& w, const std::string& team)
{
    const Json& M = C(w).at("meetings");
    const GameResult* last = nullptr;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) last = &g;
    if (!last) return;
    const bool won = (last->home == team ? last->homeScore : last->awayScore) > (last->home == team ? last->awayScore : last->homeScore);
    for (Player* p : w.on_team(team, Status::Roster)) {
        if (won) add_mood_reason(w, p->id, "meeting", "praised after a win", M.value("praise", 0.6));
        else if (trait_of(w, *p, "ego") >= M.value("callOutEgo", 14)) add_mood_reason(w, p->id, "called_out", "effort called out after a loss", M.value("callOut", 0.8));
        else if (trait_of(w, *p, "professionalism") >= M.value("callOutProfessional", 14)) add_mood_reason(w, p->id, "meeting", "took the call-out well", M.value("callOut", 0.8) * 0.5);
    }
}

void exit_interviews(World& w)
{
    for (const auto& t : w.L.teams) {
        const auto& caps = w.teams.at(t.id).locker.captains;
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            const std::string lvl = morale_level(w, p->id).at("id").get<std::string>();
            const bool captain = std::count(caps.begin(), caps.end(), p->id) > 0;
            if (!captain && lvl != "unsettled" && lvl != "unhappy" && lvl != "checked_out") continue;
            std::string ask = "no requests";
            for (const auto& r : w.files.at(p->id).mood) {
                if (reason_now(w, r) >= 0) continue;
                if (r.kind == "benched") ask = "wants a bigger role next year";
                else if (r.kind == "underpaid") ask = "wants a new contract";
            }
            if (lvl == "checked_out") ask = "wants out";
            w.log_tx(t.id, "exit_interview", p->id, (captain ? "captain: " : "") + ask);
            add_mood_reason(w, p->id, "exit_interview", ask);
        }
    }
}

// ------------------------------------------------------------------ approval

std::string approval_label(const World& w, double v)
{
    for (const auto& l : C(w).at("approval").at("labels"))
        if (v >= l.at("min").get<double>()) return l.at("label").get<std::string>();
    return "Very low";
}

std::string approval_trend(const World& w, const std::string& team, const std::string& group)
{
    const auto& tf = w.teams.at(team);
    auto a = tf.approval.find(group), b = tf.approvalWeekAgo.find(group);
    if (a == tf.approval.end() || b == tf.approvalWeekAgo.end()) return "steady";
    const double d = a->second - b->second, dead = C(w).at("approval").value("trendDeadband", 1.5);
    return d > dead ? "up" : d < -dead ? "down" : "steady";
}

void approval_week(World& w, const std::string& team)
{
    TeamFile& tf = w.teams.at(team);
    const Json& A = C(w).at("approval");
    const double pace = A.value("pace", 0.15);
    const double ws = win_share(w, team);
    const double expected = w.history.empty() ? 0.5 : std::clamp(w.history.back().standings.of(team).pct(), 0.3, 0.7);
    std::map<std::string, double> target;
    target["owner"] = 50 + 120 * (ws - expected);
    target["fans"] = 50 + 90 * (ws - 0.5) + 4 * (tf.identity.count("perennial_loser") ? -tf.identity.at("perennial_loser") / 20.0 : 0.0);
    target["media"] = 50 + 70 * (ws - 0.5) - A.value("incidentMedia", 4.0) * tf.incidentsThisSeason * pr_incident_shield(w, team) + pr_media_term(w, team); // MG32: the PR director
    if (const double fc = fan_confidence(w, team); fc >= 0) target["fans"] = fc; // MG32: the fans' group is fan confidence
    target["staff"] = 25 + 0.5 * tf.locker.buyIn + 30 * (ws - 0.5);
    for (auto& [g, v] : target) v = std::clamp(v, 0.0, 100.0);
    if (tf.approval.empty())
        for (const auto& [g, v] : target) tf.approval[g] = 50;
    tf.approvalWeekAgo = tf.approval;
    for (const auto& [g, v] : target) tf.approval[g] += pace * (v - tf.approval[g]);
    tf.approval["players"] = tf.locker.buyIn; // the players' group is the locker room's buy-in (F1)
}

// ------------------------------------------------------------------ identity

void identity_season_end(World& w)
{
    const Json& I = C(w).at("identity");
    const int season = w.year.season;
    const int n = w.L.team_count();
    // points scored / allowed per team this season
    std::map<std::string, double> pf, pa;
    for (const auto& g : w.season.results) {
        pf[g.home] += g.homeScore; pa[g.home] += g.awayScore;
        pf[g.away] += g.awayScore; pa[g.away] += g.homeScore;
    }
    auto rank_of = [&](const std::map<std::string, double>& m, const std::string& team, bool high) {
        int better = 0;
        for (const auto& [t, v] : m)
            if (t != team && (high ? v > m.at(team) : v < m.at(team))) ++better;
        return better;
    };
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        auto roster = w.on_team(t.id, Status::Roster);
        std::map<std::string, double> fit;
        int drafted = 0, qbs = 0;
        for (const Player* p : roster) {
            if (w.files.at(p->id).draftedBy == t.id) ++drafted;
        }
        for (const auto& p : w.st.players)
            if (p.group == "QB" && p.overall >= 75 && w.files.count(p.id) && w.files.at(p.id).draftedBy == t.id) ++qbs;
        double faSpend = 0;
        for (const auto& f : w.faLog)
            if (f.team == t.id && civil(f.day).year == season) faSpend += static_cast<double>(f.apy);
        int picksForVets = 0, ruthless = 0;
        for (const auto& tr : w.trades) {
            if (civil(tr.day).year != season) continue;
            const bool gavePicks = (tr.from == t.id && !tr.fromPicks.empty()) || (tr.to == t.id && !tr.toPicks.empty());
            const auto& got = tr.from == t.id ? tr.toPlayers : tr.to == t.id ? tr.fromPlayers : std::vector<std::string>{};
            for (const auto& id : got)
                if (const Player* q = w.player(id); q && gavePicks && q->age >= 27) ++picksForVets;
        }
        for (const auto& x : w.log)
            if (x.teamId == t.id && (x.kind == "release" || x.kind == "waive") && civil(x.day).year == season)
                if (const Player* q = w.player(x.playerId); q && q->age >= 28 && q->overall >= 70) ++ruthless;
        double pass = 0;
        int plans = 0;
        for (const auto& g : tf.plans)
            if (g.season == season) { pass += g.passRate; ++plans; }
        const double ws = win_share(w, t.id);
        fit["draft_built"] = std::clamp((static_cast<double>(drafted) / std::max<std::size_t>(1, roster.size()) - 0.3) / 0.4, 0.0, 1.0);
        fit["big_spenders"] = std::clamp((faSpend / static_cast<double>(league_cap(w, season)) - 0.05) / 0.15, 0.0, 1.0);
        fit["win_now"] = std::min(1.0, picksForVets / 3.0);
        fit["defensive_powerhouse"] = pa.count(t.id) ? 1.0 - static_cast<double>(rank_of(pa, t.id, false)) / std::max(1, n - 1) : 0.5;
        fit["offensive_juggernaut"] = pf.count(t.id) ? 1.0 - static_cast<double>(rank_of(pf, t.id, true)) / std::max(1, n - 1) : 0.5;
        fit["ground_and_pound"] = plans ? std::clamp((0.55 - pass / plans) / 0.1, 0.0, 1.0) : 0.0;
        fit["qb_factory"] = std::min(1.0, qbs / 2.0);
        fit["players_team"] = tf.locker.buyIn / 100.0;
        fit["cutthroat"] = std::min(1.0, ruthless / 6.0);
        fit["perennial_loser"] = std::clamp((0.45 - ws) / 0.15, 0.0, 1.0);
        for (const auto& [id, f] : fit) {
            double& v = tf.identity[id];
            v = std::clamp(v * I.value("decay", 0.85) + (f - 0.5) * I.value("gain", 30.0), 0.0, 100.0);
        }
        const auto [label, strength] = team_identity(w, t.id);
        if (!label.empty()) w.log_tx(t.id, "identity", "", label + " (" + strength + ")");
    }
}

std::pair<std::string, std::string> team_identity(const World& w, const std::string& team)
{
    const Json& I = C(w).at("identity");
    const auto& id = w.teams.at(team).identity;
    std::string best;
    double v = 0;
    for (const auto& [k, x] : id)
        if (x > v) { v = x; best = k; }
    if (best.empty() || v < I.value("emerging", 15.0)) return {"", ""};
    std::string label = best;
    for (const auto& e : I.at("list"))
        if (e.at("id").get<std::string>() == best) label = e.at("label").get<std::string>();
    const std::string strength = v >= I.value("defining", 60.0) ? "defining" : v >= I.value("established", 35.0) ? "established" : "emerging";
    return {label, strength};
}

double identity_fa_pull(const World& w, const std::string& team, const Player& p)
{
    const Json& I = C(w).at("identity");
    const auto& id = w.teams.at(team).identity;
    auto at = [&](const char* k) { auto it = id.find(k); return it == id.end() ? 0.0 : it->second; };
    const double est = I.value("established", 35.0);
    double pull = 0;
    if (p.age <= 26 && (at("draft_built") >= est || at("qb_factory") >= est)) pull += I.value("faPull", 0.03);
    if (p.age >= 29 && at("win_now") >= est) pull += I.value("faPull", 0.03);
    if (at("players_team") >= est) pull += I.value("faPull", 0.03) / 2;
    if (at("perennial_loser") >= est) pull -= I.value("faPull", 0.03);
    return pull;
}

// ------------------------------------------------------------------ rivalries

double rivalry(const World& w, const std::string& a, const std::string& b)
{
    auto it = w.rivalries.find(pair_key(a, b));
    return it == w.rivalries.end() ? 0.0 : it->second;
}

void rivalry_init(World& w)
{
    const Json& R = C(w).at("rivalry");
    for (const auto& t : w.L.teams)
        for (const auto& u : w.L.teams)
            if (t.id < u.id && w.L.same_division(t.id, u.id)) w.rivalries[pair_key(t.id, u.id)] = R.value("startDivision", 25.0);
    for (const auto& t : w.L.teams)
        if (!t.rivalId.empty() && std::any_of(w.L.teams.begin(), w.L.teams.end(), [&](const Team& u) { return u.id == t.rivalId; })) w.rivalries[pair_key(t.id, t.rivalId)] = std::max(rivalry(w, t.id, t.rivalId), R.value("startRival", 60.0));
}

void rivalry_after_game(World& w, const GameResult& g, bool playoff)
{
    const Json& R = C(w).at("rivalry");
    if (std::abs(g.homeScore - g.awayScore) <= R.value("closeMargin", 7)) bump(w, g.home, g.away, R.value("closeGame", 6.0));
    if (playoff) bump(w, g.home, g.away, R.value("playoffElimination", 20.0));
}

void rivalry_scan(World& w)
{
    const Json& R = C(w).at("rivalry");
    for (; w.rivalryLogCursor < w.log.size(); ++w.rivalryLogCursor) {
        const Transaction& t = w.log[w.rivalryLogCursor];
        if (t.kind == "trade" && !t.otherTeamId.empty()) bump(w, t.teamId, t.otherTeamId, R.value("trade", 3.0));
        else if (t.kind == "sign" && !t.playerId.empty())
            if (auto f = w.files.find(t.playerId); f != w.files.end() && !f->second.expiredFrom.empty() && f->second.expiredFrom != t.teamId)
                if (const Player* p = w.player(t.playerId); p && p->overall >= 75) bump(w, t.teamId, f->second.expiredFrom, R.value("faDeparture", 4.0));
    }
}

void rivalry_new_league_year(World& w)
{
    const Json& R = C(w).at("rivalry");
    for (auto& [k, v] : w.rivalries) v *= R.value("decay", 0.85);
    for (auto& [id, tf] : w.teams) tf.incidentsThisSeason = 0;
}

} // namespace fmgmt
