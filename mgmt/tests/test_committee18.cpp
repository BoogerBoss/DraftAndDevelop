// Group 10 M4: #18 changes between seasons - the committee's catalogue, proposals, the vote and overrides, schedule
// changes (extra games, a second bye, international games), trends, AI value after a change, the report.
#include <doctest/doctest.h>

#include <cmath>
#include <set>

#include "footballmgmt/committee.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/schedule.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/valuation.h"

using namespace fmgmt;

namespace {

Json value_at(const Json& raw, const std::string& key)
{
    const Json* j = &raw;
    std::string cur;
    for (std::size_t i = 0; i <= key.size(); ++i) {
        if (i == key.size() || key[i] == '.') {
            if (!j->contains(cur)) return Json();
            j = &(*j)[cur];
            cur.clear();
        } else cur += key[i];
    }
    return *j;
}

void run_to(Franchise& f, const std::string& event, int season)
{
    World& w = f.w();
    while (w.year.season < season) f.run_until(w.year.nextStart + 1);
    f.run_until(w.year.day_of(event) + 1);
}

} // namespace

TEST_CASE("committee18: the catalogue - only rules the engine or the schedule reads, each on the default rules' steps")
{
    Franchise f(DataDir(), {"default-32", 1801});
    const World& w = f.w();
    const Json& C = w.dir.cached("league/committee.json");
    REQUIRE(C.at("entries").size() >= 6);
    std::set<std::string> ids;
    for (const auto& e : C.at("entries")) {
        CHECK(ids.insert(e.value("id", "")).second);
        for (const auto& k : e.at("keys")) {
            INFO(k.get<std::string>());
            CHECK(rule_votable(k.get<std::string>()));
            CHECK_FALSE(value_at(w.rules.raw, k.get<std::string>()).is_null());
        }
        if (e.contains("steps")) {
            const Json& s0 = e.at("steps")[0];
            Json now = Json::array();
            for (const auto& k : e.at("keys")) now.push_back(value_at(w.rules.raw, k.get<std::string>()));
            CHECK(now == (s0.is_array() ? s0 : Json::array({s0}))); // the default league starts on the first step
        }
    }
    // never voted: the cap and contracts, the play clock and the kickoff (the engine doesn't read them)
    CHECK_FALSE(rule_votable("leagueAndCap.capAmount"));
    CHECK_FALSE(rule_votable("kicking.kickoffTouchbackYardLine"));
}

TEST_CASE("committee18: proposals at the combine, the vote at the annual meeting (3/4), in force the season after; your vote counts; override = Commissioner mode [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 1802});
    World& w = f.w();
    w.userTeam = w.L.teams.front().id;
    const int s0 = w.year.season;
    run_to(f, "combine", s0);
    const auto ballot = committee_ballot(w);
    REQUIRE_FALSE(ballot.empty());
    CHECK(ballot.size() <= 3);
    CHECK_FALSE(league_events(w, -1, "committee_proposals").empty());
    const CommitteeProposal* p = ballot.front();
    CHECK(p->voteSeason == s0 + 1);
    CHECK((p->stance == "supports" || p->stance == "neutral" || p->stance == "opposes"));
    CHECK(committee_cast(w, p->id, false) == "");
    const std::string pid = p->id;
    const std::string entryId = p->entry;
    const Json to = p->to, from = p->from;
    run_to(f, "annual_meeting", s0 + 1);
    const CommitteeProposal* v = nullptr;
    for (const auto& x : w.committee.proposals)
        if (x.id == pid) v = &x;
    REQUIRE(v);
    CHECK(v->voted);
    CHECK(v->need == static_cast<int>(std::ceil(0.75 * w.L.teams.size())));
    CHECK(v->passed == (v->yes >= v->need));
    CHECK(v->votes.at(w.userTeam) == false); // your vote
    CHECK(committee_cast(w, pid, true) != "");
    // the season after the vote: nothing changes this season
    const Json* e = nullptr;
    for (const auto& x : w.dir.cached("league/committee.json").at("entries"))
        if (x.value("id", "") == entryId) e = &x;
    REQUIRE(e);
    const std::string key = e->at("keys")[0].get<std::string>();
    CHECK(value_at(w.rules.raw, key) == from[0]);
    // override: the result flips, the save is in Commissioner mode for good
    const bool before = v->passed;
    CHECK_FALSE(w.committee.commissionerMode);
    CHECK(committee_override(w, pid) == "");
    CHECK(w.committee.commissionerMode);
    CHECK(v->passed != before);
    CHECK(committee_override(w, pid) != "");
    const bool inForce = v->passed; // copied: the next combine adds proposals (the vector may move)
    f.run_until(w.year.nextStart + 1);
    CHECK(value_at(w.rules.raw, key) == (inForce ? to[0] : from[0]));
    CHECK(committee_view(w).at("commissionerMode").get<bool>());
}

TEST_CASE("committee18: the extra game is proposed only during TV talks, never past 20 [slow]")
{
    Franchise f(DataDir(), {"default-32", 1803});
    World& w = f.w();
    run_to(f, "combine", w.year.season);
    const int vs = w.year.season + 1;
    auto has = [&](const std::string& id) {
        for (const auto& p : w.committee.proposals)
            if (p.voteSeason == vs && p.entry == id) return true;
        return false;
    };
    if (w.capEco.tv.status == "running") CHECK_FALSE(has("extra_game"));
    // open talks and draft again
    w.committee.proposals.erase(std::remove_if(w.committee.proposals.begin(), w.committee.proposals.end(), [&](const CommitteeProposal& p) { return p.voteSeason == vs; }),
                                w.committee.proposals.end());
    w.capEco.tv.status = "talks";
    committee_publish(w);
    CHECK(has("extra_game")); // the owners' strongest item while talks are open
    for (const auto& p : w.committee.proposals)
        if (p.entry == "extra_game") {
            CHECK(p.to[0].get<int>() == p.from[0].get<int>() + 1);
            CHECK(p.to[0].get<int>() <= 20);
            CHECK(p.to[1].get<int>() == std::max(0, p.from[1].get<int>() - 1));
        }
    // at 20 games it is never proposed
    CHECK(schedule_rule_change(w, w.year.season + 1, {{"leagueAndCap", {{"seasonGames", 20}, {"preseasonGames", 0}}}}, "test") == "");
    w.committee.proposals.erase(std::remove_if(w.committee.proposals.begin(), w.committee.proposals.end(), [&](const CommitteeProposal& p) { return p.voteSeason == vs; }),
                                w.committee.proposals.end());
    committee_publish(w);
    CHECK_FALSE(has("extra_game"));
}

TEST_CASE("committee18: 18+ games bring a second bye; a 20-game season starts earlier and still ends before the season's end")
{
    Franchise f(DataDir(), {"default-32", 1804});
    World& w = f.w();
    const int s = w.year.season;
    for (int games : {17, 18, 20}) {
        INFO(games);
        w.st.league.rules.leagueAndCap.seasonGames = games;
        committee_before_schedule(w, s);
        Rng r(w.seed ^ 77, 3);
        const Schedule sch = make_schedule(w.L, s, w.lastFinish, r);
        CHECK(check_schedule(w.L, sch).empty());
        const int byes = games >= 18 ? 2 : 1;
        for (const auto& [t, b] : sch.byes) CHECK(static_cast<int>(b.size()) == byes);
        CHECK(sch.weeks == games + byes);
        const LeagueYearDates y = resolve_year(w.yearData, s, 0, sch.weeks, 4, w.rules.leagueAndCap.tradeDeadlineWeek);
        CHECK(y.playoffRounds.front() < y.day_of("season_end"));
        CHECK(y.playoffRounds.front() < y.day_of("awards"));
    }
}

TEST_CASE("committee18: international games - North American hosts by rotation, neutral sites abroad, travel rules hold")
{
    Franchise f(DataDir(), {"default-32", 1805});
    World& w = f.w();
    const int s = w.year.season;
    w.st.league.rules.leagueAndCap.internationalGames = 2;
    committee_before_schedule(w, s);
    Rng r(w.seed ^ 91, 5);
    w.season.schedule = make_schedule(w.L, s, w.lastFinish, r);
    committee_after_schedule(w, s);
    int intl = 0;
    std::set<std::string> hosts;
    for (const auto& g : w.season.schedule.games)
        if (!g.site.empty()) {
            ++intl;
            CHECK(g.neutral);
            CHECK(w.L.city_of(g.home).region == "north_america");
            CHECK(hosts.insert(g.home).second);
            bool leagueCity = false;
            for (const auto& t : w.L.teams) leagueCity = leagueCity || w.L.team(t.id).cityId == g.site;
            CHECK_FALSE(leagueCity);
        }
    CHECK(intl == 2);
    CHECK(check_schedule(w.L, w.season.schedule).empty());
    CHECK(league_events(w, -1, "international_game").size() == 2);
    // the rotation: a host waits 4 seasons
    for (const auto& h : hosts) CHECK(w.committee.hosted.at(h) == s);
    // a refusal needs a reason, once in 4 seasons
    const std::string host = *hosts.begin();
    CHECK(international_refuse(w, host, "") != "");
    CHECK(international_refuse(w, host, "our stadium opens that month") == "");
    bool home = false;
    for (const auto& g : w.season.schedule.games) home = home || (g.home == host && g.site.empty());
    CHECK(home);
    CHECK(international_refuse(w, host, "again") != "");
}

TEST_CASE("committee18: AI value follows a passed change - analytics GMs at the announcement, old-school GMs a season later [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 1806});
    World& w = f.w();
    const std::string a = w.L.teams[0].id, o = w.L.teams[1].id;
    w.teams.at(a).philosophy.scale["analytics"] = 18;
    w.teams.at(o).philosophy.scale["analytics"] = 3;
    const Player* cb = nullptr;
    for (const auto& p : w.st.players)
        if (p.group == "CB" && !p.teamId.empty()) cb = &p;
    REQUIRE(cb);
    const double va0 = player_value(w, a, *cb, false).positionFactor, vo0 = player_value(w, o, *cb, false).positionFactor;
    CommitteeChange ch;
    ch.proposal = "T1";
    ch.entry = "defensive_holding";
    ch.announced = w.year.season;
    ch.effective = w.year.season + 1;
    ch.nudges["CB"] = -10;
    w.committee.changes.push_back(ch);
    committee_annual_meeting(w); // re-reads the changes (no ballot this year)
    ++w.serial;
    CHECK(committee_role_factor(w, a, "CB") == doctest::Approx(0.9));
    CHECK(committee_role_factor(w, o, "CB") == doctest::Approx(1.0));
    CHECK(player_value(w, a, *cb, false).positionFactor == doctest::Approx(va0 * 0.9));
    CHECK(player_value(w, o, *cb, false).positionFactor == doctest::Approx(vo0));
    f.run_until(w.year.nextStart + 1); // a season on: old school too
    CHECK(committee_role_factor(w, o, "CB") == doctest::Approx(0.9));
}

TEST_CASE("committee18: trends - a winning family's pick weight rises; a family past 35 % pulls its counters; hot profiles ask more")
{
    Franchise f(DataDir(), {"stage4-8", 1807});
    World& w = f.w();
    REQUIRE(w.committee.ready);
    w.committee.hot["air_raid"] = 0.2;
    w.committee.hot["power_run"] = -0.2;
    CHECK(scheme_trend_mult(w, "air_raid") > 1.5);
    CHECK(scheme_trend_mult(w, "power_run") < 0.7);
    for (const auto& t : w.L.teams) set_team_schemes(w, t.id, "air_raid", w.teams.at(t.id).defScheme, w.teams.at(t.id).coverage);
    committee_new_league_year(w, w.year.season);
    CHECK(w.committee.counter.count("two_high"));
    CHECK(scheme_trend_mult(w, "two_high") > 1.5);
    // a head coach whose profile matches recent successful hires asks for more
    const Staff* c = nullptr;
    for (const auto& s : w.st.staff)
        if (s.role == "Offensive coordinator") c = &s;
    REQUIRE(c);
    w.committee.fashion.clear();
    w.committee.fashion[coach_profile(w, *c)] = 1.0;
    CHECK(coach_fashion_pay(w, *c, "Head coach") == doctest::Approx(1.15));
    CHECK(coach_fashion_pay(w, *c, "Offensive coordinator") == doctest::Approx(1.0));
    CHECK(coach_trend_term(w, *c, "Head coach") >= 1.5);
}

TEST_CASE("committee18: the State of the League report after the awards; scoring and ties; the almanac's eras [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 1808});
    World& w = f.w();
    const int s0 = w.year.season;
    run_to(f, "awards", s0);
    REQUIRE(w.committee.reports.count(s0));
    const Json& r = w.committee.reports.at(s0);
    CHECK(r.at("scoring").at("pointsPerTeamGame").get<double>() > 10);
    CHECK(r.at("schemes").at("offence").size() >= 1);
    CHECK(r.contains("comingNextSeason"));
    CHECK(r.at("schedule").at("games").get<int>() == w.rules.leagueAndCap.seasonGames);
    CHECK(league_points_per_game(w, 1) == doctest::Approx(r.at("scoring").at("pointsPerTeamGame").get<double>()));
    const Json v = committee_view(w);
    REQUIRE(v.at("eras").size() >= 1);
    CHECK(v.at("eras").front().at("from").get<int>() == s0);
}

#include "footballmgmt/game_session.h"

TEST_CASE("committee18: your to-dos - the ballot when the proposals are published [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 1809;
    o.simGames = false;
    GameSession s(o);
    World& w = s.w();
    const int combine = w.year.day_of("combine");
    for (int i = 0; i < 400 && w.today <= combine; ++i) {
        s.advance();
        if (s.stop().kind == StopKind::DepthChart) s.delegate_depth(true); // game day's holds: the staff's word
        if (s.stop().kind == StopKind::CheckIn) s.confirm_actives();
        for (const auto& t : std::vector<TodoItem>(s.todos())) // a staff pop-up or a discipline card: the staff's word
            if (t.open && (t.kind == "staff_move" || t.kind == "discipline")) s.todo_accept(t.id);
    }
    bool ballot = false;
    for (const auto& t : s.todos()) ballot = ballot || t.kind == "committee_ballot";
    CHECK(ballot);
    CHECK_FALSE(committee_ballot(w).empty());
}

TEST_CASE("committee18: override keeps a passed change out (and forces a failed one in) [slow]")
{
    for (const bool passed : {true, false}) {
        Franchise f(DataDir(), {"stage4-8", 1810});
        World& w = f.w();
        f.run_until(w.year.day_of("annual_meeting") + 1);
        CommitteeProposal p;
        p.id = "PX";
        p.entry = "overtime_length";
        p.voteSeason = w.year.season;
        p.from = Json::array({10});
        p.to = Json::array({15});
        p.voted = true;
        p.passed = passed;
        p.kind = "rule";
        w.committee.proposals.push_back(p);
        if (passed) {
            REQUIRE(schedule_rule_change(w, w.year.season + 1, {{"overtime", {{"lengthMinutes", 15}}}}, "test") == "");
            CommitteeChange ch;
            ch.proposal = "PX";
            ch.entry = "overtime_length";
            ch.announced = w.year.season;
            ch.effective = w.year.season + 1;
            w.committee.changes.push_back(ch);
        }
        REQUIRE(committee_override(w, "PX") == "");
        CHECK(w.committee.commissionerMode);
        f.run_until(w.year.nextStart + 1);
        INFO("passed " << passed);
        CHECK(w.rules.overtime.lengthMinutes == (passed ? 10 : 15));
        CHECK(w.committee.changes.size() == (passed ? 0u : 1u));
    }
}

TEST_CASE("committee18: override keeps a passed extra game out [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 1811});
    World& w = f.w();
    f.run_until(w.year.day_of("annual_meeting") + 1);
    const int g = w.rules.leagueAndCap.seasonGames, pre = w.rules.leagueAndCap.preseasonGames;
    CommitteeProposal p;
    p.id = "PG";
    p.entry = "extra_game";
    p.voteSeason = w.year.season;
    p.from = Json::array({g, pre});
    p.to = Json::array({g + 1, std::max(0, pre - 1)});
    p.voted = true;
    p.passed = true;
    p.kind = "revenue";
    w.committee.proposals.push_back(p);
    REQUIRE(schedule_rule_change(w, w.year.season + 1, {{"leagueAndCap", {{"seasonGames", g + 1}, {"preseasonGames", std::max(0, pre - 1)}}}}, "test") == "");
    REQUIRE(committee_override(w, "PG") == "");
    f.run_until(w.year.nextStart + 1);
    CHECK(w.rules.leagueAndCap.seasonGames == g);
    CHECK(w.rules.leagueAndCap.preseasonGames == pre);
}
