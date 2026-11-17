#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 555}};
    World& w = f.w();
    std::string team = w.L.teams.front().id, other = w.L.teams.back().id;
    Player* p = nullptr;
    Lab()
    {
        for (Player* q : w.on_team(team, Status::Roster))
            if (q->overall >= 72 && q->age >= 25 && q->age <= 29) { p = q; break; }
        REQUIRE(p);
    }
    void set_pref(const std::string& key, int imp, int dir = 1)
    {
        for (auto& pr : p->preferences)
            if (pr.key == key) { pr.importance = imp; pr.direction = dir; pr.raw = imp; }
    }
    void flat_prefs()
    {
        for (auto& pr : p->preferences) { pr.importance = 1; pr.raw = 1; }
        set_pref("money", 10);
    }
};

} // namespace

TEST_CASE("negotiation: asks follow the player's preferences")
{
    Lab L;
    L.flat_prefs();
    const Money base = player_ask(L.w, L.p->id, L.team).apy;
    L.set_pref("money", 20);
    CHECK(player_ask(L.w, L.p->id, L.team).apy > base); // top dollar
    L.set_pref("money", 10);
    // loyalty: his original team gets a discount
    L.w.file(L.p->id).draftedBy = L.team;
    L.set_pref("loyalty", 20);
    CHECK(player_ask(L.w, L.p->id, L.team).apy < player_ask(L.w, L.p->id, L.other).apy);
    // taxes: a high-tax city costs more than a low-tax one when take-home pay matters
    L.flat_prefs();
    L.set_pref("taxes", 20);
    std::string low, high;
    for (const auto& t : L.w.L.teams) {
        const std::string tax = L.w.L.city_of(t.id).tax;
        if (tax == "low" && low.empty()) low = t.id;
        if (tax == "high" && high.empty()) high = t.id;
    }
    if (!low.empty() && !high.empty()) CHECK(player_ask(L.w, L.p->id, high).apy > player_ask(L.w, L.p->id, low).apy);
    // the team only roughly knows another team's player's preferences
    const auto own = believed_preferences(L.w, L.team, L.p->id), theirs = believed_preferences(L.w, L.other, L.p->id);
    int errOwn = 0, errTheirs = 0;
    for (const auto& pr : L.p->preferences) { errOwn += std::abs(own.at(pr.key) - pr.importance); errTheirs += std::abs(theirs.at(pr.key) - pr.importance); }
    CHECK(errOwn <= errTheirs);
}

TEST_CASE("negotiation: offers at the ask are accepted, lowballs refused (and count as hard-ball)")
{
    Lab L;
    L.flat_prefs();
    L.w.contracts.at(L.p->id).signedDay = L.w.today - 400; // past any cooling-off
    const Ask a = player_ask(L.w, L.p->id, L.team);
    REQUIRE(a.willing);
    CHECK(evaluate_offer(L.w, L.team, L.p->id, {a.years, a.apy, {}}).accepted);
    CHECK_FALSE(evaluate_offer(L.w, L.team, L.p->id, {a.years, a.apy * 7 / 10, {}}).accepted);
    CHECK_FALSE(evaluate_offer(L.w, L.team, L.p->id, {a.years + 3, a.apy, {}}).accepted); // wrong length
    negotiate_extension(L.w, L.team, L.p->id, {a.years, a.apy * 7 / 10, {}});
    CHECK(L.w.teams.at(L.team).reputation.bySeason[2027]["hard_ball"] >= 1);
}

TEST_CASE("negotiation: promises are worth the team's credibility, and keeping or breaking them moves it")
{
    Lab L;
    L.flat_prefs();
    const Money plain = player_ask(L.w, L.p->id, L.team).apy;
    const Money promised = player_ask(L.w, L.p->id, L.team, {"start", "no_trade"}).apy;
    CHECK(promised < plain);
    L.w.teams[L.team].reputation.credibility = 10;
    CHECK(player_ask(L.w, L.p->id, L.team, {"start", "no_trade"}).apy > promised); // worth less from a team nobody believes
    L.w.teams[L.team].reputation.credibility = 60;
    CHECK(make_promise(L.w, L.team, L.p->id, "start", 2027).empty());
    L.w.file(L.p->id).line(2027, L.team).gamesActive = 16; // played, never started: broken
    resolve_promises(L.w);
    CHECK(L.w.teams.at(L.team).reputation.credibility < 60);
    CHECK(L.w.promises.back().resolved);
    CHECK_FALSE(L.w.promises.back().kept);
}

TEST_CASE("negotiation: cooling-off, the rookie rule and the tag deadline stop talks")
{
    Lab L;
    L.w.contracts.at(L.p->id).signedDay = L.w.today - 10;
    L.w.contracts.at(L.p->id).kind = "veteran";
    CHECK_FALSE(player_ask(L.w, L.p->id, L.team).willing); // cooling-off (our own rule)
    L.w.contracts.at(L.p->id).kind = "franchise";
    L.w.today = L.w.year.day_of("tag_deadline") + 3;
    CHECK_FALSE(player_ask(L.w, L.p->id, L.team).willing);
    L.w.today = L.w.year.start;
    L.w.contracts.at(L.p->id).kind = "rookie";
    L.w.contracts.at(L.p->id).signedSeason = 2026;
    CHECK_FALSE(player_ask(L.w, L.p->id, L.team).willing);
}

TEST_CASE("negotiation: behavioural reputation becomes public tags that move asks")
{
    Lab L;
    L.flat_prefs();
    const Money before = player_ask(L.w, L.p->id, L.other).apy;
    for (int i = 0; i < 5; ++i) rep_event(L.w, L.other, "cuts_injured");
    update_reputation_tags(L.w);
    const auto& tags = L.w.teams.at(L.other).reputation.tags;
    CHECK(std::find(tags.begin(), tags.end(), "cuts_injured") != tags.end());
    CHECK(rep_effect(L.w, L.other, "ask") > 0);
    CHECK(player_ask(L.w, L.p->id, L.other).apy > before);
}

TEST_CASE("negotiation: an underpaid, ambitious star holds out or holds in at camp (or gets paid)")
{
    Lab L;
    L.p->overall = 88;
    L.p->personality[static_cast<std::size_t>(L.w.pd.trait("financial_ambition"))] = 18;
    Contract& c = L.w.contracts.at(L.p->id);
    // a cheap final year
    c.years.erase(c.years.begin() + 1, c.years.end());
    c.years[0].base = minimum_salary(L.w, 5, 2027);
    c.years[0].proration = 0;
    c.bonuses.clear();
    c.accelerated = 0;
    L.w.today = L.w.year.day_of("camp");
    holdouts_at_camp(L.w);
    const PlayerFile& f = L.w.files.at(L.p->id);
    const bool paid = L.w.contracts.at(L.p->id).last_real_season() > 2027;
    CHECK((paid || f.holdoutUntil > L.w.today));
    if (!paid) {
        const int until = f.holdoutUntil;
        for (int d = L.w.today; d <= until; ++d) { L.w.today = d; holdouts_daily(L.w); }
        CHECK(L.w.files.at(L.p->id).holdoutUntil == -1);
        CHECK(L.w.player(L.p->id)->status == Status::Roster);
    }
}
