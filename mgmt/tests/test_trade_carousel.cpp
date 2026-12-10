// The trade carousel (Rob 2026-12-07): a player who improved over the offseason was read at last year's overall by his
// own team (its band leans that way until practice narrows it) and at this year's by everyone else, so owners sold him
// cheap and every buyer, its band reopened, sold him on. Two fixes: other teams' reads reset at the new league year too
// (wider, leaning toward last year, fading with his games), and a team asks a fading premium for a player it just
// traded for.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/fog.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/health.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/trades.h"

using namespace fmgmt;

TEST_CASE("carousel A: at the new league year other teams read a changed player near last year's overall, and it fades with his games")
{
    Franchise f(DataDir(), {"default-32", 2028});
    World& w = f.w();
    f.run_until(w.year.start + 3);
    double sumGap = 0, sumRead = 0;
    int n = 0;
    Player* probe = nullptr;
    for (auto& p : w.st.players) {
        if (p.status != Status::Roster || p.prevOverall <= 0 || std::abs(p.overall - p.prevOverall) < 4) continue;
        const std::string other = p.teamId == w.L.teams[0].id ? w.L.teams[1].id : w.L.teams[0].id;
        CHECK(others_new_year_open(w, other, p) == doctest::Approx(1.0)); // no snaps yet this season
        sumGap += p.prevOverall - p.overall;
        sumRead += believed(w, other, p).overall - p.overall;
        if (!probe && p.overall - p.prevOverall >= 4) probe = &p;
        ++n;
    }
    REQUIRE(n >= 50);
    // outsiders lean toward last year as much as the data says (othersLean 1): the mean read sits on last year's
    // overall, within the noise
    CHECK(std::abs(sumRead / n - sumGap / n) < 1.0);
    // an improver: still read near last year's before he plays; read at this year's once he's played the reveal snaps
    REQUIRE(probe);
    const std::string other = probe->teamId == w.L.teams[0].id ? w.L.teams[1].id : w.L.teams[0].id;
    const double before = believed(w, other, *probe).overall;
    w.file(probe->id).line(w.year.season, probe->teamId).snaps = 4;
    CHECK(others_new_year_open(w, other, *probe) == doctest::Approx(0.5));
    w.file(probe->id).line(w.year.season, probe->teamId).snaps = 8;
    CHECK(others_new_year_open(w, other, *probe) == doctest::Approx(0.0));
    const double after = believed(w, other, *probe).overall;
    // the lean is gone (the band also narrows back, so its noise moves the read a little too)
    CHECK(after - before > 0.5 * (probe->overall - probe->prevOverall));
    // the wider read waits for the offseason programme (free agency's rush reads them unwidened)
    CHECK(others_new_year_widen(w) == doctest::Approx(0.0));
    f.run_until(w.year.day_of("offseason_phase1"));
    CHECK(others_new_year_widen(w) == doctest::Approx(0.5));
}

TEST_CASE("carousel B: a team asks a fading premium for a player it just traded for")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 45);
    const std::string A = w.L.teams[1].id, B = w.L.teams[2].id;
    // A's best player, asked for by B for nothing (only A's give side matters here)
    const Player* best = nullptr;
    for (const Player* p : w.on_team(A, Status::Roster))
        if (!best || p->overall > best->overall) best = p;
    REQUIRE(best);
    TradeProposal t;
    t.from = B;
    t.to = A;
    t.toPlayers = {best->id};
    PlayerFile& file = w.file(best->id);
    file.tradedInDay = -1;
    const double plain = evaluate_trade(w, A, t).give;
    REQUIRE(plain > 0);
    file.tradedInDay = w.today; // traded for today: x 1.5
    CHECK(recent_trade_premium(w, *best) == doctest::Approx(1.5));
    CHECK(evaluate_trade(w, A, t).give == doctest::Approx(plain * 1.5).epsilon(0.01));
    file.tradedInDay = w.today - 28; // half way: x 1.25
    CHECK(recent_trade_premium(w, *best) == doctest::Approx(1.25));
    file.tradedInDay = w.today - 56; // gone
    CHECK(recent_trade_premium(w, *best) == doctest::Approx(1.0));
    CHECK(evaluate_trade(w, A, t).give == doctest::Approx(plain));
    // a real trade stamps the day: A's cheapest player to the team with the most cap room
    std::string roomy;
    Money most = -1;
    for (const auto& t2 : w.L.teams)
        if (t2.id != A && cap_room(w, t2.id, cap_season(w)) > most) { most = cap_room(w, t2.id, cap_season(w)); roomy = t2.id; }
    const Player* cheap = nullptr;
    for (const Player* p : w.on_team(A, Status::Roster))
        if (w.contracts.count(p->id) && (!cheap || cap_hit(w, w.contracts.at(p->id), cap_season(w)) < cap_hit(w, w.contracts.at(cheap->id), cap_season(w)))) cheap = p;
    REQUIRE(cheap);
    TradeProposal real;
    real.from = roomy;
    real.to = A;
    real.toPlayers = {cheap->id};
    const std::string why = execute_trade(w, real);
    INFO(why);
    REQUIRE(why.empty());
    CHECK(w.files.at(cheap->id).tradedInDay == w.today);
    CHECK(w.player(cheap->id)->teamId == roomy);
}

TEST_CASE("carousel A on your screens: your scouting view of another team's player resets the same way")
{
    Franchise f(DataDir(), {"default-32", 2028});
    World& w = f.w();
    f.run_until(w.year.start + 3);
    const Player* imp = nullptr;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster && p.prevOverall > 0 && p.overall - p.prevOverall >= 5) { imp = &p; break; }
    REQUIRE(imp);
    AssessContext plain{"XX", nullptr, 60, false, true, w.seed, w.year.season};
    AssessContext reset = plain;
    reset.othersOpen = 1.0;
    reset.othersLean = 1.0;
    reset.othersWiden = 0.5;
    reset.othersLast = imp->prevOverall;
    const PlayerKnowledge a = assess(w.fog, w.pd, *imp, plain), b = assess(w.fog, w.pd, *imp, reset);
    REQUIRE(a.overallBand);
    REQUIRE(b.overallBand);
    CHECK(b.overallHalfWidth == doctest::Approx(a.overallHalfWidth * 1.5));
    const double ca = (a.overallBand->first + a.overallBand->second) / 2.0, cb = (b.overallBand->first + b.overallBand->second) / 2.0;
    // the centre moves toward last year's overall by about the gap (the noise is wider too, so within a few points)
    CHECK(cb < ca);
    CHECK(std::abs((cb - ca) - (imp->prevOverall - imp->overall)) < 3.5);
    // and the wiring: others_new_year_open is 1 for him before he plays
    CHECK(others_new_year_open(w, "XX", *imp) == doctest::Approx(1.0));
}
