// #54 Plan mode: moves pencilled over a copy of the world (nothing real happens), the strip now -> planned, the Plan
// list's cap effects, odds and flags, Make it real (Me lines queued, Delegate lines worked within the limits, in order),
// saved alternatives.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/plan_mode.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {

// a veteran on `team` whose release saves cap room this season
const Player* cut_candidate(const World& w, const std::string& team)
{
    const Player* best = nullptr;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (release_saving(w, p->id) > 0 && (!best || release_saving(w, p->id) > release_saving(w, best->id))) best = p;
    return best;
}

const Player* top_base(const World& w, const std::string& team)
{
    const Player* best = nullptr;
    Money top = 0;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (auto c = w.contracts.find(p->id); c != w.contracts.end())
            if (const ContractYear* y = c->second.year(cap_season(w)); y && !y->isVoid && y->base > top) { top = y->base; best = p; }
    return best;
}

} // namespace

TEST_CASE("#54 a copy is its own world; pencilling changes nothing real")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 5);
    const std::string team = w.L.teams[0].id;
    {
        World c = plan_copy(w);
        CHECK(c.serial != w.serial);
    }
    const Player* p = cut_candidate(w, team);
    REQUIRE(p);
    const Money used = team_cap_used(w, team, cap_season(w));
    REQUIRE(pencil(w, team, {"cut", p->id}).empty());
    CHECK(w.planMode.count(team));
    const PlanView v = plan_view(w, w.plans.at(team));
    // the league is untouched
    CHECK(w.player(p->id)->teamId == team);
    CHECK(team_cap_used(w, team, cap_season(w)) == used);
    // the plan shows the cut's effect: room up by his saving
    REQUIRE(v.lines.size() == 1);
    CHECK(v.lines[0].possible);
    CHECK(v.lines[0].oddsWord == "Certain");
    // (in the offseason only the top 51 count, so a cut can even raise the count: the 52nd moves in)
    CHECK(v.lines[0].capNow != 0);
    CHECK(v.planned.roomNow - v.now.roomNow == -v.lines[0].capNow);
    CHECK(v.planned.rosterCount == v.now.rosterCount - 1);
    // the preview before pencilling: one more move on top
    const Player* q = top_base(w, team);
    REQUIRE(q);
    World::PlanMove r{"restructure", q->id};
    r.amount = w.contracts.at(q->id).year(cap_season(w))->base / 2;
    const PlanStrip pv = plan_preview(w, w.plans.at(team), r);
    CHECK(pv.roomNow >= v.planned.roomNow);
    CHECK(w.plans.at(team).moves.size() == 1); // the preview didn't pencil it
    // one line per player: a second move for him replaces the first
    REQUIRE(pencil(w, team, {"keep", p->id}).empty());
    CHECK(w.plans.at(team).moves.size() == 1);
    CHECK(unpencil(w, team, p->id).empty());
    CHECK_FALSE(unpencil(w, team, p->id).empty());
}

TEST_CASE("#54 make it real: delegated own-contract lines give exactly the planned cap; Me lines are queued")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 5);
    const std::string team = w.L.teams[1].id;
    const Player* p = cut_candidate(w, team);
    const Player* q = top_base(w, team);
    REQUIRE(p);
    REQUIRE(q);
    REQUIRE(p != q);
    World::PlanMove cut{"cut", p->id};
    World::PlanMove re{"restructure", q->id};
    re.amount = w.contracts.at(q->id).year(cap_season(w))->base / 2;
    REQUIRE(pencil(w, team, re).empty());
    REQUIRE(pencil(w, team, cut).empty());
    delegate_all(w, team);
    const PlanView v = plan_view(w, w.plans.at(team));
    // restructures run before cuts in the list's order
    REQUIRE(v.lines.size() == 2);
    CHECK(v.lines[0].move.kind == "restructure");
    const auto reports = make_plan_real(w, team);
    REQUIRE(reports.size() == 2);
    for (const auto& r : reports) {
        CHECK(r.result == "done");
        CHECK_FALSE(r.why.empty());
    }
    const PlanStrip after = plan_strip(w, team);
    CHECK(after.roomNow == v.planned.roomNow);
    CHECK(after.roomNext == v.planned.roomNext);
    CHECK(w.player(p->id)->teamId != team);
    CHECK_FALSE(w.planMode.count(team));
    CHECK_FALSE(w.plans.count(team));

    // Me lines: queued deals on the to-do list, nothing done
    const Player* p2 = cut_candidate(w, team);
    REQUIRE(p2);
    REQUIRE(pencil(w, team, {"cut", p2->id}).empty());
    const auto r2 = make_plan_real(w, team);
    REQUIRE(r2.size() == 1);
    CHECK(r2[0].result == "queued");
    CHECK(w.player(p2->id)->teamId == team);
    bool queued = false;
    for (const auto& t : w.planTodos) queued |= t.move.playerId == p2->id && t.isDue;
    CHECK(queued);
}

TEST_CASE("#54 lines that are no longer possible are flagged; odds follow the offer; limits send deals to you")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 5);
    const std::string team = w.L.teams[2].id;
    const Player* p = cut_candidate(w, team);
    REQUIRE(p);
    REQUIRE(pencil(w, team, {"cut", p->id}).empty());
    REQUIRE(release_player(w, team, p->id).empty()); // he's gone for real
    const PlanView v = plan_view(w, w.plans.at(team));
    REQUIRE(v.lines.size() == 1);
    CHECK_FALSE(v.lines[0].possible);
    CHECK_FALSE(v.lines[0].flag.empty());

    // an extension: far under his ask is unlikely, far over likely
    const Player* star = nullptr;
    for (const Player* q : w.on_team(team, Status::Roster)) {
        if (!w.contracts.count(q->id) || q->id == p->id) continue;
        Offer o;
        o.years = 3;
        o.apy = market_apy(w, *q, cap_season(w));
        if (evaluate_offer(w, team, q->id, o).ask.willing) { star = q; break; }
    }
    REQUIRE(star);
    const Money fair = market_apy(w, *star, cap_season(w));
    World::PlanMove lo{"extend", star->id};
    lo.years = 3;
    lo.apy = fair / 3;
    World::PlanMove hi = lo;
    hi.apy = fair * 3;
    CHECK(plan_odds(w, team, lo) < plan_odds(w, team, hi));
    CHECK(plan_odds(w, team, {"cut", star->id}) == 1.0);

    // a tiny guarantee limit: the delegated GM brings the extension to you
    w.delegationLimits[team].maxGuarantee = 1;
    World::PlanMove ext = hi;
    ext.who = "delegate";
    REQUIRE(pencil(w, team, ext).empty());
    unpencil(w, team, p->id);
    const auto reps = make_plan_real(w, team);
    REQUIRE(reps.size() == 1);
    CHECK(reps[0].result == "to you");
    CHECK(reps[0].why.find("limits") != std::string::npos);
}

TEST_CASE("#54 one plan plus up to two saved alternatives")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 5);
    const std::string team = w.L.teams[3].id;
    const Player* p = cut_candidate(w, team);
    REQUIRE(p);
    REQUIRE(pencil(w, team, {"cut", p->id}).empty());
    CHECK(save_plan(w, team, "A").empty());
    REQUIRE(pencil(w, team, {"keep", p->id}).empty());
    CHECK(save_plan(w, team, "B").empty());
    CHECK_FALSE(save_plan(w, team, "C").empty()); // the limit
    CHECK(save_plan(w, team, "B").empty());       // replacing by name is fine
    CHECK(load_plan(w, team, "A").empty());
    REQUIRE(w.plans.at(team).moves.size() == 1);
    CHECK(w.plans.at(team).moves[0].kind == "cut");
    CHECK_FALSE(load_plan(w, team, "Z").empty());
}

TEST_CASE("#54 a pencilled signing: the planned roster has him, the real one doesn't")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 5);
    const std::string team = w.L.teams[4].id;
    const Player* fa = nullptr;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && (!fa || p.overall > fa->overall)) fa = &p;
    if (!fa) { // (some leagues have nobody unsigned on day 5: release another team's best vested veteran: his deal counts in the top 51)
        const std::string other = w.L.teams[5].id;
        const Player* c = nullptr;
        for (const Player* q : w.on_team(other, Status::Roster))
            if (w.files.at(q->id).accrued >= w.rules.roster.vestedVeteranSeasons && (!c || q->overall > c->overall)) c = q; // a vested veteran goes straight to free agency
        REQUIRE(c);
        const std::string cid = c->id;
        REQUIRE(release_player(w, other, cid, "test").empty());
        fa = w.player(cid);
    }
    REQUIRE(fa);
    World::PlanMove s{"sign", fa->id};
    s.years = 2;
    s.apy = market_apy(w, *fa, cap_season(w));
    REQUIRE(pencil(w, team, s).empty());
    const PlanView v = plan_view(w, w.plans.at(team));
    REQUIRE(v.lines.size() == 1);
    if (v.lines[0].possible) {
        CHECK(v.lines[0].capNow > 0);
        CHECK(v.planned.rosterCount == v.now.rosterCount + 1);
    }
    CHECK(w.player(fa->id)->status == Status::FreeAgent);
    CHECK(v.lines[0].odds > 0);
    CHECK(v.lines[0].odds < 1);
}
