// #45 A4-A7: contract bets (incentives and escalators priced on each side's odds), options, role terms, AI structure.
#include <doctest/doctest.h>

#include "footballmgmt/contract_bets.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/franchise.h"
#include <functional>

#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {
struct BetLab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    BetLab() { f.run_until(w.year.start + 30); }
    Player* rostered(const std::function<bool(const Player&)>& pick)
    {
        for (auto& p : w.st.players)
            if (p.status == Status::Roster && !p.teamId.empty() && pick(p)) return &p;
        return nullptr;
    }
};
} // namespace

TEST_CASE("#45 A4 contract bets: each side prices an incentive on its own odds; a confident player believes more")
{
    BetLab L;
    Player* young = L.rostered([&](const Player& p) { return p.age <= 24 && p.potential(L.w.pd) - p.overall >= 8 && p.group == "WR"; });
    REQUIRE(young);
    const auto ego = static_cast<std::size_t>(L.w.pd.trait("ego"));
    young->personality[ego] = 19;
    const int s = cap_season(L.w);
    const Incentive inc = make_incentive(L.w, *young, "production", s + 1, 1000000, true);
    CHECK(inc.escalator);
    CHECK(inc.threshold > 0);
    const double his = incentive_odds(L.w, *young, inc, ""), ours = incentive_odds(L.w, *young, inc, young->teamId);
    CHECK((his > 0 && his < 1));
    CHECK((ours > 0 && ours < 1));
    CHECK(his >= ours); // he believes in more than the team's scouts do: the bet both sides like
    for (const char* t : kIncentiveTypes) {
        const Incentive i = make_incentive(L.w, *young, t, s, 500000, false);
        const double o = incentive_odds(L.w, *young, i, young->teamId);
        CHECK((o > 0 && o < 1));
    }
}

TEST_CASE("#45 A4 incentives on the cap: likely ones count now and true up; an earned escalator raises next season's base")
{
    BetLab L;
    Player* p = L.rostered([&](const Player& q) { return L.w.contracts.count(q.id) && L.w.contracts.at(q.id).last_real_season() >= cap_season(L.w) + 2; });
    REQUIRE(p);
    Contract& c = L.w.contracts.at(p->id);
    const int s = cap_season(L.w);
    const Money before = cap_hit(L.w, c, s);
    Incentive likely = make_incentive(L.w, *p, "snaps", s, 750000, false);
    likely.likely = true;
    c.incentives.push_back(likely);
    CHECK(cap_hit(L.w, c, s) == before + 750000);
    Incentive notLikely = make_incentive(L.w, *p, "pro_bowl", s, 500000, false);
    c.incentives.push_back(notLikely);
    CHECK(cap_hit(L.w, c, s) == before + 750000); // not likely: nothing now
    // an escalator earned this season (he played every snap of it) raises next season's base
    L.w.file(p->id).line(s, p->teamId).snaps = static_cast<double>(L.w.rules.leagueAndCap.seasonGames);
    Incentive esc = make_incentive(L.w, *p, "snaps", s, 400000, true);
    c.incentives.push_back(esc);
    const Money nextBase = c.year(s + 1)->base;
    settle_incentives(L.w, s);
    CHECK(c.year(s + 1)->base == nextBase + 400000);
    for (const auto& i : c.incentives) CHECK(i.settled);
}

TEST_CASE("#45 A6 roles: what he expects costs nothing, below it costs steeply, far below can be a dealbreaker")
{
    BetLab L;
    Player* star = nullptr;
    for (auto& p : L.w.st.players)
        if (p.status == Status::Roster && p.group == "QB" && (!star || p.overall > star->overall)) star = &p;
    REQUIRE(star);
    const std::string exp = expected_role(L.w, *star, star->teamId);
    CHECK(role_rank(exp) <= 1); // the league's best quarterback expects to start, or more
    bool deal = false;
    CHECK(role_ask_factor(L.w, *star, star->teamId, exp, &deal) == doctest::Approx(1.0));
    CHECK_FALSE(deal);
    const int r = role_rank(exp);
    const double one = role_ask_factor(L.w, *star, star->teamId, kRoles[r + 1], &deal);
    const double two = role_ask_factor(L.w, *star, star->teamId, kRoles[r + 2], &deal);
    CHECK(one > 1.0);
    CHECK(two > one);
    // a playing-time, high-ego player won't take a role two steps below at any price
    for (auto& pr : star->preferences)
        if (pr.key == "playing_time") pr.importance = 20;
    star->personality[static_cast<std::size_t>(L.w.pd.trait("ego"))] = 18;
    star->personality[static_cast<std::size_t>(L.w.pd.trait("financial_ambition"))] = 5;
    role_ask_factor(L.w, *star, star->teamId, kRoles[r + 2], &deal);
    CHECK(deal);
    // an offer with that role is refused outright
    const Ask a = player_ask(L.w, star->id, star->teamId);
    if (a.willing) {
        Offer o{a.years, a.apy * 2, {}, "even", 0, 0, kRoles[r + 2]};
        CHECK_FALSE(evaluate_offer(L.w, star->teamId, star->id, o).accepted);
    }
}

TEST_CASE("#45 A6 a role term voids on a trade; A5 a player option voids when his market beats it")
{
    BetLab L;
    Player* p = L.rostered([&](const Player& q) { return L.w.contracts.count(q.id) && L.w.contracts.at(q.id).kind == "veteran" && L.w.contracts.at(q.id).last_real_season() >= cap_season(L.w) + 1; });
    REQUIRE(p);
    Contract& c = L.w.contracts.at(p->id);
    c.role = "starter";
    std::string other;
    for (const auto& t : L.w.L.teams)
        if (t.id != p->teamId) { other = t.id; break; }
    L.w.teams.at(other).cap.rollover[cap_season(L.w)] += 200000000;
    REQUIRE(move_contract_in_trade(L.w, p->teamId, other, p->id).empty());
    CHECK(L.w.contracts.at(p->id).role.empty());
    // a player option on next season with tiny pay: he voids it
    Contract& k = L.w.contracts.at(p->id);
    const int s = cap_season(L.w);
    k.playerOptionSeason = s + 1;
    k.year(s + 1)->base = minimum_salary(L.w, 0, s + 1);
    p->overall = 85;
    player_options(L.w);
    CHECK(k.year(s + 1)->isVoid);
}

TEST_CASE("#45 A7 AI structure: tight now goes cap-friendly, room now front-loads; the GM's scales set the years")
{
    BetLab L;
    const std::string team = L.w.L.teams[0].id;
    Player* p = L.rostered([&](const Player& q) { return q.teamId == team && q.age <= 26; });
    REQUIRE(p);
    Philosophy& ph = L.w.teams.at(team).philosophy;
    const auto base = ai_structure(L.w, team, *p, 10000000, 3);
    CHECK(valid_shape(base.shape));
    CHECK(base.voidYears >= 0);
    ph.scale["aggressive"] = 20;
    CHECK(ai_structure(L.w, team, *p, 10000000, 3).years == 4);
    ph.scale["aggressive"] = 2;
    CHECK(ai_structure(L.w, team, *p, 10000000, 3).years == 2);
}
