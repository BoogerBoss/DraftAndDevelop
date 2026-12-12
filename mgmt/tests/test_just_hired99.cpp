// #99 a "just hired" start and #100 your legacy page (group 13b; proposals/99-just-hired-and-legacy.md, approved
// 2026-12-01). #99: out of work on Black Monday, 3+ openings, 2+ interviews, a guaranteed offer from the weakest
// opening that holds, the question when you decline your last offer. #100: the Legacy tab (Career so far, final when
// you retire), its sections, the verdict, the all-time table, the send-off, and AI GMs' tab.
#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/hall_of_fame.h"
#include "footballmgmt/legacy.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 9999}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    int season = w.year.season;
    int count_kind(const std::string& k) const
    {
        int n = 0;
        for (const auto& t : w.log) n += t.kind == k;
        return n;
    }
    void answer_interviews()
    {
        for (const auto& iv : w.youInterviews)
            if (!iv.done && w.today <= iv.deadline) {
                std::map<std::string, std::string> a;
                for (const auto& q : iv.questions)
                    for (const auto& qq : w.dir.cached("owner/interviews.json").at("questions"))
                        if (qq.at("id").get<std::string>() == q) a[q] = qq.at("replies")[0].at("id").get<std::string>();
                answer_interview(w, iv.id, a);
            }
    }
};

} // namespace

TEST_CASE("#99 just hired [slow]: out of work on Black Monday with 3+ openings; 2+ interviews; the weakest opening's offer holds; declining the last asks first")
{
    Lab L;
    start_just_hired(L.w, "Rob Test");
    CHECK(L.w.you.active);
    CHECK(L.w.you.team.empty());
    CHECK(L.w.userTeam.empty());
    CHECK(reputation_word(L.w, L.w.you.reputation) == "Unproven");
    CHECK(just_hired_cycle(L.w));
    CHECK(L.count_kind("you_just_hired") == 1);
    const int bm = just_hired_black_monday(L.w);
    REQUIRE(bm > L.w.today);
    L.f.run_until(bm + 1); // the save opens on Black Monday's news
    int open = 0;
    for (const auto& s : L.w.seatSearches) open += s.stage < 4 && s.season == L.season;
    CHECK(open >= 3);
    CHECK(L.w.seatSoak[L.season]["jhOpenings"] >= 3);
    CHECK_FALSE(L.w.you.guaranteeTeam.empty());
    // the first cycle: answer every interview, take nothing, until the guaranteed offer is out
    const int until = L.w.year.day_of("combine");
    while (L.w.today < until && L.w.you.guaranteeOffer < 0) {
        L.answer_interviews();
        L.f.advance_day();
    }
    L.answer_interviews();
    int interviews = 0;
    for (const auto& iv : L.w.youInterviews) interviews += iv.stage == 1 && iv.day >= bm;
    MESSAGE("openings " << open << ", interviews " << interviews << ", offers " << L.w.seatOffers.size() << ", guaranteed " << L.w.you.guaranteeTeam);
    CHECK(interviews >= 2);
    REQUIRE(L.w.you.guaranteeOffer >= 0);
    const SeatOffer* g = nullptr;
    for (const auto& o : L.w.seatOffers)
        if (o.id == L.w.you.guaranteeOffer) g = &o;
    REQUIRE(g);
    CHECK(g->state == "open");
    CHECK(g->team == L.w.you.guaranteeTeam);
    CHECK(g->deadline >= L.w.today + 5); // it holds
    CHECK(L.w.seatSoak[L.season]["jhOffered"] == 1);
    // decline every other offer, then the guaranteed one: the game asks first (sit out a season, or take it)
    const int gid = g->id;
    const std::string gteam = g->team;
    for (const auto& o : std::vector<SeatOffer>(L.w.seatOffers))
        if (o.state == "open" && o.id != gid) CHECK(decline_offer(L.w, o.id).empty());
    CHECK_FALSE(decline_offer(L.w, gid).empty());
    CHECK_FALSE(just_hired_question(L.w).empty());
    for (const auto& o : L.w.seatOffers)
        if (o.id == gid) CHECK(o.state == "open");
    // take it: hired, newly in the seat
    CHECK(accept_offer(L.w, gid).empty());
    CHECK(L.w.you.team == gteam);
    CHECK(L.w.userTeam == gteam);
    CHECK(seat_holder(L.w, gteam) == "you");
    CHECK_FALSE(just_hired_cycle(L.w));
    CHECK(just_hired_question(L.w).empty());
    const Json r = resume_json(L.w, "you");
    REQUIRE(r.at("rows").size() == 1);
    CHECK(r.at("rows")[0].at("team") == gteam);
}

TEST_CASE("#99 just hired [slow]: sitting out instead turns the guaranteed offer down and stops looking")
{
    Lab L;
    start_just_hired(L.w);
    L.f.run_until(just_hired_black_monday(L.w) + 1);
    const int until = L.w.year.day_of("combine");
    while (L.w.today < until && L.w.you.guaranteeOffer < 0) L.f.advance_day(); // no answers: no-shows
    REQUIRE(L.w.you.guaranteeOffer >= 0);
    const int gid = L.w.you.guaranteeOffer;
    for (const auto& o : std::vector<SeatOffer>(L.w.seatOffers))
        if (o.state == "open" && o.id != gid) decline_offer(L.w, o.id);
    CHECK_FALSE(decline_offer(L.w, gid).empty());
    CHECK(sit_out(L.w, true).empty());
    for (const auto& o : L.w.seatOffers)
        if (o.id == gid) CHECK(o.state == "declined");
    CHECK_FALSE(L.w.you.seeking);
    CHECK(L.w.you.team.empty());
    // no second guarantee this cycle
    const std::size_t offers = L.w.seatOffers.size();
    for (int k = 0; k < 10; ++k) L.f.advance_day();
    int open = 0;
    for (std::size_t i = offers; i < L.w.seatOffers.size(); ++i) open += L.w.seatOffers[i].state == "open";
    CHECK(open == 0);
}

TEST_CASE("#100 the Legacy tab: Career so far while you work, final when you retire; its sections; the send-off")
{
    Lab L;
    start_your_career(L.w, L.A, "Rob Test");
    // a career's worth of seasons on your seat row
    for (auto& t : L.w.seatTerms)
        if (t.person == "you") {
            t.seasons = 8;
            t.wins = 80;
            t.losses = 56;
            t.trips = 5;
            t.playoffWins = 4;
            t.titles = 0;
            t.shares = {0.5, 0.6, 0.6, 0.55, 0.6, 0.65, 0.6, 0.5};
            t.baseShare = 0.45;
        }
    L.w.you.earningsByTeam[L.A] = 12.5;
    L.w.you.earningsM = 12.5;
    const auto tabs = person_tabs(L.w, "you");
    CHECK(std::count(tabs.begin(), tabs.end(), "legacy") == 1);
    OJson p = legacy_json(L.w, "you");
    CHECK(p.at("title") == "Career so far");
    CHECK_FALSE(p.at("final").get<bool>());
    for (const char* k : {"header", "numbers", "timeline", "jobs", "deals", "drafts", "trees", "earnings", "rank", "hallOfFame"}) CHECK_MESSAGE(p.contains(k), k);
    CHECK(p.at("header").at("name") == "Rob Test");
    CHECK(p.at("header").at("reputation") == "Unproven");
    CHECK(p.at("header").at("verdict") == "a builder who never won the big one");
    CHECK(p.at("header").at("difficulty").is_null()); // #51 not built
    CHECK(p.at("numbers").at("wins").get<int>() == 80);
    CHECK(p.at("earnings").at("totalM").get<double>() == doctest::Approx(12.5));
    CHECK(p.at("earnings").at("byClub").size() == 1);
    // the all-time table: every executive in the save, you among them
    const OJson table = executive_table(L.w);
    CHECK(table.size() >= L.w.L.teams.size());
    bool youIn = false;
    for (const auto& row : table) youIn = youIn || row.at("person") == "you";
    CHECK(youIn);
    CHECK(p.at("rank").at("of").get<int>() == static_cast<int>(table.size()));
    CHECK(p.at("rank").at("ranks").contains("wins"));
    CHECK(p.at("hallOfFame").at("status") == "still working");
    // retire: the news, the send-off from your last owner, the page final
    CHECK(retire_you(L.w).empty());
    CHECK(L.count_kind("you_send_off") == 1);
    CHECK_FALSE(L.w.you.sendOff.empty());
    CHECK(L.w.you.sendOff.front().find("owner") != std::string::npos);
    p = legacy_json(L.w, "you");
    CHECK(p.at("title") == "Legacy");
    CHECK(p.at("final").get<bool>());
    CHECK(p.at("sendOff").size() == L.w.you.sendOff.size());
    CHECK(p.at("hallOfFame").at("status") == "not yet eligible");
    CHECK(p.at("hallOfFame").at("eligibleFrom").get<int>() == L.season + 5);
}

TEST_CASE("#100 the verdict: the first rule that fits (a dynasty, a title, never the big one, a losing record)")
{
    Lab L;
    auto term = [&](const std::string& id, int seasons, int wins, int losses, int trips, int titles) {
        SeatTerm t;
        t.person = id;
        t.team = L.B;
        t.from = L.season - seasons;
        t.to = L.season - 1;
        t.seasons = seasons;
        t.wins = wins;
        t.losses = losses;
        t.trips = trips;
        t.titles = titles;
        L.w.seatTerms.push_back(t);
    };
    term("V1", 12, 120, 84, 8, 2);
    term("V2", 10, 100, 70, 6, 1);
    term("V3", 9, 85, 68, 5, 0);
    term("V4", 6, 40, 62, 0, 0);
    term("V5", 2, 15, 19, 0, 0);
    CHECK(legacy_verdict(L.w, "V1") == "a dynasty builder");
    CHECK(legacy_verdict(L.w, "V2") == "the one who brought the title home");
    CHECK(legacy_verdict(L.w, "V3") == "a builder who never won the big one");
    CHECK(legacy_verdict(L.w, "V4") == "never found the formula");
    CHECK(legacy_verdict(L.w, "V5") == "gone before the work could show");
}

TEST_CASE("#100 AI GMs: the same Legacy tab (one person page), in the seat and after")
{
    Lab L;
    const Staff* gm = nullptr;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.B && s.role == "General manager") gm = &s;
    REQUIRE(gm);
    const std::string id = gm->id;
    const auto tabs = person_tabs(L.w, id);
    CHECK(std::count(tabs.begin(), tabs.end(), "legacy") == 1);
    const OJson page = person_page(L.w, id, L.A);
    bool found = false;
    for (const auto& t : page.at("tabs"))
        if (t.at("id") == "legacy") {
            found = true;
            CHECK(t.at("title") == "Legacy");
            CHECK(t.at("body").at("title") == "Career so far");
            CHECK(t.at("body").at("header").at("name") == gm->name());
        }
    CHECK(found);
    CHECK_FALSE(has_legacy(L.w, L.w.st.players.front().id));
    CHECK(legacy_json(L.w, L.w.st.players.front().id).empty());
}
