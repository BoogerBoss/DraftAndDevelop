// #9 AI valuation, #10 league moves and news, #11 section 1 projection engine (AV1-AV9).
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/valuation.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/news.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

std::vector<const Player*> roster(const World& w, const std::string& team)
{
    std::vector<const Player*> v = w.on_team(team, Status::Roster);
    return v;
}

} // namespace

TEST_CASE("AV1 projection: growth for the young, decline past the peak, a band that widens, team control by season")
{
    Lab L;
    const int first = horizon_first_season(L.w);
    const Player *young = nullptr, *old = nullptr;
    for (const auto& t : L.w.L.teams)
        for (const Player* p : roster(L.w, t.id)) {
            const Belief b = believed(L.w, t.id, *p);
            if (!young && p->age <= 22 && b.potential > b.overall + 8) young = p;
            if (!old && p->age >= 33 && p->group != "ST") old = p;
        }
    REQUIRE(young);
    REQUIRE(old);
    const Projection& py = project(L.w, young->teamId, *young);
    REQUIRE(py.seasons.size() == 4);
    CHECK(py.seasons[0].season == first);
    CHECK(py.seasons[3].median > py.seasons[0].median + 2);
    for (std::size_t y = 1; y < 4; ++y) CHECK(py.seasons[y].sd >= py.seasons[y - 1].sd - 1e-9);
    // never past what his team believes his potential is (plus scheme fit)
    const Belief by = believed(L.w, young->teamId, *young);
    CHECK(py.seasons[3].median <= std::max(by.potential, by.overall) + 10);
    const Projection& po = project(L.w, old->teamId, *old);
    CHECK(po.seasons[3].median < po.seasons[0].median - 3);
    // quantiles: below the median under 50 %, above it over
    CHECK(py.seasons[2].at(0.2) < py.seasons[2].median);
    CHECK(py.seasons[2].at(0.8) > py.seasons[2].median);

    // control: under contract with a cap hit, then a free-agency class with a keep chance under 1
    const Player* expiring = nullptr;
    for (const Player* p : roster(L.w, L.A))
        if (L.w.contracts.count(p->id) && L.w.contracts.at(p->id).last_real_season() == first) { expiring = p; break; }
    REQUIRE(expiring);
    const Projection& pe = project(L.w, L.A, *expiring);
    CHECK(pe.seasons[0].control == "contract");
    CHECK(pe.seasons[0].keep == doctest::Approx(1.0));
    CHECK(pe.seasons[0].capHit > 0);
    CHECK((pe.seasons[1].control == "ufa" || pe.seasons[1].control == "rfa" || pe.seasons[1].control == "erfa"));
    CHECK(pe.seasons[1].keep < 1.0);
    CHECK(pe.seasons[1].capHit == 0);
    // a later UFA season is less likely to be kept than the first
    if (pe.seasons[1].control == "ufa") CHECK(pe.seasons[2].keep <= pe.seasons[1].keep + 1e-9);
}

TEST_CASE("AV1 projection: each team's own view; cached for the day; an injury refreshes it and costs games")
{
    Lab L;
    // another team reads a player it barely knows with a wider band than his own team does
    const Player* p = nullptr;
    for (const Player* q : roster(L.w, L.B))
        if (q->age >= 25 && q->age <= 29 && known_pct(L.w, L.A, *q, TrFootball) < 60) { p = q; break; }
    REQUIRE(p);
    const Projection& mine = project(L.w, L.B, *p);
    const Projection& theirs = project(L.w, L.A, *p);
    CHECK(theirs.seasons[0].sd > mine.seasons[0].sd);
    // cached: the same object until something changes
    CHECK(&project(L.w, L.B, *p) == &mine);
    const double before = mine.seasons[0].games;
    CHECK(before == doctest::Approx(1.0));
    PlayerFile& f = L.w.file(p->id);
    f.injuryGames = 6;
    f.injuryLo = 4;
    f.injuryHi = 8;
    const Projection& hurt = project(L.w, L.B, *p);
    CHECK(hurt.seasons[0].games < 0.8);
    CHECK(hurt.seasons[1].games == doctest::Approx(1.0));
}

TEST_CASE("AV1 projected depth: best projected first per group and season; players not kept drop out")
{
    Lab L;
    const ProjectedDepth d = project_depth(L.w, L.A, 0.5);
    REQUIRE(d.seasons.size() == 4);
    for (const auto& season : d.seasons)
        for (const auto& [g, v] : season) {
            for (std::size_t i = 1; i < v.size(); ++i) CHECK(v[i - 1].overall >= v[i].overall);
            for (const auto& s : v) CHECK(s.keep >= 0.5);
        }
    // fewer players are projected to be held in Y4 than in Y1 (deals end)
    std::size_t y1 = 0, y4 = 0;
    for (const auto& [g, v] : d.seasons[0]) y1 += v.size();
    for (const auto& [g, v] : d.seasons[3]) y4 += v.size();
    CHECK(y4 < y1);
}

TEST_CASE("AV2 horizon: weights by lean sum to one; win-now GMs weight this season more; a lost season moves weight on")
{
    Lab L;
    auto& ph = L.w.teams.at(L.A).philosophy.scale;
    ph["win_now"] = 20;
    const auto now = horizon_weights(L.w, L.A);
    ph["win_now"] = 1;
    const auto later = horizon_weights(L.w, L.A);
    CHECK(now[0] + now[1] + now[2] + now[3] == doctest::Approx(1.0));
    CHECK(later[0] + later[1] + later[2] + later[3] == doctest::Approx(1.0));
    CHECK(now[0] > later[0] + 0.2);
    CHECK(later[3] > now[3]);
    // the owner's horizon moves the lean up to 2 points
    ph["win_now"] = 10;
    L.w.teams.at(L.A).owner.scales["horizon"] = 1;
    const double eager = effective_lean(L.w, L.A);
    L.w.teams.at(L.A).owner.scales["horizon"] = 20;
    const double patient = effective_lean(L.w, L.A);
    CHECK(eager == doctest::Approx(12.0));
    CHECK(patient == doctest::Approx(8.0));
}

TEST_CASE("AV2 season worth: (games left + playoff games) / season x (0.3 + 0.7 x odds); 2-9 sells, 8-3 buys")
{
    Lab L;
    const SeasonOutlook pre = season_outlook(L.w, L.A);
    CHECK(pre.gamesLeft == doctest::Approx(pre.fullSeason));
    CHECK(pre.worth > 0.3);
    CHECK(pre.worth <= 1.2);
    // fake a 2-9 start for A and an 8-3 start for B
    auto& res = L.w.season.results;
    res.clear();
    for (int i = 0; i < 11; ++i) {
        GameResult a;
        a.week = i + 1;
        a.home = L.A;
        a.away = "ZZZ";
        a.homeScore = i < 2 ? 21 : 10;
        a.awayScore = 14;
        res.push_back(a);
        GameResult b = a;
        b.home = L.B;
        b.homeScore = i < 8 ? 21 : 10;
        res.push_back(b);
    }
    L.w.season.season = horizon_first_season(L.w);
    L.w.season.complete = false;
    const SeasonOutlook bad = season_outlook(L.w, L.A), good = season_outlook(L.w, L.B);
    CHECK(bad.odds < 0.15);
    CHECK(good.odds > 0.6);
    CHECK(bad.worth < 0.25);
    CHECK(good.worth > 0.25);
    CHECK(good.worth > 2 * bad.worth);
}

TEST_CASE("AV2 player value: over replacement, from the team's own view; young growth vs a declining veteran by lean")
{
    Lab L;
    // replacement levels: every group has one, below its best players
    for (const char* g : {"QB", "RB", "WR", "OL", "DL", "LB", "CB", "S"}) {
        const double rep = replacement_level(L.w, g);
        CHECK(rep > 40);
        CHECK(rep < 80);
    }
    CHECK(value_curve(L.w, 85) > 4 * value_curve(L.w, 70));
    // a good young player and a declining veteran on A: the rebuild GM likes the young one more than the win-now GM
    const Player *young = nullptr, *vet = nullptr;
    for (const Player* p : roster(L.w, L.A)) {
        const Belief b = believed(L.w, L.A, *p);
        if (p->age <= 24 && b.potential > b.overall + 5 && b.overall >= 65 && (!young || b.overall > believed(L.w, L.A, *young).overall)) young = p;
        if (p->age >= 31 && b.overall >= 70 && p->group != "ST" && p->group != "QB" && (!vet || b.overall > believed(L.w, L.A, *vet).overall)) vet = p;
    }
    REQUIRE(young);
    REQUIRE(vet);
    auto& ph = L.w.teams.at(L.A).philosophy.scale;
    ph["win_now"] = 1;
    const double yR = player_value(L.w, L.A, *young).value, vR = player_value(L.w, L.A, *vet).value;
    ph["win_now"] = 20;
    const double yW = player_value(L.w, L.A, *young).value, vW = player_value(L.w, L.A, *vet).value;
    CHECK(yR / std::max(1e-9, vR) > yW / std::max(1e-9, vW));
    CHECK(vW > vR);
    // a cautious GM reads an unknown player lower than an aggressive one (the quantile)
    const Player* other = nullptr;
    for (const Player* p : roster(L.w, L.B))
        if (known_pct(L.w, L.A, *p, TrFootball) < 50 && believed(L.w, L.A, *p).overall >= 72) { other = p; break; }
    REQUIRE(other);
    ph["aggressive"] = 1;
    const double cautious = player_value(L.w, L.A, *other).value;
    ph["aggressive"] = 20;
    const double bold = player_value(L.w, L.A, *other).value;
    CHECK(bold > cautious);
}

namespace {

const Player* best_at(const World& w, const std::string& team, const std::string& group)
{
    const Player* out = nullptr;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (p->group == group && w.contracts.count(p->id) && (!out || believed(w, team, *p).overall > believed(w, team, *out).overall)) out = p;
    return out;
}

std::vector<std::string> picks_in_round(const World& w, const std::string& team, int round, int year)
{
    std::vector<std::string> v;
    for (const auto& pk : w.picks)
        if (pk.owner == team && pk.round == round && pk.year == year && pk.usedOn.empty()) v.push_back(pk.id);
    return v;
}

} // namespace

TEST_CASE("AV3 marginal value: a player who wouldn't start adds only insurance; one who would adds a lot")
{
    Lab L;
    const auto mine = roster_of(L.w, L.A);
    const double base = roster_value(L.w, L.A, mine);
    // the league's best WR (off A) and the worst rostered WR on B, added to A
    const Player *star = nullptr, *scrub = nullptr;
    for (const Player* p : L.w.on_team(L.B, Status::Roster))
        if (p->group == "WR" && (!scrub || p->overall < scrub->overall)) scrub = p;
    for (const auto& t : L.w.L.teams)
        if (t.id != L.A)
            for (const Player* p : L.w.on_team(t.id, Status::Roster))
                if (p->group == "WR" && (!star || p->overall > star->overall)) star = p;
    REQUIRE(star);
    REQUIRE(scrub);
    auto plus = [&](const Player* p) { auto v = mine; v.push_back(p); return roster_value(L.w, L.A, v) - base; };
    CHECK(plus(scrub) >= 0);
    CHECK(plus(star) > 4 * std::max(1e-6, plus(scrub)));
    // two of B's backups at a position A is set at add less than their two values added up
    std::vector<const Player*> backups;
    for (const Player* p : L.w.on_team(L.B, Status::Roster))
        if (p->group == "LB" && backups.size() < 2 && p != best_at(L.w, L.B, "LB")) backups.push_back(p);
    REQUIRE(backups.size() == 2);
    auto v2 = mine;
    v2.insert(v2.end(), backups.begin(), backups.end());
    const double both = roster_value(L.w, L.A, v2) - base;
    CHECK(both <= plus(backups[0]) + plus(backups[1]) + 1e-6);
}

TEST_CASE("AV3 picks: Day 3 piles are discounted, firsts never; an unset pick lands later once its team gets better")
{
    Lab L;
    const int year = L.w.upcoming_draft_year() + 1;
    // A's 6th and 7th for nothing: each extra Day 3 pick B takes counts a little less
    std::vector<std::string> late;
    for (int r = 4; r <= 7; ++r)
        for (const auto& id : picks_in_round(L.w, L.A, r, year)) late.push_back(id);
    REQUIRE(late.size() >= 4);
    TradeProposal one{L.A, L.B, {}, {}, {late[3]}, {}, {}};
    double single = 0;
    for (const auto& pk : L.w.picks)
        if (pk.id == late[3]) single = pick_trade_value_in(L.w, L.B, pk, &one);
    TradeProposal pile{L.A, L.B, {}, {}, late, {}, {}};
    double sum = 0;
    for (const auto& id : late)
        for (const auto& pk : L.w.picks)
            if (pk.id == id) sum += pick_trade_value_in(L.w, L.B, pk, &pile);
    CHECK(evaluate_trade(L.w, L.B, pile).get < sum - 1e-9);
    CHECK(single > 0);
    // a first is never discounted however many B holds
    const auto firsts = picks_in_round(L.w, L.A, 1, year);
    REQUIRE(!firsts.empty());
    TradeProposal f{L.A, L.B, {}, {}, {firsts[0]}, {}, {}};
    double fv = 0;
    for (const auto& pk : L.w.picks)
        if (pk.id == firsts[0]) fv = pick_trade_value_in(L.w, L.B, pk, &f);
    CHECK(evaluate_trade(L.w, L.B, f).get == doctest::Approx(fv).epsilon(0.09)); // AV6: within the GM's judgement noise
    // A's first, as B sees it, is worth less when A takes B's best players in the same trade
    std::vector<std::string> stars;
    for (const char* g : {"QB", "WR", "CB", "Edge"})
        if (const Player* p = best_at(L.w, L.B, g)) stars.push_back(p->id);
    TradeProposal boost{L.A, L.B, {}, stars, {firsts[0]}, {}, {}};
    double boosted = 0;
    for (const auto& pk : L.w.picks)
        if (pk.id == firsts[0]) boosted = pick_trade_value_in(L.w, L.B, pk, &boost);
    CHECK(boosted < fv);
}

TEST_CASE("AV3 the star floor: a top player doesn't go for a pile of late picks")
{
    Lab L;
    const Player* star = nullptr;
    for (const auto& t : L.w.L.teams) { // B: the first team (not A) holding a top-3 % player at his position
        if (t.id == L.A) continue;
        for (const Player* p : L.w.on_team(t.id, Status::Roster))
            if (L.w.contracts.count(p->id) && top_at_position(L.w, t.id, *p, 0.03) && (!star || player_value(L.w, t.id, *p).value > player_value(L.w, t.id, *star).value)) star = p;
        if (star) { L.B = t.id; break; }
    }
    REQUIRE(star);
    std::vector<std::string> late;
    for (int yr = L.w.upcoming_draft_year(); yr < L.w.upcoming_draft_year() + 2; ++yr)
        for (int r = 5; r <= 7; ++r)
            for (const auto& id : picks_in_round(L.w, L.A, r, yr)) late.push_back(id);
    TradeProposal t{L.A, L.B, {}, {star->id}, late, {}, {}};
    const TradeValuation v = evaluate_trade(L.w, L.B, t);
    CHECK_FALSE(v.accept);
    CHECK(v.reason == "star_floor");
}

TEST_CASE("AV3 conditions: only listed kinds in steps; priced between met and not met; resends get the same answer")
{
    Lab L;
    PickCondition c;
    c.kind = "snap_share";
    c.threshold = 0.55;
    c.roundShift = -1;
    CHECK_FALSE(check_condition(L.w, c).empty());
    c.threshold = 0.5;
    CHECK(check_condition(L.w, c).empty());
    c.kind = "made_up";
    CHECK_FALSE(check_condition(L.w, c).empty());
    // a conditional 3rd that becomes a 2nd if a B player starts for A
    const int year = L.w.upcoming_draft_year() + 1;
    const auto thirds = picks_in_round(L.w, L.B, 3, year);
    REQUIRE(!thirds.empty());
    const Player* wr = best_at(L.w, L.A, "WR");
    REQUIRE(wr);
    PickCondition cond;
    cond.kind = "snap_share";
    cond.playerId = wr->id;
    cond.threshold = 0.5;
    cond.roundShift = -1;
    cond.season = horizon_first_season(L.w);
    TradeProposal plain{L.B, L.A, {}, {wr->id}, {thirds[0]}, {}, {}};
    TradeProposal withCond = plain;
    withCond.conditions.push_back({thirds[0], cond});
    double base = 0, priced = 0;
    for (const auto& pk : L.w.picks)
        if (pk.id == thirds[0]) {
            base = pick_trade_value_in(L.w, L.A, pk, &plain);
            priced = pick_trade_value_in(L.w, L.A, pk, &withCond);
        }
    CHECK(priced > base);
    DraftPick second;
    for (const auto& pk : L.w.picks)
        if (pk.id == thirds[0]) second = pk;
    second.round = 2;
    CHECK(priced < pick_trade_value_in(L.w, L.A, second, &plain));
    // resends: the same answer; the third annoys the GM and he stops taking calls
    const TradeValuation a1 = answer_trade(L.w, L.A, plain);
    const TradeValuation a2 = answer_trade(L.w, L.A, plain);
    CHECK(a1.accept == a2.accept);
    answer_trade(L.w, L.A, plain);
    CHECK(L.w.callsBlockedUntil.count(L.A + "|" + L.B));
    TradeProposal other{L.B, L.A, {}, {}, {thirds[0]}, {}, {}};
    CHECK(answer_trade(L.w, L.A, other).reason == "not_taking_calls");
}

TEST_CASE("AV3 the body count: a team won't trade away the bodies it needs when nobody is left to sign")
{
    Lab L;
    for (auto& p : L.w.st.players)
        if (p.status == Status::FreeAgent && p.group == "QB") p.status = Status::Retired;
    std::vector<std::string> qbs;
    for (const Player* p : L.w.on_team(L.B, Status::Roster))
        if (p->group == "QB" && L.w.contracts.count(p->id)) qbs.push_back(p->id);
    REQUIRE(qbs.size() >= 2);
    TradeProposal t{L.A, L.B, {}, qbs, {}, {}, {}};
    const TradeValuation v = evaluate_trade(L.w, L.B, t);
    CHECK_FALSE(v.accept);
    CHECK(v.reason == "body_count");
}

TEST_CASE("AV4 F72: prices follow the cap plus the league's mean carryover")
{
    Lab L;
    const int s = cap_season(L.w);
    const Player* p = best_at(L.w, L.A, "WR");
    REQUIRE(p);
    for (auto& [id, tf] : L.w.teams) tf.cap.rollover.erase(s);
    for (auto& [id, tf] : L.w.teams) tf.cap.rollover.erase(s - 1);
    L.w.today += 1; // a new day drops the cached factor
    const Money plain = market_apy(L.w, *p, s);
    CHECK(market_cap_factor(L.w, s) == doctest::Approx(1.0));
    for (auto& [id, tf] : L.w.teams) tf.cap.rollover[s] = league_cap(L.w, s) / 10;
    L.w.today += 1;
    CHECK(market_cap_factor(L.w, s) == doctest::Approx(1.1).epsilon(0.01));
    CHECK(market_apy(L.w, *p, s) > plain);
    // capped at carryMax
    for (auto& [id, tf] : L.w.teams) tf.cap.rollover[s] = league_cap(L.w, s);
    L.w.today += 1;
    CHECK(market_cap_factor(L.w, s) == doctest::Approx(1.6).epsilon(0.01));
}

TEST_CASE("AV4 market: M per position and tier within 0.8-1.2; budgets by spend scale; a free agent's ask moves with his factor")
{
    Lab L;
    L.w.teams.at(L.A).philosophy.scale["fa_spender"] = 20;
    L.w.teams.at(L.B).philosophy.scale["fa_spender"] = 1;
    fa_market_prepass(L.w);
    REQUIRE_FALSE(L.w.faMarket.empty());
    for (const auto& [k, m] : L.w.faMarket) {
        CHECK(m >= 0.8 - 1e-9);
        CHECK(m <= 1.2 + 1e-9);
    }
    auto share = [&](const std::string& t) {
        const Money room = next_cap_budget(L.w, t) - team_cap_used(L.w, t, cap_season(L.w) + 1);
        return room > 0 ? static_cast<double>(L.w.faBudget.at(t)) / static_cast<double>(room) : -1.0;
    };
    if (share(L.A) > 0 && share(L.B) > 0) {
        CHECK(share(L.A) > 0.65);
        CHECK(share(L.B) < 0.3);
    }
    // a free agent's ask follows his moving factor
    // make one: a B receiver whose contract is gone
    Player* fa = nullptr;
    for (Player* p : L.w.on_team(L.B, Status::Roster))
        if (p->group == "WR" && p->overall >= 60) { fa = p; break; }
    REQUIRE(fa);
    L.w.contracts.erase(fa->id);
    fa->status = Status::FreeAgent;
    fa->teamId.clear();
    L.w.reindex();
    L.w.faAsk[fa->id] = 1.0;
    const Money full = player_ask(L.w, fa->id, L.A).apy;
    L.w.faAsk[fa->id] = 0.7;
    const Money fallen = player_ask(L.w, fa->id, L.A).apy;
    CHECK(fallen < full);
    CHECK(fallen >= minimum_salary(L.w, L.w.files.count(fa->id) ? L.w.files.at(fa->id).credited : 0, cap_season(L.w)));
    // a rostered player's ask doesn't move with the market
    const Player* own = best_at(L.w, L.A, "QB");
    CHECK(fa_ask_factor(L.w, *own) == doctest::Approx(1.0));
}

namespace {

// A veteran of `team` who will talk about an extension (for the talks tests).
const Player* talker(World& w, const std::string& team)
{
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto c = w.contracts.find(p->id);
        if (c == w.contracts.end() || c->second.kind == "rookie" || c->second.kind == "franchise" || c->second.kind == "transition" || p->overall < 60) continue;
        c->second.signedDay = w.today - 1000; // past any cooling-off from signing
        if (player_ask(w, p->id, team).willing) return p;
    }
    return nullptr;
}

} // namespace

TEST_CASE("AV5 talks: the inflated opening ask, the gap table, walking away and coming back with a round less")
{
    Lab L;
    const Player* p = talker(L.w, L.A);
    REQUIRE(p);
    const Ask real = player_ask(L.w, p->id, L.A);
    const Money open = opening_ask(L.w, L.A, p->id);
    CHECK(open >= real.apy);
    TalkState& st = talk_state(L.w, L.A, p->id);
    CHECK(st.askNow == open);
    const int base = st.base;
    CHECK(base >= 1);
    // an insult leaves one round; the next miss walks him
    TalkResult r = submit_offer(L.w, L.A, p->id, {real.years, open / 2, {}});
    CHECK(r.kind == "insult");
    CHECK(r.roundsLeft == 1);
    r = submit_offer(L.w, L.A, p->id, {real.years, open * 6 / 10, {}});
    CHECK(r.kind == "walk");
    CHECK(r.coolUntilHour > L.w.today * 24 + L.w.hour);
    CHECK(submit_offer(L.w, L.A, p->id, {real.years, open, {}}).kind == "cooling");
    // after the cooling-off he comes back with a round less; meeting his current terms signs
    L.w.today = r.coolUntilHour / 24;
    L.w.hour = r.coolUntilHour % 24;
    const TalkResult back = submit_offer(L.w, L.A, p->id, {real.years, talk_state(L.w, L.A, p->id).askNow, {}});
    CHECK(back.accepted);
    CHECK(talk_state(L.w, L.A, p->id).base == std::max(1, base - 1));
    CHECK(agent_relationship(L.w, p->id, L.A) < 0);
}

TEST_CASE("AV5 talks: resends count as lowballs; the exploit harness never beats a straight fair offer")
{
    Lab L;
    const Player* p = talker(L.w, L.A);
    REQUIRE(p);
    const Ask real = player_ask(L.w, p->id, L.A);
    // a counter, then the same number again: a lowball
    const Money open = talk_state(L.w, L.A, p->id).askNow;
    TalkResult r1 = submit_offer(L.w, L.A, p->id, {real.years, open * 85 / 100, {}});
    if (r1.kind == "counter") {
        const TalkResult r2 = submit_offer(L.w, L.A, p->id, {real.years, open * 85 / 100, {}});
        CHECK((r2.kind == "lowball" || r2.kind == "walk"));
    }
    // harness: lowball / withdraw loops then creeping up never sign below what a straight offer at his floor pays
    Lab L2;
    const Player* q = talker(L2.w, L2.A);
    REQUIRE(q);
    const Ask qa = player_ask(L2.w, q->id, L2.A);
    Money straightPrice = 0;
    {
        Lab L3;
        const Player* q3 = talker(L3.w, L3.A); // the same player, past his cooling-off
        REQUIRE(q3);
        REQUIRE(q3->id == q->id);
        // the cheapest straight offer he takes: step down from his ask until he says no
        Money o = qa.apy;
        Money last = 0;
        for (int k = 0; k < 30; ++k) {
            L3.w.talks.clear();
            if (!submit_offer(L3.w, L3.A, q->id, {qa.years, o, {}}).accepted) break;
            last = o;
            o = o * 99 / 100;
        }
        straightPrice = last;
    }
    REQUIRE(straightPrice > 0);
    Money signedAt = 0;
    Money offer = qa.apy * 50 / 100;
    for (int k = 0; k < 20 && signedAt == 0; ++k) {
        if (k % 3 == 2) withdraw_offer(L2.w, L2.A, q->id);
        const TalkResult r = submit_offer(L2.w, L2.A, q->id, {qa.years, offer, {}});
        if (r.accepted) signedAt = offer;
        else if (r.kind == "walk" || r.kind == "cooling") L2.w.today = std::max(L2.w.today + 1, r.coolUntil);
        offer = offer * 104 / 100;
    }
    if (signedAt > 0) CHECK(signedAt >= straightPrice * 99 / 100);
}

TEST_CASE("AV5 our valuation band and the AI's talks")
{
    Lab L;
    const Player* p = talker(L.w, L.A);
    REQUIRE(p);
    const ValuationBand mine = our_valuation(L.w, L.A, *p);
    CHECK(mine.lo <= mine.mid);
    CHECK(mine.mid <= mine.hi);
    // another team that knows him less sees a band at least as wide
    const ValuationBand theirs = our_valuation(L.w, L.B, *p);
    CHECK(theirs.hi - theirs.lo >= mine.hi - mine.lo);
    // the AI signs inside its limit, never over it
    const Ask a = player_ask(L.w, p->id, L.A);
    const bool ok = ai_extend(L.w, L.A, p->id, a.years, a.apy);
    if (ok) CHECK(L.w.contracts.at(p->id).apy() <= a.apy * 102 / 100);
}

TEST_CASE("AV6 GMs as people: the philosophy is the GM's; a new GM brings his own; Ruthless is the label")
{
    Lab L;
    const std::string gm = gm_of(L.w, L.A);
    REQUIRE_FALSE(gm.empty());
    REQUIRE(L.w.gmPhilosophy.count(gm));
    CHECK(L.w.gmPhilosophy.at(gm).scale == L.w.teams.at(L.A).philosophy.scale);
    fire_gm(L.w, L.A, "test");
    L.f.run_until(L.w.today + 14); // #16: the owner's search hires his successor
    const std::string fresh = gm_of(L.w, L.A);
    CHECK(fresh != gm);
    REQUIRE(L.w.gmPhilosophy.count(fresh));
    CHECK(L.w.gmPhilosophy.at(fresh).scale == L.w.teams.at(L.A).philosophy.scale);
    CHECK(L.w.gmPhilosophy.count(gm)); // the old GM keeps his, out of a job
    // the label list says Ruthless, not Cutthroat
    bool ruthless = false;
    for (const auto& l : L.w.draftData.philosophy.at("labels")) ruthless = ruthless || l.at("label").get<std::string>() == "Ruthless";
    CHECK(ruthless);
}

TEST_CASE("AV6 the analytics scale: production moves the view; steeper age curves; a flatter pick chart")
{
    Lab L;
    auto& ph = L.w.teams.at(L.A).philosophy.scale;
    // a veteran with a big production season last year
    Player* p = nullptr;
    for (Player* q : L.w.on_team(L.A, Status::Roster))
        if (q->age >= 31 && q->group != "ST") { p = q; break; }
    REQUIRE(p);
    SeasonLine& line = L.w.file(p->id).line(L.w.year.season - 1, L.A);
    line.gamesActive = 16;
    line.snaps = 16;
    line.production = 16 * ((p->overall - 50) / 25.0 + 1.0); // a full point a snap above what his rating predicts
    ph["analytics"] = 1;
    L.w.today += 1;
    const Projection old = project(L.w, L.A, *p);
    ph["analytics"] = 20;
    L.w.today += 1;
    const Projection fresh = project(L.w, L.A, *p);
    CHECK(fresh.seasons[0].median > old.seasons[0].median + 1.0);
    // steeper decline for the analytics GM (from his Y1 read)
    CHECK(fresh.seasons[0].median - fresh.seasons[3].median > old.seasons[0].median - old.seasons[3].median);
    // a flatter chart: a second-rounder against a first
    const int year = L.w.upcoming_draft_year() + 1;
    const auto r1 = picks_in_round(L.w, L.A, 1, year), r2 = picks_in_round(L.w, L.A, 2, year);
    REQUIRE(!r1.empty());
    REQUIRE(!r2.empty());
    auto ratio = [&]() {
        double a = 0, b = 0;
        for (const auto& pk : L.w.picks) {
            if (pk.id == r1[0]) a = pick_trade_value(L.w, L.A, pk);
            if (pk.id == r2[0]) b = pick_trade_value(L.w, L.A, pk);
        }
        return b / a;
    };
    ph["analytics"] = 10;
    const double plain = ratio();
    ph["analytics"] = 20;
    CHECK(ratio() > plain);
}

TEST_CASE("AV7 the roster audit: holes now and later with reasons; a filled need closes for the week")
{
    Lab L;
    const RosterAudit& a = roster_audit(L.w, L.A);
    for (std::size_t i = 1; i < a.needs.size(); ++i) CHECK(a.needs[i - 1].urgency >= a.needs[i].urgency);
    for (const auto& n : a.needs) CHECK_FALSE(n.reason.empty());
    // take away A's quarterbacks: a QB need now, with its reason, at the top
    for (Player* p : L.w.on_team(L.A, Status::Roster))
        if (p->group == "QB") { p->teamId = "ZZZ"; }
    L.w.reindex();
    L.w.today += 1;
    const RosterAudit& b = roster_audit(L.w, L.A);
    bool qb = false;
    for (const auto& n : b.needs) qb = qb || (n.group == "QB" && n.when == 0);
    CHECK(qb);
    CHECK(need_level(L.w, L.A, "QB") >= 1.0);
    CHECK(top_need(L.w, L.A) == "QB");
    CHECK(need_open(L.w, L.A, "QB"));
    // a signing at QB closes the need for the week
    const Player* fa = nullptr;
    for (const auto& p : L.w.st.players)
        if (p.group == "QB" && p.teamId == "ZZZ") { fa = &p; break; }
    REQUIRE(fa);
    L.w.needFilled[L.A + "|QB"] = L.w.today;
    CHECK_FALSE(need_open(L.w, L.A, "QB"));
    CHECK(top_need(L.w, L.A) != "QB");
    L.w.today += 7;
    CHECK(need_open(L.w, L.A, "QB"));
}

TEST_CASE("AV8 reasons: every move gets a reason, its decider and a public line; profile never reads ratings")
{
    Lab L;
    Player* p = nullptr;
    for (Player* q : L.w.on_team(L.A, Status::Roster))
        if (L.w.contracts.count(q->id)) { p = q; break; }
    REQUIRE(p);
    L.w.log_tx(L.A, "release", p->id, "cap room");
    const Transaction& t = L.w.log.back();
    CHECK(t.reason == "cap_savings");
    CHECK(t.decider == gm_of(L.w, L.A));
    CHECK(t.line.find(p->name()) != std::string::npos);
    L.w.log_tx(L.A, "some_unlisted_kind", "", "");
    CHECK(L.w.log.back().reason == "routine");
    // the public profile: contract, honours, role; changing his true overall changes nothing
    const double before = public_profile(L.w, *p);
    p->overall = 99;
    CHECK(public_profile(L.w, *p) == doctest::Approx(before));
    L.w.file(p->id).proBowls += 2;
    CHECK(public_profile(L.w, *p) > before);
}

TEST_CASE("AV8 rumours carry a likelihood word; power rankings order teams from public facts")
{
    Lab L;
    for (int i = 0; i < 60; ++i) add_rumour(L.w, L.A, "", "holdout", 0.7, "test " + std::to_string(i));
    REQUIRE_FALSE(L.w.rumours.empty());
    CHECK(L.w.rumours.size() < 60);
    CHECK(L.w.rumours.back().word == "Likely");
    // A wins every game, B loses every game
    auto& res = L.w.season.results;
    res.clear();
    for (int i = 0; i < 6; ++i) {
        GameResult g;
        g.week = i + 1;
        g.home = L.A;
        g.away = L.B;
        g.homeScore = 30;
        g.awayScore = 10;
        res.push_back(g);
    }
    power_rankings_week(L.w, 6);
    REQUIRE_FALSE(L.w.powerRankings.empty());
    const PowerWeek& pw = L.w.powerRankings.back();
    CHECK(pw.rows.size() == L.w.L.teams.size());
    int ra = 0, rb = 0;
    for (const auto& r : pw.rows) {
        if (r.team == L.A) ra = r.rank;
        if (r.team == L.B) rb = r.rank;
    }
    CHECK(ra < rb);
    CHECK(pw.rows.front().rank == 1);
}

TEST_CASE("Tuning: premium stars (top QB / WR / CB / Edge / LT) are kept; a tagged star is extended in his tag year")
{
    Lab L;
    // the league's best QB is a premium star from his own team's view; a running back never is
    const Player* qb = nullptr;
    const Player* rb = nullptr;
    for (const auto& p : L.w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        if (p.group == "QB" && p.age <= 30 && (!qb || p.overall > qb->overall)) qb = &p;
        if (p.group == "RB" && (!rb || p.overall > rb->overall)) rb = &p;
    }
    REQUIRE(qb);
    REQUIRE(rb);
    CHECK(premium_star(L.w, qb->teamId, *qb));
    CHECK_FALSE(premium_star(L.w, rb->teamId, *rb));
    // make him a tagged player in his tag year: on the July deadline the tag turns into a long deal; after it, no talks
    const std::string team = qb->teamId, id = qb->id;
    Contract& c = L.w.contracts.at(id);
    const int s = cap_season(L.w);
    c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [s](const ContractYear& y) { return y.season > s; }), c.years.end());
    REQUIRE(c.last_real_season() == s);
    c.kind = "franchise";
    c.signedDay = L.w.today - 1000;
    L.w.today = L.w.year.day_of("tag_deadline") + 1;
    CHECK_FALSE(player_ask(L.w, id, team).willing);
    L.w.today = L.w.year.day_of("tag_deadline");
    ai_tag_extensions(L.w);
    CHECK(L.w.contracts.at(id).last_real_season() > s);
}

TEST_CASE("#42 fixes: a close offer earns an extra round; opening day's cooling-off is 6 hours")
{
    // a close offer: rounds left go up by one (the first time); a second close offer uses a round
    {
        // a player whose flexibility is tight enough that 96 % of his ask is a close offer, not a signing
        Lab L;
        int closes = 0;
        for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
            auto c = L.w.contracts.find(p->id);
            if (c == L.w.contracts.end() || c->second.kind == "rookie" || c->second.kind == "franchise" || c->second.kind == "transition") continue;
            c->second.signedDay = L.w.today - 1000;
            const Ask real = player_ask(L.w, p->id, L.A);
            if (!real.willing) continue;
            TalkState& st = talk_state(L.w, L.A, p->id);
            st.askNow = real.apy;
            const int before = st.base - st.roundsUsed;
            const Money close = real.apy * 96 / 100;
            const TalkResult r1 = submit_offer(L.w, L.A, p->id, {real.years, close, {}});
            if (r1.kind != "close") continue;
            CHECK(r1.roundsLeft == before + 1); // the first close offer earns a round
            const TalkResult r2 = submit_offer(L.w, L.A, p->id, {real.years, close + 10000, {}});
            if (r2.kind == "close") CHECK(r2.roundsLeft == r1.roundsLeft - 1); // later ones use a round
            ++closes;
            break;
        }
        CHECK(closes == 1);
    }
    // opening day: a walk-away cools for 6 hours, the same day; a daily round's for 2 days
    {
        Lab L;
        const Player* p = talker(L.w, L.A);
        REQUIRE(p);
        L.w.today = L.w.year.start; // free agency's opening day
        L.w.hour = 9;
        const int years = player_ask(L.w, p->id, L.A).years;
        TalkResult r;
        for (int i = 0; i < 8 && r.kind != "walk"; ++i) r = submit_offer(L.w, L.A, p->id, {years, talk_state(L.w, L.A, p->id).askNow / 2, {}});
        REQUIRE(r.kind == "walk");
        CHECK(r.coolUntilHour == L.w.today * 24 + 15);
        CHECK(r.coolUntil == L.w.today);
        L.w.hour = 14;
        CHECK(submit_offer(L.w, L.A, p->id, {years, talk_state(L.w, L.A, p->id).askNow, {}}).kind == "cooling");
        L.w.hour = 15;
        CHECK(submit_offer(L.w, L.A, p->id, {years, talk_state(L.w, L.A, p->id).askNow, {}}).kind != "cooling");
    }
    {
        Lab L;
        const Player* p = talker(L.w, L.A);
        REQUIRE(p);
        L.w.today = L.w.year.start + 3; // a daily round
        const int years = player_ask(L.w, p->id, L.A).years;
        TalkResult r;
        for (int i = 0; i < 8 && r.kind != "walk"; ++i) r = submit_offer(L.w, L.A, p->id, {years, talk_state(L.w, L.A, p->id).askNow / 2, {}});
        REQUIRE(r.kind == "walk");
        CHECK(r.coolUntil == L.w.today + 2);
    }
}
