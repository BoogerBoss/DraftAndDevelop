// #40 A2-A4: Extension / Rework / Restructure, the renegotiation and rookie rules, the expiring-contracts stop and its
// reminders, tags, tenders and the option by price.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {
Franchise& offseason_lab()
{
    // one league year played to just after the expiring-contracts stop, shared (a year takes a while)
    static Franchise f(DataDir(), {"stage4-8", 2027});
    static bool ran = false;
    if (!ran) {
        f.run_until(f.w().year.day_of("expiring_contracts") + 1);
        ran = true;
    }
    return f;
}
// a veteran deal with at least `left` seasons after this one
std::string veteran_with_years(const World& w, int left)
{
    const int s = cap_season(w);
    for (const auto& [id, c] : w.contracts)
        if ((c.kind == "veteran" || c.kind == "extension") && c.last_real_season() >= s + left && c.renegotiations == 0) {
            const Player* p = w.player(id);
            if (p && p->teamId == c.teamId && p->status == Status::Roster) return id;
        }
    return "";
}
} // namespace

TEST_CASE("#40 A2 Extension: tears up the years he has left and replaces them, with the line that says so")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 30);
    const std::string id = veteran_with_years(w, 2);
    REQUIRE_FALSE(id.empty());
    const Contract before = w.contracts.at(id);
    const std::string team = before.teamId;
    const int s = cap_season(w);
    int left = 0;
    for (const auto& y : before.years) left += y.season > s && !y.isVoid && !y.option;
    const std::string line = extension_line(w, id, left + 2, 10000000, 4000000);
    CHECK(line.find("replaces his last " + std::to_string(left)) != std::string::npos);
    CHECK(line.find("adds 2") != std::string::npos);
    CHECK(line.find("new money") != std::string::npos);
    w.teams.at(team).cap.rollover[s] += 100000000; // room for the bonus
    REQUIRE(extend_contract(w, team, id, left + 2, 10000000, 4000000).empty());
    const Contract& c = w.contracts.at(id);
    CHECK(c.kind == "extension");
    CHECK(c.last_real_season() == s + left + 2);
    // this season's pay stands; every season after it is the new deal's
    CHECK(c.year(s)->base == before.year(s)->base);
    CHECK(c.year(s + 1)->base >= 10000000 - 4000000 / (left + 2) - 1000);
    CHECK(c.renegotiations == 1);
    CHECK(c.lastRaiseDay == w.today);
    CHECK(w.log.back().detail.find("Extension: replaces his last") != std::string::npos);
    CHECK(check_contracts(w).empty());
    // a second raise within 12 months is against the rule (a pay cut isn't a raise)
    CHECK_FALSE(raise_lock(w, c).empty());
    CHECK_FALSE(rework_contract(w, team, id, {1000000, 0, 0}).empty());
}

TEST_CASE("#40 A2 Rework: no new years: a raise, more guarantees or a pay cut; the three kinds each say why")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 30);
    const std::string id = veteran_with_years(w, 1);
    REQUIRE_FALSE(id.empty());
    const std::string team = w.contracts.at(id).teamId;
    const int s = cap_season(w);
    w.teams.at(team).cap.rollover[s] += 100000000;
    const Contract before = w.contracts.at(id);
    // his first renegotiation: any time
    CHECK(raise_lock(w, before).empty());
    REQUIRE(rework_contract(w, team, id, {500000, 2000000, 0}).empty());
    const Contract& c = w.contracts.at(id);
    CHECK(c.last_real_season() == before.last_real_season()); // no new years
    CHECK(c.year(s)->base == before.year(s)->base + 500000);
    Money guaranteed = 0, was = 0;
    for (const auto& y : c.years) guaranteed += y.guaranteed;
    for (const auto& y : before.years) was += y.guaranteed;
    CHECK(guaranteed > was);
    CHECK(w.log.back().kind == "rework");
    // a pay cut: base down, never below the minimum or a guarantee; #40: he refuses one past what he expects to keep
    CHECK_FALSE(rework_contract(w, team, id, {0, 0, 100000000}).empty());
    if (const Money most = acceptable_pay_cut(w, id); most > 0) REQUIRE(rework_contract(w, team, id, {0, 0, most}).empty());
    for (const auto& y : w.contracts.at(id).years)
        if (y.season >= s && !y.isVoid) CHECK(y.base >= y.guaranteed);
    CHECK(check_contracts(w).empty());
    const auto kinds = deal_kinds(w, team, id);
    REQUIRE(kinds.size() == 3);
    CHECK(kinds[0].kind == "extension");
    CHECK(kinds[1].kind == "rework");
    CHECK(kinds[2].kind == "restructure");
    for (const auto& k : kinds) CHECK_FALSE(k.why.empty());
    CHECK_FALSE(kinds[0].allowed); // a raise came less than 12 months ago
}

TEST_CASE("#40 A2 the rookie lock opens after the last regular-season game of his third season [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 30);
    Contract c;
    c.kind = "rookie";
    c.signedSeason = cap_season(w) - 2; // this is his third season
    CHECK_FALSE(rookie_deal_lock(w, c).empty());
    f.run_until(w.year.weekGames.back() + 1);
    CHECK(rookie_deal_lock(w, c).empty());
    c.signedSeason = cap_season(w) - 1; // his second
    CHECK_FALSE(rookie_deal_lock(w, c).empty());
}

TEST_CASE("#40 A2 the expiring-contracts stop: every expiring player decided, reminders before it, tags by price [slow]")
{
    Franchise& f = offseason_lab();
    World& w = f.w();
    const int s = cap_season(w);
    int expiring = 0, decided = 0, tagged = 0;
    for (const auto& t : w.L.teams)
        for (const auto& e : expiring_contracts(w, t.id)) {
            ++expiring;
            decided += !e.decided.empty();
            CHECK_FALSE(e.why.empty());
            CHECK((e.choice == "re-sign" || e.choice == "tag" || e.choice == "tender" || e.choice == "let walk"));
            tagged += e.decided == "tag";
        }
    CHECK(expiring > 0);
    CHECK(decided == expiring);
    // the reminders: every two weeks from the deadline, then weekly; logged while players were undecided
    const auto days = expiring_reminder_days(w);
    REQUIRE(days.size() >= 4);
    CHECK(days.front() == w.year.tradeDeadline);
    CHECK(days[1] - days[0] == 14);
    CHECK(days.back() - days[days.size() - 2] == 7);
    CHECK(days.back() < expiring_stop_day(w));
    int reminders = 0;
    for (const auto& t : w.log) reminders += t.kind == "expiring_reminder";
    CHECK(reminders > 0);
    // tags: any kind the planner priced; the tag is recorded as the decision
    for (const auto& [id, c] : w.contracts)
        if (c.kind == "franchise" || c.kind == "transition") {
            if (c.signedSeason == s || c.first_season() == s + 1) CHECK(expiring_decision(w, c.teamId, id) == "tag");
        }
    (void)tagged;
}

TEST_CASE("#40 A2 \"I just signed\" is the player's choice; the price of a deal falls as it gets dearer")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 30);
    const std::string id = veteran_with_years(w, 1);
    REQUIRE_FALSE(id.empty());
    Contract& c = w.contracts.at(id);
    c.signedDay = w.today - 7;
    Player* p = w.player(id);
    const std::string team = c.teamId;
    const auto fa = static_cast<std::size_t>(w.pd.trait("financial_ambition"));
    p->personality[fa] = 5;
    const Ask calm = player_ask(w, id, team);
    CHECK_FALSE(calm.willing);
    CHECK(calm.why.find("I just signed") != std::string::npos);
    p->personality[fa] = 18;
    CHECK(player_ask(w, id, team).willing);
    // the planner's price of the same player at more money is lower
    const int s = cap_season(w);
    CHECK(price_deal(w, team, *p, 5000000, 3, s + 1) > price_deal(w, team, *p, 25000000, 3, s + 1));
}
