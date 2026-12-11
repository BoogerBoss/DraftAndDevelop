#include "footballmgmt/preseason.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/camp_theme.h"
#include "footballmgmt/business.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/health.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

const Json& PS(const World& w) { return w.practiceData.at("preseason"); }

int poisson_draw(Rng& r, double lambda)
{
    if (lambda <= 0) return 0;
    const double L = std::exp(-lambda);
    int k = 0;
    double p = 1.0;
    do {
        ++k;
        p *= r.unit();
    } while (p > L && k < 50);
    return k - 1;
}

// The plan's shares [starters, second string, the rest] for preseason game `week` (1-based) of `count`.
std::array<double, 3> plan_for(const World& w, int week, int count)
{
    const Json& plans = PS(w).at("snapPlans");
    const std::string key = std::to_string(count);
    std::array<double, 3> out{0.25, 0.45, 0.35};
    if (plans.contains(key)) {
        const Json& p = plans.at(key)[static_cast<std::size_t>(std::clamp(week, 1, count) - 1)];
        for (std::size_t i = 0; i < 3; ++i) out[i] = p[i].get<double>();
    } else if (week == count) out = {0.0, 0.55, 0.5}; // any other count: starters sit the last one
    return out;
}

// A team rests its starters the week it practised with its opponent (the real reason clubs hold joint practices).
bool rests_starters(const World& w, const PreseasonGame& g) { return g.joint && PS(w).value("restStartersJointWeek", true); }

std::array<double, 3> team_plan(const World& w, const PreseasonGame& g)
{
    std::array<double, 3> p = plan_for(w, g.week, static_cast<int>(w.year.preseasonGames.size()));
    if (rests_starters(w, g)) { p[1] += p[0]; p[0] = 0.0; }
    return p;
}

// The lineup's strength by the truth: each group's best `starters` overalls among `players` (45 for a missing body),
// averaged, on the same scale as the regular season's chart strength.
double lineup_strength(const World& w, const std::vector<const Player*>& players)
{
    std::map<std::string, std::vector<double>> by;
    for (const Player* p : players) by[p->group].push_back(p->overall);
    double sum = 0;
    int n = 0;
    for (const auto& [g, st] : w.gen.starters) {
        if (g == "ST") continue;
        auto it = by.find(g);
        std::vector<double> v = it == by.end() ? std::vector<double>{} : it->second;
        std::sort(v.rbegin(), v.rend());
        for (int i = 0; i < st; ++i) { sum += i < static_cast<int>(v.size()) ? v[static_cast<std::size_t>(i)] : 45.0; ++n; }
    }
    return n ? sum / n : 60.0;
}

// The healthy roster by practice group (0 starters, 1 second string, 2 the rest).
std::array<std::vector<const Player*>, 3> tiers_of(const World& w, const std::string& team)
{
    std::array<std::vector<const Player*>, 3> t;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (!w.injured(*p)) t[static_cast<std::size_t>(std::clamp(practice_group(w, team, p->id), 0, 2))].push_back(p);
    return t;
}

double team_strength(const World& w, const std::string& team, const std::array<double, 3>& plan)
{
    const auto t = tiers_of(w, team);
    std::vector<const Player*> all, noFirst, rest;
    for (int k = 0; k < 3; ++k)
        for (const Player* p : t[static_cast<std::size_t>(k)]) {
            all.push_back(p);
            if (k >= 1) noFirst.push_back(p);
            if (k >= 2) rest.push_back(p);
        }
    const double s[3] = {lineup_strength(w, all), lineup_strength(w, noFirst), lineup_strength(w, rest)};
    double num = 0, den = 0;
    for (std::size_t k = 0; k < 3; ++k) { num += plan[k] * s[k]; den += plan[k]; }
    return den > 0 ? num / den : s[1];
}

PlayerFile& pre_line(World& w, const std::string& id)
{
    PlayerFile& f = w.file(id);
    if (f.preSeason != w.year.season) { f.preSeason = w.year.season; f.preGames = 0; f.preSnaps = 0; f.preProduction = 0; }
    return f;
}

// The snaps, production, rust and the read this game gives each player who played.
std::map<std::string, double> record_preseason(World& w, const std::string& team, const PreseasonGame& g)
{
    const auto plan = team_plan(w, g);
    const auto t = tiers_of(w, team);
    std::map<std::string, double> shares;
    Rng r = w.rng("preseason-production/" + team);
    for (std::size_t k = 0; k < 3; ++k)
        for (const Player* p : t[k]) {
            const double bs = battle_snap_share(w, team, p->id, plan[0], plan[1]); // #127: a battle splits the starter's snaps
            const double sh = std::min(1.0, bs >= 0 ? bs : plan[k]);
            if (sh <= 0) continue;
            shares[p->id] = sh;
            PlayerFile& f = pre_line(w, p->id);
            ++f.preGames;
            f.preSnaps += sh;
            f.preProduction += sh * ((p->overall - 50) / 25.0 + r.gauss(0, 0.35));
        }
    rust_after_game(w, team, shares); // game snaps clear rust (and set this week's exposure for the staff's read)
    return shares;
}

// Injuries in a preseason game: the regular rate a team-game, on whoever plays, weighted by snaps.
void preseason_injuries(World& w, const std::string& team, const std::map<std::string, double>& shares)
{
    if (!w.rules.sliders.injuries || shares.empty()) return;
    Rng r = w.rng("preseason-injury/" + team);
    const int n = poisson_draw(r, w.policy.injuriesPerTeamPerGame * w.rules.sliders.injuryRate * prevention_mult(w, team) * PS(w).value("injuryScale", 1.0));
    std::vector<std::string> ids;
    std::vector<double> pw;
    for (const auto& [id, sh] : shares) {
        ids.push_back(id);
        pw.push_back(sh * injury_pick_weight(w, *w.player(id), w.files.at(id)));
    }
    for (int k = 0; k < n; ++k) {
        const std::string& id = ids[static_cast<std::size_t>(r.weighted(pw))];
        if (!w.injured(*w.player(id))) inflict_injury(w, team, id, "injury", r);
    }
}

} // namespace

void preseason_schedule(World& w)
{
    // the Preseason plan's picks stay; the head coaches book around them
    std::vector<PreseasonGame> picks;
    if (w.preseasonSeason == w.year.season)
        for (const auto& g : w.preseason)
            if (g.picked) picks.push_back(g);
    w.preseason.clear();
    w.preseasonSeason = w.year.season;
    const int count = static_cast<int>(w.year.preseasonGames.size());
    if (count == 0) return;
    const Json& S = PS(w).at("schedule");
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    // home targets: every team plays 8 home and 8 away in the regular season (Rob 2026-12-08), so the preseason splits
    // evenly; an odd count's extra home game goes to every other club, swapping each season
    std::map<std::string, int> homeTarget, homeHave;
    {
        const int lo = count / 2, extra = count % 2;
        for (std::size_t i = 0; i < teams.size(); ++i)
            homeTarget[teams[i]] = lo + (extra && (i + static_cast<std::size_t>(w.year.season)) % 2 == 0 ? 1 : 0);
    }
    std::map<std::string, std::set<std::string>> met;
    std::map<std::pair<std::string, int>, bool> busy; // (team, week)
    auto add = [&](const std::string& a, const std::string& b, int week, bool joint) {
        // the team further below its home target hosts
        const int needA = homeTarget[a] - homeHave[a], needB = homeTarget[b] - homeHave[b];
        const bool aHome = needA != needB ? needA > needB : (Rng::hash(a + b + std::to_string(w.year.season)) & 1u);
        PreseasonGame g;
        g.week = week;
        g.day = w.year.preseasonGames[static_cast<std::size_t>(week - 1)];
        g.home = aHome ? a : b;
        g.away = aHome ? b : a;
        g.joint = joint;
        g.id = "S" + std::to_string(w.year.season) + "-" + std::to_string(week) + "-" + g.home + "-" + g.away;
        ++homeHave[g.home];
        met[a].insert(b);
        met[b].insert(a);
        busy[{a, week}] = busy[{b, week}] = true;
        w.preseason.push_back(g);
    };
    // the week two camps' joint practices fall in (the first preseason game after their last joint day), else 0
    const int campStart = w.year.day_of("camp");
    auto joint_week = [&](const std::string& a, const std::string& b) {
        for (const auto& jb : w.teams.at(a).joint) {
            if (jb.partner != b || jb.days.empty()) continue;
            const int lastDay = campStart + jb.days.back();
            for (int k = 0; k < count; ++k)
                if (w.year.preseasonGames[static_cast<std::size_t>(k)] >= lastDay) return k + 1;
        }
        return 0;
    };
    // 0. the picks, as booked
    for (PreseasonGame g : picks) {
        g.joint = joint_week(g.home, g.away) == g.week;
        ++homeHave[g.home];
        met[g.home].insert(g.away);
        met[g.away].insert(g.home);
        busy[{g.home, g.week}] = busy[{g.away, g.week}] = true;
        w.preseason.push_back(g);
    }
    // 1. joint-practice partners meet in the week of their practices
    for (const auto& a : teams)
        for (const auto& jb : w.teams.at(a).joint) {
            if (!jb.host || jb.days.empty()) continue; // once a pair, by the host
            const int week = joint_week(a, jb.partner);
            if (!week || busy[{a, week}] || busy[{jb.partner, week}] || met[a].count(jb.partner)) continue;
            add(a, jb.partner, week, true);
        }
    // 2. the rest pair up week by week: each club asks for the partner it likes best (outside the division, the other
    // conference, coaches who get on, not too far, not met yet), in a seeded order
    for (int week = 1; week <= count; ++week) {
        // a greedy pass can leave the last two clubs with only a rematch: try other orders (up to 20) before allowing one
        std::vector<std::pair<std::string, std::string>> pairs;
        for (int attempt = 0; attempt < 20; ++attempt) {
            Rng r = w.rng("preseason-schedule/" + std::to_string(week) + (attempt ? "/" + std::to_string(attempt) : ""));
            std::vector<std::string> order = teams;
            r.shuffle(order);
            std::set<std::string> taken;
            for (const auto& t : teams)
                if (busy[{t, week}]) taken.insert(t);
            pairs.clear();
            bool rematch = false;
            for (const auto& a : order) {
                if (taken.count(a)) continue;
                std::string best;
                double bestScore = -1e18;
                for (const auto& b : teams) {
                    if (b == a || taken.count(b)) continue;
                    double s = r.unit() * S.value("noise", 1.0);
                    if (met[a].count(b)) s -= S.value("rematch", 5.0);
                    if (w.L.same_division(a, b)) s -= S.value("division", 2.0);
                    if (!w.L.same_conference(a, b)) s += S.value("otherConference", 0.3);
                    const std::string rel = head_coach_relation(w, a, b);
                    if (rel == "liked") s += S.value("liked", 0.4);
                    if (rel == "hostile") s -= S.value("hostile", 1.0);
                    s -= S.value("perThousandKm", 0.25) * w.L.distance_km(a, b) / 1000.0;
                    if (s > bestScore) { bestScore = s; best = b; }
                }
                if (best.empty()) continue;
                rematch = rematch || met[a].count(best);
                taken.insert(a);
                taken.insert(best);
                pairs.push_back({a, best});
            }
            if (!rematch) break;
        }
        for (const auto& [a, b] : pairs) add(a, b, week, false);
    }
    std::stable_sort(w.preseason.begin(), w.preseason.end(), [](const PreseasonGame& x, const PreseasonGame& y) { return x.week < y.week; });
    for (const auto& g : w.preseason)
        if (!g.picked) w.log_tx(g.home, "preseason_game", "", "Preseason week " + std::to_string(g.week) + ": hosts " + w.L.team(g.away).name + (g.joint ? " (joint-practice partners)" : ""), g.away);
}

// ------------------------------------------------------------------ the Preseason plan

namespace {

void start_picks(World& w)
{
    if (w.preseasonSeason == w.year.season) return;
    w.preseason.clear();
    w.preseasonSeason = w.year.season;
}

std::string closed_why(const World& w)
{
    if (w.preseasonBookedSeason == w.year.season) return "the Preseason plan is closed: the head coaches have booked this year's";
    if (w.today > preseason_plan_day(w)) return "the Preseason plan closed with the offseason programme's first day";
    return "";
}

void drop_joint(World& w, const std::string& team, const std::string& partner)
{
    auto& a = w.teams.at(team).joint;
    a.erase(std::remove_if(a.begin(), a.end(), [&](const JointBooking& x) { return partner.empty() || x.partner == partner; }), a.end());
    for (auto& [id, tf] : w.teams)
        if (id != team)
            tf.joint.erase(std::remove_if(tf.joint.begin(), tf.joint.end(), [&](const JointBooking& x) { return x.partner == team && (partner.empty() || id == partner); }), tf.joint.end());
}

} // namespace

int preseason_plan_day(const World& w) { return w.year.day_of("offseason_phase1"); }

bool preseason_plan_open(const World& w) { return closed_why(w).empty(); }

std::string preseason_book_game(World& w, const std::string& team, int week, const std::string& opponent, bool home)
{
    if (const std::string why = closed_why(w); !why.empty()) return why;
    const int count = static_cast<int>(w.year.preseasonGames.size());
    if (week < 1 || week > count) return "pick a preseason week from 1 to " + std::to_string(count);
    if (opponent == team || !w.teams.count(opponent) || !w.teams.count(team)) return "pick another team";
    start_picks(w);
    for (const auto& g : w.preseason) {
        const bool mine = g.home == team || g.away == team, theirs = g.home == opponent || g.away == opponent;
        if (mine && theirs) return "you already play " + w.L.team(opponent).name + " in week " + std::to_string(g.week);
        if (g.week != week) continue;
        if (mine) return "you already have a game in week " + std::to_string(week);
        if (theirs) return w.L.team(opponent).name + " already play in week " + std::to_string(week);
    }
    PreseasonGame g;
    g.week = week;
    g.day = w.year.preseasonGames[static_cast<std::size_t>(week - 1)];
    g.home = home ? team : opponent;
    g.away = home ? opponent : team;
    g.picked = true;
    g.id = "S" + std::to_string(w.year.season) + "-" + std::to_string(week) + "-" + g.home + "-" + g.away;
    w.preseason.push_back(g);
    std::stable_sort(w.preseason.begin(), w.preseason.end(), [](const PreseasonGame& x, const PreseasonGame& y) { return x.week < y.week; });
    w.teams.at(team).preseasonPlanSeason = w.year.season;
    w.log_tx(team, "preseason_game", "", "Preseason week " + std::to_string(week) + ": " + (home ? "hosts " : "at ") + w.L.team(opponent).name + " (booked in the Preseason plan)", opponent);
    return "";
}

std::string preseason_cancel_game(World& w, const std::string& team, int week)
{
    if (const std::string why = closed_why(w); !why.empty()) return why;
    if (w.preseasonSeason != w.year.season) return "no game booked in week " + std::to_string(week);
    for (auto it = w.preseason.begin(); it != w.preseason.end(); ++it)
        if (it->week == week && it->picked && (it->home == team || it->away == team)) {
            w.preseason.erase(it);
            return "";
        }
    return "no game booked in week " + std::to_string(week);
}

std::string preseason_book_joint(World& w, const std::string& team, const std::string& partner, bool host)
{
    if (const std::string why = closed_why(w); !why.empty()) return why;
    const std::string err = book_joint_practice(w, team, partner, host, true);
    if (!err.empty()) return err;
    TeamFile& tf = w.teams.at(team);
    tf.jointDelegated = false;
    tf.preseasonPlanSeason = w.year.season;
    return "";
}

std::string preseason_cancel_joint(World& w, const std::string& team, const std::string& partner)
{
    if (const std::string why = closed_why(w); !why.empty()) return why;
    TeamFile& tf = w.teams.at(team);
    if (std::none_of(tf.joint.begin(), tf.joint.end(), [&](const JointBooking& x) { return x.partner == partner; })) return "no joint practice booked with that team";
    drop_joint(w, team, partner);
    tf.jointDelegated = false;
    tf.preseasonPlanSeason = w.year.season;
    return "";
}

std::string preseason_no_joint(World& w, const std::string& team)
{
    if (const std::string why = closed_why(w); !why.empty()) return why;
    drop_joint(w, team, "");
    TeamFile& tf = w.teams.at(team);
    tf.jointDelegated = false;
    tf.preseasonPlanSeason = w.year.season;
    return "";
}

std::string preseason_delegate(World& w, const std::string& team)
{
    if (const std::string why = closed_why(w); !why.empty()) return why;
    drop_joint(w, team, "");
    if (w.preseasonSeason == w.year.season)
        w.preseason.erase(std::remove_if(w.preseason.begin(), w.preseason.end(), [&](const PreseasonGame& g) { return g.picked && (g.home == team || g.away == team); }), w.preseason.end());
    TeamFile& tf = w.teams.at(team);
    tf.jointDelegated = true;
    tf.preseasonPlanSeason = -1;
    return "";
}

void preseason_plan_book(World& w)
{
    if (w.preseasonBookedSeason == w.year.season) return;
    joint_practices_book(w);  // #19: the head coaches' joint practices, around the ones already booked
    preseason_schedule(w);    // then the games, around the picks
    w.preseasonBookedSeason = w.year.season;
}

void preseason_new_league_year(World& w)
{
    w.preseason.clear();
    w.preseasonSeason = -1;
    for (auto& [id, tf] : w.teams) {
        tf.joint.clear();
        tf.jointScouted.clear();
        tf.jointDelegated = true;
        tf.preseasonPlanSeason = -1;
    }
}

void play_preseason_if_due(World& w)
{
    if (w.preseasonSeason != w.year.season) return;
    const Json& E = PS(w).at("effects");
    for (auto& g : w.preseason) {
        if (g.played || g.day != w.today) continue;
        // a game day: the charts as for a regular game (your holes and injured covered for this game only)
        GameDayCharts gameCharts(w);
        build_depth_chart(w, g.home);
        build_depth_chart(w, g.away);
        const auto plan = team_plan(w, g);
        std::map<std::string, double> strength{{g.home, team_strength(w, g.home, plan)}, {g.away, team_strength(w, g.away, plan)}};
        Rng r(w.seed ^ Rng::hash("pregame/" + g.id), Rng::hash(g.id) | 1u);
        const ScoreLine sc = placeholder_score(w.L, w.placeholder, strength, g.home, g.away, false, true, r); // no overtime: a tie stands
        g.homeScore = sc.home;
        g.awayScore = sc.away;
        g.played = true;
        for (const std::string* side : {&g.home, &g.away}) {
            const auto shares = record_preseason(w, *side, g);
            preseason_injuries(w, *side, shares);
            // morale: the win or loss lands at effects.morale of a regular game's (ties: nothing)
            const int mine = *side == g.home ? g.homeScore : g.awayScore, theirs = *side == g.home ? g.awayScore : g.homeScore;
            if (mine != theirs) {
                const bool won = mine > theirs;
                for (Player* p : w.on_team(*side, Status::Roster))
                    if (!w.injured(*p)) add_mood_reason(w, p->id, won ? "win" : "loss", won ? "a preseason win" : "a preseason loss", E.value("morale", 0.2) * tone_mult(w, *side, won));
            }
            GameResult res{g.id, g.week, g.home, g.away, g.homeScore, g.awayScore};
            fans_preseason_game(w, *side, res, E.value("fans", 0.2));
        }
        business_preseason_gate(w, g.home, g.away);
        scouting_after_game(w, g.home, g.away); // playing a team scouts part of its roster
        w.log_tx(g.home, "preseason_result", "", "Preseason: " + w.L.team(g.home).name + " " + std::to_string(g.homeScore) + ", " + w.L.team(g.away).name + " " + std::to_string(g.awayScore), g.away);
    }
}

double preseason_snaps(const World& w, const Player& p)
{
    const auto f = w.files.find(p.id);
    return f == w.files.end() || f->second.preSeason != w.year.season ? 0.0 : f->second.preSnaps;
}

double preseason_share(const World& w, const std::string& team, const std::string& playerId, int week)
{
    const PreseasonGame* g = preseason_game_of(w, team, week);
    if (!g) return 0.0;
    const auto plan = team_plan(w, *g);
    if (const double bs = battle_snap_share(w, team, playerId, plan[0], plan[1]); bs >= 0) return std::min(1.0, bs); // #127 position battles
    return std::min(1.0, plan[static_cast<std::size_t>(std::clamp(practice_group(w, team, playerId), 0, 2))]);
}

const PreseasonGame* preseason_game_of(const World& w, const std::string& team, int week)
{
    if (w.preseasonSeason != w.year.season) return nullptr;
    for (const auto& g : w.preseason)
        if (g.week == week && (g.home == team || g.away == team)) return &g;
    return nullptr;
}

} // namespace fmgmt
