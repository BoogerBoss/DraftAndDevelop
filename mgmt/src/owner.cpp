#include "footballmgmt/staff_career.h"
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
        // #16: the review runs before season_end closes the books, so it reads the season as they'll close
        const double tv = b.books.season == w.year.season ? 0.0 : (business_layer(w) != "off" ? w.businessData.at("tvM").get<double>() : 0.0);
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
    if (g.kind == "condition") return r.wins >= g.target;
    return 0;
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


} // namespace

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
        // the GM has been in the job a while already (#179): tenure staggered so the owners' clocks don't all
        // run out in the same winter; the GM has known the owner that long
        const Json& T = O(w).at("firing").contains("startTenure") ? O(w).at("firing").at("startTenure") : Json::array({0, 0});
        const int lo = T[0].get<int>(), hi = T[1].get<int>();
        o.gmSeasons = o.seasonsKnown = lo + static_cast<int>(r.unit() * (hi - lo + 1)) % (hi - lo + 1);
        set_goals(w, t.id);
        choose_vision(w, t.id, true);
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
        if (o.visionDeadline < w.year.season) choose_vision(w, t.id, false);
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
    const double gap = ws - expected; // #80: a declared rebuild's losing hurts less for a while; a contender's more
    // #41: the staff-harmony and conduct lines (staff and media approval, a little)
    auto group = [&](const char* g) { auto it = w.teams.at(team).approval.find(g); return it == w.teams.at(team).approval.end() ? 50.0 : it->second; };
    const double harmony = (group("staff") - 50) * S.value("staffWeight", 0.05) + (group("media") - 50) * S.value("mediaWeight", 0.05);
    const double target = std::clamp(55 + 110 * (gap < 0 ? gap * direction_loss_scale(w, team) : gap) + fanTerm + harmony, 0.0, 100.0);
    const double market = 1.0 + S.value("market", 0.08) * (w.L.city_of(team).marketIndex - 3);
    const double pace = S.value("pace", 0.12) * (1.4 - o.scales["patience"] / 20.0) * market;
    o.standingWeekAgo = o.standing;
    o.standing = std::clamp(o.standing + pace * (target - o.standing), 0.0, 100.0);
    w.teams.at(team).approval["owner"] = o.standing; // the owner's approval group is his standing
    const std::string label = standing_label(w, o.standing);
    // #16 section 2: a spell at Low or Very low; a warning in it comes before any firing
    if (label == "Low" || label == "Very low") o.inSpell = true;
    else o.inSpell = o.spellWarned = false;
    // an emergency meeting the first time it falls to Low
    if (!o.meetingThisSeason && (label == "Low" || label == "Very low")) {
        o.spellWarned = true;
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
    // #16: the final warning's condition, judged once its games are played
    if (o.finalSeason == w.year.season && o.finalGames > 0 && r.games >= o.finalGames) {
        const bool met = r.wins >= o.finalWins;
        w.log_tx(team, "owner_final_warning", "", met ? "the final warning's condition met" : "the final warning's condition missed");
        o.finalSeason = -1;
        if (!met && !seat_search_open(w, team)) {
            o.spellWarned = true;
            fire_gm(w, team, "missed the final warning (win " + std::to_string(o.finalWins) + " of the first " + std::to_string(o.finalGames) + ")");
            return;
        }
    }
    // a spell at Very low ends with the seat holder fired (only after a warning in this spell; none while a search runs)
    o.veryLowWeeks = standing_label(w, o.standing) == "Very low" ? o.veryLowWeeks + 1 : 0;
    if (o.veryLowWeeks >= S.value("firedWeeks", 4) + o.scales["patience"] / 5 && o.gmSeasons >= O(w).at("firing").value("minSeasons", 2) && o.spellWarned && !seat_search_open(w, team))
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
    const Json& Rv = O(w).at("review");
    {
        const auto& t = w.L.team(team);
        OwnerState& o = w.teams.at(t.id).owner;
        o.reviewedSeason = w.year.season;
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
        const int vs = score_vision(w, t.id);
        if (vs) {
            delta += vs > 0 ? G.at("vision").value("met", 15.0) : G.at("vision").value("missed", -15.0);
            card += "; vision (" + o.vision.label + "): " + (vs > 0 ? "met" : "missed");
        }
        o.standing = std::clamp(o.standing + delta, 0.0, 100.0);
        w.teams.at(t.id).approval["owner"] = o.standing;
        // one pitch for extra money (the AI asks for its weakest facility)
        Rng r(w.seed ^ Rng::hash("owner-pitch/" + t.id + "/" + std::to_string(w.year.season)), 29);
        const double accept = o.scales["spending"] / 25.0 + o.standing / 200.0;
        o.pitchAccepted = r.chance(std::clamp(accept, 0.0, 0.95));
        if (!o.pitchAccepted) o.standing = std::clamp(o.standing + Rv.value("pitchRejected", -2.0), 0.0, 100.0);
        w.log_tx(t.id, "owner_review", "", card + " -> standing " + standing_label(w, o.standing) + (o.pitchAccepted ? "; pitch for facilities money accepted" : "; pitch rejected"));
        seat_review(w, t.id, vs); // #16: the resume's season line
        const std::string label = standing_label(w, o.standing);
        if (label == "Low" || label == "Very low") o.inSpell = true;
        else o.inSpell = o.spellWarned = false;
        if (label == "Very low" && primaryMissed && o.gmSeasons + 1 >= O(w).at("firing").value("minSeasons", 2) && !seat_search_open(w, t.id)) {
            if (o.spellWarned) {
                fire_gm(w, t.id, "the season review (" + card + ")");
                return;
            }
            // #16 section 2: no warning came in this spell: a final warning instead (a condition for next season)
            const Json& F = w.dir.cached("owner/career.json").at("warning");
            o.spellWarned = true;
            o.finalSeason = w.year.season + 1;
            o.finalWins = F.value("finalWins", 6);
            o.finalGames = F.value("finalGames", 10);
            w.log_tx(t.id, "owner_final_warning", "", "a final warning: win " + std::to_string(o.finalWins) + " of the first " + std::to_string(o.finalGames) + " next season");
            seat_count(w, "finalWarnings");
        }
        seat_contract_review(w, t.id); // #16 section 1: extension, a year, or not renewed; an AI GM may retire
    }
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
    // #16: the owner fires the seat holder (you on your club, the AI GM elsewhere), only after a warning in this spell
    OwnerState& ow = w.teams.at(team).owner;
    seat_count(w, "firings");
    if (ow.spellWarned) seat_count(w, "firingsWarned");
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
