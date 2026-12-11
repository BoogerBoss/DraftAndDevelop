// #119 the Hall of Fame (group 13b; proposals/119-hall-of-fame.md, approved 2026-12-01, Rob's Q5: at most 4 a year at
// 95 %): one hall, three routes; the committee of reporters with leans; eligibility (5 seasons; contributors at 70;
// the seniors route after 25); the case from public records with its word; the vote (25 / 15 / at most 4 at 95 %);
// the announcement and the summer ceremony; the set history's classes; your nod; Commissioner mode; the page.
#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/hall_of_fame.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 11919}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    int season = w.year.season;
    std::size_t next = 0;

    // Retires a real player with a made-up public record: `seasons` seasons ending `last`, All-League and Pro Bowl
    // seasons from the last back, `starts` starts a season.
    std::string retire_player(int last, int seasons, int allLeague, int proBowls, int starts = 16, const std::string& team = "")
    {
        Player* p = nullptr;
        for (; next < w.st.players.size(); ++next)
            if (w.st.players[next].status == Status::Roster && w.st.players[next].group != "ST") { p = &w.st.players[next++]; break; }
        REQUIRE(p);
        const std::string id = p->id;
        PlayerFile& f = w.file(id);
        f.seasons.clear();
        for (int k = 0; k < seasons; ++k) {
            SeasonLine l;
            l.season = last - k;
            l.teamId = team.empty() ? A : team;
            l.gamesActive = 17;
            l.gamesStarted = starts;
            l.production = 1.0;
            l.allPro = k < allLeague ? 1 : 0;
            l.proBowl = k < allLeague + proBowls ? 1 : 0;
            f.seasons.push_back(l);
        }
        archive_retired_player(w, *p);
        w.contracts.erase(id);
        w.st.players.erase(std::remove_if(w.st.players.begin(), w.st.players.end(), [&](const Player& x) { return x.id == id; }), w.st.players.end());
        w.reindex();
        next = 0;
        return id;
    }
    int count_kind(const std::string& k) const
    {
        int n = 0;
        for (const auto& t : w.log) n += t.kind == k;
        return n;
    }
};

} // namespace

TEST_CASE("#119 league start: a committee of about 40 reporters (a beat writer per market, national writers) and the set history's classes")
{
    Lab L;
    const HallOfFame& h = L.w.hall;
    CHECK(h.seeded);
    CHECK(h.committee.size() == 40);
    std::map<std::string, int> beats;
    std::set<std::string> leans;
    for (const auto& v : h.committee) {
        leans.insert(v.lean);
        if (v.lean == "beat") beats[v.market]++;
        else CHECK(v.market.empty());
    }
    CHECK(beats.size() == L.w.L.teams.size());
    for (const auto& [m, n] : beats) CHECK(n == 1);
    CHECK(leans.count("analytics"));
    CHECK(leans.count("hot_take"));
    // the set history: classes from the league's early years to now, 0-4 a year, about 2, every route
    REQUIRE_FALSE(h.members.empty());
    std::map<int, int> byClass;
    std::set<std::string> routes;
    for (const auto& e : h.members) {
        CHECK(e.seeded);
        CHECK(e.inducted);
        byClass[e.classYear]++;
        routes.insert(e.route);
        CHECK(e.classYear <= L.season);
        CHECK(e.classYear >= L.w.L.founded);
    }
    for (const auto& [y, n] : byClass) CHECK(n <= 4);
    const double years = L.season - (L.w.L.founded + 17) + 1;
    MESSAGE("seeded " << h.members.size() << " members over " << years << " classes");
    CHECK(h.members.size() / years > 1.2);
    CHECK(h.members.size() / years < 2.8);
    CHECK(routes.count("player"));
    const OJson j = hall_of_fame_json(L.w);
    CHECK(j.at("members").get<int>() == static_cast<int>(h.members.size()));
    CHECK(j.at("committee").size() == 40);
}

TEST_CASE("#119 the case from public records: the word (Lock .. Long shot), 5 seasons to wait, the lines")
{
    Lab L;
    const std::string star = L.retire_player(L.season - 6, 12, 6, 3);
    const std::string solid = L.retire_player(L.season - 6, 9, 0, 1);
    const std::string recent = L.retire_player(L.season - 2, 12, 7, 2);
    const HofCase a = hof_case(L.w, star), b = hof_case(L.w, solid), c = hof_case(L.w, recent);
    CHECK(a.route == "player");
    CHECK(a.word == "Lock");
    CHECK(a.eligibleFrom == L.season - 6 + 5);
    CHECK(hof_eligible(L.w, a));
    CHECK(b.word == "Long shot");
    CHECK(a.score > b.score);
    CHECK_FALSE(a.lines.empty());
    CHECK(a.lines.front() == "6 All-League");
    // retired two seasons ago: not on a ballot until his fifth
    CHECK(c.word == "Lock");
    CHECK_FALSE(hof_eligible(L.w, c));
    const OJson pj = hof_person_json(L.w, recent);
    CHECK(pj.at("status") == "not yet eligible");
    CHECK(pj.at("eligibleFrom").get<int>() == L.season + 3);
    CHECK(pj.at("caseWord") == "Lock");
    // a player still in the league has no case yet
    CHECK(hof_case(L.w, L.w.st.players.front().id).person.empty());
    // the case word is on his page (Career and history)
    const OJson page = person_page(L.w, star, L.A);
    bool shown = false;
    for (const auto& t : page.at("tabs"))
        if (t.at("id") == "career") shown = t.at("body").contains("hallOfFame") && t.at("body").at("hallOfFame").at("caseWord") == "Lock";
    CHECK(shown);
}

TEST_CASE("#119 the vote: semifinalists and finalists, at most 4 in, each on 95 % of public ballots; announced, then the summer ceremony")
{
    Lab L;
    std::vector<std::string> locks, shots;
    for (int i = 0; i < 6; ++i) locks.push_back(L.retire_player(L.season - 5 - i, 12, 6 + i % 2, 3));
    for (int i = 0; i < 3; ++i) shots.push_back(L.retire_player(L.season - 7, 8, 0, 1));
    const auto cands = hof_candidates(L.w);
    CHECK(cands.size() == 9);
    const HofVote& v = hall_of_fame_vote(L.w);
    CHECK(v.season == L.season);
    CHECK(v.classYear == L.season + 1);
    CHECK(v.semifinalists.size() == 9); // fewer than 25 eligible: all of them
    CHECK(v.finalists.size() == 9);
    CHECK(v.ballots.size() == L.w.hall.committee.size()); // every voter's ballot, public
    int elected = 0;
    for (const auto& f : v.finalists) {
        CAPTURE(f.person);
        CHECK(f.share == doctest::Approx(f.yes / 40.0));
        if (f.elected) {
            ++elected;
            CHECK(f.share >= 0.95);
            CHECK(f.word == "Lock");
            const HofEntry* e = hof_member(L.w, f.person);
            REQUIRE(e);
            CHECK_FALSE(e->inducted); // announced now, inducted in the summer
            CHECK(e->classYear == L.season + 1);
        }
        if (f.word == "Long shot") { CHECK_FALSE(f.elected); CHECK(f.share < 0.95); }
    }
    MESSAGE("elected " << elected << " of 6 locks");
    CHECK(elected >= 1);
    CHECK(elected <= 4);
    CHECK(L.count_kind("hof_class") == elected);
    // the ballots agree with the counts
    for (const auto& f : v.finalists) {
        int yes = 0;
        for (const auto& [voter, list] : v.ballots) yes += std::count(list.begin(), list.end(), f.person) > 0;
        CHECK(yes == f.yes);
    }
    // the same season's vote runs once
    CHECK(&hall_of_fame_vote(L.w) == &L.w.hall.votes.back());
    CHECK(L.w.hall.votes.size() == 1);
    // the ceremony: inducted, "Hall of Fame, class of ..."; no longer a candidate
    hall_of_fame_ceremony(L.w);
    for (const auto& f : v.finalists)
        if (f.elected) {
            CHECK(hof_line(L.w, f.person) == "Hall of Fame, class of " + std::to_string(L.season + 1));
            CHECK(hof_member(L.w, f.person)->inducted);
            CHECK(hof_person_json(L.w, f.person).at("status") == "member");
        }
    CHECK(L.count_kind("hof_inducted") == elected);
    for (const auto& c : hof_candidates(L.w)) CHECK_FALSE(hof_member(L.w, c.person));
    // the team page lists its members (the seeded ones included)
    CHECK(hof_team_json(L.w, L.A).size() >= static_cast<std::size_t>(elected));
}

TEST_CASE("#119 the seniors route: 25 seasons eligible without induction moves him to the seniors ballot, one a year")
{
    Lab L;
    const std::string old1 = L.retire_player(L.season - 31, 10, 4, 3);
    const std::string old2 = L.retire_player(L.season - 33, 10, 4, 3);
    const std::string now = L.retire_player(L.season - 6, 10, 4, 3);
    const HofCase c = hof_case(L.w, old1);
    CHECK(c.word != "Long shot");
    CHECK(hof_person_json(L.w, old1).at("status") == "seniors ballot");
    const HofVote& v = hall_of_fame_vote(L.w);
    CHECK(std::count(v.semifinalists.begin(), v.semifinalists.end(), old1) == 0);
    CHECK(std::count(v.semifinalists.begin(), v.semifinalists.end(), old2) == 0);
    CHECK(std::count(v.semifinalists.begin(), v.semifinalists.end(), now) == 1);
    int seniors = 0;
    for (const auto& f : v.finalists) seniors += f.senior;
    CHECK(seniors == 1);
}

TEST_CASE("#119 contributors: an executive's case from his seats; you while you work, and 5 seasons after you retire; your nod")
{
    Lab L;
    // a retired AI GM with titles and Executive of the Year
    RetiredPerson r;
    r.id = "S-HOF";
    r.first = "Old";
    r.last = "Builder";
    r.kind = "staff";
    r.role = "General manager";
    r.season = L.season - 7;
    L.w.retiredPeople.push_back(r);
    SeatTerm t;
    t.person = "S-HOF";
    t.team = L.B;
    t.from = L.season - 22;
    t.to = L.season - 7;
    t.seasons = 16;
    t.wins = 160;
    t.losses = 112;
    t.titles = 3;
    t.confTitles = 4;
    t.playoffWins = 14;
    t.trips = 10;
    t.eoy = 2;
    t.ended = "retired";
    L.w.seatTerms.push_back(t);
    const HofCase c = hof_case(L.w, "S-HOF");
    CHECK(c.route == "contributor");
    CHECK(c.word == "Lock");
    CHECK(c.team == L.B);
    CHECK(hof_eligible(L.w, c));
    // a long-serving GM without titles: not a lock
    r.id = "S-LONG";
    L.w.retiredPeople.push_back(r);
    t.person = "S-LONG";
    t.titles = 0;
    t.confTitles = 0;
    t.playoffWins = 2;
    t.trips = 4;
    t.eoy = 0;
    L.w.seatTerms.push_back(t);
    CHECK(hof_case(L.w, "S-LONG").word == "Long shot");
    // you: a case word while you work, never eligible until you retire; 5 seasons after
    start_your_career(L.w, L.A);
    const OJson working = hof_person_json(L.w, "you");
    CHECK(working.at("route") == "contributor");
    CHECK(working.at("status") == "still working");
    CHECK_FALSE(working.at("caseWord").get<std::string>().empty());
    CHECK(retire_you(L.w).empty());
    const HofCase y = hof_case(L.w, "you");
    CHECK(y.eligibleFrom == L.season + 5);
    // your nod: a player your club drafted in your seasons goes in (a fresh career, so the term covers his draft)
    Lab M;
    start_your_career(M.w, M.A);
    const std::string mine = M.retire_player(M.season - 5, 12, 7, 3, 16, M.A);
    M.w.file(mine).draftedBy = M.A;
    M.w.file(mine).draftYear = M.season;
    for (int i = 0; i < 3; ++i) M.retire_player(M.season - 8, 8, 0, 1);
    const double rep = M.w.you.reputation;
    hall_of_fame_vote(M.w);
    if (hof_member(M.w, mine)) {
        CHECK(M.count_kind("hof_you") == 1);
        CHECK(M.w.you.reputation == doctest::Approx(rep + 0.2));
    } else
        CHECK(M.count_kind("hof_you") == 0);
}

TEST_CASE("#119 Commissioner mode: induct or remove anyone")
{
    Lab L;
    const std::string p = L.retire_player(L.season - 1, 6, 0, 0); // not eligible, not a case for the vote
    CHECK_FALSE(hof_member(L.w, p));
    CHECK(hof_commissioner_induct(L.w, p).empty());
    REQUIRE(hof_member(L.w, p));
    CHECK(hof_member(L.w, p)->byCommissioner);
    CHECK_FALSE(hof_commissioner_induct(L.w, p).empty()); // already in
    CHECK(hof_commissioner_remove(L.w, p).empty());
    CHECK_FALSE(hof_member(L.w, p));
    CHECK(hof_person_json(L.w, p).at("status") == "removed");
    CHECK_FALSE(hof_commissioner_remove(L.w, p).empty());
    CHECK_FALSE(hof_commissioner_induct(L.w, "nobody").empty());
    // a seeded member can be removed too
    const std::string seeded = L.w.hall.members.front().person;
    CHECK(hof_commissioner_remove(L.w, seeded).empty());
}

TEST_CASE("#119 a season [slow]: the vote runs the week before the championship game; the soak report reads it")
{
    Lab L;
    const int voteDay = L.w.year.playoffRounds.back() - 7;
    L.f.run_until(voteDay + 1);
    REQUIRE(L.w.hall.votes.size() == 1);
    CHECK(L.w.hall.votes.back().day == voteDay);
    CHECK(L.w.hall.votes.back().season == L.season);
    const Json r = hall_soak_report(L.w);
    CHECK(r.at("votes").get<int>() == 1);
    CHECK(r.at("maxYear").get<int>() <= 4);
}
