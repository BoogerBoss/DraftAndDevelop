// A whole game: downs, distance, field position, scoring, the clock and simple play callers.
// The plays themselves are the full 11-on-11 sim (PassPlay: passes and designed runs); kicks
// (punts, field goals, extra points, kickoffs) are resolved by rolls against data in Rules for
// now. Deterministic: one Pcg32 for the game's decisions, and every play's own seed drawn from it.
#include "footballsim/game.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballsim/hash.h"

namespace fsim {

namespace {

int to_int(Scalar v) { return static_cast<int>(std::lround(v)); }

const char* kRouteName[] = {"A", "B", "X", "Y", "RB"};

} // namespace

Game::Game(const GameSetup& setup) : setup_(setup), rng_(setup.seed * 0x9E3779B97F4A7C15ULL + 77)
{
    const Rules& r = setup_.rules;
    state_.clock = r.quarter_seconds;
    state_.timeouts = {r.timeouts_per_half, r.timeouts_per_half};
    first_half_receiver_ = static_cast<int>(rng_.next_below(2));
    kickoff(first_half_receiver_);
}

void Game::note(const std::string& s)
{
    log_.push_back({state_.quarter, state_.clock, state_.offense, state_.down, state_.distance, state_.yardline, s});
}

// ---------------------------------------------------------------------------------------------
// Possession changes.
void Game::kickoff(int receiving)
{
    const Rules& r = setup_.rules;
    const int spread = r.kickoff_start_spread;
    const int start = r.kickoff_start + static_cast<int>(rng_.next_below(static_cast<std::uint32_t>(2 * spread + 1))) - spread;
    turnover(receiving, start);
    note(setup_.teams[std::size_t(receiving)].name + " take the kickoff at their " + std::to_string(start));
}

void Game::turnover(int new_offense, int new_yardline)
{
    state_.offense = new_offense;
    state_.yardline = std::clamp(new_yardline, 1, 99);
    state_.down = 1;
    state_.distance = std::min(setup_.rules.first_down_yards, 100 - state_.yardline);
    state_.clock_running = false;
    ++stats_[std::size_t(new_offense)].drives;
    if (state_.quarter >= 5) {
        // Overtime: both teams get the ball once; after that the next score wins.
        if (ot_possessed_[0] && ot_possessed_[1] && state_.score[0] != state_.score[1]) state_.over = true;
        ot_possessed_[std::size_t(new_offense)] = true;
    }
}

void Game::score_touchdown()
{
    const Rules& r = setup_.rules;
    const int o = state_.offense;
    state_.score[std::size_t(o)] += r.touchdown_points;
    stats_[std::size_t(o)].touchdowns++;
    std::string pat = "extra point no good";
    if (u01() < r.extra_point_make) {
        state_.score[std::size_t(o)] += r.extra_point_points;
        pat = "extra point good";
    }
    note("TOUCHDOWN " + setup_.teams[std::size_t(o)].name + ", " + pat);
}

// ---------------------------------------------------------------------------------------------
// Fourth down: punt, kick, or go for it. Returns true if it kicked (and resolved the kick).
bool Game::fourth_down_kick()
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const bool late = (state_.quarter == 4 && state_.clock < 300) || state_.quarter >= 5;
    const Scalar fg_dist = static_cast<Scalar>(100 - state_.yardline + 17);

    // Go for it: short yardage in their half, or late and a field goal won't do.
    if (state_.distance <= 1 && state_.yardline >= 50) return false;
    if (late && lead < -3) return false;
    if (state_.quarter == 4 && state_.clock < 120 && lead < 0 && fg_dist > 55) return false;

    if (fg_dist <= 57) {
        // Make rate from the table.
        Scalar p = r.fg_make.back();
        for (std::size_t i = 0; i + 1 < r.fg_distance.size(); ++i) {
            if (fg_dist <= r.fg_distance[i + 1]) {
                const Scalar f = clamp((fg_dist - r.fg_distance[i]) / (r.fg_distance[i + 1] - r.fg_distance[i]), Scalar(0), Scalar(1));
                p = r.fg_make[i] + (r.fg_make[i + 1] - r.fg_make[i]) * f;
                break;
            }
        }
        if (fg_dist < r.fg_distance.front()) p = r.fg_make.front();
        stats_[std::size_t(o)].fg_att++;
        ++stats_[std::size_t(o)].plays;
        if (u01() < p) {
            state_.score[std::size_t(o)] += r.field_goal_points;
            stats_[std::size_t(o)].fg_made++;
            note(setup_.teams[std::size_t(o)].name + " field goal from " + std::to_string(to_int(fg_dist)) + " is GOOD");
            end_play(5, true);
            if (!state_.over) kickoff(d);
        } else {
            note(setup_.teams[std::size_t(o)].name + " field goal from " + std::to_string(to_int(fg_dist)) + " is no good");
            const int spot = std::max(20, 100 - (state_.yardline - 7));
            end_play(5, true);
            if (!state_.over) turnover(d, spot);
        }
        return true;
    }

    // Punt; inside their 45 he aims to pin them rather than kick it through the end zone.
    Scalar net = r.punt_net + (u01() * 2 - 1) * r.punt_spread;
    if (state_.yardline > 55) net = min(net, static_cast<Scalar>(100 - state_.yardline - 8));
    const int land = state_.yardline + to_int(net);
    const int spot = land >= 100 ? r.punt_touchback : 100 - land;
    stats_[std::size_t(o)].punts++;
    ++stats_[std::size_t(o)].plays;
    note(setup_.teams[std::size_t(o)].name + " punt, " + setup_.teams[std::size_t(d)].name + " ball at their " + std::to_string(spot));
    end_play(8, true);
    if (!state_.over) turnover(d, spot);
    return true;
}

// ---------------------------------------------------------------------------------------------
// The play callers.
PassSetup Game::setup_for_next()
{
    const Rules& r = setup_.rules;
    // Fourth-down kicks and kneel-downs are resolved here without a play.
    while (!state_.over) {
        if (state_.down == 4 && fourth_down_kick()) continue;
        const int o = state_.offense, d = 1 - o;
        const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
        // Victory formation: leading, and the defence can't stop the clock enough to get it back.
        const Scalar can_burn = static_cast<Scalar>(5 - state_.down) * Scalar(40) - static_cast<Scalar>(state_.timeouts[std::size_t(d)]) * 40;
        if (state_.quarter == 4 && lead > 0 && state_.clock_running && state_.clock <= can_burn && state_.down < 4) {
            ++stats_[std::size_t(o)].plays;
            ++stats_[std::size_t(o)].rush_att;
            stats_[std::size_t(o)].rush_yards -= 1;
            note(setup_.teams[std::size_t(o)].name + " kneel");
            state_.yardline = std::max(1, state_.yardline - 1);
            ++state_.down;
            ++state_.distance;
            end_play(2, false);
            continue;
        }
        break;
    }

    const int o = state_.offense, d = 1 - o;
    const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const int dist = state_.distance;
    const bool late = state_.quarter >= 4 && state_.clock < 300;

    // Run or pass by situation.
    Scalar p_run = 0.52;
    if (state_.down == 2) p_run = dist >= 8 ? Scalar(0.38) : (dist <= 3 ? Scalar(0.62) : Scalar(0.5));
    if (state_.down == 3) p_run = dist <= 2 ? Scalar(0.55) : (dist <= 5 ? Scalar(0.2) : Scalar(0.07));
    if (state_.down == 4) p_run = dist <= 1 ? Scalar(0.55) : Scalar(0.15);
    if (state_.yardline >= 97) p_run = max(p_run, Scalar(0.6));
    if (late && lead < 0) p_run *= Scalar(0.4);
    if (late && lead > 0) p_run = min(Scalar(0.9), p_run * Scalar(1.6));
    if (state_.quarter == 2 && state_.clock < 120) p_run *= Scalar(0.5);

    PassSetup s;
    const Team& off = setup_.teams[std::size_t(o)];
    const Team& def = setup_.teams[std::size_t(d)];
    s.qb = off.qb;
    s.receivers = off.receivers;
    s.line = off.line;
    s.defenders = def.defenders;
    s.rush = def.rush;
    s.full_line = true;
    s.yards_to_goal = static_cast<Scalar>(100 - state_.yardline);
    s.down = state_.down;
    s.to_go = dist;
    s.seed = (static_cast<std::uint64_t>(rng_.next_u32()) << 32) | rng_.next_u32();

    if (u01() < p_run) {
        s.run = static_cast<int>(rng_.next_below(static_cast<std::uint32_t>(run_book().size())));
    } else {
        // Concepts that fit the distance: quick game when it's short, shots and intermediate
        // routes when it's long.
        std::vector<int> pool;
        if (dist <= 3) pool = {1, 4, 5, 2};
        else if (dist >= 7) pool = {0, 2, 3, 5};
        else pool = {0, 1, 2, 3, 4, 5};
        s.play = pool[rng_.next_below(static_cast<std::uint32_t>(pool.size()))];
    }

    // The defensive call sheet (docs/coverage-next.md item 4): the NFL mix, shifted by situation
    // (more man on 3rd and short and in the red zone, more two-high and fire zones on 3rd and long,
    // Cover 0 on 3rd and short and at the goal line) and scaled by the coordinator's dials. It only
    // uses what a coordinator can know: down, distance, field position, the clock, the personnel.
    const Coordinator& dc = def.dc;
    // Base mix: about a quarter of snaps bring five or more (NFL ~26%): fire zones, Cover 0 and
    // the Cover 1 robber blitz.
    std::array<Scalar, kCoverageCount> w{Scalar(0.21), Scalar(0.08), Scalar(0.18), Scalar(0.08), Scalar(0.04),
                                         Scalar(0.15), Scalar(0.08), Scalar(0.03), Scalar(0.04), Scalar(0.11)};
    auto scale = [&](Coverage c, Scalar f) { w[static_cast<std::size_t>(c)] *= f; };
    // 3rd and medium: the pressure down.
    const bool third_medium = state_.down >= 3 && dist >= 3 && dist <= 10;
    if (third_medium) {
        scale(Coverage::Cover0, Scalar(1.5));
        scale(Coverage::FireZone, Scalar(1.5));
        scale(Coverage::Cover1, Scalar(1.2));
    }
    if (state_.down >= 3 && dist <= 3) {
        scale(Coverage::Cover1, Scalar(1.8));
        scale(Coverage::Man2, Scalar(1.5));
        scale(Coverage::Cover0, Scalar(2.0));
    }
    if (state_.down >= 3 && dist >= 7) {
        scale(Coverage::Cover1, Scalar(0.8));
        scale(Coverage::Cover0, Scalar(0.5));
        scale(Coverage::FireZone, Scalar(1.5));
        for (Coverage c : {Coverage::Cover2, Coverage::Cover4, Coverage::Palms, Coverage::Man2, Coverage::Tampa2}) scale(c, Scalar(1.5));
    }
    if (state_.yardline >= 80) {
        scale(Coverage::Cover1, Scalar(1.6));
        scale(Coverage::Man2, Scalar(1.4));
        scale(Coverage::Cover0, Scalar(state_.yardline >= 95 ? 2.5 : 1.5));
    }
    // Two-minute defense: no blitzing, keep everything in front.
    const bool two_minute = (state_.quarter == 2 || state_.quarter >= 4) && state_.clock < 120 && lead < 0;
    if (two_minute) {
        scale(Coverage::Cover0, Scalar(0.2));
        scale(Coverage::FireZone, Scalar(0.5));
        for (Coverage c : {Coverage::Cover2, Coverage::Cover4, Coverage::Tampa2}) scale(c, Scalar(1.6));
    }
    const Scalar aggressive = Scalar(0.3) + Scalar(1.4) * clamp(Scalar(dc.aggression) / 100, 0, 1); // 1.0 at 50
    const Scalar man = Scalar(0.5) + clamp(Scalar(dc.man_lean) / 100, 0, 1);                          // 1.0 at 50
    for (Coverage c : {Coverage::Cover0, Coverage::FireZone}) scale(c, aggressive);
    for (Coverage c : {Coverage::Cover1, Coverage::Man2, Coverage::Cover0}) scale(c, man);
    Scalar total = 0;
    for (Scalar v : w) total += v;
    Scalar pick = u01() * total;
    s.coverage = Coverage::Cover3;
    for (int c = 0; c < kCoverageCount; ++c) {
        if ((pick -= w[std::size_t(c)]) < 0) {
            s.coverage = static_cast<Coverage>(c);
            break;
        }
    }
    s.disguise = clamp(Scalar(dc.disguise) / 100, 0, 1);
    // Cover 1 with the robber sent: about 45% of Cover 1 calls at league average, 60% on 3rd and medium.
    s.blitz = s.coverage == Coverage::Cover1 && !two_minute && u01() < Scalar(third_medium ? 0.6 : 0.45) * aggressive;
    // Bracket the offense's clear best receiver (by speed, routes and hands) in man.
    if ((s.coverage == Coverage::Cover1 && !s.blitz) || s.coverage == Coverage::Man2) {
        int best = -1;
        Scalar best_r = 0, sum = 0;
        for (int k = 0; k < 4; ++k) {
            const SkillRatings& rr = off.receivers[std::size_t(k)];
            const Scalar v = Scalar(rr.speed + rr.route_running + rr.hands) / 3;
            sum += v;
            if (v > best_r) {
                best_r = v;
                best = k;
            }
        }
        const Scalar margin = best_r - (sum - best_r) / 3;
        if (best >= 0 && margin >= 4 && u01() < Scalar(0.8) * clamp(Scalar(dc.bracket) / 100, 0, 1)) s.bracket = best;
    }
    (void)r;
    pending_ = s;
    pending_valid_ = true;
    return s;
}

// ---------------------------------------------------------------------------------------------
// The result of a scrimmage play.
void Game::apply(const PassReport& rep)
{
    if (state_.over || !pending_valid_) return;
    pending_valid_ = false;
    ++play_count_;
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    TeamStats& st = stats_[std::size_t(o)];
    const std::string& name = setup_.teams[std::size_t(o)].name;
    ++st.plays;
    const int start_down = state_.down;
    const Scalar elapsed = max(rep.end_time, Scalar(2));
    const int g = to_int(rep.yards);
    char buf[160];

    // Turnovers first.
    if (rep.outcome == PassOutcome::Interception) {
        ++st.pass_att;
        ++st.interceptions;
        const int at = state_.yardline + to_int(rep.air_yards);
        const int spot = at >= 100 ? 20 : 100 - at;
        std::snprintf(buf, sizeof buf, "%s pass to %s INTERCEPTED", name.c_str(), kRouteName[std::max(0, rep.target)]);
        note(buf);
        end_play(elapsed, true);
        if (!state_.over) turnover(d, spot);
        return;
    }
    const bool lost_fumble = rep.fumbled && rep.defense_recovered;

    bool stop = false;
    switch (rep.outcome) {
    case PassOutcome::Sack:
        ++st.sacks;
        st.sack_yards += -g;
        std::snprintf(buf, sizeof buf, "%s sacked for %d", name.c_str(), g);
        break;
    case PassOutcome::Run:
        ++st.rush_att;
        st.rush_yards += g;
        std::snprintf(buf, sizeof buf, "%s %s for %d", name.c_str(),
                      rep.scramble ? "QB scramble" : run_book()[std::size_t(pending_.run) % run_book().size()].name, g);
        break;
    case PassOutcome::Complete:
        ++st.pass_att;
        ++st.completions;
        st.pass_yards += g;
        std::snprintf(buf, sizeof buf, "%s %s complete to %s for %d", name.c_str(), playbook()[std::size_t(pending_.play) % playbook().size()].name,
                      kRouteName[std::max(0, rep.target)], g);
        break;
    default: // incomplete
        ++st.pass_att;
        stop = true;
        std::snprintf(buf, sizeof buf, "%s %s incomplete%s", name.c_str(), playbook()[std::size_t(pending_.play) % playbook().size()].name,
                      rep.dropped ? " (dropped)" : (rep.broken_up ? " (broken up)" : ""));
        break;
    }
    // The defense's call, as the broadcast would show it.
    std::string call = std::string(buf) + " [" + to_string(pending_.coverage);
    if (pending_.blitz) call += ", robber blitz";
    if (pending_.bracket >= 0) call += std::string(", bracket ") + kRouteName[pending_.bracket];
    note(call + "]");

    // Out of bounds stops the clock only late in a half; otherwise it restarts on the spot.
    if (rep.out_of_bounds) {
        if ((state_.quarter == 2 && state_.clock - elapsed < r.oob_stops_clock_q2) ||
            (state_.quarter >= 4 && state_.clock - elapsed < r.oob_stops_clock_q4))
            stop = true;
    }

    if (lost_fumble) {
        ++st.fumbles_lost;
        note(name + " FUMBLE, lost");
        const int spot = 100 - std::clamp(state_.yardline + g, 1, 99);
        end_play(elapsed, true);
        if (!state_.over) turnover(d, spot);
        return;
    }
    if (rep.touchdown) {
        score_touchdown();
        end_play(elapsed, true);
        if (!state_.over) kickoff(d);
        return;
    }
    const int new_yl = state_.yardline + g;
    if (new_yl <= 0) {
        state_.score[std::size_t(d)] += r.safety_points;
        note("SAFETY");
        end_play(elapsed, true);
        if (!state_.over) {
            // Free kick: the team that gave up the safety kicks.
            turnover(d, r.safety_free_kick_start);
        }
        return;
    }
    state_.yardline = std::min(new_yl, 99);

    // Downs.
    if (g >= state_.distance) {
        ++st.first_downs;
        if (start_down == 3) ++st.third_conv;
        if (start_down == 4) ++st.fourth_conv;
        state_.down = 1;
        state_.distance = std::min(r.first_down_yards, 100 - state_.yardline);
    } else {
        state_.down++;
        state_.distance -= g;
    }
    if (start_down == 3) ++st.third_att;
    if (start_down == 4) ++st.fourth_att;

    end_play(elapsed, stop);
    if (state_.over) return;
    if (state_.down > 4) {
        state_.down = 4;
        note(name + " turnover on downs");
        turnover(d, 100 - state_.yardline);
    }
}

// The clock after a play: the play's own time comes off; if the clock keeps running, so does the
// time to the next snap (paced by the score), unless the defence calls a timeout or the
// two-minute warning stops it.
void Game::end_play(Scalar elapsed, bool stop_clock)
{
    const Rules& r = setup_.rules;
    const int o = state_.offense, d = 1 - o;
    const Scalar before = state_.clock;
    state_.clock -= elapsed;
    stats_[std::size_t(o)].possession_time += min(elapsed, before);
    const bool warning_quarter = (state_.quarter == 2 || state_.quarter == 4) && r.two_minute_warning > 0;
    if (state_.clock <= 0) {
        advance_quarter();
        return;
    }
    if (warning_quarter && !state_.warned && state_.clock <= r.two_minute_warning) {
        state_.warned = true;
        state_.clock_running = false;
        note("Two-minute warning");
        return;
    }
    state_.clock_running = !stop_clock;
    if (stop_clock) return;

    const int lead = state_.score[std::size_t(o)] - state_.score[std::size_t(d)];
    const bool late4 = state_.quarter >= 4 && state_.clock < 300;
    const bool late2 = state_.quarter == 2 && state_.clock < 120;
    // The defence stops the clock when it's behind (or tied) late in the game.
    if (state_.quarter >= 4 && state_.clock < 180 && lead > 0 && lead <= 16 && state_.timeouts[std::size_t(d)] > 0) {
        --state_.timeouts[std::size_t(d)];
        state_.clock_running = false;
        note(setup_.teams[std::size_t(d)].name + " timeout");
        return;
    }
    Scalar runoff = r.huddle_runoff;
    if ((late4 && lead <= 0) || late2) runoff = r.hurry_runoff;
    if (late4 && lead > 0) runoff = r.milk_runoff;
    // The clock can't run through the two-minute warning.
    if (warning_quarter && !state_.warned && state_.clock - runoff < r.two_minute_warning) {
        stats_[std::size_t(o)].possession_time += state_.clock - r.two_minute_warning;
        state_.clock = r.two_minute_warning;
        state_.warned = true;
        state_.clock_running = false;
        note("Two-minute warning");
        return;
    }
    stats_[std::size_t(o)].possession_time += min(runoff, state_.clock);
    state_.clock -= runoff;
    if (state_.clock <= 0) advance_quarter();
}

void Game::advance_quarter()
{
    const Rules& r = setup_.rules;
    state_.clock_running = false;
    const int ended = state_.quarter;
    if (ended >= 5) { // end of overtime: a tie
        state_.clock = 0;
        state_.over = true;
        note("End of overtime");
        return;
    }
    if (ended == r.quarters) {
        if (state_.score[0] != state_.score[1]) {
            state_.clock = 0;
            state_.over = true;
            note("Final");
            return;
        }
        // Overtime: one period, coin toss, both teams get the ball.
        state_.quarter = 5;
        state_.clock = r.overtime_seconds;
        state_.timeouts = {2, 2};
        state_.warned = false;
        ot_possessed_ = {false, false};
        note("Overtime");
        kickoff(static_cast<int>(rng_.next_below(2)));
        return;
    }
    state_.quarter = ended + 1;
    state_.clock = r.quarter_seconds;
    if (state_.quarter == 3) {
        state_.timeouts = {r.timeouts_per_half, r.timeouts_per_half};
        state_.warned = false;
        note("Halftime");
        kickoff(1 - first_half_receiver_);
    } else {
        note("End of quarter " + std::to_string(ended));
    }
}

PassSetup Game::call_offense(int play, int run, EyesStart eyes)
{
    if (!pending_valid_) return pending_;
    pending_.run = run;
    if (run < 0) pending_.play = play;
    pending_.eyes = eyes;
    return pending_;
}

void Game::play_next()
{
    if (state_.over) return;
    const PassSetup s = setup_for_next();
    if (state_.over || !pending_valid_) return;
    apply(PassPlay(s).run());
}

void Game::play_all()
{
    for (int guard = 0; guard < 400 && !state_.over; ++guard) play_next();
}

std::uint64_t Game::hash() const
{
    Hasher h;
    h.add_u32(static_cast<std::uint32_t>(state_.quarter));
    h.add(state_.clock);
    h.add_u32(static_cast<std::uint32_t>(state_.offense));
    h.add_u32(static_cast<std::uint32_t>(state_.down));
    h.add_u32(static_cast<std::uint32_t>(state_.distance));
    h.add_u32(static_cast<std::uint32_t>(state_.yardline));
    h.add_u32(static_cast<std::uint32_t>(state_.score[0]));
    h.add_u32(static_cast<std::uint32_t>(state_.score[1]));
    h.add_u32(static_cast<std::uint32_t>(play_count_));
    for (const TeamStats& t : stats_) {
        h.add_u32(static_cast<std::uint32_t>(t.plays));
        h.add_u32(static_cast<std::uint32_t>(t.pass_yards + 10000));
        h.add_u32(static_cast<std::uint32_t>(t.rush_yards + 10000));
        h.add(t.possession_time);
    }
    h.add_u32(static_cast<std::uint32_t>(log_.size()));
    return h.value();
}

} // namespace fsim
