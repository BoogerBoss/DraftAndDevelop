// The sim bridge (ui-prototype milestone 2): see sim_bridge.h. The rating map follows
// docs/handoffs/sim-integration-notes.md section 2; choices not settled there are logged in
// docs/handoffs/ui-prototype-inferences.md.

#include "footballmgmt/sim_bridge.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <exception>
#include <set>
#include <thread>

#include "footballmgmt/depth.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/sim_team.h"
#include "footballsim/passplay.h"
#include "footballsim/tendency.h"

namespace fmgmt {

// The team itself comes from management's team adapter (sim_team.h, fill_sim_team: true ratings, the depth chart's
// slots, the special-teams chart, fatigue, wear, coaching). The bridge adds the club's full name and the week's
// game-plan blitz and man rates (MG24) as the defensive coordinator's dials.
fsim::Team build_sim_team(const World& w, const std::string& team, SimLineup& lineup)
{
    fsim::Team t;
    lineup = fill_sim_team(w, team, t).person;
    t.name = w.L.team(team).fullName;
    const auto& plans = w.teams.at(team).plans;
    if (!plans.empty() && plans.back().season == w.year.season) {
        const GamePlan& gp = plans.back();
        t.dc.aggression = std::clamp(static_cast<int>(std::lround(50 * gp.blitzRate / 0.25)), 0, 100);
        t.dc.man_lean = std::clamp(static_cast<int>(std::lround(50 * gp.manRate / 0.30)), 0, 100);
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

} // namespace

SimMatch prepare_sim_match(const World& w, const GameRequest& g, bool fast)
{
    SimMatch m;
    m.request = g;
    m.setup.teams[0] = build_sim_team(w, g.home, m.lineups[0]);
    m.setup.teams[1] = build_sim_team(w, g.away, m.lineups[1]);
    m.setup.seed = g.seed;
    m.setup.playoff = g.playoff;
    m.setup.fast.on = fast;
    return m;
}

SimGameTracker::SimGameTracker(const fsim::Game& game) : last_(game.state()), logSeen_(game.log().size()) {}

void SimGameTracker::observe(const fsim::Game& game)
{
    const fsim::GameState& now = game.state();
    const std::size_t q = static_cast<std::size_t>(std::clamp(last_.quarter, 1, 5) - 1);
    for (std::size_t s = 0; s < 2; ++s) quarters_[s][q] += now.score[s] - last_.score[s];
    // Key plays: scores (the scoring play with its TOUCHDOWN line), turnovers, muffs and blocked kicks
    const auto& log = game.log();
    for (std::size_t i = logSeen_; i < log.size(); ++i) {
        const fsim::PlayLog& l = log[i];
        std::string text = l.text;
        const bool offTd = text.rfind("TOUCHDOWN", 0) == 0;
        if (offTd && i > 0) text = log[i - 1].text + " - " + text;
        else if (!(has(text, "touchdown") || has(text, " is good") || text == "SAFETY" || has(text, "intercept") || has(text, "fumble") ||
                   has(text, "muff") || has(text, "blocked")))
            continue;
        const int secs = static_cast<int>(l.clock);
        char buf[64];
        if (l.quarter > 4) std::snprintf(buf, sizeof buf, "OT %d:%02d ", secs / 60, secs % 60);
        else std::snprintf(buf, sizeof buf, "Q%d %d:%02d ", l.quarter, secs / 60, secs % 60);
        keyPlays_.push_back(buf + text);
    }
    logSeen_ = log.size();
    last_ = now;
}

void sim_rest_of_game(fsim::Game& game, SimGameTracker& tracker, const fsim::PassSetup* pending)
{
    if (pending && game.pending() && !game.over()) { // the snap the front end set up and never played
        game.apply(fsim::PassPlay(*pending).run());
        tracker.observe(game);
    }
    for (int guard = 0; guard < 400 && !game.over(); ++guard) { // as Game::play_all
        game.play_next();
        tracker.observe(game);
    }
}

SimBoxScore finish_sim_match(const SimMatch& m, const fsim::Game& game, const SimGameTracker& tracker)
{
    const GameRequest& g = m.request;
    SimBoxScore b;
    b.gameId = g.id;
    b.home = g.home;
    b.away = g.away;
    b.season = g.season;
    b.week = g.week;
    b.playoff = g.playoff;
    b.fast = m.setup.fast.on;
    b.seed = g.seed;
    b.quarters = tracker.quarters();
    b.keyPlays = tracker.key_plays();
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
            const std::string& id = m.lineups[side][static_cast<std::size_t>(person)];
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

namespace {

// Runs a prepared game AI against AI (touches nothing but its own data: safe on any thread).
SimBoxScore run(const SimMatch& m)
{
    fsim::Game game(m.setup);
    SimGameTracker t(game);
    sim_rest_of_game(game, t);
    return finish_sim_match(m, game, t);
}

} // namespace

SimBoxScore play_sim_game(const World& w, const GameRequest& g, bool fast) { return run(prepare_sim_match(w, g, fast)); }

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
    std::vector<SimMatch> prep;
    std::vector<char> theirs(games.size(), 0); // 1 = you play it (human)
    prep.reserve(games.size());
    for (std::size_t i = 0; i < games.size(); ++i) {
        theirs[i] = human && mine && mine(games[i]) ? 1 : 0;
        prep.push_back(prepare_sim_match(w, games[i], theirs[i] ? false : fast)); // a watched game is full mode (notes 3.8)
    }
    std::vector<SimBoxScore> out(games.size());
    const unsigned hw = std::max(1u, std::thread::hardware_concurrency());
    const std::size_t n = std::min<std::size_t>(games.size(), threads > 0 ? static_cast<std::size_t>(threads) : hw);
    std::atomic<std::size_t> next{0};
    auto worker = [&] {
        for (std::size_t i = next++; i < games.size(); i = next++)
            if (!theirs[i]) out[i] = run(prep[i]);
    };
    std::vector<std::thread> pool;
    if (n > 1)
        for (std::size_t k = 0; k < n; ++k) pool.emplace_back(worker);
    else worker();
    // Yours, on this thread while the pool plays the rest (a failure still joins the pool before it leaves)
    std::exception_ptr failed;
    for (std::size_t i = 0; i < games.size(); ++i)
        if (theirs[i]) {
            try {
                out[i] = human(prep[i]);
            } catch (...) {
                failed = std::current_exception();
                break;
            }
        }
    for (auto& th : pool) th.join();
    if (failed) std::rethrow_exception(failed);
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
