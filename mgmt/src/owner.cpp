#include "footballmgmt/staff_career.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/ladders.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/business.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/health.h"
#include "footballmgmt/news.h"
#include "footballmgmt/seat.h"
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

int season_games(const World& w)
{
    const int g = w.rules.leagueAndCap.seasonGames;
    return g > 0 ? g : std::max<int>(1, static_cast<int>(w.year.weekGames.size()));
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

int playoff_wins(const World& w, const std::string& team)
{
    int n = 0;
    for (const auto& rd : w.season.bracket.rounds)
        for (const auto& g : rd.games) n += g.winner == team;
    return n;
}

// #15: young players (25 or under) this season, visible facts only: their starts and snaps against the club's,
// and how many started `minStarts`+ games
struct Young { double starts = 0, all = 0, snaps = 0, allSnaps = 0; int starters = 0; };
Young young_of(const World& w, const std::string& team, int minStarts)
{
    Young y;
    const int season = w.year.season;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto f = w.files.find(p->id);
        if (f == w.files.end()) continue;
        const SeasonLine* l = f->second.line_of(season);
        if (!l) continue;
        y.all += l->gamesStarted;
        y.allSnaps += l->snaps;
        if (p->age <= 25) {
            y.starts += l->gamesStarted;
            y.snaps += l->snaps;
            y.starters += l->gamesStarted >= minStarts;
        }
    }
    return y;
}

double young_share(const World& w, const std::string& team)
{
    const Young y = young_of(w, team, 99);
    return y.all > 0 ? y.starts / y.all : 0.0;
}

double vision_metric(const World& w, const std::string& team, const OwnerGoal& v);
double more_metric(const World& w, const std::string& team, const OwnerGoal& v, bool& known);

void add_goal(OwnerState& o, const std::string& tier, const std::string& kind, int target, const std::string& label, int top = 0)
{
    OwnerGoal g;
    g.tier = tier;
    g.kind = kind;
    g.target = target;
    g.threshold = target;
    g.top = top;
    g.label = label;
    o.goals.push_back(g);
}

int goal_met(const World& w, const std::string& team, const OwnerGoal& g)
{
    const Record r = record_of(w, team);
    if (g.kind == "wins" || g.kind == "condition") return r.wins >= g.target;
    if (g.kind == "playoffs") return in_playoffs(w, team);
    if (g.kind == "title") return w.season.bracket.champion == team;
    if (g.kind == "division") return division_winner(w, team);
    if (g.kind == "winning_record") return r.games > 0 && r.wins * 2 > r.games;
    if (g.kind == "fans") { auto it = w.teams.at(team).approval.find("fans"); return it == w.teams.at(team).approval.end() || it->second >= 40; }
    if (g.kind == "profit") { // MG32: the books - the owner's share of revenue delivered (80% of it counts)
        if (business_layer(w) == "off") return true;
        const BusinessState& b = w.teams.at(team).business;
        // #16: the review runs before season_end closes the books, so it reads the season as they'll close
        const double tv = b.books.season == w.year.season ? 0.0 : (business_layer(w) != "off" ? league_tv_money_m(w, w.year.season) : 0.0); // #17: this season's TV money
        return projected_operating_result(w, team) >= O(w).at("goals").value("profitDelivered", 0.8) * b.ownerShare * (b.books.revenue() + tv);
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
    return 0;
}

bool pct_kind(const std::string& k) { return k == "young_snap_share" || k == "homegrown_share" || k == "cap_use_pct"; }

// A goal's metric now, and whether it counts in steps (a count) or is yes-or-no.
double goal_value(const World& w, const std::string& team, const OwnerGoal& g, bool& count)
{
    count = true;
    const Record r = record_of(w, team);
    if (g.kind == "wins" || g.kind == "condition") return r.wins;
    if (g.kind == "young_starters") return young_of(w, team, O(w).at("goals").value("youngStarts", 8)).starters;
    if (g.kind == "fans_hold") { auto it = w.teams.at(team).approval.find("fans"); return it == w.teams.at(team).approval.end() ? 50.0 : it->second; }
    static const char* yesNo[] = {"playoffs", "title", "division", "winning_record", "fans", "profit", "develop_qb", "draft"};
    for (const char* k : yesNo)
        if (g.kind == k && g.tier != "culture") {
            count = false;
            return goal_met(w, team, g);
        }
    if (g.kind == "develop_qb") { count = false; return goal_met(w, team, g); }
    return vision_metric(w, team, g);
}

double goal_target(const OwnerGoal& g) { return g.tier == "culture" || g.kind == "fans_hold" ? g.threshold : static_cast<double>(g.target); }

// #15 Q3: a goal measured in steps from its target
struct Scored { double points = 0, steps = 0; std::string word; bool met = false; };
Scored score_goal(const World& w, const std::string& team, const OwnerGoal& g)
{
    const Json& G = O(w).at("goals");
    const std::string tier = G.at("perStep").contains(g.tier) ? g.tier : std::string("secondary");
    const double step = G.at("perStep").value(tier, 2.0), metP = G.at("met").value(tier, 4.0);
    const Json& W = G.at("words"); // Well short, Short, Just short, Met, Above, Well above
    bool count = true;
    const double v = goal_value(w, team, g, count);
    Scored s;
    if (!count) {
        s.met = v >= 0.5;
        if (s.met) {
            s.points = metP;
            s.word = W[3].get<std::string>();
        } else {
            s.steps = G.value("binaryMissSteps", 2.0);
            s.points = -step * s.steps;
            s.word = W[1].get<std::string>();
        }
    } else {
        const double tgt = goal_target(g);
        const double unit = pct_kind(g.kind) ? 5.0 : 1.0;
        const double shortBy = g.below ? v - tgt : tgt - v;
        if (shortBy > 1e-9) {
            s.steps = std::ceil(shortBy / unit - 1e-9);
            s.points = -step * s.steps;
            s.word = W[s.steps >= 4 ? 0 : s.steps >= 2 ? 1 : 2].get<std::string>();
        } else {
            s.met = true;
            s.points = metP;
            s.word = W[3].get<std::string>();
            if (g.top > 0 && !g.below) {
                const double over = v - g.top;
                const Json& A = G.at("above");
                if (over >= 1) {
                    s.points += step * A[0].get<double>();
                    s.word = W[4].get<std::string>();
                }
                if (over >= 2) {
                    s.points += step * A[1].get<double>();
                    s.word = W[5].get<std::string>();
                }
            }
        }
    }
    if (s.met && g.tier == "primary" && (g.kind == "wins" || g.kind == "playoffs")) s.points += step * G.value("playoffWinSteps", 1.0) * playoff_wins(w, team);
    return s;
}

// A goal's progress during the season (#7's words): On track | Behind (judged goals: Met | Missed)
std::string goal_progress(const World& w, const std::string& team, const OwnerGoal& g)
{
    if (g.met == 1) return "Met";
    if (g.met == 0) return "Missed";
    const Record r = record_of(w, team);
    const int games = season_games(w);
    if (g.kind == "wins" || g.kind == "condition") return r.games == 0 || r.wins * games >= g.target * r.games ? "On track" : "Behind";
    if (g.kind == "playoffs" || g.kind == "division" || g.kind == "winning_record") return r.games == 0 || r.wins * 2 > r.games ? "On track" : "Behind";
    if (g.kind == "title") return r.games == 0 || r.wins * 3 >= r.games * 2 ? "On track" : "Behind";
    if (g.kind == "young_starters") {
        const Young y = young_of(w, team, 1);
        const int need = g.target * O(w).at("goals").value("youngStarts", 8);
        return r.games == 0 || y.starts * games >= need * r.games ? "On track" : "Behind";
    }
    bool count = true;
    const double v = goal_value(w, team, g, count);
    if (!count) return v >= 0.5 ? "On track" : "Behind";
    return (g.below ? v <= goal_target(g) + 1e-9 : v >= goal_target(g) - 1e-9) ? "On track" : "Behind";
}

// The area a goal's content belongs to (the swap's fit: what the owner cares about)
std::string content_area(const std::string& kind)
{
    if (kind == "wins" || kind == "playoffs" || kind == "title" || kind == "division" || kind == "winning_record" || kind == "condition") return "winning";
    if (kind == "young_starters" || kind == "develop_qb" || kind == "drafted_starters" || kind == "homegrown_share" || kind == "young_snap_share" || kind == "draft") return "development";
    if (kind == "profit" || kind == "fans" || kind == "fans_hold" || kind == "cap_use_pct" || kind == "international_players") return "money";
    return "culture";
}

// ---- More vision metrics (#180). Helpers first.
std::vector<const Player*> top_players(const World& w, const std::string& team, std::size_t n)
{
    std::vector<const Player*> ps = w.on_team(team, Status::Roster);
    std::sort(ps.begin(), ps.end(), [](const Player* a, const Player* b) { return a->overall != b->overall ? a->overall > b->overall : a->id < b->id; });
    if (ps.size() > n) ps.resize(n);
    return ps;
}

double starters_mean_age(const World& w, const std::string& team)
{
    const auto ps = top_players(w, team, 22);
    double s = 0;
    for (const Player* p : ps) s += p->age;
    return ps.empty() ? 0.0 : s / static_cast<double>(ps.size());
}

// A field of the season's books (this season's, or last season's when `last`) against the league mean.
double books_ratio(const World& w, const std::string& team, const std::string& field, bool last)
{
    auto pick = [&](const BusinessBooks& k) {
        if (field == "tickets") return k.ticketsM;
        if (field == "suites") return k.suitesM;
        if (field == "merch") return k.merchM;
        if (field == "ops_share") return k.revenue() > 0 ? k.operationsM / k.revenue() : 0.0;
        return 0.0;
    };
    auto of = [&](const std::string& id) -> double {
        const BusinessState& b = w.teams.at(id).business;
        if (!last) return pick(b.books);
        return b.history.empty() ? pick(b.books) : pick(b.history.back());
    };
    if (field == "ops_share") return of(team);
    double sum = 0;
    for (const auto& t : w.L.teams) sum += of(t.id);
    return sum > 0 ? of(team) / (sum / static_cast<double>(w.L.teams.size())) : 0.0;
}

int merch_rank(const World& w, const std::string& team)
{
    const double mine = w.teams.at(team).business.books.merchM;
    int rank = 1;
    for (const auto& t : w.L.teams) rank += t.id != team && w.teams.at(t.id).business.books.merchM > mine;
    return rank;
}

int unit_rank(const World& w, const std::string& team, const std::string& group, std::size_t n)
{
    auto unit = [&](const std::string& id) {
        std::vector<int> o;
        for (const Player* p : w.on_team(id, Status::Roster))
            if (p->group == group) o.push_back(p->overall);
        std::sort(o.rbegin(), o.rend());
        double s = 0;
        for (std::size_t i = 0; i < n; ++i) s += i < o.size() ? o[i] : 40;
        return s;
    };
    const double mine = unit(team);
    int rank = 1;
    for (const auto& t : w.L.teams) rank += t.id != team && unit(t.id) > mine;
    return rank;
}

bool played_in_round(const PlayoffRound& rd, const std::string& team)
{
    for (const auto& g : rd.games)
        if (g.home == team || g.away == team) return true;
    return false;
}

double cap_use(const World& w, const std::string& team)
{
    const Money cap = league_cap(w, w.year.season);
    return cap > 0 ? static_cast<double>(team_cap_used(w, team, w.year.season)) / static_cast<double>(cap) : 0.0;
}

double more_metric(const World& w, const std::string& team, const OwnerGoal& v, bool& known)
{
    known = true;
    const TeamFile& tf = w.teams.at(team);
    const Record r = record_of(w, team);
    const double share = r.games ? (r.wins + 0.5 * (r.games - r.wins - r.losses)) / r.games : 0.0;
    const Bracket& br = w.season.bracket;
    const std::string& k = v.kind;
    const int season = w.year.season;
    if (k == "conf_final") { // reached the last conference round (or the championship game)
        for (std::size_t i = br.rounds.size(); i-- > 0;) {
            if (br.rounds[i].conference.empty()) {
                if (played_in_round(br.rounds[i], team)) return 1;
                continue;
            }
            const std::string name = br.rounds[i].name;
            for (const auto& rd : br.rounds)
                if (rd.name == name && played_in_round(rd, team)) return 1;
            return 0;
        }
        return 0;
    }
    if (k == "host_playoff") {
        for (const auto& rd : br.rounds)
            for (const auto& g : rd.games)
                if (g.home == team && !g.neutral) return 1;
        return 0;
    }
    if (k == "bye") { // seeded, but no game in the first round
        bool seeded = false;
        for (const auto& [conf, ids] : w.season.standings.seeds) seeded = seeded || std::find(ids.begin(), ids.end(), team) != ids.end();
        if (!seeded || br.rounds.empty()) return 0;
        for (const auto& rd : br.rounds)
            if (rd.name == br.rounds.front().name && played_in_round(rd, team)) return 0;
        return 1;
    }
    if (k == "rival_wins") {
        const std::string rival = w.L.team(team).rivalId;
        int n = 0;
        for (const auto& g : w.season.results) {
            if (!((g.home == team && g.away == rival) || (g.away == team && g.home == rival))) continue;
            const int m = g.home == team ? g.homeScore : g.awayScore, o = g.home == team ? g.awayScore : g.homeScore;
            n += m > o;
        }
        return n;
    }
    if (k == "home_division_unbeaten") {
        for (const auto& g : w.season.results)
            if (g.home == team && w.L.same_division(team, g.away) && g.homeScore < g.awayScore) return 0;
        return 1;
    }
    if (k == "top_pick_starter" || k == "late_pro_bowl" || k == "homegrown_star" || k == "legacy") {
        int n = 0;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            const PlayerFile& f = w.files.at(p->id);
            if (f.draftedBy != team) continue;
            if (k == "top_pick_starter") {
                if (f.draftRound == 1 && f.draftPick <= 15 && p->yearsPro <= 3)
                    if (const SeasonLine* l = f.line_of(season); l && l->gamesStarted >= 8) ++n;
            } else if (k == "homegrown_star") n += p->international && p->overall >= 85;
            else if (k == "legacy") n += p->yearsWithTeam >= 10;
        }
        if (k == "late_pro_bowl")
            for (const auto& t : w.log)
                if (t.day >= w.year.start && t.kind == "pro_bowl" && t.teamId == team)
                    if (auto f = w.files.find(t.playerId); f != w.files.end() && f->second.draftedBy == team && f->second.draftRound >= 4) ++n;
        return n;
    }
    if (k == "starters_age_drop") return v.base - starters_mean_age(w, team);
    if (k == "homegrown_share") {
        const auto ps = top_players(w, team, 22);
        int n = 0;
        for (const Player* p : ps) n += w.files.at(p->id).draftedBy == team;
        return ps.empty() ? 0.0 : 100.0 * n / static_cast<double>(ps.size());
    }
    if (k == "dead_money_pct") {
        const Money cap = league_cap(w, season);
        return cap > 0 ? 100.0 * static_cast<double>(tf.cap.dead_in(season)) / static_cast<double>(cap) : 0.0;
    }
    if (k == "stars_lost" || k == "big_fa") {
        int n = 0;
        for (const auto& t : w.log) {
            if (t.day < w.year.start || t.kind != "sign" || t.playerId.empty()) continue;
            const Player* p = w.player(t.playerId);
            auto f = w.files.find(t.playerId);
            if (!p || p->overall < 85 || f == w.files.end() || f->second.expiredFrom.empty()) continue;
            if (k == "stars_lost") n += f->second.expiredFrom == team && t.teamId != team;
            else n += t.teamId == team && f->second.expiredFrom != team;
        }
        return n;
    }
    if (k == "ol_rank") return unit_rank(w, team, "OL", 5);
    if (k == "tickets_share_gain") return books_ratio(w, team, "tickets", false) - v.base;
    if (k == "suites_share_gain") return books_ratio(w, team, "suites", false) - v.base;
    if (k == "ops_share_drop") return 100.0 * (v.base - books_ratio(w, team, "ops_share", false));
    if (k == "merch_rank") return merch_rank(w, team);
    if (k == "family_sat") { auto it = tf.business.sat.find("family"); return it == tf.business.sat.end() ? 0.0 : it->second; }
    if (k == "core_gain" || k == "intl_fans_gain") {
        auto it = tf.business.mix.find(k == "core_gain" ? "core" : "international");
        return it == tf.business.mix.end() ? 0.0 : 100.0 * (it->second - v.base);
    }
    if (k == "region_vs_rival") {
        const std::string rival = w.L.team(team).rivalId;
        if (!w.teams.count(rival) || w.teams.at(rival).business.fanBaseK <= 0) return 0;
        return tf.business.fanBaseK / w.teams.at(rival).business.fanBaseK;
    }
    if (k == "sellout_losing") return tf.business.books.capacity > 0 && tf.business.books.attendance / tf.business.books.capacity >= 0.97 && share < 0.5 ? 1 : 0;
    if (k == "incidents") return tf.incidentsThisSeason;
    if (k == "hc_changes") {
        int n = 0;
        for (const auto& f : w.firings) n += f.team == team && f.season == season && f.role == "Head coach";
        return n;
    }
    if (k == "unhappy_players") {
        int n = 0;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            const std::string id = morale_level(w, p->id).value("id", std::string());
            n += id == "unhappy" || id == "checked_out";
        }
        return n;
    }
    if (k == "fa_reputation") {
        double s = 0;
        for (const auto& tag : tf.reputation.tags)
            for (const auto& pat : w.reputationData.at("patterns"))
                if (pat.value("id", std::string()) == tag) s += pat.value("faInterest", 0.0);
        return s;
    }
    if (k == "proud") return tf.business.confidence >= v.threshold && r.wins * 2 > r.games ? v.threshold : 0.0;
    if (k == "frugal_playoffs") return cap_use(w, team) <= 0.90 && in_playoffs(w, team) ? 1 : 0;
    if (k == "spend_win") return cap_use(w, team) >= 0.97 && in_playoffs(w, team) ? 1 : 0;
    if (k == "young_snap_share") { // #15 culture goal: the snaps of players 25 or under (%)
        const Young y = young_of(w, team, 99);
        return y.allSnaps > 0 ? 100.0 * y.snaps / y.allSnaps : 0.0;
    }
    if (k == "cap_use_pct") return 100.0 * cap_use(w, team);
    if (k == "parked") return 0; // waits for a system that isn't built yet (sponsors, stadium, sale, meddling)
    known = false;
    return 0;
}

// Seasons since the club last made the playoffs (history only).
int playoff_drought(const World& w, const std::string& team)
{
    int n = 0;
    for (auto it = w.history.rbegin(); it != w.history.rend(); ++it) {
        bool in = false;
        for (const auto& rd : it->bracket.rounds) in = in || played_in_round(rd, team);
        for (const auto& [c, ids] : it->standings.seeds) in = in || std::find(ids.begin(), ids.end(), team) != ids.end();
        if (in) break;
        ++n;
    }
    return n;
}

// ---- Visions (owner.json `visions`, #179): a multi-season mandate chosen from the owner's personality and
// the club's situation. Each season the vision's metric is read at the review; the mode decides how seasons
// count: any (once is enough), count (`need` of the window), every (each season), average (the window's mean),
// end (only the last season).
double vision_metric(const World& w, const std::string& team, const OwnerGoal& v)
{
    const TeamFile& tf = w.teams.at(team);
    const Record r = record_of(w, team);
    const double share = r.games ? (r.wins + 0.5 * (r.games - r.wins - r.losses)) / r.games : 0.0;
    {
        bool known = false;
        const double m = more_metric(w, team, v, known);
        if (known) return m;
    }
    const std::string& k = v.kind;
    if (k == "title") return w.season.bracket.champion == team;
    if (k == "playoffs") return in_playoffs(w, team);
    if (k == "playoff_win") {
        for (const auto& rd : w.season.bracket.rounds)
            for (const auto& g : rd.games)
                if (g.winner == team) return 1;
        return 0;
    }
    if (k == "division") return division_winner(w, team);
    if (k == "wins") return r.wins;
    if (k == "win_share") return share;
    if (k == "winning_record") return r.wins * 2 >= r.games ? 1 : 0;
    if (k == "improve") return share - v.base;
    if (k == "profit" || k == "develop_qb") {
        OwnerGoal g;
        g.kind = k;
        return goal_met(w, team, g);
    }
    if (k == "fill") return tf.business.books.capacity > 0 ? 100.0 * tf.business.books.attendance / tf.business.books.capacity : 0.0;
    if (k == "fan_confidence") return tf.business.confidence;
    if (k == "fan_growth") return v.base > 0 ? 100.0 * (tf.business.fanBaseK / v.base - 1.0) : 0.0;
    if (k == "atmosphere") return tf.business.atmosphere;
    if (k == "revenue_vs_league") {
        double sum = 0;
        for (const auto& t : w.L.teams) sum += w.teams.at(t.id).business.books.revenue();
        return sum > 0 ? tf.business.books.revenue() / (sum / static_cast<double>(w.L.teams.size())) : 0.0;
    }
    if (k == "young_core" || k == "stars" || k == "international_players" || k == "drafted_starters") {
        int n = 0;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            if (k == "young_core") n += p->age <= 25 && p->overall >= 75;
            else if (k == "stars") n += p->overall >= 90;
            else if (k == "international_players") n += p->international;
            else if (p->yearsPro <= 3 && w.files.at(p->id).draftedBy == team)
                if (const SeasonLine* l = w.files.at(p->id).line_of(w.year.season); l && l->gamesStarted >= 8) ++n;
        }
        return n;
    }
    if (k == "facilities") {
        double s = 0;
        for (const auto& [ty, f] : tf.facilities) s += f.level;
        return tf.facilities.empty() ? 0.0 : s / static_cast<double>(tf.facilities.size());
    }
    if (k == "players_approval" || k == "media_approval" || k == "fans_approval") {
        auto it = tf.approval.find(k.substr(0, k.find('_')));
        return it == tf.approval.end() ? 50.0 : it->second;
    }
    if (k == "identity") {
        const std::string s = team_identity(w, team).second;
        return s == "defining" ? 3 : s == "established" ? 2 : s == "emerging" ? 1 : 0;
    }
    return 0;
}

std::string fmt_target(double v)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, std::abs(v - std::round(v)) < 1e-9 ? "%.0f" : "%.2f", v);
    return buf;
}

std::string fill_label(const World& w, std::string s, const OwnerGoal& v, int yearsLeft)
{
    auto sub = [&](const std::string& key, const std::string& val) {
        for (std::size_t at; (at = s.find(key)) != std::string::npos;) s.replace(at, key.size(), val);
    };
    sub("{n}", std::to_string(yearsLeft));
    sub("{seasons}", yearsLeft == 1 ? "season" : "seasons");
    sub("{targetWord}", label_for(w, "attitude", v.threshold)); // #24: attitudes in words, never a number (owner goals)
    sub("{target}", fmt_target(v.kind == "win_share" || v.kind == "improve" ? v.threshold * 100.0 : v.threshold));
    sub("{need}", std::to_string(v.need));
    return s;
}

bool in_range(const Json& when, const char* key, double x)
{
    if (!when.contains(key)) return true;
    const Json& a = when.at(key);
    return x >= a[0].get<double>() && x <= a[1].get<double>();
}

// Picks a vision for the coming seasons. `first`: at league start, a vision already under way (years left
// staggered) so mandates don't all end in the same season.
void choose_vision(World& w, const std::string& team, bool first)
{
    OwnerState& o = w.teams.at(team).owner;
    const Json& V = O(w).at("visions");
    const City& c = w.L.city_of(team);
    const bool abroad = c.region != "north_america" || c.country == "Mexico";
    const double ls = last_share(w, team);
    std::vector<const Json*> ok;
    double total = 0;
    for (const auto& v : V) {
        const Json when = v.contains("when") ? v.at("when") : Json::object();
        bool e = in_range(when, "lastShare", ls) && in_range(when, "market", c.marketIndex);
        for (const char* s : {"patience", "spending", "horizon", "involvement", "motive"}) e = e && in_range(when, s, o.scales[s]);
        if (when.contains("abroad")) e = e && when.at("abroad").get<bool>() == abroad;
        if (when.contains("drought")) e = e && in_range(when, "drought", playoff_drought(w, team));
        if (when.value("hasRival", false)) e = e && w.teams.count(w.L.team(team).rivalId);
        if (v.value("needsBusiness", false)) e = e && business_layer(w) != "off";
        if (!e || v.value("weight", 1.0) <= 0) continue;
        ok.push_back(&v);
        total += v.value("weight", 1.0);
    }
    if (ok.empty()) {
        ok.push_back(&V.at(0));
        total = V.at(0).value("weight", 1.0);
    }
    Rng r(w.seed ^ Rng::hash("vision/" + team + "/" + std::to_string(w.year.season)), 41);
    double pick = r.unit() * total;
    const Json* chosen = ok.back();
    for (const Json* v : ok) {
        pick -= v->value("weight", 1.0);
        if (pick <= 0) {
            chosen = v;
            break;
        }
    }
    // #16 section 4: your plan answer in the interview becomes your first vision
    int forcedYears = 0;
    if (!o.nextVision.empty()) {
        for (const auto& v : V)
            if (v.at("id").get<std::string>() == o.nextVision) chosen = &v;
        forcedYears = o.nextVisionYears;
        o.nextVision.clear();
        o.nextVisionYears = 0;
        first = false;
    }
    const Json& v = *chosen;
    OwnerGoal g;
    g.tier = "vision";
    g.id = v.at("id").get<std::string>();
    g.kind = v.at("kind").get<std::string>();
    g.mode = v.value("mode", std::string("any"));
    g.threshold = v.value("target", 1.0);
    g.need = v.value("need", 1);
    g.years = forcedYears > 0 ? forcedYears : v.value("years", 3);
    int left = g.years;
    if (first && g.mode != "count" && g.mode != "average") left = 1 + static_cast<int>(r.unit() * g.years) % g.years;
    g.startSeason = w.year.season;
    const BusinessState& bs = w.teams.at(team).business;
    g.below = v.value("below", false);
    g.base = g.kind == "fan_growth" ? bs.fanBaseK : g.kind == "improve" ? ls : 0.0;
    if (g.kind == "starters_age_drop") g.base = starters_mean_age(w, team);
    if (g.kind == "tickets_share_gain") g.base = books_ratio(w, team, "tickets", true);
    if (g.kind == "suites_share_gain") g.base = books_ratio(w, team, "suites", true);
    if (g.kind == "ops_share_drop") g.base = books_ratio(w, team, "ops_share", true);
    if (g.kind == "core_gain") g.base = bs.mix.count("core") ? bs.mix.at("core") : 0.0;
    if (g.kind == "intl_fans_gain") g.base = bs.mix.count("international") ? bs.mix.at("international") : 0.0;
    g.label = fill_label(w, v.at("label").get<std::string>(), g, left);
    g.met = -1;
    o.vision = g;
    o.visionDeadline = w.year.season + left - 1;
}

// Reads this season against the vision. Returns +1 met, -1 missed, 0 still open.
int score_vision(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    OwnerGoal& v = o.vision;
    if (v.met != -1 || o.visionDeadline < w.year.season || v.kind.empty()) return 0;
    const double m = vision_metric(w, team, v);
    const bool pass = v.below ? m <= v.threshold + 1e-9 : m >= v.threshold - 1e-9;
    const bool last = o.visionDeadline == w.year.season;
    if (v.mode == "any") {
        if (pass) v.met = 1;
    } else if (v.mode == "count") {
        v.progress += pass;
        if (v.progress >= v.need) v.met = 1;
        else if (v.progress + (o.visionDeadline - w.year.season) < v.need) v.met = 0;
    } else if (v.mode == "every") {
        v.progress += pass;
        if (!pass) v.met = 0;
    } else if (v.mode == "average") {
        v.sum += m;
        ++v.progress;
        if (last) v.met = v.below ? v.sum / v.progress <= v.threshold + 1e-9 : v.sum / v.progress >= v.threshold - 1e-9;
    } else if (v.mode == "end") {
        if (last) v.met = pass;
    }
    if (v.met == -1 && last) v.met = v.mode == "every" ? 1 : 0;
    if (v.met != -1) o.visionDeadline = w.year.season; // settled: a new vision next league year
    return v.met == -1 ? 0 : v.met ? 1 : -1;
}

// ---------------------------------------------------------------- #15 the areas

const std::vector<std::string>& area_ids()
{
    static const std::vector<std::string> ids = {"winning", "development", "culture", "goals", "money"};
    return ids;
}

double sc(const OwnerState& o, const char* k) { return o.scales.count(k) ? o.scales.at(k) : 10; }

void ensure_areas(OwnerState& o)
{
    for (const auto& a : area_ids())
        if (!o.areas.count(a)) o.areas[a] = o.standing; // save migration: every area starts at the old standing
    for (const auto& a : area_ids())
        if (!o.areasWeekAgo.count(a)) o.areasWeekAgo[a] = o.areas[a];
}

double approval_of(const World& w, const std::string& team, const char* g)
{
    auto it = w.teams.at(team).approval.find(g);
    return it == w.teams.at(team).approval.end() ? 50.0 : it->second;
}

int unhappy_count(const World& w, const std::string& team)
{
    OwnerGoal g;
    g.kind = "unhappy_players";
    bool known = false;
    return static_cast<int>(std::lround(more_metric(w, team, g, known)));
}

int holdout_count(const World& w, const std::string& team)
{
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (auto f = w.files.find(p->id); f != w.files.end() && f->second.holdoutUntil >= w.today) ++n;
    return n;
}

void recompute_overall(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    ensure_areas(o);
    double s = 0;
    for (const auto& [a, wt] : owner_area_weights(w, team)) s += wt * o.areas.at(a);
    o.standing = std::clamp(s, 0.0, 100.0);
    w.teams.at(team).approval["owner"] = o.standing; // the owner's approval group is his overall standing (one writer)
}

void add_area(World& w, const std::string& team, const std::string& area, double size, const std::string& text)
{
    OwnerState& o = w.teams.at(team).owner;
    ensure_areas(o);
    const std::string a = o.areas.count(area) ? area : std::string("goals");
    o.areas[a] = std::clamp(o.areas[a] + size, 0.0, 100.0);
    if (!text.empty() && std::abs(size) > 1e-9) {
        o.lines.push_back({w.today, O(w).at("areas").at("names").value(a, a), text, size});
        if (o.lines.size() > 40) o.lines.erase(o.lines.begin());
    }
    recompute_overall(w, team);
}

// The area that pulls overall down the most: its weight x how far it sits under neutral (50)
std::string worst_area(const World& w, const std::string& team)
{
    const OwnerState& o = w.teams.at(team).owner;
    std::string worst = "winning";
    double most = -1e9;
    for (const auto& [a, wt] : owner_area_weights(w, team))
        if (wt > 1e-9 && o.areas.count(a) && wt * (50.0 - o.areas.at(a)) > most) {
            most = wt * (50.0 - o.areas.at(a));
            worst = a;
        }
    return worst;
}

// ---------------------------------------------------------------- #15 section 3 the expectation

// The public roster rank (the power rankings' read: the top 24 public profiles), every club at once
std::map<std::string, int> public_roster_ranks(const World& w)
{
    std::vector<std::pair<double, std::string>> v;
    for (const auto& t : w.L.teams) {
        std::vector<double> s;
        for (const Player* p : w.on_team(t.id, Status::Roster)) s.push_back(public_profile(w, *p));
        std::sort(s.rbegin(), s.rend());
        double sum = 0;
        for (std::size_t i = 0; i < s.size() && i < 24; ++i) sum += s[i];
        v.push_back({-sum, t.id});
    }
    std::sort(v.begin(), v.end());
    std::map<std::string, int> rank;
    for (std::size_t i = 0; i < v.size(); ++i) rank[v[i].second] = static_cast<int>(i) + 1;
    return rank;
}

// The GM's own read (true ratings: the top 24 overalls), every club at once
std::map<std::string, int> true_roster_ranks(const World& w)
{
    std::vector<std::pair<double, std::string>> v;
    for (const auto& t : w.L.teams) {
        std::vector<int> s;
        for (const Player* p : w.on_team(t.id, Status::Roster)) s.push_back(p->overall);
        std::sort(s.rbegin(), s.rend());
        double sum = 0;
        for (std::size_t i = 0; i < s.size() && i < 24; ++i) sum += s[i];
        v.push_back({-sum, t.id});
    }
    std::sort(v.begin(), v.end());
    std::map<std::string, int> rank;
    for (std::size_t i = 0; i < v.size(); ++i) rank[v[i].second] = static_cast<int>(i) + 1;
    return rank;
}

double rank_share(const World& w, int rank, int of)
{
    const Json& E = O(w).at("expectation");
    const double top = E.value("top", 0.75), bottom = E.value("bottom", 0.25);
    return of > 1 ? top + (bottom - top) * (rank - 1) / static_cast<double>(of - 1) : 0.5;
}

// e for `season`: `ls` is the last season's win share (and its record for the Why?), `first` the GM's first season
OwnerExpectation compute_expectation(const World& w, const std::string& team, int season, int rank, int of, double ls, const Record& last, bool first)
{
    const Json& E = O(w).at("expectation");
    const OwnerState& o = w.teams.at(team).owner;
    OwnerExpectation x;
    x.season = season;
    const double proj = rank_share(w, rank, of);
    double wR = E.value("roster", 0.45), wL = E.value("last", 0.30);
    if (first) { // judged on the inherited roster: last season's weight goes to the projection
        wR += wL;
        wL = 0;
    }
    double e = wR * proj + wL * ls + E.value("mean", 0.25) * 0.5;
    char buf[96];
    std::snprintf(buf, sizeof buf, "The media rank our roster %d of %d", rank, of);
    x.why.push_back({buf, proj >= 0.5 ? 1 : -1});
    if (!first && last.games > 0) {
        std::snprintf(buf, sizeof buf, "Last season %d-%d", last.wins, last.losses);
        x.why.push_back({buf, ls >= 0.5 ? 1 : -1});
    }
    const int market = w.L.city_of(team).marketIndex;
    e += E.value("market", 0.01) * (market - 3);
    if (market != 3) x.why.push_back({market > 3 ? "A big market" : "A small market", market > 3 ? 1 : -1});
    const double ot = E.value("owner", 0.02);
    if (sc(o, "horizon") <= 4 || sc(o, "patience") <= 4) {
        e += ot;
        x.why.push_back({"An impatient, win-now owner", 1});
    } else if (sc(o, "horizon") >= 17 && sc(o, "patience") >= 13) {
        e -= ot;
        x.why.push_back({"A patient, long-term owner", -1});
    }
    const int games = season_games(w);
    if (first) {
        e -= E.value("graceWins", 1.0) / games;
        x.why.push_back({"First season: judged on the roster you inherited", -1});
    }
    const Json& C = E.at("clamp");
    e = std::clamp(e, C[0].get<double>(), C[1].get<double>());
    x.share = e;
    x.low = std::clamp(static_cast<int>(std::floor(e * games)), 0, games);
    x.high = std::min(games, x.low + 1);
    for (const auto& row : E.at("ladder"))
        if (e >= row.value("from", 0.0) - 1e-9) {
            x.headline = row.value("headline", std::string());
            break;
        }
    return x;
}

std::string wins_label(int n) { return "Win at least " + std::to_string(n) + " games"; }

// Goals from the expectation's headline row (replaces the old hard-coded templates)
void set_goals(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    o.goals.clear();
    const OwnerExpectation& x = o.expectation;
    const Json& E = O(w).at("expectation");
    const Json* row = &E.at("ladder").back();
    for (const auto& r : E.at("ladder"))
        if (x.share >= r.value("from", 0.0) - 1e-9) {
            row = &r;
            break;
        }
    const int ys = O(w).at("goals").value("youngStarters", 3), yg = O(w).at("goals").value("youngStarts", 8);
    auto add_kind = [&](const std::string& tier, const std::string& kind) {
        if (kind == "wins") add_goal(o, tier, "wins", x.low, wins_label(x.low), x.high);
        else if (kind == "playoffs") add_goal(o, tier, "playoffs", 0, tier == "stretch" ? "Surprise everyone: make the playoffs" : "Make the playoffs");
        else if (kind == "title") add_goal(o, tier, "title", 0, "Win the championship");
        else if (kind == "division") add_goal(o, tier, "division", 0, "Win the division");
        else if (kind == "winning_record") add_goal(o, tier, "winning_record", 0, "A winning record");
        else if (kind == "young_starters")
            add_goal(o, tier, "young_starters", ys, "Show progress: " + std::to_string(ys) + " young players (25 or under) start " + std::to_string(yg) + "+ games");
    };
    add_kind("primary", row->value("primary", std::string("wins")));
    if (row->contains("secondary")) add_kind("secondary", row->value("secondary", std::string("wins")));
    else {
        const bool longTerm = sc(o, "horizon") >= 13, profit = sc(o, "motive") >= 13 && business_layer(w) != "off";
        if (longTerm) add_goal(o, "secondary", "develop_qb", 0, "Develop a young quarterback");
        else if (profit) add_goal(o, "secondary", "profit", 0, "Turn a profit");
        else add_goal(o, "secondary", "fans", 0, "Keep the fans with us");
    }
    if (row->contains("stretch")) add_kind("stretch", row->value("stretch", std::string("playoffs")));
}

// Camp: the expectation is fixed; the win goals take its band
void retarget_goals(OwnerState& o)
{
    for (auto& g : o.goals)
        if (g.kind == "wins" && !g.swapped) {
            g.target = o.expectation.low;
            g.threshold = g.target;
            g.top = o.expectation.high;
            g.label = wins_label(g.target);
        }
}

// ---------------------------------------------------------------- #15 section 4 culture goals

bool lean_fits(const Json& lean, const OwnerState& o)
{
    if (lean.empty()) return false;
    for (auto it = lean.begin(); it != lean.end(); ++it) {
        const double s = sc(o, it.key().c_str());
        if (s < it.value()[0].get<double>() || s > it.value()[1].get<double>()) return false;
    }
    return true;
}

bool culture_needs(const World& w, const std::string& team, const Json& c)
{
    if (c.value("needsBusiness", false) && business_layer(w) == "off") return false;
    const std::string need = c.value("needs", std::string());
    if (need.empty()) return true;
    if (need == "young_qb") {
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->group == "QB" && p->age <= 25) return true;
        return false;
    }
    if (need == "unhappy_now") return unhappy_count(w, team) > 0;
    if (need == "star_expiring") {
        const int cs = cap_season(w);
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->overall >= 85)
                if (auto c2 = w.contracts.find(p->id); c2 != w.contracts.end() && c2->second.last_real_season() == cs) return true;
        return false;
    }
    if (need == "abroad") {
        const City& city = w.L.city_of(team);
        return city.region != "north_america" || city.country == "Mexico";
    }
    return true;
}

OwnerGoal culture_goal(const Json& c)
{
    OwnerGoal g;
    g.tier = "culture";
    g.id = c.value("id", std::string());
    g.kind = c.value("kind", std::string());
    g.threshold = c.value("target", 0.0);
    g.target = static_cast<int>(std::lround(g.threshold));
    g.below = c.value("below", false);
    g.area = c.value("area", std::string("culture"));
    std::string s = c.value("label", std::string());
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.0f", g.threshold);
    for (std::size_t at; (at = s.find("{target}")) != std::string::npos;) s.replace(at, 8, buf);
    g.label = s;
    return g;
}

void draw_culture_goals(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    o.goals.erase(std::remove_if(o.goals.begin(), o.goals.end(), [](const OwnerGoal& g) { return g.tier == "culture"; }), o.goals.end());
    const Json& C = O(w).at("cultureGoals");
    Rng r(w.seed ^ Rng::hash("culture-goals/" + team + "/" + std::to_string(w.year.season)), 61);
    const double inv = sc(o, "involvement");
    int n = 0;
    for (const auto& row : C.at("count"))
        if (inv <= row.value("to", 20.0)) {
            if (r.chance(row.value("one", 0.0))) n = r.chance(row.value("two", 0.0)) ? 2 : 1;
            break;
        }
    std::vector<const Json*> pool;
    std::vector<double> wts;
    for (const auto& c : C.at("list")) {
        if (!culture_needs(w, team, c)) continue;
        bool dup = false;
        for (const auto& g : o.goals) dup = dup || g.kind == c.value("kind", std::string());
        if (dup) continue;
        pool.push_back(&c);
        wts.push_back(lean_fits(c.value("lean", Json::object()), o) ? C.value("leanWeight", 3.0) : 1.0);
    }
    for (int i = 0; i < n && !pool.empty(); ++i) {
        double tot = 0;
        for (double x : wts) tot += x;
        double pick = r.unit() * tot;
        std::size_t k = pool.size() - 1;
        for (std::size_t j = 0; j < pool.size(); ++j) {
            pick -= wts[j];
            if (pick <= 0) {
                k = j;
                break;
            }
        }
        o.goals.push_back(culture_goal(*pool[k]));
        pool.erase(pool.begin() + static_cast<std::ptrdiff_t>(k));
        wts.erase(wts.begin() + static_cast<std::ptrdiff_t>(k));
    }
}

// ---------------------------------------------------------------- #15 section 6 meetings and the final warning

std::string fill_text(std::string s, int n, int g)
{
    for (std::size_t at; (at = s.find("{n}")) != std::string::npos;) s.replace(at, 3, std::to_string(n));
    for (std::size_t at; (at = s.find("{g}")) != std::string::npos;) s.replace(at, 3, std::to_string(g));
    return s;
}

// A condition about `area` over the next `games` (0 = the table's), from `gamesNow`
OwnerCondition make_condition(const World& w, const std::string& team, const std::string& area, int gamesNow, int games, int season, bool warning)
{
    const Json& M = O(w).at("meeting").at(area);
    OwnerCondition c;
    c.area = area;
    c.season = season;
    c.warning = warning;
    const int tableGames = M.value("games", 4);
    const int g = games > 0 ? games : tableGames;
    c.untilGames = gamesNow + g;
    if (area == "winning") c.need = games > 0 ? w.dir.cached("owner/career.json").at("warning").value("finalWins", 6) : M.value("wins", 2);
    if (area == "development") c.need = static_cast<int>(std::lround(M.value("starts", 8) * static_cast<double>(g) / tableGames));
    c.text = fill_text(M.value("text", std::string()), c.need, g);
    return c;
}

// The condition's starting point (when it starts: now, or the first game of the season it's for)
void start_condition(const World& w, const std::string& team, OwnerCondition& c)
{
    if (c.area == "winning") c.base = record_of(w, team).wins;
    else if (c.area == "development") c.base = young_of(w, team, 99).starts;
    else if (c.area == "culture") {
        c.base = w.teams.at(team).incidentsThisSeason;
        c.base2 = unhappy_count(w, team);
    } else if (c.area == "money") c.base = approval_of(w, team, "fans");
}

bool condition_met(const World& w, const std::string& team, const OwnerCondition& c)
{
    if (c.area == "winning") return record_of(w, team).wins - c.base >= c.need;
    if (c.area == "development") return young_of(w, team, 99).starts - c.base >= c.need;
    if (c.area == "culture") return w.teams.at(team).incidentsThisSeason <= c.base && unhappy_count(w, team) <= c.base2;
    if (c.area == "money") return approval_of(w, team, "fans") >= c.base - 1.0;
    // goals: the primary goal back on track
    const OwnerState& o = w.teams.at(team).owner;
    for (const auto& g : o.goals)
        if (g.tier == "primary") return goal_progress(w, team, g) == "On track";
    return true;
}

// ---------------------------------------------------------------- #15 Q5 the swap

double swap_chance(const World& w, const std::string& team, const OwnerGoal& old, const std::vector<OwnerGoal>& repl)
{
    const Json& X = O(w).at("swap");
    const OwnerState& o = w.teams.at(team).owner;
    const auto wt = owner_area_weights(w, team);
    auto weight = [&](const std::string& a) { return wt.count(a) ? wt.at(a) : 0.0; };
    double mean = 0;
    for (const auto& g : repl) mean += weight(content_area(g.kind));
    mean /= std::max<std::size_t>(1, repl.size());
    // fit: how much he cares about the new goals' areas against the other four areas' mean (Winning always
    // outweighs them, so it isn't the yardstick)
    double four = 0;
    for (const char* a : {"development", "culture", "goals", "money"}) four += weight(a);
    four = std::max(0.02, four / 4.0);
    const double fit = std::clamp((content_area(old.kind) == "winning" ? mean / four : mean / std::max(0.02, weight(content_area(old.kind)))) - 1.0, -1.0, 1.0);
    const double p = X.value("base", 0.45) + X.value("fit", 0.25) * fit + X.value("standing", 0.3) * (o.standing - 50) / 100.0 - X.value("meddle", 0.01) * (sc(o, "involvement") - 10);
    const Json& C = X.at("clamp");
    return std::clamp(p, C[0].get<double>(), C[1].get<double>());
}

} // namespace

// ---------------------------------------------------------------- public

std::map<std::string, double> owner_area_weights(const World& w, const std::string& team)
{
    const Json& A = O(w).at("areas");
    const OwnerState& o = w.teams.at(team).owner;
    const bool off = business_layer(w) == "off";
    double win = A.value("winning", 0.55);
    if (sc(o, "horizon") <= 4) win += A.at("winNudge").value("winNow", 0.03);
    if (sc(o, "motive") <= 8) win += A.at("winNudge").value("pride", 0.02);
    std::map<std::string, double> raw;
    const Json& B = A.at("base");
    const Json& S = A.at("shifts");
    raw["development"] = B.value("development", 0.11) + (sc(o, "horizon") >= 17 ? S.at("development").value("horizon17", 0.06) : sc(o, "horizon") >= 13 ? S.at("development").value("horizon13", 0.03) : 0.0);
    raw["culture"] = B.value("culture", 0.11) + (sc(o, "involvement") >= 13 ? S.at("culture").value("meddling", 0.03) : 0.0) + (sc(o, "motive") <= 8 ? S.at("culture").value("pride", 0.03) : 0.0);
    raw["goals"] = B.value("goals", 0.12);
    raw["money"] = off ? 0.0 : B.value("money", 0.11) + (sc(o, "motive") >= 13 ? S.at("money").value("profit", 0.06) : 0.0) + (sc(o, "spending") <= 8 ? S.at("money").value("frugal", 0.03) : 0.0);
    double rawSum = 0;
    for (const auto& [a, v] : raw) rawSum += v;
    std::map<std::string, double> out;
    if (off) { // Money greyed: its weight spreads over the others
        const double total = win + rawSum;
        out["winning"] = win / total;
        for (const auto& [a, v] : raw) out[a] = v / total;
        return out;
    }
    // Winning keeps its share; the other four split the rest
    out["winning"] = win;
    for (const auto& [a, v] : raw) out[a] = rawSum > 0 ? v / rawSum * (1.0 - win) : 0.0;
    return out;
}

std::string owner_area_label(const World& w, const std::string& team, const std::string& area)
{
    const OwnerState& o = w.teams.at(team).owner;
    return standing_label(w, o.areas.count(area) ? o.areas.at(area) : o.standing);
}

std::string owner_area_trend(const World& w, const std::string& team, const std::string& area)
{
    const OwnerState& o = w.teams.at(team).owner;
    if (!o.areas.count(area) || !o.areasWeekAgo.count(area)) return "steady";
    const double d = o.areas.at(area) - o.areasWeekAgo.at(area);
    return d > 1.0 ? "up" : d < -1.0 ? "down" : "steady";
}

std::string owner_importance_word(const World& w, double weight)
{
    // #24's amount ladder (None - Low - Some - Strong - Very strong) at owner.json `areas.importance` cut points
    const Json& L = w.ladders.at("ladders").at("amount").at("words");
    if (weight <= 1e-9) return L[0].get<std::string>();
    const Json& C = O(w).at("areas").at("importance");
    std::size_t i = 0;
    while (i < C.size() && weight >= C[i].get<double>()) ++i;
    return L[std::min<std::size_t>(i + 1, L.size() - 1)].get<std::string>();
}

std::string owner_scale_word(const World& w, const std::string& team, const std::string& scale, bool seen)
{
    const int v = seen ? owner_scale_seen(w, team, scale) : (w.teams.at(team).owner.scales.count(scale) ? w.teams.at(team).owner.scales.at(scale) : 10);
    const Json& Wd = O(w).at("scaleWords");
    if (!Wd.contains(scale)) return "Balanced";
    const std::string lo = Wd.at(scale)[0].get<std::string>(), hi = Wd.at(scale)[1].get<std::string>();
    if (v <= 4) return "Very " + std::string(1, static_cast<char>(std::tolower(static_cast<unsigned char>(lo[0])))) + lo.substr(1);
    if (v <= 8) return lo;
    if (v <= 12) return "Balanced";
    if (v <= 16) return hi;
    return "Very " + std::string(1, static_cast<char>(std::tolower(static_cast<unsigned char>(hi[0])))) + hi.substr(1);
}

std::string owner_goal_progress(const World& w, const std::string& team, const OwnerGoal& g) { return goal_progress(w, team, g); }

Json owner_view(const World& w, const std::string& team)
{
    const OwnerState& o = w.teams.at(team).owner;
    const Json& names = O(w).at("areas").at("names");
    Json areas = Json::array();
    const auto wt = owner_area_weights(w, team);
    for (const auto& a : area_ids()) {
        Json x = Json::object();
        x["id"] = a;
        x["name"] = names.value(a, a);
        x["label"] = owner_area_label(w, team, a);
        x["trend"] = owner_area_trend(w, team, a);
        x["importance"] = owner_importance_word(w, wt.count(a) ? wt.at(a) : 0.0);
        x["greyed"] = a == "money" && business_layer(w) == "off";
        x["score"] = o.areas.count(a) ? std::round(o.areas.at(a) * 10) / 10 : o.standing;
        Json why = Json::array();
        for (auto it = o.lines.rbegin(); it != o.lines.rend() && why.size() < 4; ++it)
            if (it->area == names.value(a, a)) why.push_back(Json::array({it->text, it->size >= 0 ? (it->size >= 4 ? "++" : "+") : (it->size <= -4 ? "--" : "-")}));
        x["why"] = why;
        areas.push_back(x);
    }
    auto goal_json = [&](const OwnerGoal& g, bool judged) {
        Json x = Json::object();
        x["tier"] = g.tier;
        x["label"] = g.label;
        x["area"] = g.tier == "culture" ? names.value(g.area, g.area) : std::string("Goals");
        x["culture"] = g.tier == "culture";
        x["swapped"] = g.swapped;
        x["progress"] = judged ? std::string(g.met > 0 ? "Met" : "Missed") : owner_goal_progress(w, team, g);
        if (judged) {
            x["result"] = g.result;
            x["points"] = std::round(g.points * 10) / 10;
        }
        return x;
    };
    Json goals = Json::array();
    for (const auto& g : o.goals) goals.push_back(goal_json(g, false));
    Json last = Json::array();
    for (const auto& g : o.lastGoals) last.push_back(goal_json(g, true));
    Json why = Json::array();
    for (const auto& [f, s] : o.expectation.why) why.push_back(Json::array({f, s > 0 ? "+" : "-"}));
    Json ex = Json::object();
    ex["season"] = o.expectation.season;
    ex["low"] = o.expectation.low;
    ex["high"] = o.expectation.high;
    ex["headline"] = o.expectation.headline;
    ex["line"] = std::to_string(o.expectation.season) + ": " + std::to_string(o.expectation.low) + "-" + std::to_string(o.expectation.high) + " wins - " + o.expectation.headline;
    ex["fixed"] = o.expectation.fixed;
    ex["why"] = why;
    Json personality = Json::object();
    for (const auto& s : O(w).at("scales")) personality[s.get<std::string>()] = owner_scale_word(w, team, s.get<std::string>(), true);
    Json v = Json::object();
    v["overall"] = standing_label(w, o.standing);
    v["trend"] = standing_trend(w, team);
    v["areas"] = areas;
    v["expectation"] = ex;
    v["goals"] = goals;
    v["lastGoals"] = last;
    v["lastGoalsSeason"] = o.lastGoalsSeason;
    v["personality"] = personality;
    v["tenure"] = o.gmSeasons;
    v["grace"] = o.gmSeasons <= 1 ? std::string(o.gmSeasons == 0 ? "First season: misses count less" : "Second season: misses count a little less") : std::string();
    v["swap"] = Json::object({{"open", o.swapOpen}, {"used", o.swapSeason == w.year.season}});
    Json meeting = Json::object();
    if (o.meeting.untilGames >= 0) meeting = Json::object({{"area", names.value(o.meeting.area, o.meeting.area)}, {"text", o.meeting.text}, {"warning", o.meeting.warning}});
    v["meeting"] = meeting;
    Json fin = Json::object();
    if (o.finalCondition.untilGames >= 0) fin = Json::object({{"season", o.finalCondition.season}, {"area", names.value(o.finalCondition.area, o.finalCondition.area)}, {"text", o.finalCondition.text}});
    v["finalWarning"] = fin;
    return v;
}

void owner_add_area(World& w, const std::string& team, const std::string& area, double size, const std::string& text) { add_area(w, team, area, size, text); }

std::string standing_label(const World& w, double s) { return label_for(w, "attitude", s, "0-100"); } // #24 ladder C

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
        o.areas.clear();
        o.areasWeekAgo.clear();
        ensure_areas(o);
        // the GM has been in the job a while already (#179): tenure staggered so the owners' clocks don't all
        // run out in the same winter; the GM has known the owner that long (you start at 0: seat.cpp)
        const Json& T = O(w).at("firing").contains("startTenure") ? O(w).at("firing").at("startTenure") : Json::array({0, 0});
        const int lo = T[0].get<int>(), hi = T[1].get<int>();
        o.gmSeasons = o.seasonsKnown = lo + static_cast<int>(r.unit() * (hi - lo + 1)) % (hi - lo + 1);
    }
    const auto ranks = public_roster_ranks(w);
    for (const auto& t : w.L.teams) {
        OwnerState& o = w.teams.at(t.id).owner;
        const bool you = !w.userTeam.empty() && t.id == w.userTeam;
        o.expectation = compute_expectation(w, t.id, w.year.season, ranks.at(t.id), static_cast<int>(ranks.size()), last_share(w, t.id), Record{}, you || o.gmSeasons == 0);
        set_goals(w, t.id);
        choose_vision(w, t.id, true);
        recompute_overall(w, t.id);
    }
}

void owner_new_league_year(World& w)
{
    for (const auto& t : w.L.teams) {
        OwnerState& o = w.teams.at(t.id).owner;
        o.seasonsKnown++;
        o.gmSeasons++;
        o.meetingThisSeason = false;
        o.meetingsThisSeason = 0;
        o.meeting = OwnerCondition{};
        o.talksThisSeason = 0;
        o.extraBudgetM = 0; // #15: no review pitch (#79 dropped)
        o.pitchAccepted = false;
        // goals came with the review (#15 section 3); a club the review missed draws them now
        if (o.goals.empty() || o.expectation.season < w.year.season) {
            const auto ranks = public_roster_ranks(w);
            o.expectation = compute_expectation(w, t.id, w.year.season, ranks.at(t.id), static_cast<int>(ranks.size()), last_share(w, t.id), Record{}, o.gmSeasons == 0);
            set_goals(w, t.id);
        }
        if (o.visionDeadline < w.year.season) choose_vision(w, t.id, false);
    }
}

void owner_season_start(World& w)
{
    const auto ranks = public_roster_ranks(w);
    const auto truth = true_roster_ranks(w);
    const int of = static_cast<int>(ranks.size());
    const Json& X = O(w).at("swap");
    for (const auto& t : w.L.teams) {
        OwnerState& o = w.teams.at(t.id).owner;
        ensure_areas(o);
        // the expectation is fixed at camp (the roster after free agency and the draft); the win goals take its band
        Record last;
        if (!w.history.empty()) {
            const auto& st = w.history.back().standings.of(t.id);
            last.wins = st.w;
            last.losses = st.l;
            last.games = st.w + st.l + st.t;
        }
        o.expectation = compute_expectation(w, t.id, w.year.season, ranks.at(t.id), of, last_share(w, t.id), last, o.gmSeasons == 0);
        o.expectation.fixed = true;
        if (o.goals.empty()) set_goals(w, t.id);
        retarget_goals(o);
        draw_culture_goals(w, t.id);
        o.swapOpen = true;
        w.log_tx(t.id, "owner_season_start", "", std::to_string(o.expectation.low) + "-" + std::to_string(o.expectation.high) + " wins: " + o.expectation.headline);
        // an AI GM asks for the swap when his own projection sits well under the win goal (#15 O7: by aggression)
        const bool you = !w.userTeam.empty() && t.id == w.userTeam;
        if (you) continue;
        for (std::size_t i = 0; i < o.goals.size(); ++i) {
            const OwnerGoal& g = o.goals[i];
            if (g.tier != "primary" || g.kind != "wins") continue;
            const double own = rank_share(w, truth.at(t.id), of) * season_games(w);
            if (g.target < own + X.value("aiGap", 2.0)) break;
            const double aggr = w.teams.at(t.id).philosophy.get("aggressive");
            Rng r(w.seed ^ Rng::hash("owner-swap-ai/" + t.id + "/" + std::to_string(w.year.season)), 67);
            if (!r.chance(std::clamp(X.value("aiBase", 0.45) + X.value("aiAggr", 0.04) * (aggr - 10), 0.0, 1.0))) break;
            const auto offers = owner_swap_offers(w, t.id, static_cast<int>(i));
            int best = -1;
            double bp = -1;
            for (std::size_t k = 0; k < offers.size(); ++k) {
                const double p = swap_chance(w, t.id, g, offers[k].goals);
                if (p > bp) {
                    bp = p;
                    best = static_cast<int>(k);
                }
            }
            if (best >= 0) owner_swap(w, t.id, static_cast<int>(i), best);
            break;
        }
    }
}

std::vector<SwapOffer> owner_swap_offers(const World& w, const std::string& team, int goalIndex)
{
    std::vector<SwapOffer> out;
    const OwnerState& o = w.teams.at(team).owner;
    if (goalIndex < 0 || goalIndex >= static_cast<int>(o.goals.size())) return out;
    const OwnerGoal& old = o.goals[static_cast<std::size_t>(goalIndex)];
    if (old.tier == "condition") return out;
    const int ys = O(w).at("goals").value("youngStarters", 3), yg = O(w).at("goals").value("youngStarts", 8);
    auto as_tier = [&](OwnerGoal g, const std::string& tier) {
        g.tier = tier;
        g.area = tier == "culture" ? g.area : std::string("goals");
        g.swapped = true;
        return g;
    };
    auto has = [&](const std::string& kind) {
        for (const auto& g : o.goals)
            if (g.kind == kind) return true;
        return false;
    };
    // one for one: a development goal, the owner's own kind of culture goal, a business goal (2-3 offers)
    if (!has("young_starters")) {
        OwnerGoal g;
        g.kind = "young_starters";
        g.target = ys;
        g.threshold = ys;
        g.label = "Show progress: " + std::to_string(ys) + " young players (25 or under) start " + std::to_string(yg) + "+ games";
        out.push_back({{as_tier(g, old.tier)}, "one_for_one"});
    }
    const Json& C = O(w).at("cultureGoals");
    const Json* best = nullptr;
    for (const auto& c : C.at("list")) {
        if (!culture_needs(w, team, c) || has(c.value("kind", std::string()))) continue;
        if (!best || (lean_fits(c.value("lean", Json::object()), o) && !lean_fits(best->value("lean", Json::object()), o))) best = &c;
    }
    if (best) out.push_back({{as_tier(culture_goal(*best), old.tier)}, "one_for_one"});
    if (!has("fans") && !has("profit")) {
        OwnerGoal g;
        const bool profit = sc(o, "motive") >= 13 && business_layer(w) != "off";
        g.kind = profit ? "profit" : "fans";
        g.label = profit ? "Turn a profit" : "Keep the fans with us";
        out.push_back({{as_tier(g, old.tier)}, "one_for_one"});
    }
    // one for two: the same goal a step easier, plus a smaller development goal
    {
        OwnerGoal a = old;
        if (a.kind == "wins") {
            a.target = std::max(0, a.target - 1);
            a.threshold = a.target;
            a.top = std::max(a.target, a.top - 1);
            a.label = wins_label(a.target);
        } else if (a.kind == "playoffs" || a.kind == "division" || a.kind == "title") {
            a.kind = "winning_record";
            a.label = "A winning record";
        }
        OwnerGoal b;
        b.kind = "young_starters";
        b.target = std::max(1, ys - 1);
        b.threshold = b.target;
        b.label = "Show progress: " + std::to_string(b.target) + " young players (25 or under) start " + std::to_string(yg) + "+ games";
        const std::string smaller = old.tier == "primary" ? "secondary" : "culture";
        b.area = "development";
        if (a.kind != old.kind || a.target != old.target) out.push_back({{as_tier(a, smaller), as_tier(b, smaller)}, "one_for_two"});
    }
    return out;
}

std::string owner_swap(World& w, const std::string& team, int goalIndex, int offerIndex)
{
    OwnerState& o = w.teams.at(team).owner;
    if (!o.swapOpen) return "the swap is only at the camp check-in";
    if (o.swapSeason == w.year.season) return "one swap a season";
    if (goalIndex < 0 || goalIndex >= static_cast<int>(o.goals.size())) return "no such goal";
    const OwnerGoal old = o.goals[static_cast<std::size_t>(goalIndex)];
    if (old.tier == "condition") return "a condition you agreed to can't be swapped";
    const auto offers = owner_swap_offers(w, team, goalIndex);
    if (offerIndex < 0 || offerIndex >= static_cast<int>(offers.size())) return "no such offer";
    o.swapSeason = w.year.season;
    seat_count(w, "owner:swapAsked");
    const double p = swap_chance(w, team, old, offers[static_cast<std::size_t>(offerIndex)].goals);
    Rng r(w.seed ^ Rng::hash("owner-swap/" + team + "/" + std::to_string(w.year.season)), 71);
    if (!r.chance(p)) {
        add_area(w, team, "goals", O(w).at("swap").value("refused", -1.0), "Asked to swap \"" + old.label + "\" (refused)");
        w.log_tx(team, "owner_swap", "", "refused: " + old.label);
        return "refused";
    }
    o.goals.erase(o.goals.begin() + goalIndex);
    std::string got;
    for (const auto& g : offers[static_cast<std::size_t>(offerIndex)].goals) {
        o.goals.push_back(g);
        got += (got.empty() ? "" : " + ") + g.label;
    }
    seat_count(w, "owner:swapAccepted");
    w.log_tx(team, "owner_swap", "", "accepted: " + old.label + " -> " + got);
    return "";
}

void owner_week(World& w, const std::string& team)
{
    OwnerState& o = w.teams.at(team).owner;
    ensure_areas(o);
    o.swapOpen = false; // the swap closes with the first game
    const Json& S = O(w).at("standing");
    const Json& A = O(w).at("areas");
    const Record r = record_of(w, team);
    const double e = o.expectation.season == w.year.season ? o.expectation.share : std::clamp(last_share(w, team), 0.3, 0.7);
    // the record against the expectation, read with a prior of `winPrior` games at the expectation (a 0-2 start says little)
    const double prior = A.value("winPrior", 0.0);
    const double ws = r.games + prior > 0 ? (r.wins + prior * e) / (r.games + prior) : e;
    const double gap = ws - e; // #80: a declared rebuild's losing hurts less for a while; a contender's more
    std::map<std::string, double> target;
    target["winning"] = std::clamp(A.value("winBase", 55.0) + (gap < 0 ? -A.value("winKLoss", 0.0) * gap * gap * direction_loss_scale(w, team) : A.value("winK", 110.0) * gap), 0.0, 100.0);
    {
        double mean = 0;
        for (const auto& t : w.L.teams) mean += young_share(w, t.id);
        mean /= std::max<std::size_t>(1, w.L.teams.size());
        target["development"] = std::clamp(50 + A.value("devK", 150.0) * (young_share(w, team) - mean), 0.0, 100.0);
    }
    {
        const Json& C = A.at("culture");
        double c = 50 + C.value("players", 0.4) * (approval_of(w, team, "players") - 50) + C.value("staff", 0.2) * (approval_of(w, team, "staff") - 50) +
                   C.value("media", 0.2) * (approval_of(w, team, "media") - 50);
        c += C.value("unhappy", -4.0) * unhappy_count(w, team) + C.value("holdout", -4.0) * holdout_count(w, team) + C.value("incident", -3.0) * w.teams.at(team).incidentsThisSeason;
        target["culture"] = std::clamp(c, 0.0, 100.0);
    }
    {
        // fan approval against the league's (league-wide fans run warm; the owner compares his club with the rest)
        double fm = 0;
        for (const auto& t : w.L.teams) fm += approval_of(w, t.id, "fans");
        fm /= std::max<std::size_t>(1, w.L.teams.size());
        target["money"] = std::clamp(50 + A.at("money").value("fans", 0.8) * (approval_of(w, team, "fans") - fm), 0.0, 100.0);
    }
    const double market = 1.0 + S.value("market", 0.08) * (w.L.city_of(team).marketIndex - 3);
    const double pace = S.value("pace", 0.12) * (1.4 - sc(o, "patience") / 20.0) * market;
    o.areasWeekAgo = o.areas;
    o.standingWeekAgo = o.standing;
    for (const auto& [a, tg] : target) o.areas[a] = std::clamp(o.areas[a] + pace * (tg - o.areas[a]), 0.0, 100.0);
    recompute_overall(w, team);
    const std::string label = standing_label(w, o.standing);
    // the owner eases the win goal himself when the starting quarterback is lost for the year early on (no cost)
    if (o.reopenedSeason != w.year.season && r.games > 0 && r.games <= O(w).at("swap").value("reopenWeek", 6)) {
        const Player* qb = nullptr;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (p->group == "QB" && (!qb || p->overall > qb->overall)) qb = p;
        if (qb && w.files.count(qb->id) && w.files.at(qb->id).injuryGames >= season_games(w) - r.games) {
            for (auto& g : o.goals)
                if (g.kind == "wins" && g.target > 0) {
                    g.target -= 1;
                    g.threshold = g.target;
                    g.top = std::max(g.target, g.top - 1);
                    g.label = wins_label(g.target);
                    o.reopenedSeason = w.year.season;
                }
            if (o.reopenedSeason == w.year.season) w.log_tx(team, "owner_reopen", qb->id, "the owner has eased this year's win target (the starting quarterback is out for the year)");
        }
    }
    // #16 section 2: a spell at Low or Very low; a warning in it comes before any firing
    const bool low = label == "Low" || label == "Very low";
    if (low) o.inSpell = true;
    else o.inSpell = o.spellWarned = false;
    // #15 section 6: an emergency meeting the first time overall falls to Low (the warning), or when one area falls
    // to Very low (a warning about that area only); its condition comes from the area
    if (!o.meetingThisSeason) {
        std::string area;
        bool warning = false;
        if (low) {
            area = worst_area(w, team);
            warning = true;
        } else
            for (const auto& [a, wt] : owner_area_weights(w, team))
                if (wt > 1e-9 && standing_label(w, o.areas.at(a)) == "Very low") {
                    area = a;
                    break;
                }
        if (!area.empty()) {
            o.meetingThisSeason = true;
            o.meetingsThisSeason++;
            o.meeting = make_condition(w, team, area, r.games, 0, w.year.season, warning);
            start_condition(w, team, o.meeting);
            if (warning) o.spellWarned = true;
            seat_count(w, "owner:meetings");
            if (!warning) seat_count(w, "owner:areaMeetings");
            w.log_tx(team, "owner_meeting", "", "emergency meeting (" + A.at("names").value(area, area) + "): " + o.meeting.text);
        }
    }
    if (o.meeting.untilGames >= 0 && o.meeting.season == w.year.season && r.games >= o.meeting.untilGames) {
        const bool met = condition_met(w, team, o.meeting);
        if (!met) add_area(w, team, o.meeting.area, O(w).at("meeting").value("miss", -8.0), "Missed the meeting's condition (" + o.meeting.text + ")");
        w.log_tx(team, "owner_meeting", "", met ? "the owner's condition met" : "the owner's condition missed");
        o.meeting.untilGames = -1;
    }
    // #16: the final warning's condition (from the worst area at the review), judged once its games are played
    if (o.finalCondition.season == w.year.season && o.finalCondition.untilGames >= 0) {
        if (o.finalCondition.base2 < 0) { // starts with the season's first game
            o.finalCondition.base2 = 0;
            start_condition(w, team, o.finalCondition);
            if (o.finalCondition.area == "winning" || o.finalCondition.area == "development") o.finalCondition.base = 0;
        }
        if (r.games >= o.finalCondition.untilGames) {
            const bool met = condition_met(w, team, o.finalCondition);
            w.log_tx(team, "owner_final_warning", "", met ? "the final warning's condition met" : "the final warning's condition missed");
            o.finalCondition.untilGames = -1;
            o.finalSeason = -1;
            // #15 section 2 (grace): in-season firing from year 3 only; in year 2 the miss is judged at the review
            if (!met && !seat_search_open(w, team)) {
                o.spellWarned = true;
                if (o.gmSeasons >= O(w).at("firing").value("minSeasons", 2)) {
                    fire_gm(w, team, "missed the final warning (" + o.finalCondition.text + ")");
                    return;
                }
            }
        }
    }
    // #15 O5: the hot seat reaches the news only through leaks (#63), at Low or below
    if (low) {
        Rng hr(w.seed ^ Rng::hash("owner-hot-seat/" + team + "/" + std::to_string(w.today)), 73);
        if (hr.chance(0.25)) add_rumour(w, team, "", "gm_hot_seat", label == "Very low" ? 0.75 : 0.45, "The GM is on the hot seat");
    }
    // a spell at Very low ends with the seat holder fired (only after a warning in this spell; none while a search runs;
    // #15 section 2: never in-season before year 3)
    o.veryLowWeeks = label == "Very low" ? o.veryLowWeeks + 1 : 0;
    if (o.veryLowWeeks >= S.value("firedWeeks", 4) + sc(o, "patience") / 5 && o.spellWarned && o.gmSeasons >= O(w).at("firing").value("minSeasons", 2) &&
        !seat_search_open(w, team))
        fire_gm(w, team, "a spell at Very low standing");
}

void owner_review(World& w)
{
    // #16 section 2: each club's review runs the day after its last game (seat_reviews_due); any still due run now
    for (const auto& t : w.L.teams)
        if (w.teams.at(t.id).owner.reviewedSeason != w.year.season) owner_review_team(w, t.id);
}

void owner_review_team(World& w, const std::string& team)
{
    const Json& G = O(w).at("goals");
    const Json& A = O(w).at("areas");
    OwnerState& o = w.teams.at(team).owner;
    ensure_areas(o);
    o.reviewedSeason = w.year.season;
    const Record rec = record_of(w, team);
    // #15 Q2 grace: misses count less in the first two years, by patience (very patient = the low end)
    const double pat = std::clamp((sc(o, "patience") - 1) / 19.0, 0.0, 1.0);
    double grace = 1.0;
    if (o.gmSeasons <= 1) {
        const Json& Y = O(w).at("grace").at(o.gmSeasons == 0 ? "year1" : "year2");
        grace = Y[1].get<double>() + (Y[0].get<double>() - Y[1].get<double>()) * pat;
    }
    bool primaryMissed = false;
    std::string card;
    std::map<std::string, double> byArea;
    for (auto& g : o.goals) {
        const Scored s = score_goal(w, team, g);
        g.met = s.met ? 1 : 0;
        g.result = s.word;
        g.points = s.points < 0 ? s.points * grace : s.points;
        byArea[g.tier == "culture" ? g.area : std::string("goals")] += g.points;
        primaryMissed = primaryMissed || (g.tier == "primary" && !s.met);
        card += (card.empty() ? "" : "; ") + g.label + ": " + s.word;
        if (g.tier == "culture") {
            seat_count(w, "owner:cultureN");
            if (s.met) seat_count(w, "owner:cultureMet");
        }
    }
    const int vs = score_vision(w, team);
    if (vs) {
        byArea["goals"] += vs > 0 ? G.at("vision").value("met", 15.0) : G.at("vision").value("missed", -15.0) * grace;
        card += "; vision (" + o.vision.label + "): " + (vs > 0 ? "met" : "missed");
    }
    for (const auto& [a, v] : byArea) add_area(w, team, a, v * A.value("goalsScale", 1.0), v >= 0 ? "The season's goals" : "The season's goals (missed)");
    // the review's other area terms: development (own young picks starting, young Pro Bowlers), money (the books),
    // winning (playoff wins)
    {
        const Json& D = A.at("devReview");
        double dv = 0;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            auto f = w.files.find(p->id);
            if (f == w.files.end()) continue;
            const SeasonLine* l = f->second.line_of(w.year.season);
            if (!l) continue;
            if (p->yearsPro <= 3 && f->second.draftedBy == team && l->gamesStarted >= 8) dv += D.value("pickStarter", 2.0);
            if (p->age <= 25 && l->proBowl > 0) dv += D.value("proBowl", 3.0);
        }
        dv = std::min(dv, D.value("max", 10.0));
        if (dv > 0) add_area(w, team, "development", dv, "Young players and our own picks");
    }
    if (business_layer(w) != "off") {
        const Json& M = A.at("money");
        const BusinessState& b = w.teams.at(team).business;
        const double tv = b.books.season == w.year.season ? 0.0 : league_tv_money_m(w, w.year.season);
        const double want = b.ownerShare * (b.books.revenue() + tv);
        if (want > 1e-9) {
            const double ratio = projected_operating_result(w, team) / want;
            const double mv = std::clamp((ratio - M.value("delivered", 0.8)) * M.value("review", 20.0), M.value("reviewMin", -10.0), M.value("reviewMax", 8.0));
            add_area(w, team, "money", mv, mv >= 0 ? "The books" : "The books (short of his share)");
        }
    }
    if (const int pw = playoff_wins(w, team)) add_area(w, team, "winning", A.value("playoffWin", 3.0) * pw, "Playoff wins");
    // the soak's reads: overall labels at the review, the expectation's accuracy
    const std::string label = standing_label(w, o.standing);
    seat_count(w, "owner:labels");
    seat_count(w, "owner:label:" + label);
    if (o.expectation.season == w.year.season && rec.games > 0) {
        const double mid = 0.5 * (o.expectation.low + o.expectation.high);
        seat_count(w, "owner:expN");
        seat_count(w, "owner:expAbs", std::abs(rec.wins - mid));
        seat_count(w, rec.wins > o.expectation.high ? "owner:expAbove" : rec.wins < o.expectation.low ? "owner:expBelow" : "owner:expIn");
    }
    w.log_tx(team, "owner_review", "", card + " -> standing " + label);
    seat_review(w, team, vs); // #16: the resume's season line
    if (label == "Low" || label == "Very low") o.inSpell = true;
    else o.inSpell = o.spellWarned = false;
    // keep what was judged; next season's goals come now (the expectation's first read; fixed at camp)
    o.lastGoals = o.goals;
    o.lastGoalsSeason = w.year.season;
    bool fired = false;
    if (label == "Very low" && primaryMissed && !seat_search_open(w, team)) {
        // #15 section 2 (grace): never fired at the first season's review (a final warning instead)
        if (o.spellWarned && o.gmSeasons + 1 >= O(w).at("firing").value("minSeasons", 2)) {
            fire_gm(w, team, "the season review (" + card + ")");
            fired = true;
        } else {
            // #16 section 2: no warning came in this spell: a final warning instead, its condition from the worst area
            const Json& F = w.dir.cached("owner/career.json").at("warning");
            o.spellWarned = true;
            o.finalSeason = w.year.season + 1;
            o.finalCondition = make_condition(w, team, worst_area(w, team), 0, F.value("finalGames", 10), w.year.season + 1, true);
            o.finalCondition.base2 = -1; // starts with next season's first game
            o.finalWins = o.finalCondition.need;
            o.finalGames = o.finalCondition.untilGames;
            w.log_tx(team, "owner_final_warning", "", "a final warning: " + o.finalCondition.text + " next season");
            seat_count(w, "finalWarnings");
        }
    }
    {
        const auto ranks = public_roster_ranks(w);
        const double share = rec.games ? (rec.wins + 0.5 * (rec.games - rec.wins - rec.losses)) / rec.games : 0.5;
        o.expectation = compute_expectation(w, team, w.year.season + 1, ranks.at(team), static_cast<int>(ranks.size()), share, rec, false);
        set_goals(w, team);
    }
    if (!fired) seat_contract_review(w, team); // #16 section 1: extension, a year, or not renewed; an AI GM may retire
}

double owner_vision_metric(const World& w, const std::string& team, const OwnerGoal& v, bool& known)
{
    static const char* base[] = {"title", "playoffs", "playoff_win", "division", "wins", "win_share", "winning_record", "improve", "profit", "develop_qb", "fill",
                                 "fan_confidence", "fan_growth", "atmosphere", "revenue_vs_league", "young_core", "stars", "international_players",
                                 "drafted_starters", "facilities", "players_approval", "media_approval", "fans_approval", "identity"};
    more_metric(w, team, v, known);
    for (const char* k : base) known = known || v.kind == k;
    return vision_metric(w, team, v);
}

std::string owner_talk(World& w, const std::string& team, const std::string& topic)
{
    OwnerState& o = w.teams.at(team).owner;
    if (o.talksThisSeason >= O(w).at("talks").value("perSeason", 2)) return "";
    o.talksThisSeason++;
    Rng r = w.rng("owner-talk/" + team + "/" + topic);
    const double yes = sc(o, "spending") / 20.0 * 0.6 + o.standing / 100.0 * 0.4;
    std::string ans;
    if (r.chance(yes * 0.6)) ans = "yes";
    else if (r.chance(0.5)) {
        // #15 section 6: the condition matches the topic
        const std::string area = topic.find("facilit") != std::string::npos || topic.find("stadium") != std::string::npos || topic.find("business") != std::string::npos ? "money"
                                 : topic.find("draft") != std::string::npos || topic.find("young") != std::string::npos ? "development"
                                                                                                                      : "winning";
        OwnerGoal g;
        g.tier = "condition";
        if (area == "money") {
            g.kind = "fans_hold";
            g.threshold = std::max(40.0, approval_of(w, team, "fans") - 2.0);
            g.label = "The owner's condition: keep the fans with us";
            ans = "yes_if:fans";
        } else if (area == "development") {
            g.kind = "young_starters";
            g.target = O(w).at("goals").value("youngStarters", 3);
            g.threshold = g.target;
            g.label = "The owner's condition: " + std::to_string(g.target) + " young players start " + std::to_string(O(w).at("goals").value("youngStarts", 8)) + "+ games";
            ans = "yes_if:young " + std::to_string(g.target);
        } else {
            g.kind = "condition";
            g.target = season_games(w) / 2 + 1;
            g.threshold = g.target;
            g.label = "The owner's condition: win at least " + std::to_string(g.target) + " games";
            ans = "yes_if:win " + std::to_string(g.target);
        }
        o.goals.push_back(g);
    } else ans = "no";
    w.log_tx(team, "owner_talk", "", topic + ": " + ans);
    return ans;
}

void fire_gm(World& w, const std::string& team, const std::string& reason)
{
    // #16: the owner fires the seat holder (you on your club, the AI GM elsewhere), only after a warning in this spell
    OwnerState& ow = w.teams.at(team).owner;
    seat_count(w, "firings");
    if (ow.spellWarned) seat_count(w, "firingsWarned");
    // #15 soak reads: the GM's tenure, a first-season firing, the worst area
    seat_count(w, "owner:firedTenure", ow.gmSeasons + 1);
    if (ow.gmSeasons == 0) seat_count(w, "owner:firedFirstSeason");
    if (worst_area(w, team) != "winning") seat_count(w, "owner:firedWorstNotWinning");
    Rng r(w.seed ^ Rng::hash("firing/" + team + "/" + std::to_string(w.today)), 31);
    const bool coach = r.chance(O(w).at("firing").value("coachToo", 0.5));
    if (coach) { // coaches can be replaced any time (#16 Q6): his successor now, from whoever can join today
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == "Head coach") s.leaving = true;
        fill_seat_now(w, team, "Head coach", "the owner fired his predecessor");
        w.firings.push_back({w.year.season, w.today, team, "Head coach", reason});
        w.log_tx(team, "hc_fired", "", reason);
    }
    // the seat: he leaves (an AI GM stays on the books until the new man joins); an interim runs the club until its
    // season is over, then the search (seat.cpp)
    w.firings.push_back({w.year.season, w.today, team, "General manager", reason});
    w.log_tx(team, "gm_fired", "", reason);
    seat_fired(w, team, reason);
    ow.veryLowWeeks = 0;
    ow.finalSeason = -1;
    ow.finalCondition = OwnerCondition{};
    if (coach) { // #44 A4: a new head coach brings schemes, picked toward the GM's leans
        pick_schemes_for_head_coach(w, team);
        const Philosophy& ph = w.teams.at(team).philosophy;
        const std::string po = scheme_preference(w, ph, "offence"), pd = scheme_preference(w, ph, "defence");
        if (!po.empty() || !pd.empty()) {
            ++w.hcSchemeHires[w.year.season];
            if ((!po.empty() && po == w.teams.at(team).offScheme) || (!pd.empty() && pd == w.teams.at(team).defFamily)) ++w.hcSchemeMatches[w.year.season];
        }
    }
    // the owner's fresh start (standing, the fog, a new mandate) comes with the new head of football (seat.cpp)
}

} // namespace fmgmt
