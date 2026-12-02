// The data hub's game-day reads (#14 Part C, C6; hub_play.h).
#include "footballmgmt/hub_play.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

using fsim::PlayKind;
using fsim::PlayRecord;

bool snap_state(PlayKind k)
{
    return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack || k == PlayKind::Kneel ||
           k == PlayKind::Spike || k == PlayKind::Punt || k == PlayKind::FieldGoal || k == PlayKind::Fake;
}

AnSituation situation(const PlayRecord& r)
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
    s.offHome = r.offense == 0;
    return s;
}

std::string spot(int yardline)
{
    char b[32];
    if (yardline == 50) return "midfield";
    std::snprintf(b, sizeof b, "%s %d", yardline < 50 ? "own" : "their", yardline < 50 ? yardline : 100 - yardline);
    return b;
}

std::string describe(const PlayRecord& r)
{
    char b[160];
    std::string what;
    switch (r.kind) {
    case PlayKind::Pass: what = r.turnover ? "intercepted" : r.completed ? "pass complete" : "pass incomplete"; break;
    case PlayKind::Run: what = "run"; break;
    case PlayKind::Scramble: what = "scramble"; break;
    case PlayKind::Sack: what = "sacked"; break;
    case PlayKind::Punt: what = r.turnover ? "punt, muffed and lost" : "punt"; break;
    case PlayKind::FieldGoal: what = r.blocked ? "field goal blocked" : r.made ? "field goal good" : "field goal missed"; break;
    case PlayKind::ExtraPoint: what = r.made ? "extra point good" : "extra point missed"; break;
    case PlayKind::TwoPoint: what = r.made || r.touchdown ? "two-point try good" : "two-point try failed"; break;
    case PlayKind::Kickoff: what = r.turnover ? "kickoff, fumbled and lost" : "kickoff"; break;
    case PlayKind::Onside: what = r.made ? "onside kick recovered" : "onside kick"; break;
    case PlayKind::Fake: what = r.first_down ? "fake, converted" : "fake, stopped"; break;
    case PlayKind::Kneel: what = "kneel"; break;
    default: what = fsim::to_string(r.kind); break;
    }
    std::string res = what;
    const bool gain = r.kind == PlayKind::Pass || r.kind == PlayKind::Run || r.kind == PlayKind::Scramble || r.kind == PlayKind::Sack;
    if (gain && !(r.kind == PlayKind::Pass && !r.completed)) {
        std::snprintf(b, sizeof b, ", %d yard%s", r.yards, std::abs(r.yards) == 1 ? "" : "s");
        res += b;
    }
    if (r.kind == PlayKind::FieldGoal) {
        std::snprintf(b, sizeof b, " from %d", static_cast<int>(r.kick_distance));
        res += b;
    }
    if ((r.kind == PlayKind::Kickoff || r.kind == PlayKind::Punt) && r.return_yards) {
        std::snprintf(b, sizeof b, ", returned %d", static_cast<int>(r.return_yards));
        res += b;
    }
    if (r.touchdown) res += r.turnover && gain ? ", returned for a touchdown" : ", touchdown";
    else if (r.turnover && gain && r.kind != PlayKind::Pass) res += ", fumble lost";
    if (r.safety) res += ", safety";
    if (snap_state(r.kind)) {
        std::snprintf(b, sizeof b, "%s & %d at %s: ", r.down == 1 ? "1st" : r.down == 2 ? "2nd" : r.down == 3 ? "3rd" : "4th", static_cast<int>(r.distance),
                      spot(r.yardline).c_str());
        return b + res;
    }
    return res;
}

} // namespace

GameWp hub_game_wp(const World& w, const SimBoxScore& b, std::size_t top)
{
    GameWp g;
    g.fitted = an_models_fitted(w);
    const auto& plays = b.plays;
    if (plays.empty()) return g;
    // before each record: the model's at a scrimmage state; otherwise (kickoffs, tries, pre-snap flags) carried on
    double last = 0.5;
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const PlayRecord& r = plays[i];
        if (snap_state(r.kind) || r.kind == PlayKind::NoPlay) {
            const double wp = an_wp(w, situation(r));
            last = r.offense == 0 ? wp : 1.0 - wp;
        }
        g.home.push_back(last);
        g.quarter.push_back(r.quarter);
    }
    g.home.push_back(b.score[0] > b.score[1] ? 1.0 : b.score[0] < b.score[1] ? 0.0 : 0.5);
    g.quarter.push_back(plays.back().quarter);
    const std::array<std::string, 2> team{b.home, b.away};
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const PlayRecord& r = plays[i];
        WpSwing s;
        s.play = static_cast<int>(i);
        s.quarter = r.quarter;
        s.clock = r.clock;
        s.team = team[r.offense > 1 ? 0 : r.offense];
        s.before = g.home[i];
        s.after = g.home[i + 1];
        s.text = describe(r);
        if (std::abs(s.after - s.before) > 1e-9) g.swings.push_back(std::move(s));
        // 4th downs: the head coach's call against the model (as analytics_ingest's decision review)
        const bool fourth = r.down == 4 && (r.kind == PlayKind::Pass || r.kind == PlayKind::Run || r.kind == PlayKind::Scramble || r.kind == PlayKind::Sack ||
                                            r.kind == PlayKind::Punt || r.kind == PlayKind::FieldGoal || r.kind == PlayKind::Fake);
        if (!fourth || !r.counted) continue; // a play a flag wiped out isn't a call that stood
        WpDecision d;
        d.play = static_cast<int>(i);
        d.quarter = r.quarter;
        d.clock = r.clock;
        d.team = team[r.offense > 1 ? 0 : r.offense];
        d.down = 4;
        d.distance = r.distance;
        d.yardline = r.yardline;
        d.chose = r.kind == PlayKind::Punt ? "punt" : r.kind == PlayKind::FieldGoal ? "field goal" : "go";
        d.model = decision_options(w, situation(r), "fourth");
        d.line = d.model.line;
        double best = 0, mine = -1;
        for (const auto& x : d.model.options) {
            best = std::max(best, x.wp);
            if (x.option == d.chose) mine = x.wp;
        }
        d.wpLost = mine >= 0 ? best - mine : 0;
        g.decisions.push_back(std::move(d));
    }
    std::stable_sort(g.swings.begin(), g.swings.end(), [](const WpSwing& a, const WpSwing& c) {
        return std::abs(a.after - a.before) > std::abs(c.after - c.before);
    });
    if (g.swings.size() > top) g.swings.resize(top);
    return g;
}

} // namespace fmgmt
