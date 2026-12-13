// The sim bridge (ui-prototype milestone 2): see sim_bridge.h. The rating map follows
// docs/handoffs/sim-integration-notes.md section 2; choices not settled there are logged in
// docs/handoffs/ui-prototype-inferences.md.

#include "footballmgmt/analytics_ingest.h"
#include "footballmgmt/sim_bridge.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <exception>
#include <set>
#include <thread>

#include "footballmgmt/business.h"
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
        // M2: the plan's pass rate and the play-caller's own run <-> pass lean call the offence together (Rob
        // 2026-12-12: "in combination so it can fight it or add to it"). The plan's distance from its neutral (0.55)
        // moves his tendency on the sim's own scale: the sim moves its neutral pass share 0.08 per 10 points above 10
        // and per 9 below (rulebook 28), so a plan rate r adds (r - 0.55) / 0.08 x 10 (or x 9) points to his lean.
        // (The staff's plan no longer holds his lean, schemes.cpp, so it counts once.)
        const double d = gp.passRate - kPlanNeutralPassRate;
        int& pf = (t.coaching.hc_calls_offence ? t.hc.tend : t.oc.tend).pass_first;
        pf = std::clamp(static_cast<int>(std::lround(pf + d / 0.08 * (d >= 0 ? 10 : 9))), 1, 20);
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

void add_stat_line(fsim::StatLine& a, const fsim::StatLine& b)
{
    a.pass_att += b.pass_att;
    a.completions += b.completions;
    a.pass_yards += b.pass_yards;
    a.pass_td += b.pass_td;
    a.ints_thrown += b.ints_thrown;
    a.sacked += b.sacked;
    a.sack_yards += b.sack_yards;
    a.rush_att += b.rush_att;
    a.rush_yards += b.rush_yards;
    a.rush_td += b.rush_td;
    a.targets += b.targets;
    a.receptions += b.receptions;
    a.rec_yards += b.rec_yards;
    a.rec_td += b.rec_td;
    a.fumbles_lost += b.fumbles_lost;
    a.tackles += b.tackles;
    a.assists += b.assists;
    a.sacks += b.sacks;
    a.pressures += b.pressures;
    a.pass_breakups += b.pass_breakups;
    a.interceptions += b.interceptions;
    a.missed_tackles += b.missed_tackles;
    a.forced_fumbles += b.forced_fumbles;
    a.snaps += b.snaps;
    a.fg_att += b.fg_att;
    a.fg_made += b.fg_made;
    a.fg_long = std::max(a.fg_long, b.fg_long);
    a.xp_att += b.xp_att;
    a.xp_made += b.xp_made;
    for (std::size_t i = 0; i < a.fg_att_by.size(); ++i) {
        a.fg_att_by[i] += b.fg_att_by[i];
        a.fg_made_by[i] += b.fg_made_by[i];
    }
    a.punts += b.punts;
    a.punt_yards += b.punt_yards;
    a.punt_net += b.punt_net;
    a.punt_long = std::max(a.punt_long, b.punt_long);
    a.punts_in20 += b.punts_in20;
    a.punt_touchbacks += b.punt_touchbacks;
    a.punts_blocked += b.punts_blocked;
    a.kick_ret += b.kick_ret;
    a.kick_ret_yards += b.kick_ret_yards;
    a.kick_ret_td += b.kick_ret_td;
    a.punt_ret += b.punt_ret;
    a.punt_ret_yards += b.punt_ret_yards;
    a.punt_ret_td += b.punt_ret_td;
    a.fair_catches += b.fair_catches;
}

namespace {

// #90: the home crowd for the sim, 0..1: the stadium's atmosphere / 75 (a full, loud house is 1); 0.8 with the business
// layer off (no atmosphere kept).
double home_crowd(const World& w, const std::string& team)
{
    if (business_layer(w) == "off" || !w.teams.count(team)) return 0.8;
    return w.teams.at(team).business.atmosphere / 75.0;
}

} // namespace

namespace {

// The kicker or punter the team adapter picks (sim_team.h: the first healthy man on the special chart's slot who is on
// the roster or an elevated practice-squad player), for his stat line.
std::string specialist(const World& w, const std::string& team, const char* slot)
{
    const auto& ch = w.teams.at(team).depth.chart;
    auto pk = ch.find("special");
    if (pk == ch.end()) return "";
    auto sl = pk->second.find(slot);
    if (sl == pk->second.end()) return "";
    for (const auto& id : sl->second)
        if (const Player* p = w.player(id); p && p->teamId == team && (p->status == Status::Roster || (p->status == Status::PracticeSquad && w.files.at(p->id).elevated)) &&
                                            !w.injured(*p))
            return id;
    return "";
}

} // namespace

SimMatch prepare_sim_match(const World& w, const GameRequest& g, bool fast)
{
    SimMatch m;
    m.request = g;
    m.setup.teams[0] = build_sim_team(w, g.home, m.lineups[0]);
    m.setup.teams[1] = build_sim_team(w, g.away, m.lineups[1]);
    for (std::size_t side = 0; side < 2; ++side) {
        const std::string& team = side == 0 ? g.home : g.away;
        m.specialists[side] = {specialist(w, team, "K"), specialist(w, team, "P")};
    }
    m.setup.rules = sim_rules(w.rules); // group 10 M1: this season's rules
    m.setup.seed = g.seed;
    m.setup.fill_unsent = false; // management sends every rating; a franchise game plays exactly what it sent
    m.setup.playoff = g.playoff;
    // #90: home-field advantage is the crowd (the stadium's atmosphere; 75 and up a full house); none at a neutral site.
    m.setup.neutral = g.neutral;
    m.setup.crowd = fsim::Scalar(std::clamp(home_crowd(w, g.home), 0.0, 1.0));
    m.setup.fast.on = fast;
    return m;
}

fsim::Rules sim_rules(const Rules& r)
{
    fsim::Rules s; // the engine's defaults for everything it doesn't take from the league
    s.quarter_seconds = fsim::Scalar(r.timing.quarterMinutes * 60);
    s.two_minute_warning = r.timing.twoMinuteWarning ? fsim::Scalar(120) : fsim::Scalar(0);
    s.timeouts_per_half = r.timing.timeoutsPerHalf;
    s.overtime_seconds = fsim::Scalar(r.overtime.lengthMinutes * 60);
    s.playoff_overtime_seconds = fsim::Scalar(r.overtime.playoffLengthMinutes * 60);
    s.first_down_yards = r.downsAndField.yardsToGain;
    s.punt_touchback = r.downsAndField.puntTouchbackYardLine;
    s.touchdown_points = r.scoring.touchdown;
    s.field_goal_points = r.scoring.fieldGoal;
    s.safety_points = r.scoring.safety;
    s.extra_point_points = r.scoring.pointAfter;
    s.two_point_points = r.scoring.twoPoint;
    s.two_point_from = fsim::Scalar(r.scoring.twoPointYardLine);
    auto yards = [&](const char* key, int& field) {
        if (const PenaltyRule* p = r.penalty(key)) field = p->yards;
    };
    yards("false_start", s.false_start_yards);
    yards("offside", s.offside_yards);
    yards("offensive_holding", s.holding_yards);
    yards("defensive_holding", s.defensive_holding_yards);
    yards("offensive_pass_interference", s.opi_yards);
    return s;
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
    b.plays = game.plays();
    b.lineups = m.lineups;
    b.specialists = m.specialists;
    // #93: the injuries, by player (a stand-in's has no player: management has nobody to record it on)
    for (const fsim::GameInjury& gi : game.injuries()) {
        GameInjuryReport r;
        r.team = gi.team == 0 ? g.home : g.away;
        r.playerId = gi.person >= 0 && gi.person < fsim::kPeople ? m.lineups[std::size_t(gi.team)][std::size_t(gi.person)] : "";
        r.part = fsim::to_string(gi.area);
        r.cls = fsim::to_string(gi.severity);
        r.force = double(gi.force);
        r.contact = gi.contact;
        r.returned = gi.returned;
        r.aggravated = gi.aggravated;
        r.hurtSnaps = gi.hurt_snaps;
        r.quarter = gi.quarter;
        b.injuries.push_back(r);
    }
    if (b.score[0] == b.score[1] && !g.allowTie && !g.playoff) {
        // A playoff game never ends tied (the sim plays overtime periods until someone wins). A regular-season game
        // with ties off is settled by a seeded coin: three points to the winner (the sim's regular-season overtime
        // can end tied).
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
            // a slot the team couldn't fill (no backup at that position) still plays in the sim with a stand-in: his
            // line goes to one "stand-ins" row (no player id) so the players add up to the team
            auto it = at.find(id);
            if (it == at.end()) {
                it = at.emplace(id, b.players[side].size()).first;
                b.players[side].push_back({});
                b.players[side].back().playerId = id;
                b.players[side].back().slot = id.empty() ? "stand-ins" : fsim::person_name(person);
            }
            SimPlayerLine& pl = b.players[side][it->second];
            const fsim::PlayerLoad& ld = game.load(static_cast<int>(side), person);
            pl.snaps += ld.snaps;
            pl.carries += ld.carries;
            pl.catches += ld.catches;
            add_style(pl.style, game.style(static_cast<int>(side), person));
            add_stat_line(pl.line, game.player_line(static_cast<int>(side), person));
            pl.passAtt = pl.line.pass_att;
            pl.completions = pl.line.completions;
            pl.passYards = pl.line.pass_yards;
            pl.interceptions = pl.line.ints_thrown;
            pl.sacks = pl.line.sacked;
        }
        // the kicker's and the punter's lines (the sim keeps them apart from its people)
        for (std::size_t k = 0; k < 2; ++k) {
            const std::string& id = m.specialists[side][k];
            if (id.empty()) continue;
            auto it = at.find(id);
            if (it == at.end()) {
                it = at.emplace(id, b.players[side].size()).first;
                b.players[side].push_back({});
                b.players[side].back().playerId = id;
                b.players[side].back().slot = k == 0 ? "kicker" : "punter";
            }
            add_stat_line(b.players[side][it->second].line, k == 0 ? game.kicker_line(static_cast<int>(side)) : game.punter_line(static_cast<int>(side)));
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
    board = std::make_shared<Scoreboard>();
    auto worker = [&] {
        for (std::size_t i = next++; i < games.size(); i = next++)
            if (!theirs[i]) {
                out[i] = run(prep[i]);
                board->add({out[i].gameId, out[i].home, out[i].away, out[i].score[0], out[i].score[1], out[i].quarters});
            }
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
        scores.push_back({b.score[0], b.score[1], b.stats[0].touchdowns, b.stats[1].touchdowns, true, b.injuries}); // (#93: its injuries)
        for (std::size_t side = 0; side < 2; ++side)
            for (const SimPlayerLine& pl : b.players[side]) {
                if (pl.playerId.empty()) continue; // the stand-ins' row (no player)
                SimSeasonStats& s = seasonStats[pl.playerId][b.season];
                s.team = side == 0 ? b.home : b.away;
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
                add_stat_line(s.line, pl.line);
                // #74's style stats on his file too (the booth's reputations, the player page): until now only
                // leaguesim's tendencies run wrote them (booth plan 2b found every reputation line dead)
                if (w.player(pl.playerId)) add_style_stats(w.file(pl.playerId).style[b.season], pl.style);
            }
        ++gamesPlayed;
        analytics_ingest(w, b); // #14 Part B: the play records into the analytics counts
        const std::string id = b.gameId;
        boxes[id] = std::move(b);
    }
    // #14: play records are kept for the current and last season only (older games keep their box scores)
    for (auto& [gid, bx] : boxes)
        if (bx.season < w.year.season - 1 && !bx.plays.empty()) {
            bx.plays.clear();
            bx.plays.shrink_to_fit();
        }
    seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    return scores;
}

} // namespace fmgmt
