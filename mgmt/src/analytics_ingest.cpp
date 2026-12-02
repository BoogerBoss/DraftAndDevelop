// #14 Part B: a finished game's play records into the analytics counts (analytics_ingest.h).
//
// Who's who: a record names people by the sim's Person ids, mapped to players through the box score's lineups
// (SimBoxScore::lineups, kKickerPerson / kPunterPerson through its specialists). Two things the record doesn't
// carry are read from the slots: the four rushers are persons 11-14 (kPersonRush + k) and the line's slots 0-4
// persons 6-10 (kPersonLine + slot), so a swing lineman or a rotated rusher on a snap is credited to the starter
// he replaced (rare; docs/handoffs/group8-inferences.md M5).
#include "footballmgmt/analytics_ingest.h"

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/analytics.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

using fsim::PlayKind;
using fsim::PlayRecord;

bool scrimmage(PlayKind k) { return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack; }
bool dropback(PlayKind k) { return k == PlayKind::Pass || k == PlayKind::Sack || k == PlayKind::Scramble; }
bool snap_state(PlayKind k) // a record that starts from a down-and-distance (its situation is a scrimmage state)
{
    return scrimmage(k) || k == PlayKind::Kneel || k == PlayKind::Spike || k == PlayKind::Punt || k == PlayKind::FieldGoal || k == PlayKind::Fake ||
           k == PlayKind::NoPlay;
}

// the team's score at a record
int score_of(const PlayRecord& r, int team) { return team == r.offense ? r.score_off : r.score_def; }

const Json& SET(const World& w) { return w.analytics.settings; }
double sv(const Json& j, const char* k, double d) { return j.is_object() && j.contains(k) ? j.at(k).get<double>() : d; }

AnSituation situation(const PlayRecord& r, bool offHome)
{
    AnSituation s;
    s.quarter = r.quarter;
    s.clock = r.clock;
    s.down = std::max<int>(1, r.down);
    s.distance = std::max<int>(1, r.distance);
    s.yardline = std::clamp<int>(r.yardline, 1, 99);
    s.scoreOff = r.score_off;
    s.scoreDef = r.score_def;
    s.toOff = r.timeouts_off;
    s.toDef = r.timeouts_def;
    s.offHome = offHome;
    return s;
}

} // namespace

std::vector<double> analytics_play_epa(const World& w, const std::vector<PlayRecord>& plays)
{
    std::vector<double> out(plays.size(), 0.0);
    const double tdPts = sv(SET(w).value("plays", Json::object()), "touchdownPoints", 7);
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const PlayRecord& r = plays[i];
        if (!r.counted) continue;
        const int o = r.offense, d = 1 - o;
        double before;
        if (r.kind == PlayKind::Kickoff || r.kind == PlayKind::Onside) before = -an_ep(w, 1, 10, 25);
        else if (snap_state(r.kind) && r.kind != PlayKind::NoPlay) before = an_ep(w, r.down, r.distance, r.yardline);
        else continue; // tries, pre-snap flags
        double after = 0;
        if (i + 1 < plays.size()) {
            const PlayRecord& n = plays[i + 1];
            const int pts = (score_of(n, o) - score_of(r, o)) - (score_of(n, d) - score_of(r, d));
            if (pts != 0) {
                // a touchdown is worth its try too
                after = std::abs(pts) == 6 ? (pts > 0 ? tdPts : -tdPts) : pts;
            } else {
                const bool halfOver = (r.quarter <= 2 && n.quarter >= 3) || (r.quarter <= 4 && n.quarter >= 5);
                if (!halfOver && snap_state(n.kind)) {
                    const double v = an_ep(w, n.down, n.distance, n.yardline);
                    after = n.offense == o ? v : -v;
                }
            }
        } else if (r.touchdown) after = r.turnover ? -tdPts : tdPts;
        out[i] = after - before;
    }
    return out;
}

void analytics_ingest(World& w, const SimBoxScore& b)
{
    AnalyticsStore& A = w.analytics;
    A.on = true;
    A.games++;
    const int season = b.season;
    const std::array<std::string, 2> team{b.home, b.away};
    const Json P = SET(w).value("plays", Json::object());
    const Json WAR = SET(w).value("war", Json::object());
    const Json G = WAR.value("grades", Json::object());
    const double deep = sv(P, "deep", 20), shortT = sv(P, "short", 10), explosive = sv(P, "explosive", 12), lightBox = sv(P, "lightBox", 6),
                 heavyBox = sv(P, "heavyBox", 8), riskySep = sv(P, "riskySep", 1.0), greatSep = sv(P, "greatSep", 1.0), redZone = sv(P, "redZone", 80);
    auto share = [&](const char* k, const char* r, double d) { return sv(WAR.value(k, Json::object()), r, d); };

    // this game's counts, by player and by side
    std::map<std::string, PCounts> pc;
    std::array<TCounts, 2> tc{};
    std::array<std::map<std::string, AnSplit>, 2> splits;
    auto id_of = [&](int side, int person) -> const std::string* {
        if (person >= 0 && person < fsim::kPeople) {
            const std::string& id = b.lineups[static_cast<std::size_t>(side)][static_cast<std::size_t>(person)];
            return id.empty() ? nullptr : &id;
        }
        if (person == fsim::kKickerPerson || person == fsim::kPunterPerson) {
            const std::string& id = b.specialists[static_cast<std::size_t>(side)][person == fsim::kKickerPerson ? 0 : 1];
            return id.empty() ? nullptr : &id;
        }
        return nullptr;
    };
    auto add = [&](int side, int person, PC k, double v) {
        if (const std::string* id = id_of(side, person)) at(pc[*id], k) += static_cast<float>(v);
    };
    auto credit = [&](int side, int person, double v) {
        if (const std::string* id = id_of(side, person)) {
            at(pc[*id], PC::epa_credit) += static_cast<float>(v);
            at(pc[*id], PC::credit_plays) += 1;
        }
    };
    auto grade = [&](int side, int person, double v) { add(side, person, PC::grade_sum, v); };
    auto T = [&](int side, TC k, double v) { at(tc[static_cast<std::size_t>(side)], k) += static_cast<float>(v); };

    // the box score's lines (the traditional stats)
    for (std::size_t side = 0; side < 2; ++side)
        for (const auto& pl : b.players[side]) {
            if (pl.playerId.empty()) continue;
            PCounts& c = pc[pl.playerId];
            const fsim::StatLine& l = pl.line;
            at(c, PC::games) += 1;
            at(c, PC::snaps) += static_cast<float>(pl.snaps);
            at(c, PC::pass_att) += l.pass_att;
            at(c, PC::completions) += l.completions;
            at(c, PC::pass_yards) += l.pass_yards;
            at(c, PC::pass_td) += l.pass_td;
            at(c, PC::ints_thrown) += l.ints_thrown;
            at(c, PC::sacked) += l.sacked;
            at(c, PC::sack_yards) += l.sack_yards;
            at(c, PC::rush_att) += l.rush_att;
            at(c, PC::rush_yards) += l.rush_yards;
            at(c, PC::rush_td) += l.rush_td;
            at(c, PC::targets) += l.targets;
            at(c, PC::receptions) += l.receptions;
            at(c, PC::rec_yards) += l.rec_yards;
            at(c, PC::rec_td) += l.rec_td;
            at(c, PC::fumbles_lost) += l.fumbles_lost;
            at(c, PC::tackles) += l.tackles;
            at(c, PC::assists) += l.assists;
            at(c, PC::sacks) += l.sacks;
            at(c, PC::pressures) += l.pressures;
            at(c, PC::pass_breakups) += l.pass_breakups;
            at(c, PC::interceptions) += l.interceptions;
            at(c, PC::missed_tackles) += l.missed_tackles;
            at(c, PC::forced_fumbles) += l.forced_fumbles;
            at(c, PC::tackle_att) += l.tackles + l.assists + l.missed_tackles;
            at(c, PC::fg_att) += l.fg_att;
            at(c, PC::fg_made) += l.fg_made;
            at(c, PC::xp_att) += l.xp_att;
            at(c, PC::xp_made) += l.xp_made;
            at(c, PC::punts) += l.punts;
            at(c, PC::punt_yards) += l.punt_yards;
            at(c, PC::punt_net) += l.punt_net;
            at(c, PC::punts_in20) += l.punts_in20;
            at(c, PC::kick_ret) += l.kick_ret;
            at(c, PC::kick_ret_yards) += l.kick_ret_yards;
            at(c, PC::punt_ret) += l.punt_ret;
            at(c, PC::punt_ret_yards) += l.punt_ret_yards;
            at(c, PC::ret_td) += l.kick_ret_td + l.punt_ret_td;
        }

    const std::vector<double> epa = analytics_play_epa(w, b.plays);
    std::array<double, 2> defPlays{}, defDropbacks{};
    for (std::size_t i = 0; i < b.plays.size(); ++i) {
        const PlayRecord& r = b.plays[i];
        const int o = r.offense, d = 1 - o;
        if (r.foul_accepted && r.foul_team >= 0 && r.foul_team <= 1) T(r.foul_team, TC::penalties, 1);
        // the try after a touchdown (a two-point try's record doesn't count in the stats): the call against the model
        if (r.kind == PlayKind::ExtraPoint || r.kind == PlayKind::TwoPoint) {
            const Advice a = decision_options(w, situation(r, o == 0), "two");
            const std::string chose = r.kind == PlayKind::TwoPoint ? "two" : "kick";
            double best = 0, mine = -1;
            for (const auto& x : a.options) {
                best = std::max(best, x.wp);
                if (x.option == chose) mine = x.wp;
            }
            T(o, TC::two_n, 1);
            T(o, TC::two_agree, a.pick == chose);
            if (mine >= 0) T(o, TC::two_wp_lost, best - mine);
        }
        if (r.kind == PlayKind::ExtraPoint) credit(o, fsim::kKickerPerson, (r.made ? 1.0 : 0.0) - an_xp(w));
        if (!r.counted) continue;
        const double e = epa[i];
        const bool ok = e > 0;
        A.plays++;
        // special teams
        if (r.kind == PlayKind::Punt || r.kind == PlayKind::FieldGoal || r.kind == PlayKind::Kickoff || r.kind == PlayKind::Onside) {
            T(o, TC::st_plays, 1);
            T(o, TC::st_epa, e);
            T(d, TC::st_epa, -e);
            if (r.kind == PlayKind::Punt) credit(o, fsim::kPunterPerson, e);
            if (r.returner >= 0 && (r.kind == PlayKind::Punt || r.kind == PlayKind::Kickoff)) credit(d, r.returner, -e);
            if (r.kind == PlayKind::FieldGoal) {
                const double pf = an_fg(w, r.kick_distance);
                add(o, fsim::kKickerPerson, PC::fg_xmade, pf);
                credit(o, fsim::kKickerPerson, 3.0 * ((r.made ? 1.0 : 0.0) - pf));
            }
        }
        // the decision review: 4th downs (the head coach's call) and the try after a touchdown
        const bool fourth = r.down == 4 && (scrimmage(r.kind) || r.kind == PlayKind::Punt || r.kind == PlayKind::FieldGoal || r.kind == PlayKind::Fake);
        if (fourth) {
            const Advice a = decision_options(w, situation(r, o == 0), "fourth");
            const std::string chose = r.kind == PlayKind::Punt ? "punt" : r.kind == PlayKind::FieldGoal ? "field goal" : "go";
            double best = 0, mine = -1;
            for (const auto& x : a.options) {
                best = std::max(best, x.wp);
                if (x.option == chose) mine = x.wp;
            }
            T(o, TC::fourth_n, 1);
            T(o, TC::fourth_go, chose == "go");
            T(o, TC::fourth_model_go, a.pick == "go");
            T(o, TC::fourth_agree, a.pick == chose);
            if (mine >= 0) T(o, TC::fourth_wp_lost, best - mine);
        }
        if (!scrimmage(r.kind)) continue;

        // --- the teams
        const bool pass = dropback(r.kind);
        T(o, TC::off_plays, 1);
        T(o, TC::off_epa, e);
        T(o, TC::off_success, ok);
        T(d, TC::def_plays, 1);
        T(d, TC::def_epa, e);
        T(d, TC::def_success, ok);
        defPlays[static_cast<std::size_t>(d)] += 1;
        if (pass) {
            T(o, TC::off_pass, 1);
            T(o, TC::off_pass_epa, e);
            T(d, TC::def_pass, 1);
            T(d, TC::def_pass_epa, e);
            T(d, TC::def_dropbacks, 1);
            T(d, TC::def_blitz, r.blitz);
            T(o, TC::play_action, r.play_action);
            defDropbacks[static_cast<std::size_t>(d)] += 1;
        } else {
            T(o, TC::off_run, 1);
            T(o, TC::off_run_epa, e);
            T(d, TC::def_run, 1);
            T(d, TC::def_run_epa, e);
        }
        if (r.box > 0) {
            T(d, TC::box_sum, r.box);
            T(d, TC::box_n, 1);
        }
        if (r.down <= 2) {
            T(o, TC::early, 1);
            T(o, TC::early_pass, pass);
        }
        if (r.down == 1) { T(o, TC::d1_n, 1); T(o, TC::d1_s, ok); }
        if (r.down == 2) { T(o, TC::d2_n, 1); T(o, TC::d2_s, ok); }
        if (r.down == 3) {
            T(o, TC::d3_n, 1);
            T(o, TC::d3_s, ok);
            T(o, TC::third_conv, r.first_down || (r.touchdown && !r.turnover));
        }
        switch (r.personnel) {
        case 10: T(o, TC::pers_10, 1); break;
        case 11: T(o, TC::pers_11, 1); break;
        case 12: T(o, TC::pers_12, 1); break;
        case 13: T(o, TC::pers_13, 1); break;
        case 21: T(o, TC::pers_21, 1); break;
        case 22: T(o, TC::pers_22, 1); break;
        default: break;
        }
        T(o, TC::under_center, r.under_center);
        if (r.turnover) {
            T(o, TC::turnovers, 1);
            T(d, TC::takeaways, 1);
        }
        // red zone: a trip is the first snap of a possession inside the line
        if (r.yardline >= redZone) {
            bool newTrip = true;
            for (std::size_t k = i; k-- > 0;) {
                const PlayRecord& p = b.plays[k];
                if (!p.counted || p.kind == PlayKind::NoPlay) continue;
                newTrip = !(scrimmage(p.kind) && p.offense == o && p.yardline >= redZone);
                break;
            }
            if (newTrip) T(o, TC::rz_trips, 1);
            if (r.touchdown && !r.turnover) T(o, TC::rz_td, 1);
        }
        // the splits (the offence's)
        auto split = [&](const std::string& k) {
            AnSplit& s = splits[static_cast<std::size_t>(o)][k];
            s.plays += 1;
            s.yards += r.yards;
            s.epa += static_cast<float>(e);
            s.success += ok;
            s.firsts += r.first_down;
            s.tds += r.touchdown && !r.turnover;
        };
        split(o == 0 ? "home" : "away");
        split(r.quarter >= 5 ? "ot" : "q" + std::to_string(r.quarter));
        split("d" + std::to_string(std::clamp<int>(r.down, 1, 4)));
        if (r.yardline >= redZone) split("redzone");
        if (r.down == 3) split(r.distance <= 3 ? "3rd:short" : r.distance <= 6 ? "3rd:mid" : "3rd:long");
        split("vs:" + team[static_cast<std::size_t>(d)]);
        const int myScore = b.score[static_cast<std::size_t>(o)], theirs = b.score[static_cast<std::size_t>(d)];
        if (myScore != theirs) split(myScore > theirs ? "win" : "loss");

        // --- the players
        const double air = r.air_yards / 10.0, sepT = r.sep_throw >= 0 ? r.sep_throw / 10.0 : -1.0, sepC = r.sep_catch >= 0 ? r.sep_catch / 10.0 : -1.0;
        if (pass) {
            add(o, r.passer, PC::dropbacks, 1);
            add(o, r.passer, PC::db_epa, e);
            add(o, r.passer, PC::db_success, ok);
            const bool pressured = r.pressured || r.kind == PlayKind::Sack;
            add(o, r.passer, PC::pressured_db, pressured);
            if (r.kind == PlayKind::Sack) add(o, r.passer, PC::sacks_pressured, 1);
            if (r.kind == PlayKind::Scramble) add(o, r.passer, PC::scrambles, 1);
            // the line at 2.5 s, and the rush
            if (r.line_25) {
                int free = 0;
                for (int s = 0; s < 5; ++s) free += !(r.line_held & (1u << s));
                const bool beat = r.rush_beat != 0;
                for (int s = 0; s < 5; ++s) {
                    const int person = fsim::kPersonLine + s;
                    const bool held = r.line_held & (1u << s);
                    add(o, person, PC::pb_25, 1);
                    add(o, person, PC::pb_held, held);
                    if (!held && beat && free > 0) {
                        add(o, person, PC::pb_beat, 1.0 / free);
                        grade(o, person, sv(G, "olBeat", -0.15) / free);
                    }
                    if (held) grade(o, person, sv(G, "olHeld", 0.03));
                    if (!held && r.kind == PlayKind::Sack && free > 0) add(o, person, PC::sacks_allowed, 1.0 / free);
                }
                for (int k = 0; k < 4; ++k) {
                    const int person = fsim::kPersonRush + k;
                    const bool won = r.rush_beat & (1u << k);
                    add(d, person, PC::pr_25, 1);
                    add(d, person, PC::pr_wins, won);
                    if (won) grade(d, person, sv(G, "rushWin", 0.10));
                }
            } else if (r.kind == PlayKind::Sack)
                for (int s = 0; s < 5; ++s) add(o, fsim::kPersonLine + s, PC::sacks_allowed, 0.2);
            if (r.pressurer >= 0) add(d, r.pressurer, PC::rush_pressures, 1);
            if (r.sacker >= 0) {
                add(d, r.sacker, PC::rush_sacks, 1);
                if (r.pressurer < 0) add(d, r.sacker, PC::rush_pressures, 1);
            }
        }
        if (r.kind == PlayKind::Pass) {
            // every eligible on the field: the team's attempt (target share), a route when he ran one
            for (int k = 0; k < 5; ++k) {
                if (r.eligible[static_cast<std::size_t>(k)] < 0) continue;
                if (!r.throwaway) add(o, r.eligible[static_cast<std::size_t>(k)], PC::team_att, 1);
                if (r.routes & (1u << k)) add(o, r.eligible[static_cast<std::size_t>(k)], PC::routes, 1);
            }
            if (r.throwaway) add(o, r.passer, PC::throwaways, 1);
            else {
                add(o, r.passer, PC::aimed, 1);
                add(o, r.passer, PC::air_sum, air);
                add(o, r.passer, PC::aimed_comp, r.completed);
                if (r.time_to_throw >= 0) {
                    add(o, r.passer, PC::ttt_sum, r.time_to_throw);
                    add(o, r.passer, PC::ttt_n, 1);
                }
                add(o, r.passer, air >= deep ? PC::deep_n : air < shortT ? PC::short_n : PC::medium_n, 1);
                if (r.down == 3) {
                    add(o, r.passer, PC::third_att, 1);
                    add(o, r.passer, PC::third_short, air < r.distance);
                }
                if (r.read_step >= 0) {
                    add(o, r.passer, PC::read_n, 1);
                    add(o, r.passer, PC::first_read, r.read_step == 0);
                }
                add(o, r.passer, PC::xcomp_sum, an_xcomp(w, air, sepT, r.pressured, r.blind, r.read_step, r.time_to_throw >= 0 ? r.time_to_throw / 10.0 : 2.5));
                const bool risky = r.blind || (sepT >= 0 && sepT < riskySep);
                add(o, r.passer, PC::risky, risky);
                add(o, r.passer, PC::risky_int, risky && r.interceptor >= 0);
                add(o, r.passer, PC::great, r.completed && (r.contested || (sepT >= 0 && sepT < greatSep)));
                // the target
                if (r.target >= 0) {
                    add(o, r.target, PC::tgt_air_sum, air);
                    add(o, r.target, PC::rec_epa, e);
                    add(o, r.target, PC::contested_t, r.contested);
                    add(o, r.target, PC::contested_c, r.contested && r.completed);
                    add(o, r.target, PC::catchable, r.completed || r.dropped);
                    add(o, r.target, PC::drops, r.dropped);
                    if (r.completed) {
                        add(o, r.target, PC::yac_sum, r.yac / 10.0);
                        add(o, r.target, PC::xyac_sum, an_xyac(w, air, std::max(0.0, sepC)));
                        add(o, r.target, PC::xyac_n, 1);
                        if (sepC >= 0) {
                            add(o, r.target, PC::sepc_sum, r.sep_catch);
                            add(o, r.target, PC::sepc_n, 1);
                        }
                    }
                }
                // the coverage defender
                if (r.covered_by >= 0) {
                    add(d, r.covered_by, PC::cov_targets, 1);
                    add(d, r.covered_by, PC::cov_comp, r.completed);
                    add(d, r.covered_by, PC::cov_yards, r.completed ? r.yards : 0);
                    add(d, r.covered_by, PC::cov_td, r.completed && r.touchdown);
                    add(d, r.covered_by, PC::cov_int, r.interceptor >= 0);
                    if (r.sep_throw >= 0) {
                        add(d, r.covered_by, PC::cov_sep_sum, r.sep_throw);
                        add(d, r.covered_by, PC::cov_sep_n, 1);
                    }
                }
            }
        }
        if (r.kind == PlayKind::Run && r.carrier >= 0) {
            add(o, r.carrier, PC::carries, 1);
            add(o, r.carrier, PC::run_yards, r.yards);
            add(o, r.carrier, PC::before_sum, r.before_contact);
            add(o, r.carrier, PC::after_sum, r.after_contact);
            add(o, r.carrier, PC::missed_forced, r.missed);
            add(o, r.carrier, PC::xrush_sum, an_xrush(w, r.box, r.distance, r.yardline));
            add(o, r.carrier, PC::stuffs, r.stuffed);
            add(o, r.carrier, PC::explosive, r.yards >= explosive);
            add(o, r.carrier, PC::bounces, r.bounced);
            if (r.box > 0 && r.box <= lightBox) {
                add(o, r.carrier, PC::light_n, 1);
                add(o, r.carrier, PC::light_yds, r.yards);
            }
            if (r.box >= heavyBox) {
                add(o, r.carrier, PC::heavy_n, 1);
                add(o, r.carrier, PC::heavy_yds, r.yards);
            }
            add(o, r.carrier, PC::rush_epa, e);
            add(o, r.carrier, PC::rush_success, ok);
            for (int s = 0; s < 5; ++s) {
                add(o, fsim::kPersonLine + s, PC::run_snaps, 1);
                add(o, fsim::kPersonLine + s, PC::run_stuffs, r.stuffed);
            }
            if (r.tackler >= 0 && !ok) add(d, r.tackler, PC::run_stops, 1);
        }
        for (const auto m : r.missed_by)
            if (m >= 0) grade(d, m, sv(G, "missedTackle", -0.15));

        // --- WAR's credit: the play's EPA shared by role
        auto line = [&](double v) {
            for (int s = 0; s < 5; ++s) credit(o, fsim::kPersonLine + s, v / 5);
        };
        auto rushers = [&](double v) {
            for (int k = 0; k < 4; ++k) credit(d, fsim::kPersonRush + k, v / 4);
        };
        auto rest = [&](double v, int from, int to) {
            for (int p = from; p <= to; ++p) credit(d, p, v / (to - from + 1));
        };
        if (r.kind == PlayKind::Pass) {
            const bool tgt = r.target >= 0;
            credit(o, r.passer, e * (share("pass", "passer", 0.45) + (tgt ? 0.0 : share("pass", "target", 0.30))));
            if (tgt) credit(o, r.target, e * share("pass", "target", 0.30));
            line(e * share("pass", "line", 0.25));
            const bool cov = r.covered_by >= 0;
            if (cov) credit(d, r.covered_by, -e * share("defPass", "coverage", 0.45));
            rushers(-e * share("defPass", "rush", 0.25));
            rest(-e * (share("defPass", "rest", 0.30) + (cov ? 0.0 : share("defPass", "coverage", 0.45))), fsim::kPersonDefender, fsim::kPersonDefender + 6);
        } else if (r.kind == PlayKind::Sack) {
            credit(o, r.passer, e * share("sack", "passer", 0.35));
            line(e * share("sack", "line", 0.65));
            if (r.sacker >= 0) credit(d, r.sacker, -e * share("defSack", "sacker", 0.50));
            rushers(-e * (share("defSack", "rush", 0.25) + (r.sacker >= 0 ? 0.0 : share("defSack", "sacker", 0.50))));
            rest(-e * share("defSack", "rest", 0.25), fsim::kPersonDefender, fsim::kPersonDefender + 6);
        } else if (r.kind == PlayKind::Scramble) {
            credit(o, r.passer, e * share("scramble", "passer", 1.0));
            rest(-e, fsim::kPersonRush, fsim::kPersonDefender + 6);
        } else if (r.kind == PlayKind::Run) {
            credit(o, r.carrier, e * share("run", "carrier", 0.55));
            line(e * share("run", "line", 0.45));
            const bool tk = r.tackler >= 0;
            if (tk) credit(d, r.tackler, -e * share("defRun", "tackler", 0.35));
            rest(-e * (share("defRun", "rest", 0.65) + (tk ? 0.0 : share("defRun", "tackler", 0.35))), fsim::kPersonRush, fsim::kPersonDefender + 6);
        }
    }

    // coverage snaps: a defender's snaps x his side's dropback share this game
    for (std::size_t side = 0; side < 2; ++side) {
        const std::size_t def = side; // the players on `side` defend when the other side has the ball
        const double shareDb = defPlays[def] > 0 ? defDropbacks[def] / defPlays[def] : 0.0;
        for (const auto& pl : b.players[side]) {
            if (pl.playerId.empty()) continue;
            const Player* p = w.player(pl.playerId);
            if (!p) continue;
            const std::string g = an_group(*p);
            if (g == "LB" || g == "CB" || g == "S" || g == "DL" || g == "Edge") at(pc[pl.playerId], PC::cov_snaps) += static_cast<float>(pl.snaps * shareDb);
        }
    }

    // the result
    for (std::size_t s = 0; s < 2; ++s) {
        const int me = b.score[s], them = b.score[1 - s];
        T(static_cast<int>(s), TC::games, 1);
        T(static_cast<int>(s), TC::points_for, me);
        T(static_cast<int>(s), TC::points_against, them);
        T(static_cast<int>(s), me > them ? TC::wins : me < them ? TC::losses : TC::ties, 1);
        if (std::abs(me - them) <= 8 && me != them) T(static_cast<int>(s), me > them ? TC::one_score_w : TC::one_score_l, 1);
        if (b.playoff) continue; // the regular season's splits and lines; the playoffs keep only the counts below
    }

    // into the seasons (each player's game, its half, the log)
    auto& seasonPlayers = A.players[season];
    for (auto& [id, c] : pc) {
        AnPlayerSeason& ps = seasonPlayers[id];
        const Player* p = w.player(id);
        // his side this game
        std::size_t side = 0;
        for (std::size_t s = 0; s < 2; ++s)
            for (const auto& pl : b.players[s])
                if (pl.playerId == id) side = s;
        ps.team = team[side];
        (void)p;
        if (ps.half.empty()) ps.half.assign(2, PCounts{});
        const std::size_t h = static_cast<std::size_t>(static_cast<int>(at(ps.c, PC::games)) % 2);
        for (int k = 0; k < kPlayerCounts; ++k) {
            ps.c[static_cast<std::size_t>(k)] += c[static_cast<std::size_t>(k)];
            ps.half[h][static_cast<std::size_t>(k)] += c[static_cast<std::size_t>(k)];
        }
        AnGameRow row;
        row.week = b.playoff ? 0 : b.week;
        row.team = team[side];
        row.opp = team[1 - side];
        row.home = side == 0;
        row.pointsFor = b.score[side];
        row.pointsAgainst = b.score[1 - side];
        row.c = c;
        ps.log.push_back(row);
    }
    auto& seasonTeams = A.teams[season];
    for (std::size_t s = 0; s < 2; ++s) {
        AnTeamSeason& ts = seasonTeams[team[s]];
        if (ts.half.empty()) ts.half.assign(2, TCounts{});
        const std::size_t h = static_cast<std::size_t>(static_cast<int>(at(ts.c, TC::games)) % 2);
        for (int k = 0; k < kTeamCounts; ++k) {
            ts.c[static_cast<std::size_t>(k)] += tc[s][static_cast<std::size_t>(k)];
            ts.half[h][static_cast<std::size_t>(k)] += tc[s][static_cast<std::size_t>(k)];
        }
        for (const auto& [k, v] : splits[s]) {
            AnSplit& x = ts.splits[k];
            x.plays += v.plays;
            x.yards += v.yards;
            x.epa += v.epa;
            x.success += v.success;
            x.firsts += v.firsts;
            x.tds += v.tds;
        }
        AnTeamGame g;
        g.week = b.playoff ? 0 : b.week;
        g.opp = team[1 - s];
        g.home = s == 0;
        g.pointsFor = b.score[s];
        g.pointsAgainst = b.score[1 - s];
        g.c = tc[s];
        ts.log.push_back(g);
        for (const auto& st : w.st.staff)
            if (st.teamId == team[s] && st.role == "Head coach" && !st.leaving) ts.headCoach = st.id;
    }
}

} // namespace fmgmt
