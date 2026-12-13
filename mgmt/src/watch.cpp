#include "footballmgmt/watch.h"

#include <algorithm>
#include <cmath>

#include <footballsim/kickplay.h>

#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

using fsim::PlayKind;
using fsim::PlayRecord;

// "R. Leastone" for a Person on a side ("" none)
std::string person_name(const World& w, const SimBoxScore& box, int side, int person)
{
    if (side < 0 || side > 1) return {};
    std::string id;
    if (person == fsim::kKickerPerson) id = box.specialists[size_t(side)][0];
    else if (person == fsim::kPunterPerson) id = box.specialists[size_t(side)][1];
    else if (person >= 0 && person < fsim::kPeople) id = box.lineups[size_t(side)][size_t(person)];
    if (id.empty()) return {};
    const Player* p = w.player(id);
    if (!p) return {};
    if (p->first.empty()) return p->last;
    return p->first.substr(0, 1) + ". " + p->last;
}

std::string ordinal_down(int d)
{
    switch (d) {
    case 1: return "1st";
    case 2: return "2nd";
    case 3: return "3rd";
    default: return std::to_string(d) + "th";
    }
}

// "NY 25" / "50": yardline is yards from the offense's own goal line
std::string spot(const std::array<std::string, 2>& abbr, int offense, int yardline)
{
    if (yardline == 50) return "50";
    if (yardline < 50) return abbr[size_t(offense)] + " " + std::to_string(yardline);
    return abbr[size_t(1 - offense)] + " " + std::to_string(100 - yardline);
}

bool is_kick_between_drives(PlayKind k)
{
    return k == PlayKind::Kickoff || k == PlayKind::Onside || k == PlayKind::ExtraPoint || k == PlayKind::TwoPoint;
}

std::string yards_words(int y)
{
    if (y == 0) return "no gain";
    if (y < 0) return "a loss of " + std::to_string(-y);
    return std::to_string(y) + (y == 1 ? " yard" : " yards");
}

double game_seconds(int quarter, double clock, double qs) { return (quarter - 1) * qs + (qs - clock); }

} // namespace

std::string replay_play_text(const World& w, const SimBoxScore& box, const PlayRecord& r)
{
    const int off = r.offense, def = 1 - r.offense;
    auto o = [&](int p) { std::string n = person_name(w, box, off, p); return n.empty() ? std::string("the offense") : n; };
    auto d = [&](int p) { std::string n = person_name(w, box, def, p); return n.empty() ? std::string("the defense") : n; };
    std::string t;
    const bool pick = r.interceptor >= 0;
    switch (r.kind) {
    case PlayKind::Pass:
        if (pick) t = o(r.passer) + " pass intended for " + o(r.intended) + " is intercepted by " + d(r.interceptor);
        else if (r.throwaway) t = o(r.passer) + " throws it away";
        else if (r.completed) t = o(r.passer) + " pass complete to " + o(r.target >= 0 ? r.target : r.intended) + " for " + yards_words(r.yards);
        else {
            t = o(r.passer) + " pass incomplete" + (r.intended >= 0 ? ", intended for " + o(r.intended) : std::string());
            if (r.breakup >= 0) t += " (broken up by " + d(r.breakup) + ")";
            else if (r.dropped) t += " (dropped)";
        }
        break;
    case PlayKind::Run: t = o(r.carrier) + " runs for " + yards_words(r.yards); break;
    case PlayKind::Scramble: t = o(r.carrier >= 0 ? r.carrier : r.passer) + " scrambles for " + yards_words(r.yards); break;
    case PlayKind::Sack:
        t = o(r.passer) + " is sacked" + (r.sacker >= 0 ? " by " + d(r.sacker) : std::string()) + " for " + yards_words(r.yards);
        break;
    case PlayKind::Kneel: t = o(r.passer) + " takes a knee"; break;
    case PlayKind::Spike: t = o(r.passer) + " spikes it"; break;
    case PlayKind::Punt: {
        t = o(fsim::kPunterPerson) + (r.blocked ? " punt is blocked" : " punts " + std::to_string(r.kick_distance) + " yards");
        const auto kr = static_cast<fsim::KickResult>(r.kick_result);
        if (!r.blocked) {
            if (kr == fsim::KickResult::Touchback) t += ", touchback";
            else if (kr == fsim::KickResult::FairCatch) t += ", fair catch by " + d(r.returner);
            else if (kr == fsim::KickResult::Downed) t += ", downed";
            else if (kr == fsim::KickResult::OutOfBounds) t += ", out of bounds";
            else if (kr == fsim::KickResult::MuffLost) t += ", muffed by " + d(r.returner) + " and recovered by the punting team";
            else if (r.returner >= 0) t += ", " + d(r.returner) + " returns it " + std::to_string(r.return_yards);
        }
        break;
    }
    case PlayKind::FieldGoal:
        t = o(fsim::kKickerPerson) + " " + std::to_string(r.kick_distance) + "-yard field goal " +
            (r.blocked ? "is blocked" : r.made ? "is good" : "is no good");
        break;
    case PlayKind::ExtraPoint: t = std::string("Extra point ") + (r.blocked ? "is blocked" : r.made ? "is good" : "is no good"); break;
    case PlayKind::TwoPoint: t = std::string("Two-point try ") + (r.touchdown ? "is good" : "fails"); break;
    case PlayKind::Kickoff:
    case PlayKind::Onside: {
        const bool onside = r.kind == PlayKind::Onside;
        t = o(fsim::kKickerPerson) + (onside ? " tries an onside kick" : " kicks off");
        const auto kr = static_cast<fsim::KickResult>(r.kick_result);
        if (onside) t += r.made ? ", recovered by the kicking team" : ", the receiving team has it";
        else if (r.touchback || kr == fsim::KickResult::Touchback) t += ", touchback";
        else if (kr == fsim::KickResult::OutOfBounds) t += ", out of bounds";
        else if (kr == fsim::KickResult::MuffLost) t += ", muffed and recovered by the kicking team";
        else if (r.returner >= 0) t += ", " + d(r.returner) + " returns it " + std::to_string(r.return_yards);
        break;
    }
    case PlayKind::Fake: t = "A fake! " + std::string(r.first_down ? "It works: " : "It fails: ") + yards_words(r.yards); break;
    case PlayKind::NoPlay: t = "Flag before the snap"; break;
    }
    if (r.turnover && !pick && r.kind != PlayKind::Punt && r.kind != PlayKind::Kickoff && r.kind != PlayKind::Onside)
        t += ". Fumble, " + (r.forced_fumble >= 0 ? "forced by " + d(r.forced_fumble) + ", " : std::string()) + "lost";
    if (r.touchdown && r.kind != PlayKind::TwoPoint) t += r.turnover ? ", returned for a touchdown" : ". Touchdown";
    if (r.safety) t += ". Safety";
    if (r.foul != 0 && r.kind != PlayKind::NoPlay) t += r.foul_accepted ? " (flag: accepted)" : " (flag: declined)";
    return t;
}

GameReplay build_replay(const World& w, const SimMatch& m, const fsim::Game& game, const SimBoxScore& box,
                        const fcall::RuleSet* rules, fcall::BoothInfo info)
{
    GameReplay rp;
    rp.team = {m.setup.teams[0].name, m.setup.teams[1].name};
    rp.abbr = {m.request.home, m.request.away};
    rp.final = game.state().score;
    rp.quarterSeconds = double(m.setup.rules.quarter_seconds);
    const auto& recs = game.plays();
    const double qs = rp.quarterSeconds;

    // the plays: the score after each (the next record's, or the game's at the end)
    std::array<int, 2> before{};
    for (size_t i = 0; i < recs.size(); ++i) {
        const PlayRecord& r = recs[i];
        ReplayPlay p;
        p.quarter = r.quarter;
        p.clock = r.clock / 10.0;
        p.offense = r.offense;
        if (r.kind == PlayKind::Kickoff || r.kind == PlayKind::Onside) p.situation = "Kickoff";
        else if (r.kind == PlayKind::ExtraPoint) p.situation = "Extra point";
        else if (r.kind == PlayKind::TwoPoint) p.situation = "Two-point try";
        else p.situation = ordinal_down(r.down) + " & " + (r.yardline + r.distance >= 100 ? std::string("goal") : std::to_string(r.distance)) +
                           " at " + spot(rp.abbr, r.offense, r.yardline);
        p.text = replay_play_text(w, box, r);
        if (i + 1 < recs.size()) {
            const PlayRecord& n = recs[i + 1];
            p.score[size_t(n.offense)] = n.score_off;
            p.score[size_t(1 - n.offense)] = n.score_def;
        } else {
            p.score = rp.final;
        }
        p.scoring = p.score != before;
        p.turnover = r.turnover;
        before = p.score;
        rp.plays.push_back(std::move(p));
    }

    // the drives
    auto close = [&](ReplayDrive& dr, size_t nextIdx) {
        const PlayRecord& last = recs[size_t(dr.lastPlay)];
        const double endT = nextIdx < recs.size() ? game_seconds(recs[nextIdx].quarter, recs[nextIdx].clock / 10.0, qs)
                                                  : game_seconds(game.state().quarter, double(game.state().clock), qs);
        dr.seconds = std::max(0, int(std::lround(endT - game_seconds(dr.quarter, dr.clock, qs))));
        if (last.turnover) dr.result = last.interceptor >= 0 ? "Interception" : last.kind == PlayKind::Punt ? "Muffed punt" : "Fumble";
        else if (last.touchdown) dr.result = "Touchdown";
        else if (last.safety) dr.result = "Safety";
        else if (last.kind == PlayKind::FieldGoal) dr.result = last.made ? "Field goal" : last.blocked ? "Blocked field goal" : "Missed field goal";
        else if (last.kind == PlayKind::Punt) dr.result = "Punt";
        else if (nextIdx >= recs.size()) dr.result = "End of game";
        else if (recs[nextIdx].quarter >= 3 && last.quarter <= 2) dr.result = "End of half";
        else if (recs[nextIdx].offense != dr.team) dr.result = "Downs";
        else dr.result = "End of game";
    };
    int cur = -1;
    bool ended = true;
    for (size_t i = 0; i < recs.size(); ++i) {
        const PlayRecord& r = recs[i];
        if (is_kick_between_drives(r.kind)) {
            if (cur >= 0 && !ended) {
                close(rp.drives[size_t(cur)], i);
                ended = true;
            }
            continue;
        }
        const bool half = cur >= 0 && rp.drives[size_t(cur)].quarter <= 2 && r.quarter >= 3 && recs[size_t(rp.drives[size_t(cur)].lastPlay)].quarter <= 2;
        if (cur < 0 || ended || r.offense != rp.drives[size_t(cur)].team || half) {
            if (cur >= 0 && !ended) close(rp.drives[size_t(cur)], i);
            ReplayDrive dr;
            dr.team = r.offense;
            dr.quarter = r.quarter;
            dr.clock = r.clock / 10.0;
            dr.start = spot(rp.abbr, r.offense, r.yardline);
            dr.firstPlay = int(i);
            rp.drives.push_back(dr);
            cur = int(rp.drives.size()) - 1;
            ended = false;
        }
        ReplayDrive& dr = rp.drives[size_t(cur)];
        dr.lastPlay = int(i);
        if (r.kind != PlayKind::NoPlay) ++dr.plays;
        if (r.counted && (r.kind == PlayKind::Pass || r.kind == PlayKind::Run || r.kind == PlayKind::Scramble || r.kind == PlayKind::Sack ||
                          r.kind == PlayKind::Fake))
            dr.yards += r.yards;
        rp.plays[i].drive = cur;
        if (r.turnover || r.touchdown || r.safety || r.kind == PlayKind::FieldGoal || r.kind == PlayKind::Punt) {
            close(dr, i + 1);
            ended = true;
        }
    }
    if (cur >= 0 && !ended) close(rp.drives[size_t(cur)], recs.size());

    // the booth, fed every record in order with the situation after it (as the 3D game feeds it), then closed
    if (rules) {
        info.quarter_seconds = qs;
        fcall::Booth booth(*rules, info);
        booth.open();
        const auto injuries = fcall::injuries_of(game);
        for (size_t i = 0; i < recs.size(); ++i) {
            fcall::After a;
            if (i + 1 < recs.size()) {
                const PlayRecord& n = recs[i + 1];
                a.quarter = n.quarter;
                a.clock = n.clock / 10.0;
                a.offense = n.offense;
                a.down = n.down;
                a.distance = n.distance;
                a.yardline = n.yardline;
                a.score[size_t(n.offense)] = n.score_off;
                a.score[size_t(1 - n.offense)] = n.score_def;
                a.momentum = n.momentum;
            } else {
                const fsim::GameState& s = game.state();
                a.quarter = s.quarter;
                a.clock = double(s.clock);
                a.offense = s.offense;
                a.down = s.down;
                a.distance = s.distance;
                a.yardline = s.yardline;
                a.score = s.score;
                a.momentum = game.momentum_level();
                a.over = s.over;
            }
            a.has_momentum = true;
            a.injuries = injuries;
            booth.record(recs[i], a);
        }
        fcall::After end;
        end.quarter = game.state().quarter;
        end.clock = double(game.state().clock);
        end.score = game.state().score;
        end.over = true;
        booth.close(end);
        for (const fcall::Line& l : booth.lines()) {
            ReplayLine rl;
            rl.play = std::clamp(l.snap, 0, std::max(0, int(rp.plays.size()) - 1));
            rl.who = l.speaker == fcall::Speaker::PlayByPlay ? "Quinn" : l.speaker == fcall::Speaker::Analyst ? "Harmon" : "Referee";
            rl.text = l.text;
            rl.at = l.at;
            rp.lines.push_back(std::move(rl));
        }
        std::stable_sort(rp.lines.begin(), rp.lines.end(), [](const ReplayLine& a, const ReplayLine& b) { return a.play < b.play; });
        size_t k = 0;
        for (size_t i = 0; i < rp.plays.size(); ++i) {
            rp.plays[i].boothFirst = int(k);
            while (k < rp.lines.size() && rp.lines[k].play == int(i)) ++k;
            rp.plays[i].boothEnd = int(k);
        }
    }
    (void)box;
    return rp;
}

std::vector<ReplayScore> scoring_summary(const GameReplay& r)
{
    std::vector<ReplayScore> out;
    std::array<int, 2> before{};
    for (std::size_t i = 0; i < r.plays.size(); ++i) {
        const ReplayPlay& p = r.plays[i];
        for (int side = 0; side < 2; ++side) {
            const int pts = p.score[static_cast<std::size_t>(side)] - before[static_cast<std::size_t>(side)];
            if (pts > 0) out.push_back({static_cast<int>(i), p.quarter, p.clock, side, pts, p.text, p.score});
        }
        before = p.score;
    }
    return out;
}

} // namespace fmgmt
