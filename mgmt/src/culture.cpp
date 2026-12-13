#include "footballmgmt/fan_voice.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/business.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/seat.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"

namespace fmgmt {

namespace {

const Json& C(const World& w) { return w.cultureData; }

double trait_of(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }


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
    // #107: the code of conduct (discipline.cpp): a game served by anyone benched, then who breaks the code this week
    discipline_after_game(w, team);
    discipline_week(w, team);
}

void league_discipline_week(World& w, const std::string& team)
{
    const Json& L = C(w).at("league");
    if (!L.value("enabled", true)) return;
    Rng r = w.rng("league-discipline/" + team);
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        if (!f.pendingIncident.empty()) continue;
        // #83: the professionalism curve and the halved base rates (office.json)
        const Json& K = w.dir.cached("league/office.json").at("rates");
        const double pf = office_prof_mult(w, *p);
        std::string kind;
        if (r.chance(K.value("conduct", 0.000125) * pf)) kind = "conduct";
        else if (r.chance(K.value("recreational", 0.0002) * pf)) kind = "recreational";
        else if (r.chance(K.value("ped", 0.000075) * pf)) kind = "ped";
        seat_count(w, "office:expected", (K.value("conduct", 0.000125) + K.value("recreational", 0.0002) + K.value("ped", 0.000075)) * pf);
        if (kind.empty()) continue;
        seat_count(w, "office:incidents");
        if (trait_of(w, *p, "professionalism") >= 18) seat_count(w, "office:incidents18");
        f.pendingIncident = kind;
        f.rulingDay = w.today + L.value("investigationDays", 14);
        w.log_tx(team, "league_incident", p->id, kind == "conduct" ? "a minor arrest: the league investigates" : kind == "ped" ? "a failed test (performance-enhancing): the league investigates" : "a failed test (recreational): the league investigates");
        w.teams.at(team).incidentsThisSeason++;
    }
}

void league_discipline_daily(World& w)
{
    for (auto& [id, f] : w.files) {
        if (f.pendingIncident.empty() || w.today < f.rulingDay) continue;
        Player* p = w.player(id);
        const std::string kind = f.pendingIncident;
        f.pendingIncident.clear();
        f.rulingDay = -1;
        if (!p) continue;
        // #83: the commissioner rules (his strictness, the player's history and profile, his consistency); final
        const OfficeRuling rl = office_rule(w, *p, kind);
        if (rl.games > 0) {
            f.suspendedGames = rl.games;
            add_mood_reason(w, id, "suspended", rl.detail);
        }
        w.log_tx(p->teamId, "league_ruling", id, kind + ": " + rl.detail + (rl.quote.empty() ? "" : " - " + w.office.current.name() + ": \"" + rl.quote + "\""));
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
    // #83: who commits it follows the same professionalism curve (a 20 never)
    double total = 0;
    for (const Player* p : roster) { wts.push_back(office_prof_mult(w, *p)); total += wts.back(); }
    if (total <= 0) return;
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
        if (staff_hold(w, t.id, "meetings")) { // the staff pop-up (Rob 2026-12-12): left alone, no meeting (no tone for the season)
            staff_ask(w, t.id, "meetings", "the camp-opening meeting: \"" + M.at("camp").at(tone).value("label", tone) + "\"", "camp_meeting|" + tone);
            continue;
        }
        hold_camp_meeting(w, t.id, tone);
    }
}

void hold_camp_meeting(World& w, const std::string& team, const std::string& tone)
{
    const Json& M = C(w).at("meetings");
    if (!M.at("camp").contains(tone)) return;
    w.teams.at(team).campTone = tone;
    w.log_tx(team, "meeting", "", "camp opening: \"" + M.at("camp").at(tone).value("label", tone) + "\"");
}

double tone_mult(const World& w, const std::string& team, bool win)
{
    const auto& tone = w.teams.at(team).campTone;
    if (tone.empty() || !C(w).at("meetings").at("camp").contains(tone)) return 1.0;
    return C(w).at("meetings").at("camp").at(tone).value(win ? "winMult" : "lossMult", 1.0);
}

void post_game_meeting(World& w, const std::string& team)
{
    const GameResult* last = nullptr;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) last = &g;
    if (!last) return;
    if (staff_hold(w, team, "meetings")) { // the staff pop-up (Rob 2026-12-12): left alone, no meeting
        const bool won = (last->home == team ? last->homeScore : last->awayScore) > (last->home == team ? last->awayScore : last->homeScore);
        staff_ask(w, team, "meetings", std::string("the post-game meeting, week ") + std::to_string(last->week) + (won ? ": praise after the win" : ": call out the effort after the loss"),
                  "post_game|" + last->gameId);
        return;
    }
    hold_post_game_meeting(w, team, last->gameId);
}

std::string hold_post_game_meeting(World& w, const std::string& team, const std::string& gameId)
{
    const Json& M = C(w).at("meetings");
    const GameResult* last = nullptr;
    for (const auto& g : w.season.results)
        if (g.home == team || g.away == team) last = &g;
    if (!last || last->gameId != gameId) return "another game has been played since";
    const bool won = (last->home == team ? last->homeScore : last->awayScore) > (last->home == team ? last->awayScore : last->homeScore);
    for (Player* p : w.on_team(team, Status::Roster)) {
        if (won) add_mood_reason(w, p->id, "meeting", "praised after a win", M.value("praise", 0.6));
        else if (trait_of(w, *p, "ego") >= M.value("callOutEgo", 14)) add_mood_reason(w, p->id, "called_out", "effort called out after a loss", M.value("callOut", 0.8));
        else if (trait_of(w, *p, "professionalism") >= M.value("callOutProfessional", 14)) add_mood_reason(w, p->id, "meeting", "took the call-out well", M.value("callOut", 0.8) * 0.5);
    }
    return "";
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

std::string approval_label(const World& w, double v) { return label_for(w, "attitude", v, "0-100"); } // #24 ladder C

std::string approval_trend(const World& w, const std::string& team, const std::string& group)
{
    const auto& tf = w.teams.at(team);
    auto a = tf.approval.find(group), b = tf.approvalWeekAgo.find(group);
    if (a == tf.approval.end() || b == tf.approvalWeekAgo.end()) return "steady";
    const double d = a->second - b->second, dead = C(w).at("approval").value("trendDeadband", 1.5);
    return d > dead ? "up" : d < -dead ? "down" : "steady";
}

void media_reason(World& w, const std::string& team, double size, const std::string& cause, int fadeWeeks, const std::string& kind)
{
    if (size == 0 || !w.teams.count(team)) return;
    auto& v = w.teams.at(team).mediaReasons;
    if (kind != "event") v.erase(std::remove_if(v.begin(), v.end(), [&](const MoodReason& m) { return m.kind == kind; }), v.end()); // standing
    MoodReason m;
    m.day = w.today;
    m.fadeDays = 7 * fadeWeeks;
    m.kind = kind;
    m.cause = cause;
    m.size = size;
    v.push_back(m);
}

double staff_tie_reading(const World& w, const std::string& team)
{
    // the staff's ties with you: head coach x3, coordinators x2, everyone else x1 (#13's mood joins later)
    const std::string dm = decision_maker(w, team);
    double s = 0, n = 0;
    for (const auto& st : w.st.staff) {
        if (st.teamId != team || st.role == "General manager" || st.role == "Assistant GM") continue;
        const double wt = st.role == "Head coach" ? 3.0 : st.role.find("coordinator") != std::string::npos ? 2.0 : 1.0;
        s += wt * tie_score(w, st.id, dm);
        n += wt;
    }
    return n > 0 ? s / n : 0.0;
}

std::vector<std::pair<std::string, double>> approval_why(const World& w, const std::string& team, const std::string& group)
{
    std::vector<std::pair<std::string, double>> out;
    if (group == "media") {
        for (const auto& m : w.teams.at(team).mediaReasons)
            if (const double now = reason_now(w, m); std::abs(now) >= 0.5) out.push_back({m.cause, now});
    } else if (group == "players" || group == "staff") {
        // the reasons on their ties with you, summed by cause line
        const std::string dm = decision_maker(w, team);
        std::map<std::string, double> by;
        auto add = [&](const std::string& who) {
            const auto it = w.ties.find(who + "|" + dm);
            if (it == w.ties.end()) return;
            for (const auto& r : it->second.lasting) {
                const double y = std::max(0.0, (w.today - r.day) / 365.0);
                double now = r.size;
                if (!r.schedule.empty()) { const auto i = static_cast<std::size_t>(y); now = i < r.schedule.size() ? r.schedule[i] * (r.schedule.front() != 0 ? r.size / r.schedule.front() : 1.0) : 0.0; }
                else if (r.seasons > 0) now = r.size * std::max(0.0, 1.0 - y / r.seasons);
                std::string c = r.cause;
                if (const auto comma = c.rfind(", 20"); comma != std::string::npos) c = c.substr(0, comma);
                by[c] += now;
            }
        };
        if (group == "players")
            for (const Player* p : w.on_team(team, Status::Roster)) add(p->id);
        else
            for (const auto& st : w.st.staff)
                if (st.teamId == team) add(st.id);
        for (const auto& [c, v] : by)
            if (std::abs(v) >= 1) out.push_back({c, v});
    }
    std::sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return std::abs(a.second) > std::abs(b.second); });
    if (out.size() > 6) out.resize(6);
    return out;
}

void approval_week(World& w, const std::string& team)
{
    // #41: each group is a reading of something that already exists (owner: his standing, owner.cpp; fans: fan
    // confidence; players: buy-in's "you" line; staff: the staff's ties with you; media: its fading reasons)
    TeamFile& tf = w.teams.at(team);
    const Json& A = C(w).at("approval");
    const double ws = win_share(w, team);
    int games = 0;
    for (const auto& r : w.season.results) games += r.home == team || r.away == team;
    if (tf.approval.empty()) for (const char* g : {"owner", "fans", "players", "staff", "media"}) tf.approval[g] = 50;
    tf.approvalWeekAgo = tf.approval;
    // fans (unchanged): fan confidence, else the old results formula
    if (const double fc = fan_confidence(w, team); fc >= 0) tf.approval["fans"] = fc;
    else tf.approval["fans"] += A.value("pace", 0.15) * (std::clamp(50 + 90 * (ws - 0.5), 0.0, 100.0) - tf.approval["fans"]);
    // players: what the room thinks of you (#87's "you" line)
    double coachLine = 0, youLine = 0;
    team_buy_in(w, team, &coachLine, &youLine);
    tf.approval["players"] = std::clamp(50.0 + A.value("readingScale", 1.2) * youLine, 0.0, 100.0); // (ties sit near Neutral; the scale spreads the words)
    // staff: results land on their ties with you weekly; firing a colleague costs with everyone left
    const std::string dm = decision_maker(w, team);
    const double conf = std::min(1.0, games / 6.0);
    const double res = A.value("staffResults", 20.0) * conf * (ws - 0.5) * 2.0;
    for (const auto& st : w.st.staff) {
        if (st.teamId != team || st.role == "General manager" || st.role == "Assistant GM") continue;
        auto& v = w.ties[st.id + "|" + dm].lasting;
        v.erase(std::remove_if(v.begin(), v.end(), [](const TieReason& r) { return r.kind == "results"; }), v.end());
        if (std::abs(res) >= 0.5) tie_reason(w, st.id, dm, "results", res, res >= 0 ? "Results: winning" : "Results: losing");
    }
    for (; tf.firingsSeen < w.firings.size(); ++tf.firingsSeen) {
        const FiringRecord& f = w.firings[tf.firingsSeen];
        if (f.team != team) continue;
        for (const auto& st : w.st.staff)
            if (st.teamId == team && st.role != "General manager" && st.role != "Assistant GM")
                tie_reason(w, st.id, dm, "fired_colleague", A.value("firedColleague", -10.0), "Fired the " + f.role, {}, 2);
    }
    { // #13 S4: the staff's ties with you (3/2/1) blended with their morale
        const double ties = std::clamp(50.0 + A.value("readingScale", 1.2) * staff_tie_reading(w, team), 0.0, 100.0);
        const double share = w.dir.cached("staff/career.json").at("morale").value("approvalWeight", 0.5);
        tf.approval["staff"] = std::clamp((1.0 - share) * ties + share * staff_morale_reading(w, team), 0.0, 100.0);
    }
    // media: fading reasons (results and the PR director standing, incidents as they happen; press and stories add theirs)
    media_reason(w, team, A.value("mediaResults", 35.0) * conf * (ws - 0.5) * 2.0, ws >= 0.5 ? "Results: winning" : "Results: losing", 2, "results");
    media_reason(w, team, pr_media_term(w, team), "The PR director", 2, "pr");
    for (; tf.mediaIncidentsSeen < tf.incidentsThisSeason; ++tf.mediaIncidentsSeen)
        media_reason(w, team, -A.value("incidentMedia", 4.0) * pr_incident_shield(w, team), "A player incident", 10);
    if (tf.mediaIncidentsSeen > tf.incidentsThisSeason) tf.mediaIncidentsSeen = tf.incidentsThisSeason; // (a new season)
    double media = 50;
    for (const auto& m : tf.mediaReasons) media += reason_now(w, m);
    tf.mediaReasons.erase(std::remove_if(tf.mediaReasons.begin(), tf.mediaReasons.end(), [&](const MoodReason& m) { return reason_now(w, m) == 0.0; }), tf.mediaReasons.end());
    tf.approval["media"] = std::clamp(media, 0.0, 100.0);
    // media's slow nudge on the fans: a tenth of the gap each month (the first game week of a month)
    if (const double fc = fan_confidence(w, team); fc >= 0 && civil(w.today).day <= 7)
        tf.business.confidence = std::clamp(tf.business.confidence + A.value("mediaOnFans", 0.1) * (tf.approval["media"] - fc), 0.0, 100.0);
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
        fit["community_club"] = community_identity_fit(w, t.id); // #122: the club programme and its players' community work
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
