#pragma once

// The team adapter (mgmt queue item 1, sim hookups; docs/handoffs/sim-integration-notes.md sections 2, 3.7-3.11):
// a management team on game day into the sim's fsim::Team, and a league game into fsim::GameSetup. Header-only and
// on the management side, like sim_coaching.h, so the sim stays free of management code and the management library
// stays free of the sim (only code that links both - tests, tools, the Unreal module - includes it).
//
// What it fills, from the TRUE ratings (never the fog; notes section 2) of healthy players on the depth chart:
// - the QB, with pocket presence (QbRatings::pocket) and the QB realism split: pre-snap, recognition, progressions,
//   anticipation and the three accuracies by depth (02-people names);
// - the line, the receivers and the back, the tight end as a player (Team::tight_end, person kPersonTE; te_block his
//   blocking) and the fullback's blocking;
// - the four rushers, the seven defenders (the nickel corner in 2, the dime's sixth back in 3, the Mike in 4) and the
//   base linebackers (backer 0 the Sam, backer 1 the Will - the nickel's second linebacker);
// - the bench, the kicker, the punter, the returner, the eight-man special-teams core and the special-teams depth
//   chart (the sim's default chart with the chart's gunners and returners placed);
// - each man's carried fatigue and season wear by person;
// - the coaching (apply_coaching, with the special-teams duty).
// SimRoster says which player is each person, so snaps, loads and injuries can be read back by player.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/health.h"
#include "footballmgmt/sim_coaching.h"
#include "footballmgmt/tendencies.h"
#include "footballsim/tendency.h"
#include "footballmgmt/world.h"
#include "footballsim/game.h"

namespace fmgmt {

// Which management player is each sim person ("" = a default body: nobody fit the slot).
struct SimRoster {
    std::array<std::string, fsim::kPeople> person{};
};

namespace sim_team_detail {

inline int clamp100(double v) { return std::clamp(static_cast<int>(std::lround(v)), 0, 100); }

// #89 13-15: the league's mean of a rating over the rostered players of a group (Reader::move). fill_sim_team works
// them out once for the team it fills (MoveMeansScope); outside it, each call walks the league.
struct MoveMeans {
    std::map<std::pair<std::string, int>, double> mean; // (group, rating index) -> mean
};
inline thread_local const MoveMeans* g_move_means = nullptr;
inline double league_mean(const World& w, const std::string& group, int idx)
{
    if (g_move_means) {
        const auto it = g_move_means->mean.find({group, idx});
        if (it != g_move_means->mean.end()) return it->second;
    }
    double sum = 0;
    int n = 0;
    for (const auto& t : w.L.teams)
        for (const Player* q : w.on_team(t.id, Status::Roster))
            if (q->group == group) {
                sum += q->rating_i(idx);
                ++n;
            }
    return n == 0 ? -1 : sum / n;
}
struct MoveMeansScope {
    MoveMeans m;
    const MoveMeans* prev = g_move_means;
    explicit MoveMeansScope(const World& w)
    {
        std::map<std::pair<std::string, int>, std::pair<double, int>> acc;
        const int keys[3] = {w.pd.rating("acceleration"), w.pd.rating("agility"), w.pd.rating("change_of_direction")};
        for (const auto& t : w.L.teams)
            for (const Player* q : w.on_team(t.id, Status::Roster))
                for (int k : keys) {
                    auto& a = acc[{q->group, k}];
                    a.first += q->rating_i(k);
                    ++a.second;
                }
        for (const auto& [key, a] : acc) m.mean[key] = a.first / a.second;
        g_move_means = &m;
    }
    ~MoveMeansScope() { g_move_means = prev; }
    MoveMeansScope(const MoveMeansScope&) = delete;
    MoveMeansScope& operator=(const MoveMeansScope&) = delete;
};

// Penalty proneness (1-20) to penalty discipline (0-99): 1 -> 95, 10.5 -> 75, 20 -> 50 (audit F1).
inline int penalty_discipline(double proneness)
{
    const double x = std::clamp(proneness, 1.0, 20.0);
    const double d = x <= 10.5 ? 95 - (x - 1) * 20 / 9.5 : 75 - (x - 10.5) * 25 / 9.5;
    return static_cast<int>(std::lround(d));
}
struct Reader {
    const World& w;
    const Player& p;
    int r(const char* key) const { return p.rating_i(w.pd.rating(key)); }
    // A rating that may not be on the cards yet (#89: a key the Management build is renaming): the first that exists.
    int r_or(const char* key, const char* fallback) const
    {
        try {
            return r(key);
        } catch (const DataError&) {
            return r(fallback);
        }
    }
    double avg(std::initializer_list<const char*> keys) const
    {
        double s = 0;
        for (const char* k : keys) s += r(k);
        return s / static_cast<double>(keys.size());
    }
    int hidden(const char* key) const { return std::clamp(p.trait_h(w.pd, key), 1, 20); }
    // #74: tendencies are 1-20 in management; the sim reads 0-100. Each player's effective tendency carries the game
    // plan's lean (his coachability x the game-plan coach's preparation), so the sim's own dials stay at 0.
    int tend(const char* key) const { return fsim::tendency_100(effective_tendency(w, p.teamId, p, key)); }
    int personality(const char* key) const
    {
        const int i = w.pd.trait(key);
        return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? std::clamp(p.personality[static_cast<std::size_t>(i)], 1, 20) : 10;
    }
    // #89 13-15: a movement rating (acceleration, agility, change of direction) against his position across the
    // league: 75 + (his - the mean of every rostered player in his group). The sim's scale is within a position (Rob:
    // a 99 and a 50 at the same position about 0.15 s apart over 10 yards); the differences between positions stay
    // in speed and strength. (Against the whole roster, not positions.json's starter means: those sit 7-16 points
    // above the rosters by group, and unevenly, which tilted the league toward the offence.)
    int move(const char* key) const
    {
        const int i = w.pd.rating(key);
        const double mean = league_mean(w, p.group, i);
        return mean < 0 ? p.rating_i(i) : clamp100(75 + p.rating_i(i) - mean);
    }
    fsim::Scalar kg() const { return fsim::Scalar(p.body.weightLb * 0.4536); }
    // Penalty proneness 1-20 (hidden) to the sim's 0-99 penalty discipline (person-bible, Penalty proneness, Locked
    // 2026-11-30 #91; audit F1): 1 -> 95, 10.5 -> 75, 20 -> 50, straight between (the sim's curve then gives about
    // x0.12 to x2.46 the average flags).
    int penalties() const { return penalty_discipline(hidden("penalty_proneness")); }
};

// The cards' defensive backs are "CB" and "S" ("DB" was the old single group; kept so old saves still read).
inline bool defensive_back(const std::string& g) { return g == "CB" || g == "S" || g == "DB"; }
// #93 / #90: toughness (0-99), leadership (management's 0-99 to the sim's 1-20) and his in-game injury risk.
template <class R> void game_traits(const World& w, const Player& p, R& r)
{
    const Reader x{w, p};
    r.toughness = x.r("toughness");
    r.leadership = std::clamp(static_cast<int>(std::lround(1 + 19.0 * x.r("leadership") / 99.0)), 1, 20);
    const auto f = w.files.find(p.id);
    r.injury_risk = f == w.files.end() ? fsim::Scalar(1) : fsim::Scalar(in_game_injury_risk(w, p, f->second, p.teamId));
}
inline bool defensive_group(const std::string& g) { return g == "DL" || g == "Edge" || g == "LB" || defensive_back(g); }

// A skill player (receivers, backs, tight ends, defenders, returners, the core).
// The full rating card (Rob 2026-12-02, #92): every on-field rating for every player, so a man doing another position's
// job plays it with his own rating (the sim's card.h). The movement ratings against his position, as the fields; the
// rest as they are.
inline fsim::RatingCard full_card(const Reader& x)
{
    fsim::RatingCard c;
    for (int i = 0; i < fsim::kRatingCount; ++i) {
        const auto r = static_cast<fsim::Rating>(i);
        const char* k = fsim::rating_key(r);
        const bool move = r == fsim::Rating::Acceleration || r == fsim::Rating::Agility || r == fsim::Rating::ChangeOfDirection;
        try {
            c.set(r, move ? x.move(k) : x.r(k));
        } catch (const DataError&) {
            // (a rating not on this save's cards: unsent)
        }
    }
    return c;
}

inline fsim::SkillRatings skill(const World& w, const Player& p)
{
    const Reader x{w, p};
    fsim::SkillRatings s;
    s.speed = x.r("speed");
    s.acceleration = x.move("acceleration"); // #89 13-15: the movement ratings (rulebook 39), against his position
    s.agility = x.move("agility");
    s.change_of_direction = x.move("change_of_direction");
    s.route_running = clamp100(x.avg({"short_routes", "medium_routes", "deep_routes"}));
    // #89 C: each depth on its own (a route reads its depth's rating; the mean stays for the blends).
    s.short_routes = x.r("short_routes");
    s.medium_routes = x.r("medium_routes");
    s.deep_routes = x.r("deep_routes");
    s.hands = x.r("catching");
    s.anticipation = x.r("anticipation"); // #89 A (catchers), C (defenders): anticipation alone; play recognition has its own field
    s.play_recognition = x.r("play_recognition");
    s.pursuit = x.r("pursuit");
    s.hustle = x.r("hustle");
    s.shoots_gaps = x.tend("shoots_gaps");
    s.ball_skills = defensive_group(p.group) ? clamp100(x.avg({"interceptions", "pass_breakups"})) : x.r("spectacular_catch");
    if (defensive_group(p.group)) { // #89 C: the breakup and the pick apart
        s.pass_breakups = x.r("pass_breakups");
        s.interceptions = x.r("interceptions");
        s.route_squeeze = x.r("route_squeeze"); // #89 T3-29: the downfield contest on a vertical
    } else {
        s.catch_traffic = x.r("catch_in_traffic"); // #89 17: the fight for it; spectacular catch keeps the acrobatic ball
        s.hand_fighting = x.r("hand_fighting");    // #89 T3-28: ... and the hands downfield
    }
    s.ball_tracking = x.r("ball_tracking");
    s.jumping_reach = x.r("jumping_reach"); // #89 T2-16
    s.weight = x.kg();
    s.elusiveness = clamp100(x.avg({"spin", "dead_leg", "jump_cut", "hurdle", "stop_and_go"}));
    // #89 T3-32: and each juke on its own (a move reads its own; the average stays his elusiveness between moves)
    s.spin = x.r("spin");
    s.dead_leg = x.r("dead_leg");
    s.jump_cut = x.r("jump_cut");
    s.hurdle = x.r("hurdle");
    s.stop_go = x.r("stop_and_go");
    s.break_tackle = x.r("break_tackle");
    s.trucking = x.r("trucking");
    s.leg_drive = x.r("trucking"); // #89 T2-25: the card's Leg drive (key "trucking") takes the churn reads too
    s.stiff_arm = x.r("stiff_arm");
    s.balance = x.r("balance");
    s.reach_for_it = x.tend("reach_for_it");
    s.willingness = x.tend("willingness");
    s.vision = x.r("vision");
    s.ball_security = x.r("ball_security");
    s.tackling = x.r("tackling");
    s.block_shedding = x.r("block_shedding");
    s.hit_power = x.r("hit_power");
    s.man_coverage = x.r("man_coverage");
    s.press = x.r("press");
    s.release = x.r("release");
    // #89 step A: the coverage ratings alone (the sim plays each as its old blend if not sent).
    s.zone_coverage = x.r("zone_coverage");
    s.coverage_footwork = x.r("coverage_footwork");
    s.flip_hips = x.r("flip_hips");
    s.coverage_recognition = x.r_or("coverage_recognition", "finding_space"); // finding space until the rename lands
    s.penalties = x.penalties();
    s.scheme = x.r("scheme_discipline"); // #89 G
    s.presnap = x.r("pre_snap");         // #89 H: the Mike's and the safeties' calls
    s.blocking = x.r("blocking_in_space");
    s.consistency = x.hidden("consistency");
    s.concentration = x.hidden("concentration");
    s.clutch = x.hidden("clutch");
    s.aggression = x.tend("aggression");
    s.ball_hawk = x.tend("ball_hawk");
    s.hit_or_wrap = x.tend("hit_or_wrap");
    s.seeks_contact = x.tend("seeks_contact");
    s.bounce = x.tend("bounce");
    s.patience = x.tend("patience");
    s.fair_catch = x.tend("fair_catch");
    s.over_middle = x.tend("over_the_middle");
    s.stamina = x.r("stamina");
    s.recovery = x.r("recovery"); // #89 C: energy back between plays
    s.resilience = x.personality("resilience");
    game_traits(w, p, s); // #93 / #90
    s.card = full_card(x); // (#92: every rating)
    return s;
}

// A blocker (offensive line, the tight end and fullback as blockers): pass and run blocking averaged, since the sim
// keeps one set per man.
inline fsim::LinemanRatings blocker(const World& w, const Player& p)
{
    const Reader x{w, p};
    fsim::LinemanRatings l;
    l.strength = x.r("strength");
    // #89 D: the pass set (what a pass play reads) and the run set (what a designed run reads).
    l.footwork = x.r("pass_block_footwork");
    l.technique = x.r("pass_block_technique");
    l.run_footwork = x.r("run_block_footwork");
    l.run_technique = x.r("run_block_technique");
    l.run_power = x.r("run_block_power");
    l.balance = x.r("balance");
    l.anticipation = x.r("anticipation"); // #89 C: alone; pre-snap is its own
    l.presnap = x.r("pre_snap");
    l.recognition = x.r("play_recognition"); // #92: seeing the stunt and the blitzer (the pickup)
    l.pursuit = x.r("pursuit");
    l.hustle = x.r("hustle");
    l.speed = x.r("speed");
    l.acceleration = x.move("acceleration"); // #89 13-15: the movement ratings (rulebook 39), against his position
    l.agility = x.move("agility");
    l.change_of_direction = x.move("change_of_direction");
    l.power_moves = x.r("pass_block_power"); // the punch (#89 D)
    l.anchor = x.r("anchor"); // sitting down on a bull rush: the card's Anchor (#89 D; was pass block power)
    l.finesse_moves = clamp100(x.avg({"pass_block_technique", "pass_block_footwork"}));
    l.penalties = x.penalties();
    l.scheme = x.r("scheme_discipline"); // #89 G
    l.lead_block = x.r("lead_block"); // #89 T2-23 (read for the fullback's lead)
    l.consistency = x.hidden("consistency");
    l.concentration = x.hidden("concentration");
    l.clutch = x.hidden("clutch");
    l.stamina = x.r("stamina");
    l.recovery = x.r("recovery");
    l.weight = x.kg();
    l.resilience = Reader{w, p}.personality("resilience"); // #90 (linemen didn't carry it)
    game_traits(w, p, l);                               // #93 / #90
    l.card = full_card(x); // (#92: every rating)
    return l;
}

// A rusher (the four down linemen).
inline fsim::LinemanRatings rusher(const World& w, const Player& p)
{
    const Reader x{w, p};
    fsim::LinemanRatings l;
    l.strength = x.r("strength");
    l.footwork = x.r("get_off");
    l.technique = x.r("technique_rush");
    l.balance = x.r("balance");
    l.anticipation = x.r("play_recognition");
    l.pursuit = x.r("pursuit");
    l.hustle = x.r("hustle");
    l.speed = x.r("speed"); // #89 13-15: acceleration is its own now (it was averaged in)
    l.acceleration = x.move("acceleration"); // #89 13-15: the movement ratings (rulebook 39), against his position
    l.agility = x.move("agility");
    l.change_of_direction = x.move("change_of_direction");
    l.power_moves = x.r("power_rush");
    l.anchor = x.r("anchor");
    l.goes_for_sack = x.tend("goes_for_sack");
    l.jumping_reach = x.move("jumping_reach"); // #89 T2-16: batted balls, kick blocks (against his position)
    l.finesse_moves = x.r("technique_rush"); // #89 T2-22: the moves read technique rush alone ...
    l.speed_rush = x.r("speed_rush");        // ... the arc and the corner, speed rush
    l.double_teams = x.r("double_teams");    // #89 T2-21: the gate on power rush under a double; the run combo
    l.tackling = x.r("tackling");            // #92: his tackle off the block (was technique rush)
    l.block_shedding = x.r("block_shedding"); // #92: getting off a run block (was technique rush)
    l.penalties = x.penalties();
    l.scheme = x.r("scheme_discipline"); // #89 G
    l.consistency = x.hidden("consistency");
    l.concentration = x.hidden("concentration");
    l.clutch = x.hidden("clutch");
    l.stamina = x.r("stamina");
    l.recovery = x.r("recovery");
    l.weight = x.kg();
    l.resilience = Reader{w, p}.personality("resilience"); // #90 (linemen didn't carry it)
    game_traits(w, p, l);                               // #93 / #90
    l.card = full_card(x); // (#92: every rating)
    return l;
}

// The quarterback, with pocket presence and the QB realism split (sim QB realism step 3).
inline fsim::QbRatings quarterback(const World& w, const Player& p)
{
    const Reader x{w, p};
    fsim::QbRatings q;
    q.arm = x.r("arm_strength");
    q.acceleration = x.move("acceleration"); // #89 13-15: the movement ratings (rulebook 39), against his position
    q.agility = x.move("agility");
    q.change_of_direction = x.move("change_of_direction");
    q.accuracy = clamp100(x.avg({"short_accuracy", "medium_accuracy", "deep_accuracy"}));
    // #89 B: coverage recognition is the QB's post-snap read (play recognition until the cards carry it; it no
    // longer does a QB job once they do).
    const int cov_rec = x.r_or("coverage_recognition", "play_recognition");
    q.decisions = clamp100((x.r("progressions") + x.r("anticipation") + cov_rec + x.r("pre_snap")) / 4.0);
    q.pocket = x.r("pocket_presence");
    q.presnap = x.r("pre_snap");
    q.recognition = cov_rec;
    q.under_pressure = x.r("throw_under_pressure");
    q.release_speed = x.r("release_speed");
    q.on_run = x.r("throw_on_run"); // #89 E
    q.play_fake = x.r("play_fake"); // #89 F
    q.break_sack = x.r("break_sack"); // #89 T2-24
    q.progressions = x.r("progressions");
    q.anticipation = x.r("anticipation");
    q.acc_short = x.r("short_accuracy");
    q.acc_medium = x.r("medium_accuracy");
    q.acc_deep = x.r("deep_accuracy");
    q.consistency = x.hidden("consistency");
    q.concentration = x.hidden("concentration");
    q.clutch = x.hidden("clutch");
    q.aggression = x.tend("aggression");
    q.throws_deep = x.tend("throws_deep");
    q.scramble = x.tend("scramble");
    q.throw_away = x.tend("throw_away");
    q.seeks_contact = x.tend("seeks_contact");
    q.stamina = x.r("stamina");
    q.recovery = x.r("recovery");
    q.resilience = x.personality("resilience");
    game_traits(w, p, q); // #93 / #90
    q.weight = x.kg();
    q.card = full_card(x); // (#92: every rating)
    return q;
}

inline fsim::KickerRatings kicker(const World& w, const Player& p)
{
    const Reader x{w, p};
    fsim::KickerRatings k;
    k.power = x.r("kick_power");
    k.accuracy = x.r("kick_accuracy");
    k.weight = x.kg();
    return k;
}

inline fsim::KickerRatings punter(const World& w, const Player& p)
{
    const Reader x{w, p};
    fsim::KickerRatings k;
    k.power = x.r("punt_power");
    k.accuracy = x.r("punt_accuracy"); // (the sim takes a punt's hang from these two: no hang rating, F5)
    k.weight = x.kg();
    return k;
}

inline fsim::SkillRatings returner(const World& w, const Player& p)
{
    fsim::SkillRatings s = skill(w, p);
    const Reader x{w, p};
    // #89 T3-31: returns alone (fielding it cleanly, the fair-catch call); his vision and jukes are his own (it was
    // averaged into both)
    s.returns = x.r("returns");
    return s;
}

// Picks healthy players off the chart (and the roster after it), each man once.
struct Picker {
    const World& w;
    const std::string& team;
    std::set<std::string> used;
    bool ok(const Player* p) const
    {
        return p && p->teamId == team && (p->status == Status::Roster || (p->status == Status::PracticeSquad && w.files.at(p->id).elevated)) && !w.injured(*p) &&
               !used.count(p->id);
    }
    const Player* chart(const std::string& package, const std::string& slot, bool take = true)
    {
        const auto& ch = w.teams.at(team).depth.chart;
        auto pk = ch.find(package);
        if (pk == ch.end()) return nullptr;
        auto sl = pk->second.find(slot);
        if (sl == pk->second.end()) return nullptr;
        for (const auto& id : sl->second) {
            const Player* p = w.player(id);
            if (ok(p)) {
                if (take) used.insert(id);
                return p;
            }
        }
        return nullptr;
    }
    // The best unused healthy player at one of the groups, by the team's own value.
    const Player* best(std::initializer_list<const char*> groups)
    {
        const Player* bestP = nullptr;
        double bestV = -1e9;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            if (!ok(p)) continue;
            bool in = false;
            for (const char* g : groups) in = in || p->group == g;
            if (!in) continue;
            const double v = w.value(*p, team);
            if (v > bestV) { bestV = v; bestP = p; }
        }
        if (bestP) used.insert(bestP->id);
        return bestP;
    }
};

} // namespace sim_team_detail

// Fill a sim team from a management team's game-day roster. A chart slot whose listed men are all hurt or taken goes
// to the best healthy man at the position, then at a related one (Rob 2026-12-01: never a nameless body on the field);
// only a slot nobody healthy on the roster can fill keeps the sim's default body (SimRoster says "" there).
inline SimRoster fill_sim_team(const World& w, const std::string& team, fsim::Team& t)
{
    using namespace sim_team_detail;
    const MoveMeansScope means(w); // #89 13-15: the league's means at each position, once for this team
    SimRoster out;
    Picker pick{w, team, {}};
    // the chart's man, else the best healthy one at the position, else at a related one
    auto chart_or = [&](const char* package, const char* slot, std::initializer_list<const char*> groups,
                        std::initializer_list<const char*> wider) -> const Player* {
        if (const Player* p = pick.chart(package, slot)) return p;
        if (const Player* p = pick.best(groups)) return p;
        return pick.best(wider);
    };
    auto put = [&](int person, const Player* p) {
        if (p) out.person[static_cast<std::size_t>(person)] = p->id;
        return p;
    };
    t.name = team;
    // offence (11 personnel's chart; the tight end and fullback from their packages)
    if (const Player* p = put(fsim::kPersonQB, chart_or("base_off", "QB", {"QB"}, {"QB"}))) t.qb = quarterback(w, *p);
    const char* lineSlots[5] = {"LT", "LG", "C", "RG", "RT"};
    for (int i = 0; i < 5; ++i)
        if (const Player* p = put(fsim::kPersonLine + i, chart_or("base_off", lineSlots[i], {"OL"}, {"TE", "DL"}))) t.line[static_cast<std::size_t>(i)] = blocker(w, *p);
    if (const Player* p = put(fsim::kPersonReceiver + 0, chart_or("base_off", "WR1", {"WR"}, {"TE", "RB"}))) t.receivers[0] = skill(w, *p);
    if (const Player* p = put(fsim::kPersonReceiver + 3, chart_or("base_off", "WR2", {"WR"}, {"TE", "RB"}))) t.receivers[3] = skill(w, *p);
    if (const Player* p = put(fsim::kPersonReceiver + 1, chart_or("base_off", "SLOT", {"WR"}, {"TE", "RB"}))) t.receivers[1] = skill(w, *p);
    if (const Player* p = put(fsim::kPersonReceiver + 2, chart_or("", "", {"WR"}, {"TE", "RB"}))) t.receivers[2] = skill(w, *p); // the other slot
    if (const Player* p = put(fsim::kPersonReceiver + 4, chart_or("base_off", "RB", {"RB"}, {"WR", "TE"}))) t.receivers[4] = skill(w, *p);
    if (const Player* p = put(fsim::kPersonTE, chart_or("base_off", "TE", {"TE"}, {"OL", "WR"}))) {
        t.tight_end = skill(w, *p);
        t.te_block = blocker(w, *p);
    }
    if (const Player* p = pick.chart("short_yardage", "FB", false)) t.fb_block = blocker(w, *p); // blocks only, no person
    // defence: the 4-3's front, the nickel's back seven, the dime's sixth back
    const char* rushSlots[4] = {"DE1", "DT1", "DT2", "DE2"};
    for (int i = 0; i < 4; ++i)
        if (const Player* p = put(fsim::kPersonRush + i, chart_or("nickel", rushSlots[i], {"Edge", "DL"}, {"LB"}))) t.rush[static_cast<std::size_t>(i)] = rusher(w, *p);
    const std::pair<const char*, const char*> defSlots[7] = {{"nickel", "CB1"}, {"nickel", "CB2"}, {"nickel", "NCB"}, {"dime", "DIME"},
                                                             {"nickel", "MIKE"}, {"nickel", "FS"}, {"nickel", "SS"}};
    for (int i = 0; i < 7; ++i)
        if (const Player* p = put(fsim::kPersonDefender + i, i == 4   ? chart_or(defSlots[i].first, defSlots[i].second, {"LB"}, {"S", "DL"})
                                                             : i >= 5 ? chart_or(defSlots[i].first, defSlots[i].second, {"S", "DB"}, {"CB", "LB"})
                                                                      : chart_or(defSlots[i].first, defSlots[i].second, {"CB", "DB"}, {"S", "LB"})))
            t.defenders[static_cast<std::size_t>(i)] = skill(w, *p);
    if (const Player* p = put(fsim::kPersonBacker + 0, chart_or("base_def", "SAM", {"LB"}, {"S", "Edge"}))) t.backers[0] = skill(w, *p);
    if (const Player* p = put(fsim::kPersonBacker + 1, chart_or("nickel", "WILL", {"LB"}, {"S", "Edge"}))) t.backers[1] = skill(w, *p);
    // the returner: the chart's kick returner if he isn't already a starter, else the next man there. Picked before
    // the bench, so a backup who returns kicks keeps the job (the bench takes the next man at his position).
    {
        std::set<std::string> starters;
        for (const auto& id : out.person)
            if (!id.empty()) starters.insert(id);
        Picker ret{w, team, starters};
        const Player* p = ret.chart("special", "KR");
        // every man on the KR chart is already a starter (the chart keeps three names): the best healthy non-starter
        // WR, CB or RB by his return rating (ties: the lower id), so the sim never plays without a returner
        if (!p) {
            double bestV = -1e9;
            for (const Player* c : w.on_team(team, Status::Roster)) {
                if (!ret.ok(c) || !(c->group == "WR" || c->group == "CB" || c->group == "RB")) continue;
                const double v = Reader{w, *c}.r("returns");
                if (v > bestV || (v == bestV && p && c->id < p->id)) { bestV = v; p = c; }
            }
        }
        if (put(fsim::kPersonRET, p)) {
            t.returner = returner(w, *p);
            pick.used.insert(p->id);
        }
    }
    // the bench: one backup per rotating group and the swing lineman
    if (const Player* p = put(fsim::kPersonBenchRB, chart_or("", "", {"RB"}, {"WR", "TE"}))) t.bench.rb = skill(w, *p);
    if (const Player* p = put(fsim::kPersonBenchWR, chart_or("", "", {"WR"}, {"TE", "RB"}))) t.bench.wr = skill(w, *p);
    if (const Player* p = put(fsim::kPersonBenchEdge, chart_or("", "", {"Edge"}, {"DL", "LB"}))) t.bench.edge = rusher(w, *p);
    if (const Player* p = put(fsim::kPersonBenchDT, chart_or("", "", {"DL"}, {"Edge"}))) t.bench.tackle = rusher(w, *p);
    if (const Player* p = put(fsim::kPersonBenchDB, chart_or("", "", {"CB", "S", "DB"}, {"LB"}))) t.bench.db = skill(w, *p);
    if (const Player* p = put(fsim::kPersonBenchLB, chart_or("", "", {"LB"}, {"S", "Edge"}))) t.bench.lb = skill(w, *p);
    if (const Player* p = put(fsim::kPersonBenchOL, pick.best({"OL"}))) t.bench.ol = blocker(w, *p);
    // #93: the backup quarterback (in when the starter is hurt); nobody: the sim's own, a step below the starter
    t.backup_qb = fsim::backup_of(t.qb, 10);
    if (const Player* p = put(fsim::kPersonQB2, pick.best({"QB"}))) t.backup_qb = quarterback(w, *p);
    // specialists (not people on the sim's energy list)
    if (const Player* p = pick.chart("special", "K")) t.kicker = kicker(w, *p);
    if (const Player* p = pick.chart("special", "P")) t.punter = punter(w, *p);
    // the long snapper (#89 T3-30): may be a starter too (the chart falls back to OL / TE), so any healthy man on it
    {
        Picker ls{w, team, {}};
        if (const Player* p = ls.chart("special", "LS")) t.long_snap = Reader{w, *p}.r("long_snap");
    }
    std::set<std::string> taken;
    for (const auto& id : out.person)
        if (!id.empty()) taken.insert(id);
    // the special-teams core: the chart's gunners first, then the best healthy backups by their special-teams worth
    {
        std::vector<const Player*> core;
        Picker g{w, team, taken};
        for (const char* s : {"G1", "G2"})
            if (const Player* p = g.chart("special", s)) core.push_back(p);
        std::vector<std::pair<double, const Player*>> rest;
        for (const Player* p : w.on_team(team, Status::Roster)) {
            if (!g.ok(p) || !(p->group == "LB" || defensive_back(p->group) || p->group == "WR" || p->group == "RB" || p->group == "TE")) continue;
            const Reader x{w, *p};
            rest.push_back({x.avg({"speed", "tackling", "pursuit", "block_shedding", "blocking_in_space"}), p});
        }
        std::stable_sort(rest.begin(), rest.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (const auto& [v, p] : rest) {
            if (core.size() >= t.st_core.size()) break;
            core.push_back(p);
        }
        for (std::size_t k = 0; k < core.size() && k < t.st_core.size(); ++k) {
            put(fsim::kPersonST0 + static_cast<int>(k), core[k]);
            t.st_core[k] = skill(w, *core[k]);
        }
    }
    // the special-teams depth chart: the sim's default, with the chart's gunners and returners where they belong
    t.st_depth = fsim::default_st_depth(t);
    auto person_of = [&](const std::string& id) {
        for (int i = 0; i < fsim::kPeople; ++i)
            if (!id.empty() && out.person[static_cast<std::size_t>(i)] == id) return i;
        return -1;
    };
    auto chart_id = [&](const char* slot) {
        Picker any{w, team, {}};
        const Player* p = any.chart("special", slot, false);
        return p ? p->id : std::string();
    };
    auto place = [&](std::array<int, 10>& unit, std::size_t at, int person) {
        if (person < 0) return;
        for (std::size_t i = 0; i < unit.size(); ++i)
            if (unit[i] == person) std::swap(unit[i], unit[at]);
        unit[at] = person;
    };
    place(t.st_depth.punt, 0, person_of(chart_id("G1")));
    place(t.st_depth.punt, 1, person_of(chart_id("G2")));
    if (const int kr = person_of(chart_id("KR")); kr >= 0) t.st_depth.kick_returner = kr;
    if (const int pr = person_of(chart_id("PR")); pr >= 0) t.st_depth.punt_returner = pr;
    t.st_depth.set = true;
    // carried fatigue and season wear (proposal #32)
    for (int i = 0; i < fsim::kPeople; ++i) {
        const std::string& id = out.person[static_cast<std::size_t>(i)];
        if (id.empty()) continue;
        const PlayerFile& f = w.files.at(id);
        t.fatigue[static_cast<std::size_t>(i)] = fsim::Scalar(std::clamp(f.fatigue, 0.0, 1.0));
        t.wear[static_cast<std::size_t>(i)] = fsim::Scalar(std::clamp(f.wear, 0.0, 1.0));
    }
    // the staff
    apply_coaching(coaching_record(w, team), t);
    t.plan = fsim::GamePlanDials{}; // #74 A5: the dials are already in each player's effective tendency
    return out;
}

// A league game: both teams filled, the seed, and fast mode for games nobody watches (notes 3.8: pick the mode when
// the game is scheduled and keep it; a fast game replayed in full is a different game). The rules stay the sim's
// defaults until the GameRules hand-off (notes section 1) is built.
struct LeagueGame {
    fsim::GameSetup setup;
    std::array<SimRoster, 2> roster; // 0 home, 1 away
};
// #74: a played game's style lines into each player's season style stats (games, sums), by person.
inline void record_style_lines(World& w, const LeagueGame& g, const fsim::Game& game)
{
    const int season = w.year.season;
    for (int side = 0; side < 2; ++side)
        for (int i = 0; i < fsim::kPeople; ++i) {
            const std::string& id = g.roster[static_cast<std::size_t>(side)].person[static_cast<std::size_t>(i)];
            if (id.empty()) continue;
            const fsim::StyleLine& l = game.style(side, i);
            StyleStats& s = w.file(id).style[season];
            ++s.games;
            s.dropbacks += l.dropbacks;
            s.throws += l.throws;
            s.scrambles += l.scrambles;
            s.throwaways += l.throwaways;
            s.throwDepth += static_cast<double>(l.throw_depth);
            s.timeToThrow += static_cast<double>(l.time_to_throw);
            s.missedTackles += l.missed_tackles;
            s.forcedFumbles += l.forced_fumbles;
            s.interceptions += l.interceptions;
            s.bigPlaysAllowed += l.big_plays_allowed;
            s.targetsAllowed += l.targets_allowed;
            s.carries += l.carries;
            s.outsideRuns += l.outside_runs;
            s.beforeContact += static_cast<double>(l.before_contact);
            s.puntsFielded += l.punts_fielded;
            s.fairCatches += l.fair_catches;
        }
}

inline LeagueGame league_game_setup(const World& w, const std::string& home, const std::string& away, std::uint64_t seed, bool watched, bool playoff = false)
{
    LeagueGame g;
    g.roster[0] = fill_sim_team(w, home, g.setup.teams[0]);
    g.roster[1] = fill_sim_team(w, away, g.setup.teams[1]);
    g.setup.seed = seed;
    g.setup.playoff = playoff;
    g.setup.fast.on = !watched;
    return g;
}

} // namespace fmgmt
