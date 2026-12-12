// Group 10 M3: #83 the league office - the commissioner, his rulings, who gets in trouble, the owners' vote, the ballot.
#include <doctest/doctest.h>

#include <cmath>
#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/league_timeline.h"

using namespace fmgmt;

namespace {

void set_prof(World& w, int v)
{
    const auto k = static_cast<std::size_t>(w.pd.trait("professionalism"));
    for (auto& p : w.st.players) p.personality[k] = v;
}

int count_tx(const World& w, const std::string& kind, int from = 0)
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == kind && t.day >= from;
    return n;
}

} // namespace

TEST_CASE("office83: who gets in trouble - the professionalism curve: a 20 never, a 1 about every other year, smooth between")
{
    Franchise f(DataDir(), {"stage4-8", 8301});
    const Json& O = f.w().dir.cached("league/office.json");
    CHECK(office_prof_mult(O, 20) == 0);
    CHECK(office_prof_mult(O, 19) == 0);
    CHECK(office_prof_mult(O, 18) == 0);
    CHECK(office_prof_mult(O, 17) == doctest::Approx(0.1));
    CHECK(office_prof_mult(O, 15) == doctest::Approx(0.4));
    CHECK(office_prof_mult(O, 10) == doctest::Approx(1.3));
    CHECK(office_prof_mult(O, 1) == doctest::Approx(36));
    CHECK(office_prof_mult(O, 16) == doctest::Approx(0.2)); // log-linear between 0.4 and 0.1
    for (int v = 1; v < 20; ++v) CHECK(office_prof_mult(O, v) >= office_prof_mult(O, v + 1));
    // a 1's league incidents over a season (17 game weeks + 35 offseason weeks at half rate): about one in two years
    const Json& K = O.at("rates");
    const double perWeek = K.value("conduct", 0.0) + K.value("recreational", 0.0) + K.value("ped", 0.0);
    const double a1 = perWeek * 36 * (17 + 0.5 * 35);
    MESSAGE("a professionalism-1 player: " << a1 << " league incidents a season");
    CHECK(a1 > 0.3);
    CHECK(a1 < 0.7);
}

TEST_CASE("office83: rulings keep each range; strict commissioners give longer, consistent ones steadier; repeat and public offenders more")
{
    Franchise f(DataDir(), {"stage4-8", 8302});
    const Json& O = f.w().dir.cached("league/office.json");
    auto run = [&](int strict, int consistent, int prior, double profile) {
        Rng r(77, 3);
        std::map<int, int> lengths;
        double sum = 0, sq = 0, sumPoint = 0;
        const int n = 4000;
        for (int i = 0; i < n; ++i) {
            RulingInput in;
            in.kind = "conduct";
            in.strictness = strict;
            in.consistency = consistent;
            in.priorIncidents = prior;
            in.profile = profile;
            const RulingOutcome o = office_ruling(O, in, r);
            CHECK(o.games >= 1);
            CHECK(o.games <= 3);
            lengths[o.games]++;
            sum += o.games;
            sq += (o.point - o.expected) * (o.point - o.expected);
            sumPoint += o.point;
        }
        struct R { double mean, noise, point; std::map<int, int> lengths; };
        return R{sum / n, std::sqrt(sq / n), sumPoint / n, lengths};
    };
    const auto lenient = run(3, 10, 0, 0), strict = run(17, 10, 0, 0);
    MESSAGE("conduct games: lenient " << lenient.mean << ", strict " << strict.mean);
    CHECK(strict.mean > lenient.mean + 0.5);
    // spread across the range: every length is used at a middling commissioner
    const auto mid = run(10, 6, 0, 0);
    for (int g = 1; g <= 3; ++g) CHECK(mid.lengths.count(g));
    const auto erratic = run(10, 2, 0, 0), steady = run(10, 19, 0, 0);
    CHECK(erratic.noise > 2 * steady.noise);
    const auto repeat = run(10, 10, 2, 0), famous = run(10, 10, 0, 1.0);
    CHECK(repeat.point > mid.point + 0.2);
    CHECK(famous.point > mid.point + 0.1);
    // the substance ladder stays fixed by offence; the recreational fine stays inside its range
    Rng r(5, 1);
    for (int k = 0; k < 4; ++k) {
        RulingInput in;
        in.kind = "ped";
        in.pedOffence = k;
        in.strictness = 1 + 6 * k;
        const int want[] = {6, 10, 17, 17};
        CHECK(office_ruling(O, in, r).games == want[k]);
    }
    for (int s : {1, 20}) {
        RulingInput in;
        in.kind = "recreational";
        in.strictness = s;
        const RulingOutcome o = office_ruling(O, in, r);
        CHECK(o.games == 0);
        CHECK(o.fine >= 25000);
        CHECK(o.fine <= 75000);
    }
}

TEST_CASE("office83: the commissioner is in office from the start, with his two words, and rules on incidents (no appeals)")
{
    Franchise f(DataDir(), {"stage4-8", 8303});
    World& w = f.w();
    REQUIRE(w.office.ready);
    const Commissioner& c = w.office.current;
    CHECK_FALSE(c.first.empty());
    CHECK(c.since <= w.year.season);
    CHECK(c.personality.size() == w.pd.traits.size());
    CHECK_FALSE(strictness_word(w, c.strictness).empty());
    CHECK_FALSE(consistency_word(w, commissioner_consistency(c)).empty());
    REQUIRE(w.office.eras.size() == 1);
    // an incident under investigation: his ruling on its day, recorded, the suspension served in full
    Player* p = w.on_team(w.L.teams.front().id, Status::Roster).front();
    w.file(p->id).pendingIncident = "conduct";
    w.file(p->id).rulingDay = w.today + 1;
    f.run_until(w.today + 2);
    REQUIRE(w.office.rulings.size() == 1);
    const OfficeRuling& r = w.office.rulings.front();
    CHECK(r.playerId == p->id);
    CHECK(r.games >= 1);
    CHECK(r.games <= 3);
    CHECK(w.file(p->id).suspendedGames == r.games);
    CHECK(w.file(p->id).leagueIncidents == 1);
    CHECK_FALSE(r.quote.empty());
    bool news = false;
    for (const auto& t : w.log) news = news || (t.kind == "league_ruling" && t.playerId == p->id && t.detail.find(c.name()) != std::string::npos);
    CHECK(news);
    const Json v = office_view(w);
    CHECK(v.at("commissioner").at("name").get<std::string>() == c.name());
    CHECK(v.at("rulings").size() == 1);
}

TEST_CASE("office83: a league of 18+ professionals has no league incidents and no flagrant fouls; a league of 1s has plenty, offseason too [slow]")
{
    auto season = [](int prof) {
        Franchise f(DataDir(), {"stage4-8", 8304});
        World& w = f.w();
        const int from = w.today, end = w.year.nextStart;
        // every day: draft classes and free agents arrive with their own professionalism
        int offseason = 0;
        for (int d = from + 1; d <= end; ++d) {
            set_prof(w, prof);
            const std::string part = w.year.part(w.today);
            const int before = count_tx(w, "league_incident", from);
            f.run_until(d);
            if (part == "offseason" || part == "postseason") offseason += count_tx(w, "league_incident", from) - before;
        }
        // team fines by the code's weekly draw (#83's professionalism curve); #107's camp conditioning test fines whoever
        // reported out of shape (health.json outOfShape: work ethic, age, a new deal, a holdout), not a conduct roll
        int teamFines = 0;
        for (const auto& t : w.log)
            teamFines += t.kind == "conduct_fine" && t.day >= from && t.detail.rfind("Failed conditioning test", 0) != 0;
        return std::make_tuple(count_tx(w, "league_incident", from), count_tx(w, "flagrant_fine", from), offseason, teamFines);
    };
    const auto [i18, fl18, off18, c18] = season(18);
    CHECK(i18 == 0);
    CHECK(fl18 == 0);
    CHECK(c18 == 0);
    const auto [i1, fl1, off1, c1] = season(1);
    MESSAGE("professionalism 1: " << i1 << " league incidents (" << off1 << " in the offseason), " << fl1 << " flagrant fines, " << c1 << " team fines");
    CHECK(i1 > 20);
    CHECK(off1 > 0);
    CHECK(fl1 > 0);
    CHECK(c1 > 0);
}

TEST_CASE("office83: he retires at his age and a new commissioner takes office; the era is kept [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 8305});
    World& w = f.w();
    const std::string first = w.office.current.id;
    w.office.current.age = w.office.current.retireAge - 1;
    f.run_until(w.year.nextStart + 1);
    CHECK(w.office.current.id != first);
    REQUIRE(w.office.eras.size() == 2);
    CHECK(w.office.eras.front().ended == "retired");
    CHECK(w.office.eras.front().to == w.year.season);
    CHECK(w.office.eras.back().from == w.year.season);
    CHECK_FALSE(league_events(w, w.year.season, "commissioner_retires").empty());
    CHECK_FALSE(league_events(w, w.year.season, "commissioner").empty());
}

TEST_CASE("office83: the owners vote only when their approval is very low, at most once every 3 seasons, and need 3/4")
{
    Franchise f(DataDir(), {"stage4-8", 8306});
    World& w = f.w();
    const int votes0 = static_cast<int>(league_events(w, -1, "commissioner_vote").size());
    w.office.approval = 50;
    office_annual_meeting(w);
    CHECK(league_events(w, -1, "commissioner_vote").size() == static_cast<std::size_t>(votes0)); // approval fine: no vote
    w.office.approval = 0; // as low as it goes: nearly every owner votes to remove him
    const std::string before = w.office.current.id;
    office_annual_meeting(w);
    const auto ev = league_events(w, -1, "commissioner_vote");
    REQUIRE(ev.size() == static_cast<std::size_t>(votes0 + 1));
    const Json& d = ev.back()->data;
    CHECK(d.at("need").get<int>() == static_cast<int>(std::ceil(0.75 * static_cast<double>(w.L.teams.size()))));
    CHECK(d.at("passed").get<bool>() == (d.at("for").get<int>() >= d.at("need").get<int>()));
    if (d.at("passed").get<bool>()) {
        CHECK(w.office.current.id != before);
        CHECK(w.office.eras[w.office.eras.size() - 2].ended == "voted_out");
    }
    // not again within 3 seasons
    w.office.approval = 0;
    office_annual_meeting(w);
    CHECK(league_events(w, -1, "commissioner_vote").size() == static_cast<std::size_t>(votes0 + 1));
}

TEST_CASE("office83: the ballot hook - the top 3, a strict commissioner leans to safety items, each with a stance")
{
    Franchise f(DataDir(), {"stage4-8", 8307});
    World& w = f.w();
    std::vector<BallotItem> items = {{"overtime", 0.70, false, ""}, {"kickoff_spot", 0.62, false, ""}, {"onside", 0.60, false, ""}, {"helmet_rule", 0.55, true, ""}};
    w.office.current.strictness = 20;
    auto strict = office_ballot(w, items);
    REQUIRE(strict.size() == 3);
    bool safetyIn = false;
    for (const auto& b : strict) {
        safetyIn = safetyIn || b.id == "helmet_rule";
        CHECK((b.stance == "supports" || b.stance == "neutral" || b.stance == "opposes"));
    }
    CHECK(safetyIn);
    CHECK(strict.front().id == "helmet_rule");
    w.office.current.strictness = 1;
    auto lenient = office_ballot(w, items);
    bool safetyOut = true;
    for (const auto& b : lenient) safetyOut = safetyOut && b.id != "helmet_rule";
    CHECK(safetyOut);
}

TEST_CASE("office83: a ruling on one of your players is a to-do")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 8308;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    Player* p = w.on_team(s.team(), Status::Roster).front();
    w.file(p->id).pendingIncident = "ped";
    w.file(p->id).rulingDay = w.today + 1;
    for (int i = 0; i < 5 && w.office.rulings.empty(); ++i) s.advance();
    REQUIRE_FALSE(w.office.rulings.empty());
    bool todo = false;
    for (const auto& t : s.todos()) todo = todo || (t.kind == "league_ruling" && t.playerId == p->id);
    CHECK(todo);
}
