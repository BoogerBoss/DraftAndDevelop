// #13 S3 (+ scheme fit from S3b, Rob 2026-11-24): player <-> coach tie sources, on #5's store. Coach fit is #87's
// (room.cpp). Here: played for him, developed him, fairness, a coach he liked is fired (on his tie with you), and scheme
// fit (on his tie with his side's coordinator). The head coach's ties feed buy-in (#87 reads them); position coaches'
// and coordinators' feed his morale (a small standing reason) and his interest in re-signing (relation_interest).
// Data: career.json "ties".
#include "footballmgmt/staff_career.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/mood.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/tendencies.h"

namespace fmgmt {

namespace {

// a standing reason on a tie: replaces the live one of that kind (as room.cpp's)
void tie_standing(World& w, const std::string& from, const std::string& to, const std::string& kind, double size, const std::string& cause)
{
    if (from.empty() || to.empty()) return;
    auto it = w.ties.find(from + "|" + to);
    if (it != w.ties.end()) {
        auto& L = it->second.lasting;
        L.erase(std::remove_if(L.begin(), L.end(), [&](const TieReason& r) { return r.kind == kind; }), L.end());
    }
    if (std::abs(size) >= 0.5) tie_reason(w, from, to, kind, size, cause);
}

const Json& TI(const World& w) { return w.dir.cached("staff/career.json").at("ties"); }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }

const Staff* position_coach(const World& w, const std::string& team, const Player& p)
{
    int k = 0;
    const int want = offence_group(p.group) ? 0 : 1;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Position coach" && k++ == want) return &s;
    return nullptr;
}

const Staff* side_coordinator(const World& w, const std::string& team, const Player& p)
{
    return team_coach(w, team, p.group == "ST" || p.group == "K" || p.group == "P" ? "Special teams coordinator" : offence_group(p.group) ? "Offensive coordinator" : "Defensive coordinator");
}

} // namespace

void staff_ties_season_end(World& w)
{
    const Json& T = TI(w);
    const int season = w.year.season;
    for (const auto& t : w.L.teams) {
        const std::string team = t.id;
        const Staff* hc = team_coach(w, team, "Head coach");
        // fairness: who set the chart (the head coach unless it's your club and you kept it)
        const std::string setter = team == w.userTeam ? decision_maker(w, team) : hc ? hc->id : decision_maker(w, team); // #12: your chart is yours
        std::map<std::string, std::vector<const Player*>> byGroup;
        for (const Player* p : w.on_team(team, Status::Roster)) byGroup[p->group].push_back(p);
        for (const Player* p : w.on_team(team, Status::Roster)) {
            const SeasonLine* l = w.file(p->id).line_of(season);
            if (!l || l->gamesActive <= 0) continue;
            const bool started = l->gamesStarted * 2 >= std::max(1, l->gamesActive);
            const Staff* pc = position_coach(w, team, *p);
            const Staff* co = side_coordinator(w, team, *p);
            // played for him: a slow + each season together, more if he started
            const double pf = T.value("playedFor", 2.0) * (started ? T.value("startedMult", 2.0) : 1.0);
            if (hc) tie_reason(w, p->id, hc->id, "played_for", pf, "Played for him (" + std::to_string(season) + ")", {}, T.value("lasting", 3.0));
            if (pc) tie_reason(w, p->id, pc->id, "played_for", 0.75 * pf, "Coached by him (" + std::to_string(season) + ")", {}, T.value("lasting", 3.0));
            if (co) tie_reason(w, p->id, co->id, "played_for", 0.5 * pf, "Played in his unit (" + std::to_string(season) + ")", {}, T.value("lasting", 3.0));
            // developed him: he grew well this season (his position coach most, his coordinator a little)
            if (p->prevOverall >= 0 && p->overall - p->prevOverall >= T.value("grewBy", 3)) {
                if (pc) tie_reason(w, p->id, pc->id, "developed", T.value("developed", 6.0), "Developed him", {}, T.value("lasting", 3.0));
                if (co) tie_reason(w, p->id, co->id, "developed", 0.4 * T.value("developed", 6.0), "Developed him", {}, T.value("lasting", 3.0));
            }
            // fairness: among his group's best (by the count who started) yet seldom started while active
            const auto& g = byGroup[p->group];
            int starters = 0, better = 0;
            for (const Player* o : g) {
                const SeasonLine* ol = w.file(o->id).line_of(season);
                if (ol && ol->gamesStarted * 2 >= std::max(1, ol->gamesActive)) ++starters;
                if (o != p && o->overall > p->overall + T.value("fairMargin", 2)) ++better;
            }
            if (better < starters && l->gamesActive >= T.value("fairGames", 8) && l->gamesStarted * 4 < l->gamesActive && !setter.empty())
                tie_reason(w, p->id, setter, "fairness", T.value("fairness", -8.0), "Kept on the bench while playing well", {}, T.value("lasting", 3.0) - 1);
            // scheme fit (S3b): does his coordinator's scheme use his strengths?
            if (co) {
                const double fit = scheme_fit(w, team, *p) - p->overall;
                const double size = fit >= T.value("fitGood", -1.0) ? T.value("schemeFit", 4.0) : fit <= T.value("fitBad", -5.0) ? -T.value("schemeFit", 4.0) : 0.0;
                tie_standing(w, p->id, co->id, "scheme_fit", size, size >= 0 ? "His scheme suits me" : "His scheme doesn't use me");
            }
            // his position coach and coordinator: a small standing morale reason
            double best = 0;
            std::string who;
            for (const Staff* c : {pc, co})
                if (c && std::abs(tie_score(w, p->id, c->id)) > std::abs(best)) { best = tie_score(w, p->id, c->id); who = c->role == "Position coach" ? "his position coach" : "his coordinator"; }
            if (std::abs(best) >= T.value("moraleFrom", 30.0)) add_mood_reason(w, p->id, "coach_tie", std::string(best > 0 ? "Gets on with " : "Doesn't get on with ") + who, std::clamp(best / 60.0, -1.0, 1.0));
        }
    }
}

void staff_coach_fired(World& w, const std::string& team, const Staff& coach)
{
    // a coach he liked is fired: a reason on his tie with you, by how close he was to that coach
    const Json& T = TI(w);
    const std::string dm = decision_maker(w, team);
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const double t = tie_score(w, p->id, coach.id);
        if (t >= T.value("likedFrom", 30.0))
            tie_reason(w, p->id, dm, "coach_fired", T.value("coachFired", -10.0) * t / 100.0, "Fired " + coach.name() + ", a coach he liked", {}, T.value("lasting", 3.0) - 1);
    }
}

double staff_tie_interest(const World& w, const std::string& playerId, const std::string& team)
{
    // re-signing interest: his ties with his position coach and coordinator on this club
    const Player* p = w.player(playerId);
    if (!p) return 1.0;
    double f = 1.0;
    for (const Staff* c : {position_coach(w, team, *p), side_coordinator(w, team, *p)})
        if (c) f *= 1.0 + TI(w).value("interest", 0.08) * tie_score(w, playerId, c->id) / 100.0;
    return f;
}

} // namespace fmgmt
