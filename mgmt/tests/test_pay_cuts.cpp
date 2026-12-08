// #40 Pay cuts and taking less (Rob 2026-12-01): a pay cut needs his yes (he won't take less than he expects to keep of
// his deal), an Extension's ask is floored at that keep, being asked stings, the AI asks too; and the week-10 block is gone
// (this season's terms change up to its last regular-season game).
#include <doctest/doctest.h>

#include "footballmgmt/cap_planner.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {
Franchise& lab()
{
    // a month into the league year, shared (each test copies what it changes back)
    static Franchise f(DataDir(), {"stage4-8", 2027});
    static bool ran = false;
    if (!ran) {
        f.run_until(f.w().year.start + 30);
        ran = true;
    }
    return f;
}
// a rostered veteran deal with at least `left` seasons after this one, not yet renegotiated, the `nth` such
std::string veteran(const World& w, int left, int nth = 0)
{
    const int s = cap_season(w);
    for (const auto& [id, c] : w.contracts)
        if ((c.kind == "veteran" || c.kind == "extension") && c.last_real_season() >= s + left && c.renegotiations == 0) {
            const Player* p = w.player(id);
            if (p && p->teamId == c.teamId && p->status == Status::Roster && nth-- == 0) return id;
        }
    return "";
}
// sets every real year from this season: base = `base`, guaranteed = share x base
void set_deal(World& w, const std::string& id, Money base, double guaranteedShare)
{
    for (auto& y : w.contracts.at(id).years) {
        if (y.season < cap_season(w) || y.isVoid || y.option) continue;
        y.base = base;
        y.rosterBonus = y.workoutBonus = 0;
        y.guaranteed = static_cast<Money>(guaranteedShare * static_cast<double>(base));
        y.guarantee = guaranteedShare > 0 ? Guarantee::Full : Guarantee::None;
    }
}
int stings(const World& w, const std::string& id)
{
    int n = 0;
    if (auto f = w.files.find(id); f != w.files.end())
        for (const auto& m : f->second.mood) n += m.kind == "asked_pay_cut";
    return n;
}
} // namespace

TEST_CASE("#40 pay cut: an overpaid player with nothing guaranteed takes a cut down to what he expects to keep, not past it")
{
    World& w = lab().w();
    const std::string id = veteran(w, 1);
    REQUIRE_FALSE(id.empty());
    const Contract was = w.contracts.at(id);
    const std::string team = was.teamId;
    const int s = cap_season(w);
    const Money market = market_apy(w, *w.player(id), s);
    set_deal(w, id, std::max<Money>(3 * market, 6000000), 0.0);
    const KeepView k = expected_keep(w, id, s);
    MESSAGE("pay $" << k.pay / 1e6 << "M over " << k.years << " years, keeps $" << k.keep / 1e6 << "M, stay " << k.stay << ", market $" << market / 1e6 << "M");
    CHECK(k.keep < k.pay);
    CHECK(k.stay < w.negotiationData.at("payCut").at("stay").value("max", 0.98)); // overpaid: likelier to be cut
    const Money most = acceptable_pay_cut(w, id);
    REQUIRE(most > 0);
    // a cut past what he'd take is refused, the deal unchanged, and it still stung
    const Contract before = w.contracts.at(id);
    const std::string err = rework_contract(w, team, id, {0, 0, most + 1000000});
    CHECK(err.find("won't take") != std::string::npos);
    CHECK(w.contracts.at(id).year(s)->base == before.year(s)->base);
    CHECK(w.log.back().kind == "pay_cut_refused");
    CHECK(stings(w, id) == 1);
    // the cut he'd take is done: his pay over the years left stays at or above his keep
    REQUIRE(rework_contract(w, team, id, {0, 0, most}).empty());
    CHECK(w.log.back().kind == "pay_cut");
    Money pay = 0;
    for (const auto& y : w.contracts.at(id).years)
        if (y.season >= s && !y.isVoid && !y.option) pay += y.base + y.rosterBonus + y.workoutBonus;
    CHECK(pay >= k.keep);
    CHECK(pay < k.pay);
    CHECK(stings(w, id) == 1); // one sting a week (the second ask is part of the same request)
    CHECK(check_contracts(w).empty());
    w.contracts.at(id) = was;
}

TEST_CASE("#40 pay cut: a fully guaranteed deal is refused (he keeps every dollar anyway)")
{
    World& w = lab().w();
    const std::string id = veteran(w, 1, 1);
    REQUIRE_FALSE(id.empty());
    const Contract was = w.contracts.at(id);
    const int s = cap_season(w);
    set_deal(w, id, 3 * market_apy(w, *w.player(id), s), 1.0);
    CHECK(expected_keep(w, id, s).keep == expected_keep(w, id, s).pay);
    CHECK(acceptable_pay_cut(w, id) == 0);
    CHECK_FALSE(rework_contract(w, was.teamId, id, {0, 0, 500000}).empty());
    w.contracts.at(id) = was;
}

TEST_CASE("#40 taking less: an Extension's ask is floored at what he expects to keep of the years it replaces")
{
    World& w = lab().w();
    const std::string id = veteran(w, 2, 2);
    REQUIRE_FALSE(id.empty());
    const Contract was = w.contracts.at(id);
    const std::string team = was.teamId;
    const int s = cap_season(w);
    const Money market = market_apy(w, *w.player(id), s);
    const Ask before = player_ask(w, id, team);
    set_deal(w, id, std::max<Money>(4 * market, 12000000), 1.0); // guaranteed, well over his market
    w.contracts.at(id).signedDay -= 400; // past "I just signed"
    const Ask a = player_ask(w, id, team);
    const KeepView k = expected_keep(w, id, s + 1);
    REQUIRE(k.years > 0);
    bool reason = false;
    for (const auto& r : a.reasons) reason = reason || r.key == "current_deal";
    CHECK(reason);
    CHECK(a.apy > before.apy);
    CHECK(static_cast<double>(a.apy) * std::max(a.years, k.years + 1) >= static_cast<double>(k.keep) - 1e5);
    // an extension offer under his current pay stings; at it, nothing
    const int n0 = stings(w, id);
    Offer o;
    o.apy = market;
    o.years = a.years;
    evaluate_offer(w, team, id, o); // no side effects
    CHECK(stings(w, id) == n0);
    const NegotiationResult nr = negotiate_extension(w, team, id, o);
    MESSAGE("extension answer: " << nr.message << ", willing " << nr.ask.willing);
    CHECK(stings(w, id) == n0 + 1);
    w.contracts.at(id) = was;
}

TEST_CASE("#40 the cap planner prices asking for a pay cut; the week-10 block is gone (terms set after the last game)")
{
    World& w = lab().w();
    const std::string id = veteran(w, 1, 3);
    REQUIRE_FALSE(id.empty());
    const Contract was = w.contracts.at(id);
    const std::string team = was.teamId;
    const int s = cap_season(w);
    set_deal(w, id, std::max<Money>(3 * market_apy(w, *w.player(id), s), 6000000), 0.0);
    bool priced = false;
    for (const auto& m : price_cap_moves(w, team))
        if (m.kind == "pay_cut" && m.playerId == id) {
            priced = true;
            CHECK(m.capChange[0] < 0);
            CHECK(m.amount > 0);
            CHECK(m.why.find("pay cut") != std::string::npos);
        }
    CHECK(priced);
    w.contracts.at(id) = was;
    // the renegotiation window: open in week 12 (the old week-10 block), closed after the last regular-season game
    REQUIRE(w.year.weekGames.size() >= 12);
    const int today = w.today;
    w.today = w.year.weekGames[11];
    CHECK(season_terms_lock(w).empty());
    w.today = w.year.weekGames.back() + 1;
    CHECK_FALSE(season_terms_lock(w).empty());
    for (const auto& k : deal_kinds(w, team, id))
        if (k.kind == "rework" || k.kind == "restructure") CHECK_FALSE(k.allowed);
    w.today = w.year.nextStart;
    CHECK(season_terms_lock(w).empty());
    w.today = today;
}

TEST_CASE("#40 pay cut: a starter paid at his market gives almost nothing away (no free 5 % from his 95 % to stay)")
{
    World& w = lab().w();
    const int s = cap_season(w);
    const double starter = w.negotiationData.at("payCut").at("stay").value("starter", 0.95);
    int seen = 0;
    for (int nth = 0; nth < 40 && seen < 5; ++nth) {
        const std::string id = veteran(w, 1, nth);
        if (id.empty()) break;
        const Contract was = w.contracts.at(id);
        set_deal(w, id, market_apy(w, *w.player(id), s), 0.0); // at market, nothing guaranteed: the most he could give
        const KeepView k = expected_keep(w, id, s);
        if (k.stay >= starter - 1e-9) {
            ++seen;
            const Money pay = w.contracts.at(id).year(s)->base;
            const double share = static_cast<double>(acceptable_pay_cut(w, id)) / static_cast<double>(pay);
            MESSAGE(id << " at market $" << pay / 1e6 << "M takes " << 100 * share << " %");
            CHECK(share < 0.01);
        }
        w.contracts.at(id) = was;
    }
    CHECK(seen > 0);
}
