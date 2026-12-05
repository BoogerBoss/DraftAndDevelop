#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/cap_planner.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

namespace {

constexpr Money M = 1000000;

// A small league at the start of league year 2027 (March 11) to run worked examples in.
struct Lab {
    Franchise f;
    World& w;
    std::string team;
    Player* p = nullptr;
    explicit Lab(const char* rulesModel = "full") : f(DataDir(), {"stage4-8", 4242}), w(f.w())
    {
        if (std::string(rulesModel) == "simple") {
            auto& lc = const_cast<Rules&>(w.rules).leagueAndCap;
            lc.capModel = CapModel::Simple;
            lc.capRollover = false;
        }
        team = w.L.teams.front().id;
        for (Player* q : w.on_team(team, Status::Roster))
            if (q->age >= 26 && q->age <= 28 && w.files.at(q->id).credited >= 4) { p = q; break; }
        REQUIRE(p);
    }
    // gives `p` a fresh contract: `years` years at `apy`, `bonusShare` of it as a signing bonus
    Contract& sign(int years, Money apy, double bonusShare, int fullG = 0, int voidYears = 0)
    {
        w.contracts.erase(p->id);
        ContractTerms t;
        t.years = years;
        t.apy = apy;
        t.bonusShare = bonusShare;
        t.fullGuaranteedYears = fullG;
        t.voidYears = voidYears;
        Contract c = build_contract(w, *p, team, "veteran", 2027, t);
        c.id = "TEST";
        w.contracts[p->id] = c;
        return w.contracts[p->id];
    }
    Money dead(int season) const { return w.teams.at(team).cap.dead_in(season); }
};

} // namespace

TEST_CASE("contracts: figures and the market load; the starting league is cap-legal and fully contracted")
{
    Franchise f(DataDir(), {"default-32", 2027});
    const World& w = f.w();
    CHECK(league_cap(w, 2027) == 325 * M);
    CHECK(minimum_salary(w, 0, 2027) == 930000);
    CHECK(minimum_salary(w, 7, 2027) == 1345000);
    // MG24P: the minimum grows with the cap (base x cap ratio, rounded to $5K)
    CHECK(std::llabs(minimum_salary(w, 7, 2028) - static_cast<Money>(1345000.0 * league_cap(w, 2028) / league_cap(w, 2027))) <= 5000);
    const auto probs = check_contracts(w);
    for (std::size_t i = 0; i < std::min<std::size_t>(probs.size(), 10); ++i) MESSAGE(probs[i]);
    CHECK(probs.empty());
    // every team uses a believable share of the cap (top-51 offseason count)
    double lo = 1, hi = 0;
    for (const auto& t : w.L.teams) {
        const double use = static_cast<double>(team_cap_used(w, t.id, 2027)) / static_cast<double>(league_cap(w, 2027));
        lo = std::min(lo, use);
        hi = std::max(hi, use);
    }
    MESSAGE("starting cap use " << lo << " - " << hi);
    CHECK(lo > 0.65); // teams full of rookie deals start lighter
    CHECK(hi <= 1.0);
}

TEST_CASE("contracts: worked example — proration and the 5-year limit")
{
    Lab L;
    Contract& c = L.sign(4, 25 * M, 0.2); // $100M, $20M bonus
    CHECK(c.bonus_total() == 20 * M);
    for (const auto& y : c.years) CHECK(y.proration == 5 * M);
    CHECK(cap_hit(L.w, c, 2027) == c.year(2027)->base + 5 * M);
    Contract& d = L.sign(7, 20 * M, 0.25); // $140M, $35M bonus: only 5 years of proration
    CHECK(d.bonus_total() == 35 * M);
    CHECK(d.year(2031)->proration == 7 * M);
    CHECK(d.year(2032)->proration == 0);
    CHECK(check_contract_shape(L.w, d).empty());
}

TEST_CASE("contracts: worked example — dead money before and after June 1, and the post-June-1 designation")
{
    {   // release in April: all remaining proration hits now
        Lab L;
        L.sign(4, 25 * M, 0.2);
        L.w.today = day_number(2027, 4, 15);
        REQUIRE(release_player(L.w, L.team, L.p->id).empty());
        CHECK(L.dead(2027) == 20 * M);
        CHECK(L.dead(2028) == 0);
    }
    {   // release in mid June: this year's 5M now, the other 15M next year
        Lab L;
        L.sign(4, 25 * M, 0.2);
        L.w.today = day_number(2027, 6, 15);
        REQUIRE(release_player(L.w, L.team, L.p->id).empty());
        CHECK(L.dead(2027) == 5 * M);
        CHECK(L.dead(2028) == 15 * M);
    }
    {   // designated in April: everything counts until June 2, then 15M moves to 2028
        Lab L;
        L.sign(4, 25 * M, 0.2);
        L.w.today = day_number(2027, 4, 15);
        REQUIRE(designate_post_june1(L.w, L.team, L.p->id).empty());
        REQUIRE(release_player(L.w, L.team, L.p->id).empty());
        CHECK(L.dead(2027) == 20 * M);
        L.w.today = L.w.year.day_of("june1_relief");
        contracts_daily(L.w);
        CHECK(L.dead(2027) == 5 * M);
        CHECK(L.dead(2028) == 15 * M);
        // only two designations a year
        L.w.today = day_number(2027, 4, 20);
        auto ros = L.w.on_team(L.team, Status::Roster);
        CHECK(designate_post_june1(L.w, L.team, ros[0]->id).empty());
        CHECK_FALSE(designate_post_june1(L.w, L.team, ros[1]->id).empty());
    }
    {   // fully guaranteed salary is dead money too
        Lab L;
        Contract& c = L.sign(3, 10 * M, 0.0, 2);
        const Money g = c.year(2027)->guaranteed + c.year(2028)->guaranteed;
        L.w.today = day_number(2027, 4, 15);
        REQUIRE(release_player(L.w, L.team, L.p->id).empty());
        CHECK(L.dead(2027) == g);
    }
}

TEST_CASE("contracts: worked example — restructure, void years, trades")
{
    Lab L;
    Contract& c = L.sign(4, 20 * M, 0.0);
    L.w.today = day_number(2027, 3, 20);
    const Money before = cap_hit(L.w, c, 2027);
    const Money conv = c.year(2027)->base - minimum_salary(L.w, L.w.files.at(L.p->id).credited, 2027);
    REQUIRE(restructure(L.w, L.team, L.p->id, conv).empty());
    const Contract& r = L.w.contracts.at(L.p->id);
    CHECK(cap_hit(L.w, r, 2027) == before - conv + conv / 4); // the bonus spreads over the 4 years left
    CHECK(check_contract_shape(L.w, r).empty());
    // void years: a 2-year deal with 2 void years spreads a $20M bonus over 4 years; at the 2029 league year the
    // void years' $10M accelerates
    Lab V;
    Contract& vc = V.sign(2, 20 * M, 0.5, 0, 2);
    CHECK(vc.year(2027)->proration == 5 * M);
    CHECK(vc.year(2029)->isVoid);
    // trades: the old team keeps the remaining proration
    Lab T;
    T.sign(4, 25 * M, 0.2);
    T.w.today = day_number(2027, 4, 1);
    const std::string other = T.w.L.teams[1].id;
    REQUIRE(move_contract_in_trade(T.w, T.team, other, T.p->id).empty());
    CHECK(T.dead(2027) == 20 * M);
    const Contract& tc = T.w.contracts.at(T.p->id);
    CHECK(tc.teamId == other);
    CHECK(cap_hit(T.w, tc, 2027) == tc.year(2027)->base);
    CHECK(check_contract_shape(T.w, tc).empty());
}

TEST_CASE("contracts: worked example — rookie scale, the 25 % rule, undrafted deals, the veteran benefit")
{
    Lab L;
    const auto [total1, bonus1] = rookie_scale(L.w, 1, 2027);
    CHECK(total1 > 59 * M);
    CHECK(total1 < 64 * M); // 2026 #1 was ~$57.3M on a $301.2M cap
    const auto [total32, b32] = rookie_scale(L.w, 32, 2027);
    CHECK(total32 > 17 * M);
    CHECK(total32 < 19 * M);
    const auto [totalLast, bl] = rookie_scale(L.w, 257, 2027);
    CHECK(totalLast > 4 * M);
    CHECK(totalLast < 5.5 * M);
    (void)bonus1; (void)b32; (void)bl;
    Contract rk = rookie_contract(L.w, *L.p, L.team, 1, 1, 2027);
    CHECK(rk.years.size() == 5); // 4 years + the 5th-year option
    CHECK(rk.years.back().option);
    for (std::size_t i = 1; i < 4; ++i) CHECK(rk.years[i].base - rk.years[i - 1].base <= rk.years[0].base / 4 + 1000);
    CHECK(rk.bonuses.front().years == 4);
    CHECK(check_contract_shape(L.w, rk).empty());
    Contract ud = udfa_contract(L.w, *L.p, L.team, 2027);
    CHECK(ud.years.size() == 3);
    // a 4+ season veteran on a one-year minimum deal counts as a 2-year player
    Contract vm = minimum_contract(L.w, *L.p, L.team, 2027);
    CHECK(vm.vetBenefit);
    CHECK(cap_hit(L.w, vm, 2027) == minimum_salary(L.w, 2, 2027));
}

TEST_CASE("contracts: worked example — tags, tenders, the 5th-year option, the proven performance escalator")
{
    Lab L;
    // franchise tag from the seed shares while the league has no history: QB = 14.58 % of next year's cap
    const Money qb = franchise_tag_amount(L.w, "QB", 2028, false, false);
    CHECK(qb == static_cast<Money>(std::llround(0.1458 * static_cast<double>(league_cap(L.w, 2028)) / 1000.0) * 1000));
    CHECK(franchise_tag_amount(L.w, "QB", 2028, false, true) < qb); // transition is cheaper
    // 120 % of last salary when that is higher
    L.sign(1, 60 * M, 0.0);
    CHECK(tag_amount_for(L.w, L.p->id, "franchise") >= 72 * M);
    // tags only inside the window, one per team
    CHECK_FALSE(apply_tag(L.w, L.team, L.p->id, "franchise").empty());
    L.w.today = L.w.year.day_of("tag_window");
    CHECK(apply_tag(L.w, L.team, L.p->id, "franchise").empty());
    CHECK(L.w.contracts.at(L.p->id).year(2028)->guarantee == Guarantee::Full);
    Player* q = nullptr;
    for (const auto& [id, c] : L.w.contracts)
        if (c.teamId == L.team && c.last_real_season() == 2027 && id != L.p->id) q = L.w.player(id);
    if (q) CHECK_FALSE(apply_tag(L.w, L.team, q->id, "transition").empty());
    // RFA tenders: the larger of the cap share and 110 % of last salary; right of first refusal is flat
    const Money t1 = tender_amount(L.w, L.p->id, "first_round");
    CHECK(t1 >= static_cast<Money>(0.02692 * static_cast<double>(league_cap(L.w, 2028))) - 1000);
    CHECK(tender_amount(L.w, L.p->id, "right_of_first_refusal") < t1);
    // 5th-year option tiers and the escalator (fresh lab: a first-rounder and a third-rounder entering year 4)
    Lab O;
    O.w.contracts.erase(O.p->id);
    Contract rk = rookie_contract(O.w, *O.p, O.team, 1, 20, 2024);
    rk.id = "R1";
    O.w.contracts[O.p->id] = rk;
    O.w.year.season = 2027;
    PlayerFile& pf = O.w.file(O.p->id);
    pf.proBowls = 0;
    for (int s = 2024; s <= 2026; ++s) pf.line(s, O.team).snaps = 0.2 * 16;
    const Money base = fifth_year_option_amount(O.w, O.p->id);
    for (int s = 2024; s <= 2026; ++s) pf.line(s, O.team).snaps = 0.9 * 16;
    const Money pt = fifth_year_option_amount(O.w, O.p->id);
    pf.proBowls = 1;
    const Money pb1 = fifth_year_option_amount(O.w, O.p->id);
    pf.proBowls = 2;
    const Money pb2 = fifth_year_option_amount(O.w, O.p->id);
    CHECK(pt >= base);
    CHECK(pb2 > pb1);
    pf.proBowls = 0;
    Contract r3 = rookie_contract(O.w, *O.p, O.team, 3, 80, 2024);
    O.w.contracts[O.p->id] = r3;
    for (int s = 2024; s <= 2026; ++s) pf.line(s, O.team).snaps = 0.4 * 16;
    CHECK(ppe_level(O.w, O.p->id) == 1);
    for (int s = 2024; s <= 2026; ++s) pf.line(s, O.team).snaps = 0.7 * 16;
    CHECK(ppe_level(O.w, O.p->id) == 2);
    pf.proBowls = 1;
    CHECK(ppe_level(O.w, O.p->id) == 3);
}

TEST_CASE("contracts: worked example — the top-51 rule and the simple cap model")
{
    Lab L;
    // in the offseason only the 51 biggest cap hits count
    CHECK(top51_now(L.w));
    std::vector<Money> hits;
    for (const auto& [id, c] : L.w.contracts)
        if (c.teamId == L.team && c.kind != "practice_squad") hits.push_back(cap_hit(L.w, c, 2027));
    std::sort(hits.rbegin(), hits.rend());
    Money top = 0;
    for (std::size_t i = 0; i < hits.size() && i < 51; ++i) top += hits[i];
    CHECK(team_cap_used(L.w, L.team, 2027) == top + L.dead(2027));
    // simple model: salary = cap hit, no bonus, no dead money
    Lab S("simple");
    Contract& c = S.sign(4, 25 * M, 0.2);
    CHECK(c.bonus_total() == 0);
    CHECK(cap_hit(S.w, c, 2027) == c.year(2027)->base);
    S.w.today = day_number(2027, 4, 15);
    REQUIRE(release_player(S.w, S.team, S.p->id).empty());
    CHECK(S.dead(2027) == 0);
}

TEST_CASE("contracts: worked example — the cash floor is settled at the end of each block")
{
    Lab L;
    // pretend every team spent little cash in 2027-2030, then open the 2031 block
    for (auto& [id, t] : L.w.teams)
        for (int s = 2027; s <= 2030; ++s) t.cap.cash[s] = league_cap(L.w, s) / 2;
    L.w.year.season = 2031;
    contracts_new_league_year(L.w);
    int paid = 0;
    for (const auto& t : L.w.log) paid += t.kind == "cash_floor";
    CHECK(paid == static_cast<int>(L.w.teams.size()));
}

TEST_CASE("contracts: two league years stay legal every day (rosters and the cap), with expiries, re-signings and rollover [slow]")
{
    Franchise f(DataDir(), {"default-32", 2027});
    std::vector<std::string> problems;
    auto check = [&](const World& w) {
        for (const auto& m : check_rosters(w))
            if (problems.size() < 15) problems.push_back(m);
        for (const auto& m : check_contracts(w))
            if (problems.size() < 15) problems.push_back(m);
    };
    f.run_league_year(check);
    f.run_league_year(check);
    for (const auto& p : problems) MESSAGE(p);
    CHECK(problems.empty());
    const World& w = f.w();
    int expired = 0, ext = 0, fa = 0, honours = 0, rollover = 0;
    for (const auto& t : w.log) {
        expired += t.kind == "contract_expired";
        ext += t.kind == "extension";
        fa += t.kind == "sign" && t.day == w.year.start + 1;
        honours += t.kind == "pro_bowl";
    }
    for (const auto& [id, t] : w.teams) rollover += t.cap.rollover.count(w.year.season) && t.cap.rollover.at(w.year.season) > 0;
    MESSAGE("expired " << expired << ", extensions " << ext << ", free-agent signings " << fa << ", Pro Bowls " << honours << ", teams with rollover " << rollover);
    CHECK(expired > 100);
    CHECK(ext > 32);
    CHECK(honours > 50);
    CHECK(rollover > 0);
}

TEST_CASE("contracts: a tag is a one-year tender - it can't be restructured (the 2045 CLE soak case)")
{
    Lab L;
    Contract& c = L.sign(1, 60 * M, 0.0);
    c.kind = "franchise";
    CHECK_FALSE(restructure(L.w, L.team, L.p->id, 20 * M, 2).empty());
    CHECK(L.w.contracts.at(L.p->id).bonuses.empty());
    bool offered = false;
    for (const auto& k : deal_kinds(L.w, L.team, L.p->id))
        if (k.kind == "restructure") offered = k.allowed;
    CHECK_FALSE(offered);
    // the AI's cap planner never offers it either
    for (const auto& m : price_cap_moves(L.w, L.team)) CHECK_FALSE((m.kind == "restructure" && m.playerId == L.p->id));
    // the same deal untagged still restructures
    L.w.contracts.at(L.p->id).kind = "veteran";
    CHECK(restructure(L.w, L.team, L.p->id, 20 * M, 2).empty());
}

// the tag tests need a star whose tag sits near his market worth: a wide receiver. A position whose tag covers others
// isn't one: a fullback is tagged at the running backs' rate (12x his worth), a guard at the line's, tackles included
// (1.8x). The league the Lab draws decides whom it picks first (the names change, 6f03779, moved it to a fullback).
static void pick_tag_star(Lab& L)
{
    const std::string first = L.p->group + " " + L.p->position;
    Player* star = nullptr;
    for (Player* q : L.w.on_team(L.team, Status::Roster))
        if (q->group == "WR" && q->age >= 25 && q->age <= 29 && L.w.files.at(q->id).credited >= 4) { star = q; break; }
    REQUIRE(star);
    L.p = star;
    MESSAGE("tag test player: the Lab's " << first << ", taken " << L.p->group << " " << L.p->position);
}

TEST_CASE("contracts: an AI club tags only what next year's cap can carry (the group 9 soak's forced star dumps)")
{
    auto run = [](bool squeeze) {
        Lab L;
        pick_tag_star(L);
        L.p->overall = 97;
        L.p->age = 27;
        L.sign(1, 30 * M, 0.0);
        // no other expiring star competes for the club's one tag
        for (auto& [id, c] : L.w.contracts)
            if (c.teamId == L.team && id != L.p->id && c.last_real_season() == 2027)
                if (Player* q = L.w.player(id)) q->overall = std::min(q->overall, 60);
        if (squeeze) L.w.teams.at(L.team).cap.adjustments[2028] += cap_room(L.w, L.team, 2028) - 1 * M; // next year: $1M of room
        L.w.today = L.w.year.day_of("tag_window");
        ai_tags(L.w);
        return L.w.contracts.at(L.p->id).kind;
    };
    CHECK(run(false) != "veteran"); // room: the star is tagged
    CHECK(run(true) == "veteran");  // no room for the tender: no tag
}

TEST_CASE("contracts: an AI club stops tagging once the tag runs past his worth (a repeat tag grows 44 % a year)")
{
    // Rob, 2026-11-21: a star is tagged only while the tag is at most a multiple of his market value (premium 1.6x,
    // others 1.25x). The group 10 M2 soak's 5th tag ran to 55 % of the cap because only room was checked.
    auto run = [](double lastTimesWorth) {
        Lab L;
        pick_tag_star(L);
        L.p->overall = 97;
        L.p->age = 27;
        const Money worth = market_apy(L.w, *L.p, 2028);
        Contract& c = L.sign(1, static_cast<Money>(lastTimesWorth * static_cast<double>(worth)), 0.0);
        c.kind = "franchise";
        c.tagCount = 2; // the next tag is his 3rd: 144 % of this season's salary
        for (auto& [id, k] : L.w.contracts)
            if (k.teamId == L.team && id != L.p->id && k.last_real_season() == 2027)
                if (Player* q = L.w.player(id)) q->overall = std::min(q->overall, 60);
        L.w.teams.at(L.team).cap.adjustments[2028] -= 2000 * M; // room is never the reason
        L.w.today = L.w.year.day_of("tag_window");
        const Money amt = tag_amount_for(L.w, L.p->id, "franchise");
        ai_tags(L.w);
        return std::make_pair(L.w.contracts.at(L.p->id).tagCount, static_cast<double>(amt) / static_cast<double>(worth));
    };
    const auto cheap = run(0.6);
    const auto dear = run(2.0);
    MESSAGE("3rd tag at " << cheap.second << " x his worth: tags " << cheap.first << "; at " << dear.second << " x: tags " << dear.first);
    CHECK(dear.second > 1.6);
    CHECK(dear.first == 2); // not tagged again
    CHECK(cheap.second <= 1.25);
    CHECK(cheap.first == 3); // tagged a 3rd time
}

TEST_CASE("contracts: a tag's salary is not a comparable - a star's ask reads negotiated deals only")
{
    Lab L;
    const std::string key = position_key(*L.p);
    // another player at his position, on a deal: inflate it ten times
    Player* q = nullptr;
    for (const auto& [id, c] : L.w.contracts)
        if (id != L.p->id && (c.kind == "veteran" || c.kind == "extension"))
            if (Player* x = L.w.player(id); x && position_key(*x) == key) { q = x; break; }
    REQUIRE(q);
    const Money before = player_ask(L.w, L.p->id, L.team).apy;
    Contract& qc = L.w.contracts.at(q->id);
    for (auto& y : qc.years) y.base *= 10;
    auto inTable = [&] {
        ++L.w.serial; // the table is cached by day and serial
        for (const auto& r : market_table(L.w, key))
            if (r.playerId == q->id) return true;
        return false;
    };
    CHECK(inTable()); // a negotiated deal is a comparable
    qc.kind = "franchise";
    CHECK_FALSE(inTable()); // the same money as a tag is not
    CHECK(player_ask(L.w, L.p->id, L.team).apy == before);
}
