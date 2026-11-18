#include "footballmgmt/owner.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/business.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/health.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

namespace {

const Json& O(const World& w) { return w.ownerData; }

struct Record { int wins = 0, losses = 0, games = 0; };

Record record_of(const World& w, const std::string& team)
{
    Record r;
    for (const auto& g : w.season.results) {
        if (g.home != team && g.away != team) continue;
        ++r.games;
        const int m = g.home == team ? g.homeScore : g.awayScore, o = g.home == team ? g.awayScore : g.homeScore;
        r.wins += m > o;
        r.losses += m < o;
    }
    return r;
}

double last_share(const World& w, const std::string& team) { return w.history.empty() ? 0.5 : w.history.back().standings.of(team).pct(); }

void add_goal(OwnerState& o, const std::string& tier, const std::string& kind, int target, const std::string& label)
{
    OwnerGoal g;
    g.tier = tier;
    g.kind = kind;
    g.target = target;
    g.label = label;
    o.goals.push_back(g);
}

void set_goals(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    o.goals.clear();
    const Json& G = O(w).at("goals");
    const double ls = last_share(w, team);
    const int games = static_cast<int>(w.year.weekGames.size());
    const bool longTerm = o.scales["horizon"] >= 13, profit = o.scales["motive"] >= 13;
    if (ls >= G.value("contendWinShare", 0.6)) {
        add_goal(o, "primary", "playoffs", 0, "Make the playoffs");
        add_goal(o, "secondary", profit ? "profit" : "fans", 0, profit ? "Turn a profit" : "Keep the fans with us");
        add_goal(o, "stretch", "title", 0, "Win the championship");
    } else if (ls <= G.value("rebuildWinShare", 0.4) && longTerm) {
        add_goal(o, "primary", "wins", games / 3, "Win at least " + std::to_string(games / 3) + " games");
        add_goal(o, "secondary", "draft", 0, "Get a rookie into the starting line-up");
        add_goal(o, "stretch", "playoffs", 0, "Surprise everyone: make the playoffs");
    } else {
        add_goal(o, "primary", "wins", games / 2, "Win at least " + std::to_string(games / 2) + " games");
        add_goal(o, "secondary", longTerm ? "develop_qb" : (profit ? "profit" : "fans"), 0, longTerm ? "Develop a young quarterback" : (profit ? "Turn a profit" : "Keep the fans with us"));
        add_goal(o, "stretch", "division", 0, "Win the division");
    }
    // the vision: a few years ahead
    if (o.visionDeadline < w.year.season) {
        o.vision = OwnerGoal{"vision", ls >= 0.5 ? "title" : "playoffs", ls >= 0.5 ? "Win a title within " + std::to_string(G.value("visionYears", 3)) + " years" : "Build a playoff team within " + std::to_string(G.value("visionYears", 3)) + " years", 0, -1};
        o.visionDeadline = w.year.season + G.value("visionYears", 3) - 1;
    }
}

bool in_playoffs(const World& w, const std::string& team)
{
    for (const auto& r : w.season.bracket.rounds)
        for (const auto& g : r.games)
            if (g.home == team || g.away == team) return true;
    return false;
}

bool division_winner(const World& w, const std::string& team)
{
    const Record mine = record_of(w, team);
    for (const auto& t : w.L.teams)
        if (t.id != team && w.L.same_division(t.id, team) && record_of(w, t.id).wins > mine.wins) return false;
    return true;
}

int goal_met(const World& w, const std::string& team, const OwnerGoal& g)
{
    const Record r = record_of(w, team);
    if (g.kind == "wins") return r.wins >= g.target;
    if (g.kind == "playoffs") return in_playoffs(w, team);
    if (g.kind == "title") return w.season.bracket.champion == team;
    if (g.kind == "division") return division_winner(w, team);
    if (g.kind == "fans") { auto it = w.teams.at(team).approval.find("fans"); return it == w.teams.at(team).approval.end() || it->second >= 40; }
    if (g.kind == "profit") { // MG32: the books - the owner's share of revenue delivered (80% of it counts)
        if (business_layer(w) == "off") return true;
        const BusinessState& b = w.teams.at(team).business;
        return operating_result(w, team) >= O(w).at("goals").value("profitDelivered", 0.8) * b.ownerShare * b.books.revenue();
    }
    if (g.kind == "develop_qb") {
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->group == "QB" && p->age <= 26 && p->overall >= 75) return 1;
        return 0;
    }
    if (g.kind == "draft") {
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->yearsPro <= 1 && w.files.at(p->id).draftedBy == team)
                if (const SeasonLine* l = w.files.at(p->id).line_of(w.year.season); l && l->gamesStarted >= 6) return 1;
        return 0;
    }
    if (g.kind == "condition") return r.wins >= g.target;
    return 0;
}

} // namespace

std::string standing_label(const World& w, double s)
{
    for (const auto& l : O(w).at("standing").at("labels"))
        if (s >= l.at("min").get<double>()) return l.at("label").get<std::string>();
    return "Very low";
}

std::string standing_trend(const World& w, const std::string& team)
{
    const OwnerState& o = w.teams.at(team).owner;
    const double d = o.standing - o.standingWeekAgo;
    return d > 1.0 ? "up" : d < -1.0 ? "down" : "steady";
}

int owner_scale_seen(const World& w, const std::string& team, const std::string& scale)
{
    const OwnerState& o = w.teams.at(team).owner;
    const Json& F = O(w).at("fog");
    const int fog = F[static_cast<std::size_t>(std::min<int>(o.seasonsKnown, static_cast<int>(F.size()) - 1))].get<int>();
    const KeyedNoise kn{w.seed ^ Rng::hash("owner-fog/" + team)};
    const int truth = o.scales.count(scale) ? o.scales.at(scale) : 10;
    return std::clamp(truth + static_cast<int>(std::lround((kn.unit(scale) * 2 - 1) * fog)), 1, 20);
}

void owner_init(World& w)
{
    const Json& R = O(w).at("roll");
    for (const auto& t : w.L.teams) {
        Rng r(w.seed ^ Rng::hash("owner/" + t.id), 23);
        OwnerState& o = w.teams.at(t.id).owner;
        for (const auto& s : O(w).at("scales")) o.scales[s.get<std::string>()] = std::clamp(static_cast<int>(std::lround(r.gauss(R.value("mean", 10.5), R.value("sd", 4.0)))), 1, 20);
        o.standing = o.standingWeekAgo = O(w).at("standing").value("start", 55.0);
        set_goals(w, t.id);
    }
}

void owner_new_league_year(World& w)
{
    for (const auto& t : w.L.teams) {
        OwnerState& o = w.teams.at(t.id).owner;
        o.seasonsKnown++;
        o.gmSeasons++;
        o.meetingThisSeason = false;
        o.meetingUntilGames = -1;
        o.talksThisSeason = 0;
        o.extraBudgetM = o.pitchAccepted ? O(w).at("review").value("pitchAmountM", 10.0) : 0.0;
        o.pitchAccepted = false;
        set_goals(w, t.id);
    }
}

void owner_week(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    const Json& S = O(w).at("standing");
    const Record r = record_of(w, team);
    const double ls = last_share(w, team);
    const double expected = std::clamp(ls, 0.3, 0.7);
    const double ws = r.games ? static_cast<double>(r.wins) / r.games : 0.5;
    auto fans = w.teams.at(team).approval.find("fans");
    const double fanTerm = fans == w.teams.at(team).approval.end() ? 0.0 : (fans->second - 50) * S.value("fanWeight", 0.25);
    const double target = std::clamp(55 + 110 * (ws - expected) + fanTerm, 0.0, 100.0);
    const double market = 1.0 + S.value("market", 0.08) * (w.L.city_of(team).marketIndex - 3);
    const double pace = S.value("pace", 0.12) * (1.4 - o.scales["patience"] / 20.0) * market;
    o.standingWeekAgo = o.standing;
    o.standing = std::clamp(o.standing + pace * (target - o.standing), 0.0, 100.0);
    w.teams.at(team).approval["owner"] = o.standing; // the owner's approval group is his standing
    const std::string label = standing_label(w, o.standing);
    // an emergency meeting the first time it falls to Low
    if (!o.meetingThisSeason && (label == "Low" || label == "Very low")) {
        o.meetingThisSeason = true;
        o.meetingUntilGames = r.games + S.value("meetingGames", 4);
        o.meetingWinsAtStart = r.wins;
        w.log_tx(team, "owner_meeting", "", "emergency meeting: win " + std::to_string(S.value("meetingWins", 2)) + " of the next " + std::to_string(S.value("meetingGames", 4)));
    }
    if (o.meetingUntilGames >= 0 && r.games >= o.meetingUntilGames) {
        const bool met = r.wins - o.meetingWinsAtStart >= S.value("meetingWins", 2);
        if (!met) o.standing = std::clamp(o.standing + S.value("meetingMiss", -8.0), 0.0, 100.0);
        w.log_tx(team, "owner_meeting", "", met ? "the owner's condition met" : "the owner's condition missed");
        o.meetingUntilGames = -1;
    }
    // a spell at Very low ends with the GM fired
    o.veryLowWeeks = standing_label(w, o.standing) == "Very low" ? o.veryLowWeeks + 1 : 0;
    if (o.veryLowWeeks >= S.value("firedWeeks", 4) + o.scales["patience"] / 5 && o.gmSeasons >= O(w).at("firing").value("minSeasons", 2)) fire_gm(w, team, "a spell at Very low standing");
}

void owner_review(World& w)
{
    const Json& G = O(w).at("goals");
    const Json& Rv = O(w).at("review");
    for (const auto& t : w.L.teams) {
        OwnerState& o = w.teams.at(t.id).owner;
        double delta = 0;
        bool primaryMissed = false;
        std::string card;
        for (auto& g : o.goals) {
            g.met = goal_met(w, t.id, g);
            const Json& st = G.at("stakes").contains(g.tier) ? G.at("stakes").at(g.tier) : G.at("stakes").at("secondary");
            delta += g.met ? st[0].get<double>() : (g.tier == "condition" ? O(w).at("talks").value("conditionMiss", -6.0) : st[1].get<double>());
            primaryMissed = primaryMissed || (g.tier == "primary" && !g.met);
            card += (card.empty() ? "" : "; ") + g.label + ": " + (g.met ? "met" : "missed");
        }
        if (o.visionDeadline == w.year.season) {
            o.vision.met = goal_met(w, t.id, o.vision);
            delta += o.vision.met ? G.at("vision").value("met", 15.0) : G.at("vision").value("missed", -15.0);
            card += "; vision (" + o.vision.label + "): " + (o.vision.met ? "met" : "missed");
        }
        o.standing = std::clamp(o.standing + delta, 0.0, 100.0);
        w.teams.at(t.id).approval["owner"] = o.standing;
        // one pitch for extra money (the AI asks for its weakest facility)
        Rng r(w.seed ^ Rng::hash("owner-pitch/" + t.id + "/" + std::to_string(w.year.season)), 29);
        const double accept = o.scales["spending"] / 25.0 + o.standing / 200.0;
        o.pitchAccepted = r.chance(std::clamp(accept, 0.0, 0.95));
        if (!o.pitchAccepted) o.standing = std::clamp(o.standing + Rv.value("pitchRejected", -2.0), 0.0, 100.0);
        w.log_tx(t.id, "owner_review", "", card + " -> standing " + standing_label(w, o.standing) + (o.pitchAccepted ? "; pitch for facilities money accepted" : "; pitch rejected"));
        if (standing_label(w, o.standing) == "Very low" && primaryMissed && o.gmSeasons + 1 >= O(w).at("firing").value("minSeasons", 2)) fire_gm(w, t.id, "the season review (" + card + ")");
    }
}

std::string owner_talk(World& w, const std::string& team, const std::string& topic)
{
    OwnerState& o = w.teams.at(team).owner;
    if (o.talksThisSeason >= O(w).at("talks").value("perSeason", 2)) return "";
    o.talksThisSeason++;
    Rng r = w.rng("owner-talk/" + team + "/" + topic);
    const double yes = o.scales["spending"] / 20.0 * 0.6 + o.standing / 100.0 * 0.4;
    std::string ans;
    if (r.chance(yes * 0.6)) ans = "yes";
    else if (r.chance(0.5)) {
        const int need = static_cast<int>(w.year.weekGames.size()) / 2 + 1;
        add_goal(o, "condition", "condition", need, "The owner's condition: win at least " + std::to_string(need) + " games");
        ans = "yes_if:win " + std::to_string(need);
    } else ans = "no";
    w.log_tx(team, "owner_talk", "", topic + ": " + ans);
    return ans;
}

void fire_gm(World& w, const std::string& team, const std::string& reason)
{
    Rng r(w.seed ^ Rng::hash("firing/" + team + "/" + std::to_string(w.today)), 31);
    const bool coach = r.chance(O(w).at("firing").value("coachToo", 0.5));
    for (const char* role : {"General manager", "Head coach"}) {
        if (std::string(role) == "Head coach" && !coach) continue;
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == role) s.teamId.clear(); // out of a job
        Staff fresh = generate_staff(w.sd, w.pd, w.gen, w.fog, role, r.gauss(0, 1.0), team, w.st.nextStaffId, r);
        w.st.staff.push_back(fresh);
        w.firings.push_back({w.year.season, w.today, team, role, reason});
        w.log_tx(team, std::string(role) == "General manager" ? "gm_fired" : "hc_fired", "", reason);
    }
    w.teams.at(team).philosophy = roll_philosophy(w, r); // the new GM's philosophy
    assign_coach_traits(w);                              // a new head coach brings his traits
    OwnerState& o = w.teams.at(team).owner;
    o.standing = o.standingWeekAgo = O(w).at("standing").value("start", 55.0);
    o.veryLowWeeks = 0;
    o.gmSeasons = 0;
}

} // namespace fmgmt
