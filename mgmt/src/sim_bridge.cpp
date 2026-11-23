// The sim bridge (ui-prototype milestone 2): see sim_bridge.h. The rating map follows
// docs/handoffs/sim-integration-notes.md section 2; choices not settled there are logged in
// docs/handoffs/ui-prototype-inferences.md.

#include "footballmgmt/sim_bridge.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <set>
#include <thread>

#include "footballmgmt/depth.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/sim_coaching.h"
#include "footballsim/tendency.h"

namespace fmgmt {

namespace {

using fsim::Scalar;

int clamp99(double v) { return std::clamp(static_cast<int>(std::lround(v)), 0, 99); }

// One player's ratings as the sim should read them: the truth through rust (practice.h) and morale (mood.h).
struct Rater {
    const World& w;
    const Player& p;
    double morale = 0;
    Rater(const World& world, const Player& pl) : w(world), p(pl), morale(morale_rating_delta(world, pl)) {}
    int r(const char* key) const { return clamp99(rusted_rating(w, p, w.pd.rating(key)) + morale); }
    int avg(std::initializer_list<const char*> keys) const
    {
        double s = 0;
        for (const char* k : keys) s += r(k);
        return clamp99(s / static_cast<double>(keys.size()));
    }
    int hid(const char* key) const { return std::clamp(p.hidden[static_cast<std::size_t>(w.pd.hidden_index(key))], 1, 20); }
    int tend(const char* key) const { return std::clamp(p.tendencies[static_cast<std::size_t>(w.pd.tendency(key))], 0, 100); }
    int trait(const char* key) const { return std::clamp(p.personality[static_cast<std::size_t>(w.pd.trait(key))], 1, 20); }
    Scalar kg() const { return static_cast<Scalar>(p.body.weightLb * 0.4536); }
    int speed() const { return clamp99(0.7 * r("speed") + 0.3 * r("acceleration")); }
    // Discipline (the sim's 0-100, 75 = average) from the hidden penalty proneness (1-20, 10 = average).
    int discipline() const { return std::clamp(75 + 3 * (10 - hid("penalty_proneness")), 20, 99); }
    bool defence() const { return p.group == "DL" || p.group == "Edge" || p.group == "LB" || p.group == "CB" || p.group == "S"; }
};

fsim::SkillRatings skill(const Rater& x)
{
    fsim::SkillRatings s;
    s.speed = x.speed();
    s.route_running = x.avg({"short_routes", "medium_routes", "deep_routes"});
    s.hands = x.r("catching");
    s.anticipation = x.r("anticipation");
    s.play_recognition = x.r("play_recognition");
    s.pursuit = x.r("pursuit");
    s.hustle = x.r("hustle");
    s.shoots_gaps = x.tend("shoots_gaps");
    s.ball_skills = x.defence() ? x.avg({"interceptions", "pass_breakups"}) : x.avg({"catch_in_traffic", "spectacular_catch"});
    s.ball_tracking = x.r("ball_tracking");
    s.weight = x.kg();
    s.elusiveness = clamp99(0.6 * x.avg({"spin", "dead_leg", "jump_cut", "hurdle", "stop_and_go"}) + 0.2 * x.r("agility") + 0.2 * x.r("change_of_direction"));
    s.break_tackle = x.avg({"break_tackle", "stiff_arm"});
    s.trucking = x.r("trucking");
    s.balance = x.r("balance");
    s.reach_for_it = x.tend("reach_for_it");
    s.willingness = x.tend("willingness");
    s.vision = x.r("vision");
    s.ball_security = x.r("ball_security");
    s.tackling = x.r("tackling");
    s.block_shedding = x.r("block_shedding");
    s.hit_power = x.r("hit_power");
    s.man_coverage = x.avg({"man_coverage", "coverage_footwork", "flip_hips"});
    s.press = x.r("press");
    s.release = x.r("release");
    s.discipline = x.discipline();
    s.blocking = x.r("blocking_in_space");
    s.consistency = x.hid("consistency");
    s.concentration = x.hid("concentration");
    s.clutch = x.hid("clutch");
    s.aggression = x.tend("aggression");
    s.ball_hawk = x.tend("ball_hawk");
    s.hit_or_wrap = x.tend("hit_or_wrap");
    s.seeks_contact = x.tend("seeks_contact");
    s.over_middle = x.tend("over_the_middle");
    s.bounce = x.tend("bounce");
    s.fair_catch = x.tend("fair_catch");
    s.stamina = x.r("stamina");
    s.resilience = x.trait("resilience");
    return s;
}

fsim::QbRatings quarterback(const Rater& x)
{
    fsim::QbRatings q;
    q.arm = x.r("arm_strength");
    q.accuracy = x.avg({"short_accuracy", "medium_accuracy", "deep_accuracy"});
    q.decisions = x.avg({"progressions", "anticipation"});
    q.pocket = x.r("pocket_presence");
    q.presnap = x.r("pre_snap");
    q.recognition = x.r("play_recognition");
    q.progressions = x.r("progressions");
    q.anticipation = x.r("anticipation");
    q.acc_short = x.r("short_accuracy");
    q.acc_medium = x.r("medium_accuracy");
    q.acc_deep = x.r("deep_accuracy");
    q.consistency = x.hid("consistency");
    q.concentration = x.hid("concentration");
    q.clutch = x.hid("clutch");
    q.aggression = x.tend("aggression");
    q.throws_deep = x.tend("throws_deep");
    q.scramble = x.tend("scramble");
    q.throw_away = x.tend("throw_away");
    q.seeks_contact = x.tend("seeks_contact");
    q.stamina = x.r("stamina");
    q.resilience = x.trait("resilience");
    q.weight = x.kg();
    return q;
}

void line_common(const Rater& x, fsim::LinemanRatings& l)
{
    l.balance = x.r("balance");
    l.pursuit = x.r("pursuit");
    l.hustle = x.r("hustle");
    l.speed = x.speed();
    l.discipline = x.discipline();
    l.consistency = x.hid("consistency");
    l.concentration = x.hid("concentration");
    l.clutch = x.hid("clutch");
    l.stamina = x.r("stamina");
    l.weight = x.kg();
}

fsim::LinemanRatings blocker(const Rater& x)
{
    fsim::LinemanRatings l;
    line_common(x, l);
    l.strength = x.avg({"strength", "anchor"});
    l.footwork = x.avg({"pass_block_footwork", "run_block_footwork"});
    l.technique = x.avg({"pass_block_technique", "run_block_technique"});
    l.anticipation = x.avg({"anticipation", "pre_snap"});
    l.power_moves = x.avg({"pass_block_power", "run_block_power"});
    l.finesse_moves = l.technique;
    return l;
}

fsim::LinemanRatings rusher(const Rater& x)
{
    fsim::LinemanRatings l;
    line_common(x, l);
    l.strength = x.avg({"strength", "power_rush"});
    l.footwork = x.r("get_off");
    l.technique = x.r("technique_rush");
    l.anticipation = x.r("play_recognition");
    l.power_moves = x.r("power_rush");
    l.finesse_moves = x.avg({"speed_rush", "technique_rush"});
    l.goes_for_sack = x.tend("goes_for_sack");
    return l;
}

// Picks the game's players from the depth chart: game-day actives only, nobody in two starting slots.
struct Picker {
    const World& w;
    const std::string& team;
    const std::map<std::string, std::map<std::string, std::vector<std::string>>>& chart;
    std::set<std::string> active, used;

    Picker(const World& world, const std::string& t) : w(world), team(t), chart(world.teams.at(t).depth.chart)
    {
        for (const auto& id : game_day_actives(world, t).actives) active.insert(id);
    }
    const std::vector<std::string>* list(const std::string& pkg, const std::string& slot) const
    {
        auto p = chart.find(pkg);
        if (p == chart.end()) return nullptr;
        auto s = p->second.find(slot);
        return s == p->second.end() ? nullptr : &s->second;
    }
    // The first active, unused player in these chart slots (in order), else the best active unused player of the groups.
    const Player* take(std::initializer_list<std::pair<const char*, const char*>> slots, std::initializer_list<const char*> groups, bool mark = true)
    {
        for (const auto& [pkg, slot] : slots)
            if (const auto* ids = list(pkg, slot))
                for (const auto& id : *ids)
                    if (active.count(id) && !used.count(id)) {
                        if (mark) used.insert(id);
                        return w.player(id);
                    }
        const Player* best = nullptr;
        for (const char* g : groups)
            for (const Player* p : w.on_team(team, Status::Roster))
                if (p->group == g && active.count(p->id) && !used.count(p->id) && (!best || p->overall > best->overall)) best = p;
        if (best && mark) used.insert(best->id);
        return best;
    }
};

} // namespace

fsim::Team build_sim_team(const World& w, const std::string& team, SimLineup& lineup)
{
    using namespace fsim;
    lineup.fill("");
    fsim::Team t;
    t.name = w.L.team(team).fullName;
    Picker pk(w, team);
    auto put = [&](int person, const Player* p) { if (p) lineup[static_cast<std::size_t>(person)] = p->id; return p; };
    auto skillOf = [&](int person, const Player* p, fsim::SkillRatings& into) { if (put(person, p)) into = skill(Rater(w, *p)); };
    auto blockOf = [&](int person, const Player* p, fsim::LinemanRatings& into) { if (put(person, p)) into = blocker(Rater(w, *p)); };
    auto rushOf = [&](int person, const Player* p, fsim::LinemanRatings& into) { if (put(person, p)) into = rusher(Rater(w, *p)); };

    // Offence (base 11 personnel; sim slots as the position-impact map, tools/tune/impact.cpp)
    if (const Player* qb = put(kPersonQB, pk.take({{"base_off", "QB"}}, {"QB"}))) t.qb = quarterback(Rater(w, *qb));
    const char* olSlots[5] = {"LT", "LG", "C", "RG", "RT"};
    for (int k = 0; k < 5; ++k) blockOf(kPersonLine + k, pk.take({{"base_off", olSlots[k]}}, {"OL"}), t.line[std::size_t(k)]);
    skillOf(kPersonReceiver + 0, pk.take({{"base_off", "WR1"}}, {"WR"}), t.receivers[0]);
    skillOf(kPersonReceiver + 3, pk.take({{"base_off", "WR2"}}, {"WR"}), t.receivers[3]);
    skillOf(kPersonReceiver + 1, pk.take({{"base_off", "SLOT"}, {"third_down", "SLOT"}}, {"WR"}), t.receivers[1]);
    if (const Player* te = put(kPersonTE, pk.take({{"base_off", "TE"}, {"twelve", "TE"}}, {"TE"}))) {
        const Rater x(w, *te);
        t.tight_end = skill(x);
        t.te_block = blocker(x);
    }
    skillOf(kPersonReceiver + 4, pk.take({{"base_off", "RB"}}, {"RB"}), t.receivers[4]);
    // receiver 2: the other slot spot (the second tight end's in 12 personnel): the next receiver on the chart
    skillOf(kPersonReceiver + 2, pk.take({{"third_down", "SLOT"}, {"base_off", "SLOT"}, {"base_off", "WR1"}, {"base_off", "WR2"}}, {"WR", "TE"}), t.receivers[2]);
    if (const Player* fb = pk.take({{"short_yardage", "FB"}, {"goal_line_off", "FB"}}, {"FB", "TE"}, false)) t.fb_block = blocker(Rater(w, *fb));

    // Defence (4-3 slots; a 3-4 team's chart keeps the slot ids with its own roles)
    rushOf(kPersonRush + 0, pk.take({{"base_def", "DE1"}, {"nickel", "DE1"}}, {"Edge", "DL"}), t.rush[0]);
    rushOf(kPersonRush + 3, pk.take({{"base_def", "DE2"}, {"nickel", "DE2"}}, {"Edge", "DL"}), t.rush[3]);
    rushOf(kPersonRush + 1, pk.take({{"base_def", "DT1"}, {"nickel", "DT1"}}, {"DL"}), t.rush[1]);
    rushOf(kPersonRush + 2, pk.take({{"base_def", "DT2"}, {"nickel", "DT2"}}, {"DL"}), t.rush[2]);
    skillOf(kPersonDefender + 4, pk.take({{"base_def", "MIKE"}, {"nickel", "MIKE"}}, {"LB"}), t.defenders[4]);
    skillOf(kPersonDefender + 0, pk.take({{"base_def", "CB1"}}, {"CB"}), t.defenders[0]);
    skillOf(kPersonDefender + 1, pk.take({{"base_def", "CB2"}}, {"CB"}), t.defenders[1]);
    skillOf(kPersonDefender + 5, pk.take({{"base_def", "FS"}, {"nickel", "FS"}}, {"S"}), t.defenders[5]);
    skillOf(kPersonDefender + 6, pk.take({{"base_def", "SS"}, {"nickel", "SS"}}, {"S"}), t.defenders[6]);
    skillOf(kPersonDefender + 2, pk.take({{"nickel", "NCB"}, {"dime", "NCB"}}, {"CB", "S"}), t.defenders[2]);
    skillOf(kPersonBacker + 1, pk.take({{"nickel", "WILL"}, {"base_def", "WILL"}}, {"LB"}), t.backers[1]);
    skillOf(kPersonBacker + 0, pk.take({{"base_def", "SAM"}, {"goal_line_def", "SAM"}}, {"LB", "Edge"}), t.backers[0]);
    skillOf(kPersonDefender + 3, pk.take({{"dime", "DIME"}, {"short_yardage_def", "SS2"}}, {"CB", "S"}), t.defenders[3]);

    // Specialists (no sim person: their kicks aren't counted per player)
    if (const Player* k = pk.take({{"special", "K"}}, {"ST"})) {
        const Rater x(w, *k);
        t.kicker = {x.r("kick_power"), x.r("kick_accuracy"), 75, x.kg()};
    }
    if (const Player* p = pk.take({{"special", "P"}}, {"ST"})) {
        const Rater x(w, *p);
        t.punter = {x.r("punt_power"), x.r("punt_accuracy"), x.avg({"punt_power", "punt_accuracy"}), x.kg()};
    }
    // The returner may also start elsewhere (he is a second sim person for the same man)
    if (const Player* ret = put(kPersonRET, pk.take({{"special", "KR"}, {"special", "PR"}}, {"WR", "RB", "CB"}, false))) {
        t.returner = skill(Rater(w, *ret));
        const Rater x(w, *ret);
        t.returner.elusiveness = clamp99((t.returner.elusiveness + x.r("returns")) / 2.0);
        t.returner.vision = clamp99((t.returner.vision + x.r("returns")) / 2.0);
    }

    // The bench (the sim's one backup per group) and the special-teams core
    skillOf(kPersonBenchRB, pk.take({}, {"RB"}), t.bench.rb);
    skillOf(kPersonBenchWR, pk.take({}, {"WR"}), t.bench.wr);
    rushOf(kPersonBenchEdge, pk.take({}, {"Edge"}), t.bench.edge);
    rushOf(kPersonBenchDT, pk.take({}, {"DL"}), t.bench.tackle);
    skillOf(kPersonBenchDB, pk.take({}, {"CB", "S"}), t.bench.db);
    skillOf(kPersonBenchLB, pk.take({}, {"LB"}), t.bench.lb);
    blockOf(kPersonBenchOL, pk.take({}, {"OL"}), t.bench.ol);
    {
        std::vector<const Player*> core;
        for (const Player* p : w.on_team(team, Status::Roster))
            if (pk.active.count(p->id) && !pk.used.count(p->id) &&
                (p->group == "LB" || p->group == "S" || p->group == "CB" || p->group == "WR" || p->group == "RB" || p->group == "TE" || p->group == "FB" || p->group == "Edge"))
                core.push_back(p);
        auto stValue = [&](const Player* p) { return p->ratings[std::size_t(w.pd.rating("speed"))] + p->ratings[std::size_t(w.pd.rating("tackling"))] + 0.5 * p->ratings[std::size_t(w.pd.rating("pursuit"))]; };
        std::stable_sort(core.begin(), core.end(), [&](const Player* a, const Player* b) { return stValue(a) > stValue(b); });
        for (std::size_t k = 0; k < t.st_core.size() && k < core.size(); ++k) {
            pk.used.insert(core[k]->id);
            skillOf(kPersonST0 + static_cast<int>(k), core[k], t.st_core[k]);
        }
    }

    // Coaching (sim_coaching.h) and the week's game plan dials (MG24): blitz and man rates around their defaults
    apply_coaching(coaching_record(w, team), t);
    const auto& plans = w.teams.at(team).plans;
    if (!plans.empty() && plans.back().season == w.year.season) {
        const GamePlan& gp = plans.back();
        t.dc.aggression = std::clamp(static_cast<int>(std::lround(50 * gp.blitzRate / 0.25)), 0, 100);
        t.dc.man_lean = std::clamp(static_cast<int>(std::lround(50 * gp.manRate / 0.30)), 0, 100);
    }
    // Fatigue and wear (proposal #32) by person
    for (std::size_t k = 0; k < lineup.size(); ++k)
        if (!lineup[k].empty()) {
            const PlayerFile& f = w.files.at(lineup[k]);
            t.fatigue[k] = static_cast<Scalar>(std::clamp(f.fatigue, 0.0, 1.0));
            t.wear[k] = static_cast<Scalar>(std::clamp(f.wear, 0.0, 1.0));
        }
    return t;
}

namespace {

void add_style(fsim::StyleLine& a, const fsim::StyleLine& b)
{
    a.dropbacks += b.dropbacks;
    a.throws += b.throws;
    a.scrambles += b.scrambles;
    a.throwaways += b.throwaways;
    a.throw_depth += b.throw_depth;
    a.time_to_throw += b.time_to_throw;
    a.missed_tackles += b.missed_tackles;
    a.forced_fumbles += b.forced_fumbles;
    a.interceptions += b.interceptions;
    a.big_plays_allowed += b.big_plays_allowed;
    a.targets_allowed += b.targets_allowed;
    a.carries += b.carries;
    a.outside_runs += b.outside_runs;
    a.before_contact += b.before_contact;
    a.punts_fielded += b.punts_fielded;
    a.fair_catches += b.fair_catches;
}

bool has(const std::string& s, const char* what)
{
    std::string low = s;
    for (char& c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return low.find(what) != std::string::npos;
}

struct Prepared {
    fsim::GameSetup setup;
    std::array<SimLineup, 2> lineups;
};

Prepared prepare(const World& w, const GameRequest& g, bool fast)
{
    Prepared p;
    p.setup.teams[0] = build_sim_team(w, g.home, p.lineups[0]);
    p.setup.teams[1] = build_sim_team(w, g.away, p.lineups[1]);
    p.setup.seed = g.seed;
    p.setup.playoff = g.playoff;
    p.setup.fast.on = fast;
    return p;
}

// Runs a prepared game (touches nothing but its own data: safe on any thread).
SimBoxScore run(const Prepared& p, const GameRequest& g)
{
    SimBoxScore b;
    b.gameId = g.id;
    b.home = g.home;
    b.away = g.away;
    b.season = g.season;
    b.week = g.week;
    b.playoff = g.playoff;
    b.fast = p.setup.fast.on;
    b.seed = g.seed;
    fsim::Game game(p.setup);
    for (int guard = 0; guard < 400 && !game.over(); ++guard) { // as Game::play_all, watching the score by quarter
        const fsim::GameState before = game.state();
        const std::size_t logBefore = game.log().size();
        game.play_next();
        const fsim::GameState& after = game.state();
        const std::size_t q = static_cast<std::size_t>(std::clamp(before.quarter, 1, 5) - 1);
        for (std::size_t s = 0; s < 2; ++s) b.quarters[s][q] += after.score[s] - before.score[s];
        // Key plays: scores (the scoring play with its TOUCHDOWN line), turnovers, muffs and blocked kicks
        const auto& log = game.log();
        for (std::size_t i = logBefore; i < log.size(); ++i) {
            const fsim::PlayLog& l = log[i];
            std::string text = l.text;
            const bool offTd = text.rfind("TOUCHDOWN", 0) == 0;
            if (offTd && i > logBefore) text = log[i - 1].text + " - " + text;
            else if (!(has(text, "touchdown") || has(text, " is good") || text == "SAFETY" || has(text, "intercept") || has(text, "fumble") ||
                       has(text, "muff") || has(text, "blocked")))
                continue;
            const int secs = static_cast<int>(l.clock);
            char buf[64];
            if (l.quarter > 4) std::snprintf(buf, sizeof buf, "OT %d:%02d ", secs / 60, secs % 60);
            else std::snprintf(buf, sizeof buf, "Q%d %d:%02d ", l.quarter, secs / 60, secs % 60);
            b.keyPlays.push_back(buf + text);
        }
    }
    const fsim::GameState& s = game.state();
    b.score = {s.score[0], s.score[1]};
    b.stats = game.stats();
    b.hash = game.hash();
    if (b.score[0] == b.score[1] && !g.allowTie) {
        // The sim ends a tied overtime as a tie; a game that can't end tied (playoffs, or ties off) is settled by a
        // seeded coin: three points to the winner (a stand-in for another overtime period; logged for the sim session).
        const std::size_t win = ((g.seed >> 17) ^ b.hash) & 1u;
        b.score[win] += 3;
        b.quarters[win][4] += 3;
        b.tieBroken = true;
        b.keyPlays.push_back("OT field goal (tie broken by the bridge: the sim's game ended tied)");
    }
    for (std::size_t side = 0; side < 2; ++side) {
        std::map<std::string, std::size_t> at;
        for (int person = 0; person < fsim::kPeople; ++person) {
            const std::string& id = p.lineups[side][static_cast<std::size_t>(person)];
            if (id.empty()) continue;
            auto it = at.find(id);
            if (it == at.end()) {
                it = at.emplace(id, b.players[side].size()).first;
                b.players[side].push_back({});
                b.players[side].back().playerId = id;
                b.players[side].back().slot = fsim::person_name(person);
            }
            SimPlayerLine& pl = b.players[side][it->second];
            const fsim::PlayerLoad& ld = game.load(static_cast<int>(side), person);
            pl.snaps += ld.snaps;
            pl.carries += ld.carries;
            pl.catches += ld.catches;
            add_style(pl.style, game.style(static_cast<int>(side), person));
            if (person == fsim::kPersonQB) {
                const fsim::TeamStats& ts = b.stats[side];
                pl.passAtt = ts.pass_att;
                pl.completions = ts.completions;
                pl.passYards = ts.pass_yards;
                pl.interceptions = ts.interceptions;
                pl.sacks = ts.sacks;
            }
        }
    }
    return b;
}

} // namespace

SimBoxScore play_sim_game(const World& w, const GameRequest& g, bool fast) { return run(prepare(w, g, fast), g); }

void SimEngine::install(World& w)
{
    w.gameEngine = [this](World& world, const std::vector<GameRequest>& games) { return play(world, games); };
}

void SimEngine::uninstall(World& w) { w.gameEngine = nullptr; }

const SimBoxScore* SimEngine::box(const std::string& gameId) const
{
    auto it = boxes.find(gameId);
    return it == boxes.end() ? nullptr : &it->second;
}

std::vector<ScoreLine> SimEngine::play(World& w, const std::vector<GameRequest>& games)
{
    const auto t0 = std::chrono::steady_clock::now(); // reporting only: nothing in a game reads it
    // Setups are built here, one after another (they read the World); the games run in parallel (they don't).
    std::vector<Prepared> prep;
    prep.reserve(games.size());
    for (const auto& g : games) prep.push_back(prepare(w, g, fast));
    std::vector<SimBoxScore> out(games.size());
    const unsigned hw = std::max(1u, std::thread::hardware_concurrency());
    const std::size_t n = std::min<std::size_t>(games.size(), threads > 0 ? static_cast<std::size_t>(threads) : hw);
    std::atomic<std::size_t> next{0};
    auto worker = [&] {
        for (std::size_t i = next++; i < games.size(); i = next++) out[i] = run(prep[i], games[i]);
    };
    if (n <= 1) worker();
    else {
        std::vector<std::thread> pool;
        for (std::size_t k = 0; k < n; ++k) pool.emplace_back(worker);
        for (auto& th : pool) th.join();
    }
    std::vector<ScoreLine> scores;
    for (auto& b : out) {
        scores.push_back({b.score[0], b.score[1], b.stats[0].touchdowns, b.stats[1].touchdowns});
        for (std::size_t side = 0; side < 2; ++side)
            for (const SimPlayerLine& pl : b.players[side]) {
                SimSeasonStats& s = seasonStats[pl.playerId][b.season];
                s.games++;
                s.snaps += pl.snaps;
                s.carries += pl.carries;
                s.catches += pl.catches;
                s.passAtt += pl.passAtt;
                s.completions += pl.completions;
                s.passYards += pl.passYards;
                s.interceptions += pl.interceptions;
                s.sacks += pl.sacks;
                s.missedTackles += pl.style.missed_tackles;
                s.forcedFumbles += pl.style.forced_fumbles;
                s.picks += pl.style.interceptions;
                s.targetsAllowed += pl.style.targets_allowed;
            }
        ++gamesPlayed;
        const std::string id = b.gameId;
        boxes[id] = std::move(b);
    }
    seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    return scores;
}

} // namespace fmgmt
