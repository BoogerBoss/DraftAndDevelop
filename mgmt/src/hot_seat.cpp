#include "footballmgmt/hot_seat.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "footballmgmt/direction.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/owner.h"

namespace fmgmt {

namespace {

const Json& H(const World& w) { return w.dir.cached("ai/hot_seat.json"); }

const Staff* gm_staff(const World& w, const std::string& team)
{
    const std::string id = gm_of(w, team);
    for (const auto& s : w.st.staff)
        if (s.id == id) return &s;
    return nullptr;
}

double trait01(const World& w, const Staff* g, const char* k)
{
    const int i = w.pd.trait(k);
    const int v = !g || i < 0 || static_cast<std::size_t>(i) >= g->personality.size() ? 10 : g->personality[static_cast<std::size_t>(i)];
    return std::clamp((v - 1) / 19.0, 0.0, 1.0);
}

bool ai_team(const World& w, const std::string& team) { return w.teams.count(team) && (w.userTeam.empty() || team != w.userTeam); }

// how strongly his make-up points to each response (0-1): All in, Hold steady, Play it safe
std::array<double, 3> affinities(const World& w, const std::string& team)
{
    const Json& A = H(w).at("lean");
    const Staff* g = gm_staff(w, team);
    const double aggressive = std::clamp((w.teams.at(team).philosophy.get("aggressive") - 1) / 19.0, 0.0, 1.0);
    const double older = std::clamp(((g ? g->age : 50) - A.value("ageFrom", 45.0)) / A.value("ageSpan", 20.0), 0.0, 1.0);
    const int yearsLeft = g && g->contractEnd > 0 ? g->contractEnd - w.year.season : 0;
    const double secure = yearsLeft >= A.value("secureYears", 2) ? 1.0 : A.value("insecure", 0.3);
    const double allIn = (trait01(w, g, "competitiveness") + trait01(w, g, "ego") + aggressive + older) / 4.0;
    const double steady = (trait01(w, g, "professionalism") + trait01(w, g, "resilience") + secure) / 3.0;
    const double safe = ((1.0 - trait01(w, g, "ego")) + (1.0 - aggressive) + (1.0 - older)) / 3.0;
    return {allIn, steady, safe};
}

const char* kResponses[3] = {"all_in", "hold_steady", "play_safe"};

double win_share_now(const World& w, const std::string& team)
{
    int won2 = 0, games = 0;
    for (const auto& g : w.season.results) {
        if (g.home != team && g.away != team) continue;
        ++games;
        const int mine = g.home == team ? g.homeScore : g.awayScore, theirs = g.home == team ? g.awayScore : g.homeScore;
        won2 += mine > theirs ? 2 : mine == theirs ? 1 : 0;
    }
    return games ? won2 / (2.0 * games) : 0.5;
}

void roll(World& w, const std::string& team)
{
    const Json& J = H(w);
    TeamFile& t = w.teams.at(team);
    HotSeatState& hs = t.hotSeat;
    Rng r = w.rng("hot-seat|" + team + "|" + std::to_string(w.today));
    hs.since = w.today;
    hs.rolledSeason = w.year.season;
    // the reset (rare): a poor roster, a patient owner and a GM early in his tenure may declare a Rebuild instead
    const Json& R = J.at("reset");
    const std::string sug = suggest_direction(w, team).id;
    const auto pat = t.owner.scales.find("patience");
    if (t.direction != "rebuild" && t.direction != "blow_it_up" && (sug == "rebuild" || sug == "blow_it_up") &&
        pat != t.owner.scales.end() && pat->second >= R.value("ownerPatience", 12) && t.owner.gmSeasons <= R.value("maxTenure", 2) &&
        r.chance(R.value("chance", 0.4)) && set_direction(w, team, "rebuild", "hot_seat").empty()) {
        hs.response = "reset";
        hs.lean = 0;
        ++w.hotSeatRolls["reset"];
        return;
    }
    // three responses by odds, tilted by his make-up; his lean (0.5-1) scales how far he goes
    const std::array<double, 3> a = affinities(w, team);
    const double spread = J.value("spread", 2.0);
    std::vector<double> wt;
    for (std::size_t i = 0; i < 3; ++i) wt.push_back(J.at("odds").value(kResponses[i], 0.33) * std::exp(spread * (a[i] - 0.5)));
    const std::size_t k = static_cast<std::size_t>(r.weighted(wt));
    hs.response = kResponses[k];
    hs.lean = 0.5 + 0.5 * a[k];
    ++w.hotSeatRolls[hs.response];
    const char* line = k == 0 ? "All in: the GM pushes for this season" : k == 1 ? "Holding steady: the GM keeps the plan" : "Playing it safe: the GM avoids risky moves";
    w.log_tx(team, "hot_seat", "", line);
}

} // namespace

double hot_seat_pressure(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || !ai_team(w, team)) return 0;
    const std::string label = standing_label(w, it->second.owner.standing);
    const Json& P = H(w).at("pressure");
    double p = label == "Very low" ? P.value("veryLow", 1.0) : label == "Low" ? P.value("low", 0.5) : 0.0;
    if (p > 0)
        if (const Staff* g = gm_staff(w, team); g && g->contractEnd == w.year.season) p += P.value("lastYear", 0.25);
    return std::min(1.0, p);
}

std::string hot_seat_response(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    return it == w.teams.end() ? "" : it->second.hotSeat.response;
}

double hot_seat_scale(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.hotSeat.response.empty() || it->second.hotSeat.response == "reset") return 0;
    return std::clamp(it->second.hotSeat.pressure * it->second.hotSeat.lean, 0.0, 1.0);
}

namespace {
double lever(const World& w, const std::string& team, const char* key)
{
    const std::string resp = hot_seat_response(w, team);
    if (resp.empty() || resp == "reset") return 0;
    return H(w).at("levers").at(resp).value(key, 0.0) * hot_seat_scale(w, team);
}
} // namespace

double hot_seat_horizon_pull(const World& w, const std::string& team) { return std::clamp(lever(w, team, "horizon"), 0.0, 1.0); }
double hot_seat_risk_shift(const World& w, const std::string& team) { return lever(w, team, "risk"); }
double hot_seat_own_pick_factor(const World& w, const std::string& team) { return std::max(0.1, 1.0 + lever(w, team, "ownPicks")); }
double hot_seat_activity(const World& w, const std::string& team) { return std::max(0.0, 1.0 + lever(w, team, "activity")); }
bool hot_seat_buyer(const World& w, const std::string& team) { return H(w).value("allInBuyer", true) && hot_seat_response(w, team) == "all_in" && hot_seat_scale(w, team) > 0; }

double rebuild_patience_share(const World& w, const std::string& team)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end()) return 1.0;
    const std::string label = standing_label(w, it->second.owner.standing);
    const Json& Q = H(w).at("declaredUnderPressure");
    return label == "Very low" ? Q.value("veryLow", 0.25) : label == "Low" ? Q.value("low", 0.5) : 1.0;
}

void hot_seat_daily(World& w)
{
    int hot = 0;
    for (const auto& lt : w.L.teams) {
        if (!ai_team(w, lt.id)) continue;
        TeamFile& t = w.teams.at(lt.id);
        HotSeatState& hs = t.hotSeat;
        const std::string gm = gm_of(w, lt.id);
        if (hs.gm != gm) hs = HotSeatState{.gm = gm}; // a new GM starts clean
        const double p = hot_seat_pressure(w, lt.id);
        const bool pressure = p > 0;
        if (pressure && hs.response.empty()) roll(w, lt.id);
        else if (!pressure && !hs.response.empty()) hs = HotSeatState{.gm = gm}; // back to Neutral
        hs.pressure = p;
        hot += pressure ? 1 : 0;
    }
    if (w.part() == "regular") {
        w.hotSeatTeamDays += hot;
        ++w.hotSeatDays;
        w.hotSeatMax = std::max(w.hotSeatMax, hot);
    }
}

void hot_seat_season_review(World& w)
{
    const int season = w.year.season;
    // last season's records: this season's win share
    for (auto& rec : w.hotSeatLog)
        if (rec.season == season - 1 && rec.winNext < 0) rec.winNext = win_share_now(w, rec.team);
    const Json& D = w.tradeData.at("deadline");
    const int from = w.year.tradeDeadline - 7 * D.value("weeksBefore", 3);
    for (const auto& lt : w.L.teams) {
        if (!ai_team(w, lt.id)) continue;
        // the future a team holds: its picks in the first two rounds
        int top = 0;
        for (const auto& pk : w.picks)
            if (pk.owner == lt.id && pk.usedOn.empty() && pk.round <= 2) ++top;
        ++w.hotSeatTeamSeasons;
        w.hotSeatStripped += top == 0 ? 1 : 0;
        HotSeatState& hs = w.teams.at(lt.id).hotSeat;
        if (hs.response.empty()) continue;
        HotSeatRecord rec;
        rec.season = season;
        rec.team = lt.id;
        rec.response = hs.response;
        rec.win = win_share_now(w, lt.id);
        rec.topPicks = top;
        for (const auto& tx : w.log)
            if (tx.teamId == lt.id && tx.kind == "trade_acquire" && tx.day >= from && tx.day <= w.year.tradeDeadline) ++rec.deadlineBuys;
        w.hotSeatLog.push_back(rec);
        // it lasts into a new season: rolled again
        if (hs.rolledSeason < season && hs.response != "reset") roll(w, lt.id);
    }
}

} // namespace fmgmt
