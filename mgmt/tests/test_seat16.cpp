// #16 your career (group 8 M3; proposals/16-your-career.md, Refresh R1-R14, Rob's answers 2026-11-25): the seat
// apart from the GM role, the warning rule and the final warning, the per-club review, the search (interim,
// interviews, offers), your salary from the staff budget, the job market and its guarantee, the resume and
// reputation, owners remember, Executive of the Year, trees, assistants' ambitions (keep him), inherited promises.
#include <doctest/doctest.h>

#include <map>
#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 1616}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    Staff* gm(const std::string& team)
    {
        for (auto& s : w.st.staff)
            if (s.teamId == team && s.role == "General manager") return &s;
        return nullptr;
    }
    int count_kind(const std::string& k) const
    {
        int n = 0;
        for (const auto& t : w.log) n += t.kind == k;
        return n;
    }
    // play every interview and take the first offer (your price)
    void play_market(bool accept = true)
    {
        for (const auto& iv : w.youInterviews)
            if (!iv.done && w.today <= iv.deadline) {
                std::map<std::string, std::string> a;
                for (const auto& q : iv.questions)
                    for (const auto& qq : w.dir.cached("owner/interviews.json").at("questions"))
                        if (qq.at("id").get<std::string>() == q) a[q] = qq.at("replies")[0].at("id").get<std::string>();
                answer_interview(w, iv.id, a);
            }
        if (!accept) return;
        for (const auto& o : w.seatOffers)
            if (o.state == "open") { accept_offer(w, o.id); break; }
    }
};

} // namespace

TEST_CASE("#16 league start: every AI GM has a seat row (his tenure behind him); you start Unproven, newly hired, paid from the staff budget")
{
    Lab L;
    for (const auto& t : L.w.L.teams) {
        const Staff* g = L.gm(t.id);
        REQUIRE(g);
        CHECK(seat_holder(L.w, t.id) == g->id);
        int open = 0;
        for (const auto& s : L.w.seatTerms)
            if (s.person == g->id && s.team == t.id && s.to == 0) { ++open; CHECK(s.seasons == L.w.teams.at(t.id).owner.gmSeasons); }
        CHECK(open == 1);
    }
    CHECK_FALSE(L.w.you.active);
    const double before = staff_payroll_m(L.w, L.A);
    start_your_career(L.w, L.A, "Rob Test", "scouting");
    CHECK(L.w.you.active);
    CHECK(L.w.userTeam == L.A);
    CHECK(seat_holder(L.w, L.A) == "you");
    CHECK(L.gm(L.A)); // your number two keeps his job
    CHECK(reputation_word(L.w, L.w.you.reputation) == "Unproven");
    CHECK(L.w.teams.at(L.A).owner.gmSeasons == 0);
    CHECK(L.w.you.salary == seat_ask(L.w, L.w.you.reputation));
    CHECK(L.w.you.contractEnd - L.w.you.seatSince + 1 >= 4);
    CHECK(staff_payroll_m(L.w, L.A) == doctest::Approx(before + L.w.you.salary / 1e6));
    CHECK(seat_ask(L.w, 18) > seat_ask(L.w, 6)); // a bigger name costs more
}

TEST_CASE("#16 the warning rule: a review that would fire with no warning gives a final warning; with one, he's fired [slow]")
{
    Lab L;
    L.f.run_until(L.w.year.weekGames.back()); // the last regular-season game
    for (const auto& t : L.w.L.teams) // a club whose seat isn't already being searched
        if (!seat_search_open(L.w, t.id) && L.w.teams.at(t.id).owner.reviewedSeason != L.w.year.season) { L.A = t.id; break; }
    REQUIRE_FALSE(seat_search_open(L.w, L.A));
    OwnerState& o = L.w.teams.at(L.A).owner;
    o.gmSeasons = 5;
    o.spellWarned = false;
    for (auto& g : o.goals) g.kind = "title"; // every goal missed
    o.standing = 0;
    for (auto& [a, v] : o.areas) v = 0; // #15: overall standing is the areas' weighted mean
    L.gm(L.A)->contractEnd = L.w.year.season + 3; // not an expiring deal (that's the contract rule's case)
    const std::string gm = L.gm(L.A)->id;
    owner_review_team(L.w, L.A);
    CHECK(o.finalSeason == L.w.year.season + 1);
    CHECK(o.spellWarned);
    CHECK_FALSE(seat_search_open(L.w, L.A));
    CHECK(seat_holder(L.w, L.A) == gm);
    // next time (the warning came in this spell) the review fires him
    o.reviewedSeason = -1;
    o.standing = 0;
    for (auto& [a, v] : o.areas) v = 0;
    for (auto& g : o.goals) g.kind = "title";
    owner_review_team(L.w, L.A);
    CHECK(seat_search_open(L.w, L.A));
    CHECK(L.w.seatSoak[L.w.year.season]["firings"] == L.w.seatSoak[L.w.year.season]["firingsWarned"]);
    CHECK(tie_score(L.w, "owner:" + L.A, gm) < 0); // the owner remembers
}

TEST_CASE("#16 an AI GM fired: he stays on the books with an interim until the search hires his successor; the owner starts fresh")
{
    Lab L;
    const std::string A = L.A, gm = L.gm(A)->id;
    L.w.teams.at(A).owner.spellWarned = true;
    fire_gm(L.w, A, "test");
    REQUIRE(seat_search_open(L.w, A));
    CHECK(L.gm(A)->id == gm); // still in the seat until the new man joins
    CHECK(L.gm(A)->fired);
    const SeatSearch* s = seat_search_of(L.w, A);
    REQUIRE(s);
    CHECK_FALSE(s->interim.empty());
    L.f.run_until(L.w.today + 14);
    CHECK_FALSE(seat_search_open(L.w, A));
    const Staff* now = L.gm(A);
    REQUIRE(now);
    CHECK(now->id != gm);
    const Staff* old = find_staff(L.w, gm);
    REQUIRE(old);
    CHECK(old->teamId.empty()); // to the pool
    bool fired = false, fresh = false;
    for (const auto& t : L.w.seatTerms) {
        if (t.person == gm && t.team == A) fired = fired || (t.ended == "fired" && !t.endLine.empty());
        if (t.person == now->id && t.team == A && t.to == 0) fresh = true;
    }
    CHECK(fired);
    CHECK(fresh);
    CHECK(L.w.teams.at(A).owner.seasonsKnown == 0);
    CHECK(L.w.teams.at(A).owner.visionDeadline == 0);
    CHECK(L.w.gmPhilosophy.count(now->id));
}

TEST_CASE("#16 you fired: out of work, your club is AI with your number two as interim; the guarantee interviews you and an offer comes within two cycles [slow]")
{
    Lab L;
    start_your_career(L.w, L.A);
    L.w.teams.at(L.A).owner.spellWarned = true;
    fire_gm(L.w, L.A, "test");
    CHECK(L.w.you.team.empty());
    CHECK(L.w.userTeam.empty());
    CHECK(L.w.you.active);
    REQUIRE(L.gm(L.A));
    CHECK(L.gm(L.A)->interimSeat);
    CHECK(seat_search_open(L.w, L.A));
    CHECK(L.w.you.firedSeason == L.w.year.season);
    CHECK(tie_score(L.w, "owner:" + L.A, "you") < 0);
    // resume: fired, with the line
    const Json r = resume_json(L.w, "you");
    REQUIRE(r.at("rows").size() == 1);
    CHECK(r.at("rows")[0].at("ended") == "fired");
    // play the market for up to two league years: you're hired (the guarantee). A seat opens once each regular season
    // ends (an 8-club league can go two cycles without one, and the guarantee needs an opening)
    const int until = L.w.year.nextStart + 400;
    bool interviewed = false;
    std::size_t opened = 0;
    while (L.w.today < until && L.w.you.team.empty()) {
        L.f.advance_day();
        if (opened < 2 && L.w.today == L.w.year.weekGames.back() + 2) {
            const std::string t = L.w.L.teams[1 + opened++].id;
            L.w.teams.at(t).owner.spellWarned = true;
            fire_gm(L.w, t, "test");
        }
        interviewed = interviewed || !L.w.youInterviews.empty();
        L.play_market();
    }
    MESSAGE("hired at " << L.w.you.team << " after " << L.w.you.cyclesOut << " cycles out; interviews " << L.w.youInterviews.size() << ", offers " << L.w.seatOffers.size());
    CHECK(interviewed);
    REQUIRE_FALSE(L.w.you.team.empty());
    CHECK(L.w.you.team != L.A); // not the owner who just fired you
    CHECK(L.w.userTeam == L.w.you.team);
    CHECK(seat_holder(L.w, L.w.you.team) == "you");
    CHECK(L.w.you.salary > 0);
    CHECK(L.w.teams.at(L.w.you.team).owner.seasonsKnown == 0);
}

TEST_CASE("#16 an offer: at most 10 % under your price, never over; your plan answer becomes the vision; Hire my own clears the head coach")
{
    Lab L;
    start_your_career(L.w, L.A);
    L.w.teams.at(L.A).owner.spellWarned = true;
    // B's GM fired too: two openings
    L.w.teams.at(L.B).owner.spellWarned = true;
    fire_gm(L.w, L.B, "test");
    fire_gm(L.w, L.A, "test");
    // a direct offer from B (the guarantee's), with your answers on file
    SeatSearch* s = nullptr;
    for (auto& x : L.w.seatSearches)
        if (x.team == L.B) s = &x;
    REQUIRE(s);
    L.w.you.directDue = true; // the guarantee's direct offer: an unproven you needn't win the search (A fired you: B offers)
    L.f.advance_day(); // searches begin
    REQUIRE(express_interest(L.w, L.B).empty());
    YouInterview* iv = nullptr;
    for (auto& x : L.w.youInterviews)
        if (x.team == L.B) iv = &x;
    if (iv) {
        std::map<std::string, std::string> a;
        for (const auto& q : iv->questions) a[q] = q == "plan" ? "rebuild" : q == "coach" ? "own" : L.w.dir.cached("owner/interviews.json").at("questions")[0].at("replies")[0].at("id").get<std::string>();
        for (const auto& q : iv->questions)
            if (q != "plan" && q != "coach")
                for (const auto& qq : L.w.dir.cached("owner/interviews.json").at("questions"))
                    if (qq.at("id").get<std::string>() == q) a[q] = qq.at("replies")[0].at("id").get<std::string>();
        CHECK(answer_interview(L.w, iv->id, a).empty());
    }
    SeatOffer* of = nullptr;
    for (int d = 0; d < 20 && !of; ++d) {
        for (auto& o : L.w.seatOffers)
            if (o.state == "open") of = &o;
        if (!of) {
            L.f.advance_day();
            L.play_market(false); // answers only: the checks below take the offer
        }
    }
    REQUIRE(of);
    const int id = of->id;
    const long long ask = of->ask;
    CHECK_FALSE(accept_offer(L.w, id, ask + 1000).empty());
    CHECK_FALSE(accept_offer(L.w, id, static_cast<long long>(ask * 0.85)).empty());
    const std::string team = of->team;
    const std::vector<std::string> conds = of->conditions;
    const std::string took = accept_offer(L.w, id, static_cast<long long>(ask * 0.92));
    CHECK_MESSAGE(took.empty(), took);
    CHECK(L.w.you.team == team);
    CHECK(L.w.you.salary == static_cast<long long>(ask * 0.92));
    if (std::count(conds.begin(), conds.end(), "own_coach")) {
        bool hcLeaving = false;
        for (const auto& c : L.w.st.staff) hcLeaving = hcLeaving || (c.teamId == team && c.role == "Head coach" && c.leaving);
        CHECK(hcLeaving);
    }
}

TEST_CASE("#16 interest elsewhere moves the owner's Culture area: asking to apply -6 (pride x1.5)")
{
    Lab L;
    start_your_career(L.w, L.A);
    L.w.teams.at(L.B).owner.spellWarned = true;
    fire_gm(L.w, L.B, "test");
    OwnerState& o = L.w.teams.at(L.A).owner;
    o.areas["culture"] = 60; // #15: interest elsewhere moves the Culture area; overall follows by its weight
    const double before = o.standing;
    const bool pride = o.scales["motive"] <= 8;
    express_interest(L.w, L.B);
    CHECK(o.areas.at("culture") == doctest::Approx(60 - 6.0 * (pride ? 1.5 : 1.0)));
    CHECK(o.standing < before);
    REQUIRE_FALSE(o.lines.empty());
    CHECK(o.lines.back().area == "Culture");
}

TEST_CASE("#16 inherited promises: broken in the new regime's first season they cost half")
{
    Lab L;
    const int madeBefore = L.w.today - 30;
    start_your_career(L.w, L.A);
    CHECK(inherited_promise_scale(L.w, L.A, madeBefore) == doctest::Approx(0.5));
    CHECK(inherited_promise_scale(L.w, L.A, L.w.today + 1) == doctest::Approx(1.0));
    CHECK(inherited_promise_scale(L.w, L.B, madeBefore) == doctest::Approx(1.0)); // an AI GM in his seat from before
}

TEST_CASE("#16 R9 keep him: with a Good tie your coach brings the offer to you; Let him go and he leaves [slow]")
{
    Lab L;
    start_your_career(L.w, L.A);
    Staff* oc = nullptr;
    for (auto& s : L.w.st.staff)
        if (s.teamId == L.A && s.role == "Offensive coordinator") oc = &s;
    REQUIRE(oc);
    const std::string id = oc->id;
    tie_reason(L.w, id, "you", "test", 40, "A test tie");
    L.f.run_until(L.w.year.weekGames.back() + 2); // after the regular season
    oc = find_staff(L.w, id);
    REQUIRE(oc);
    if (oc->teamId != L.A) { MESSAGE("he left before the test could ask"); return; }
    CHECK(keep_him_first(L.w, *oc, L.B, "Head coach", 5000000, 4));
    REQUIRE_FALSE(L.w.keepHim.empty());
    CHECK(keep_him_open(L.w, L.B, "Head coach"));
    const int k = L.w.keepHim.back().id;
    CHECK(answer_keep_him(L.w, k, "let_go").empty());
    const Staff* after = find_staff(L.w, id);
    REQUIRE(after);
    CHECK((after->teamId == L.B || after->pendingTeam == L.B));
    // without a Good tie he just goes (an FYI)
    Staff* dc = nullptr;
    for (auto& s : L.w.st.staff)
        if (s.teamId == L.A && s.role == "Defensive coordinator") dc = &s;
    REQUIRE(dc);
    tie_reason(L.w, dc->id, "you", "test", -40, "A test tie");
    CHECK_FALSE(keep_him_first(L.w, *dc, L.B, "Defensive coordinator", 3000000, 3));
}

TEST_CASE("#16 a season: every club reviewed the day after its last game; resume lines; reputation moves; Executive of the Year; every firing warned [slow]")
{
    Lab L;
    std::map<std::string, int> reviewDay;
    L.f.run_until(L.w.year.nextStart - 1, [&](const World& w) {
        for (const auto& t : w.L.teams)
            if (w.teams.at(t.id).owner.reviewedSeason == w.year.season && !reviewDay.count(t.id)) reviewDay[t.id] = w.today;
    });
    const int season = L.w.year.season;
    CHECK(reviewDay.size() == L.w.L.teams.size());
    for (const auto& [team, day] : reviewDay) {
        bool playoff = false;
        for (const auto& r : L.w.season.standings.teams)
            if (r.teamId == team) playoff = r.seed > 0;
        if (!playoff) CHECK(day == L.w.year.weekGames.back() + 1); // Black Monday
        else CHECK(day >= L.w.year.playoffRounds.front());
    }
    for (const auto& t : L.w.L.teams) {
        bool counted = false;
        for (const auto& s : L.w.seatTerms) counted = counted || (s.team == t.id && s.lastSeason == season);
        CHECK(counted);
    }
    CHECK(L.w.execOfYear.count(season));
    const auto& k = L.w.seatSoak[season];
    MESSAGE("firings " << (k.count("firings") ? k.at("firings") : 0) << ", opened " << (k.count("seatsOpened") ? k.at("seatsOpened") : 0) << ", final warnings "
                       << (k.count("finalWarnings") ? k.at("finalWarnings") : 0));
    CHECK((k.count("firings") ? k.at("firings") : 0) == (k.count("firingsWarned") ? k.at("firingsWarned") : 0));
    // every search done before the combine; every club has a GM
    for (const auto& s : L.w.seatSearches) CHECK(s.stage == 4);
    for (const auto& t : L.w.L.teams) CHECK(L.gm(t.id));
    const Json r = resume_json(L.w, seat_holder(L.w, L.A));
    CHECK_FALSE(r.at("rows").empty());
    CHECK_FALSE(r.at("reputationWord").get<std::string>().empty());
}

TEST_CASE("#16 interview conditions: Your say on big moves (the owner's yes or no); Keep him (firing him in your first season costs standing)")
{
    Lab L;
    start_your_career(L.w, L.A);
    CHECK(owner_big_move(L.w, L.A, "a test").empty()); // no condition: no say
    L.w.you.conditions = {"owner_say", "keep_him"};
    int no = 0;
    for (int k = 0; k < 40; ++k) {
        ++L.w.today;
        no += !owner_big_move(L.w, L.A, "a test").empty();
    }
    CHECK(no > 0);
    CHECK(no < 40);
    OwnerState& o = L.w.teams.at(L.A).owner;
    o.standing = 60;
    std::string hc;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.A && s.role == "Head coach") hc = s.id;
    REQUIRE_FALSE(hc.empty());
    CHECK(fire_staff(L.w, L.A, hc, "a test").empty());
    CHECK(o.standing < 60);
}

TEST_CASE("#16 the soak's proxy: a cycle in which no seat opens doesn't count against the guarantee (group 10 soak)")
{
    auto cycle = [](int seatsLastCycle) {
        Lab L;
        You& y = L.w.you;
        y.active = false;
        y.proxy = true;
        y.proxyFiredCycle = 2027;
        y.proxyCycles = 1; // his second cycle ends now
        y.proxySeatsInCycle = seatsLastCycle;
        y.proxySeatsNext = 0;
        y.directDue = true;
        L.w.userTeam.clear();
        L.w.today = L.w.year.weekGames.back() + 1; // Black Monday: the next cycle starts
        seat_daily(L.w);
        return std::make_pair(y.proxyFiredCycle, L.w.seatSoak[2027]["proxyFailed"]);
    };
    const auto none = cycle(0);
    CHECK(none.first == 2027);   // still looking; the guarantee's offer still due
    CHECK(none.second == 0);
    const auto some = cycle(3);
    CHECK(some.first == -1);     // seats opened and none came to him: the episode failed
    CHECK(some.second == 1);
}
