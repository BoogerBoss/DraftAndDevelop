// #49 B7 group 9 M3: sponsors - one choice a season. Three offers (two with a cost, one safe) after the letter; the
// director's quality scales them and the truth of his words; every cost runs through a system that exists.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/budget.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/staff.h"

using namespace fmgmt;

namespace {

Staff* director_of(World& w, const std::string& team)
{
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Marketing and sales director") return &s;
    return nullptr;
}

// One forced offer from the pool (the money as a 0-1 director would bring it is fine for the checks)
void force_offer(World& w, const std::string& team, const std::string& id)
{
    SponsorState& s = w.teams.at(team).business.sponsor;
    sponsor_new_league_year(w); // fills every club (AI clubs take one at once)
    s = SponsorState{};
    s.season = w.year.season;
    s.offerDay = w.today;
    s.taken = -2;
    SponsorOffer o;
    o.id = id;
    o.kind = id[0] == 'S' ? "safe" : "cost";
    o.name = "Test Firm";
    o.label = id;
    if (id == "C5") o.upM["facilities"] = 10;
    else if (id == "C6") { o.upM["any"] = 10; o.size = 12; }
    else if (id == "C9") o.upM["staff"] = 8;
    else if (id == "C10") o.upM["facilities"] = 10;
    else if (id == "C4") o.upM["players"] = 8;
    else if (id == "C1") { o.size = 10; o.chance = 40; }
    else if (id == "C7") { o.upM["stream:merch"] = 0.12; o.fanType = "casual"; o.size = 8; }
    else if (id == "S1") o.upM["each"] = 1;
    s.offers.push_back(o);
}

} // namespace

TEST_CASE("#49 B7: every club gets three offers after the letter - one safe, two with a cost, all different; AI clubs choose at once, yours waits")
{
    Franchise f{DataDir(), {"default-32", 4911}};
    World& w = f.w();
    const std::string me = w.L.teams[0].id;
    w.userTeam = me;
    sponsor_new_league_year(w);
    for (const auto& t : w.L.teams) {
        const SponsorState& s = w.teams.at(t.id).business.sponsor;
        REQUIRE(s.offers.size() == 3);
        int safe = 0;
        for (const auto& o : s.offers) {
            safe += o.kind == "safe";
            CHECK_FALSE(o.name.empty());
            if (o.id == "C2" || o.id == "C17" || o.id == "C16") CHECK_FALSE(o.word.empty()); // odds come as a word, never a number
        }
        CHECK(safe == 1);
        CHECK(s.offers[0].id != s.offers[1].id);
        CHECK(s.offers[1].id != s.offers[2].id);
        CHECK(s.offers[0].id != s.offers[2].id);
        if (t.id == me) CHECK(s.taken == -2);
        else {
            CHECK(s.taken >= 0); // a safe offer is always worth something, so an AI club never turns all three down
            CHECK(s.by == "ai");
        }
    }
    const Json v = sponsor_view(w, me);
    CHECK(v.at("offers").size() == 3);
    CHECK(v.at("open").get<bool>());
    // unanswered: the director takes his pick after the answer days
    w.today += 7;
    sponsor_daily(w);
    CHECK(w.teams.at(me).business.sponsor.taken >= 0);
    CHECK(w.teams.at(me).business.sponsor.by == "director");
}

TEST_CASE("#49 B7: a better marketing director brings bigger money on the same offers")
{
    Franchise f{DataDir(), {"default-32", 4912}};
    World& w = f.w();
    const std::string A = w.L.teams[3].id;
    w.userTeam = A;
    Staff* d = director_of(w, A);
    REQUIRE(d);
    for (auto& r : d->ratings) r = 3;
    sponsor_new_league_year(w);
    const auto weak = w.teams.at(A).business.sponsor.offers;
    for (auto& r : d->ratings) r = 19;
    sponsor_new_league_year(w);
    const auto strong = w.teams.at(A).business.sponsor.offers;
    REQUIRE(weak.size() == strong.size());
    double mw = 0, ms = 0;
    for (std::size_t i = 0; i < weak.size(); ++i) {
        CHECK(weak[i].id == strong[i].id); // the same draw: only his quality differs
        for (const auto& [a, m] : weak[i].upM) mw += m;
        for (const auto& [a, m] : strong[i].upM) ms += m;
    }
    CHECK(ms > mw);
}

TEST_CASE("#49 B7: taking an offer - the money lands on top of the area's ceiling; one choice; none is allowed")
{
    Franchise f{DataDir(), {"stage4-8", 4913}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    w.userTeam = A;
    BusinessState& b = w.teams.at(A).business;
    force_offer(w, A, "C6");
    const double st = b.budget["staff"], cl = b.ceiling["staff"], tot = b.totalBudgetM;
    CHECK(sponsor_take(w, A, 0, "staff").empty());
    CHECK(b.budget["staff"] == doctest::Approx(st + 10));
    CHECK(b.ceiling["staff"] == doctest::Approx(cl + 10));
    CHECK(b.totalBudgetM == doctest::Approx(tot + 10));
    CHECK(b.sponsor.nextYearM == doctest::Approx(-12)); // C6: money now costs more later
    CHECK_FALSE(sponsor_take(w, A, 0, "staff").empty()); // one choice a season
    CHECK(sponsor_take_next_year(w, A) == doctest::Approx(-12));
    CHECK(b.sponsor.nextYearM == 0);
    force_offer(w, A, "S1");
    const double p = b.budget["players"];
    CHECK(sponsor_take(w, A, -1).empty()); // turning it down is allowed
    CHECK(b.budget["players"] == doctest::Approx(p));
}

TEST_CASE("#49 B7: each cost runs through an existing system - the Facilities lock, a programme slot, camp away, coach appearances, a stream and its grumble, the discount")
{
    Franchise f{DataDir(), {"stage4-8", 4914}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    w.userTeam = A;
    BusinessState& b = w.teams.at(A).business;
    // C5: Facilities locked
    force_offer(w, A, "C5");
    REQUIRE(sponsor_take(w, A, 0).empty());
    CHECK(sponsor_facilities_locked(w, A));
    CHECK(budget_move(w, A, "facilities", "staff", 1).find("locked") != std::string::npos);
    // C9: a programme slot
    force_offer(w, A, "C9");
    CHECK(sponsor_programme_mult(w, A) == doctest::Approx(1.0));
    REQUIRE(sponsor_take(w, A, 0).empty());
    CHECK(sponsor_programme_mult(w, A) < 1.0);
    CHECK_FALSE(sponsor_facilities_locked(w, A)); // last offer's terms are gone with a new set
    // C10: camp away (only during camp)
    force_offer(w, A, "C10");
    REQUIRE(sponsor_take(w, A, 0).empty());
    const int today = w.today;
    w.today = w.year.day_of("camp") + 3;
    CHECK(sponsor_camp_away(w, A));
    w.today = w.year.weekGames.front() + 1;
    CHECK_FALSE(sponsor_camp_away(w, A));
    w.today = today;
    // C4: coach appearances load the head coach, not a position coach
    force_offer(w, A, "C4");
    REQUIRE(sponsor_take(w, A, 0).empty());
    for (const auto& s : w.st.staff) {
        if (s.teamId != A) continue;
        if (s.role == "Head coach") CHECK(sponsor_coach_load(w, s) > 0);
        if (s.role == "Position coach") CHECK(sponsor_coach_load(w, s) == 0);
    }
    // C7: merchandise up, casual fans grumble
    force_offer(w, A, "C7");
    REQUIRE(sponsor_take(w, A, 0).empty());
    CHECK(sponsor_stream_mult(w, A, "merch") == doctest::Approx(1.12));
    CHECK(sponsor_stream_mult(w, A, "tickets") == doctest::Approx(1.0));
    CHECK(sponsor_sat_down(w, A, "casual") > 0);
    // C1: a fixed discount, only on a project of its size, once
    force_offer(w, A, "C1");
    REQUIRE(sponsor_take(w, A, 0).empty());
    CHECK(sponsor_discount(w, A, 30, false) == doctest::Approx(30)); // too small
    CHECK(sponsor_discount(w, A, 50, true) == doctest::Approx(40));
    CHECK(sponsor_discount(w, A, 50, true) == doctest::Approx(50)); // used up
    (void)b;
}

TEST_CASE("#49 B7: fans kept away cost fan revenue and come back over three seasons; C13's bet and C14's wins settle at the season's end")
{
    Franchise f{DataDir(), {"stage4-8", 4915}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    SponsorState& s = w.teams.at(A).business.sponsor;
    s.season = w.year.season;
    s.fanCuts.push_back({"corporate", 0.06, 3, 3});
    CHECK(sponsor_stream_mult(w, A, "tickets") == doctest::Approx(0.94));
    s.betWinM = 20;
    s.betLoseM = 8;
    s.perWinM = 1.5;
    sponsor_season_end(w);
    CHECK(sponsor_stream_mult(w, A, "tickets") == doctest::Approx(1.0 - 0.06 * 2.0 / 3.0)); // a step back
    int wins = 0;
    for (const auto& r : w.season.results)
        if ((r.home == A && r.homeScore > r.awayScore) || (r.away == A && r.awayScore > r.homeScore)) ++wins;
    CHECK(s.nextYearM == doctest::Approx(-8 + 1.5 * wins)); // no playoffs yet in this world: the bet is lost
    sponsor_season_end(w);
    sponsor_season_end(w);
    CHECK(s.fanCuts.empty());
    CHECK(sponsor_stream_mult(w, A, "tickets") == doctest::Approx(1.0));
}

TEST_CASE("#49 B7: delegated to the marketing director, your choice is made with the offers")
{
    Franchise f{DataDir(), {"stage4-8", 4916}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    w.userTeam = A;
    w.teams.at(A).business.sponsor.delegated = true;
    sponsor_new_league_year(w);
    CHECK(w.teams.at(A).business.sponsor.taken >= 0);
    CHECK(w.teams.at(A).business.sponsor.by == "director");
}
