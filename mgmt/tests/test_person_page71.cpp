// #71 one person page (group 8 M4; proposals/71-one-person-page.md, approved 2026-11-26): one page for everyone
// (the shared header, four shared tabs, job tabs from his current jobs), the fog (your own people numbers, everyone
// else words), your tie in #5's words, two jobs at once, retired people keep the shared tabs, a quick card for all.
#include <doctest/doctest.h>
#include <cctype>

#include <set>

#include "footballmgmt/escalation.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/tendencies.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 7171}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    const Player* player_on(const std::string& team) const
    {
        for (const auto& p : w.st.players)
            if (p.teamId == team && p.status == Status::Roster) return &p;
        return nullptr;
    }
    const Staff* staff_on(const std::string& team, const std::string& role) const
    {
        for (const auto& s : w.st.staff)
            if (s.teamId == team && s.role == role) return &s;
        return nullptr;
    }
};

std::vector<std::string> tab_ids(const OJson& page)
{
    std::vector<std::string> v;
    for (const auto& t : page.at("tabs")) v.push_back(t.at("id").get<std::string>());
    return v;
}

void check_shape(const OJson& page)
{
    REQUIRE_FALSE(page.empty());
    const OJson& h = page.at("header");
    for (const char* k : {"id", "kind", "name", "team", "roleLine", "tie", "flags", "actions"}) CHECK_MESSAGE(h.contains(k), k);
    const auto tabs = tab_ids(page);
    REQUIRE(tabs.size() >= 4);
    CHECK(tabs[0] == "profile");
    CHECK(tabs[1] == "personality");
    CHECK(tabs[2] == "career");
    CHECK(tabs[3] == "reports");
    CHECK(std::set<std::string>(tabs.begin(), tabs.end()).size() == tabs.size()); // no tab twice
}

} // namespace

TEST_CASE("#71 one page for everyone: the shared header and tabs, then job tabs by current job")
{
    Lab L;
    const Player* p = L.player_on(L.A);
    const Staff* hc = L.staff_on(L.A, "Head coach");
    const Staff* gm = L.staff_on(L.A, "General manager");
    REQUIRE(p);
    REQUIRE(hc);
    REQUIRE(gm);
    REQUIRE_FALSE(L.w.agents.empty());
    start_your_career(L.w, L.A);
    struct Case { std::string id, kind; std::vector<std::string> jobTabs; };
    const std::vector<Case> cases = {
        {p->id, "player", {"development", "stats", "contract"}},
        {hc->id, "staff", {"duties", "staff_development"}},
        {gm->id, "staff", {"philosophy", "deals", "resume"}},
        {L.w.agents.front().id, "agent", {"clients"}},
        {"owner:" + L.A, "owner", {"standing"}},
        {"you", "you", {"philosophy", "deals", "resume", "job_market"}}};
    for (const auto& c : cases) {
        CAPTURE(c.id);
        CHECK(person_kind(L.w, c.id) == c.kind);
        const OJson page = person_page(L.w, c.id, L.A);
        check_shape(page);
        const auto tabs = tab_ids(page);
        for (const auto& t : c.jobTabs) CHECK_MESSAGE(std::count(tabs.begin(), tabs.end(), t), t);
        const OJson card = quick_card(L.w, c.id, L.A);
        CHECK(card.at("open") == c.id);
        CHECK(card.at("lines").size() <= 6);
        CHECK_FALSE(card.at("name").get<std::string>().empty());
    }
    CHECK(person_kind(L.w, "nobody") == "");
    CHECK(person_page(L.w, "nobody", L.A).empty());
    CHECK(person_kind(L.w, "owner:ZZZ") == "");
}

TEST_CASE("#71 the fog: your own people show numbers, everyone else words; your owner's standing only for you")
{
    Lab L;
    const Player* mine = L.player_on(L.A);
    const Player* theirs = L.player_on(L.B);
    REQUIRE(mine);
    REQUIRE(theirs);
    const OJson g1 = person_page(L.w, mine->id, L.A).at("header").at("grade");
    // #25 (Rob 2026-12-12): your own players by their season band in numbers ("72-78"), one number once exact
    if (g1.at("overall").is_number()) CHECK(g1.at("exact") == true);
    else {
        REQUIRE(g1.at("overall").is_string());
        const std::string band = g1.at("overall").get<std::string>();
        CHECK(g1.at("exact") == false);
        CHECK(band.find('-') != std::string::npos);
        CHECK(std::isdigit(static_cast<unsigned char>(band.front())));
        CHECK(std::isdigit(static_cast<unsigned char>(band.back())));
    }
    const OJson g2 = person_page(L.w, theirs->id, L.A).at("header").at("grade");
    CHECK(g2.at("exact") == false);
    CHECK(g2.at("overall").is_string()); // a letter range ("B to A-")
    // staff: a number and a salary for yours; a word and no salary for theirs
    const Staff* myOc = L.staff_on(L.A, "Offensive coordinator");
    const Staff* theirOc = L.staff_on(L.B, "Offensive coordinator");
    REQUIRE(myOc);
    REQUIRE(theirOc);
    const OJson h1 = person_page(L.w, myOc->id, L.A).at("header");
    const OJson h2 = person_page(L.w, theirOc->id, L.A).at("header");
    CHECK(h1.at("grade").contains("fit"));
    CHECK(h1.at("contract").contains("salaryM"));
    CHECK(h2.at("grade").contains("verdict"));
    CHECK_FALSE(h2.at("contract").contains("salaryM"));
    const OJson prof = person_page(L.w, theirOc->id, L.A).at("tabs")[0].at("body").at("ratings");
    for (const auto& [group, rs] : prof.items())
        for (const auto& [label, v] : rs.items()) CHECK(v.is_string());
    const OJson mprof = person_page(L.w, myOc->id, L.A).at("tabs")[0].at("body").at("ratings");
    for (const auto& [group, rs] : mprof.items())
        for (const auto& [label, v] : rs.items()) CHECK(v.is_number());
    // morale shows only for your own people
    CHECK(person_page(L.w, myOc->id, L.A).at("tabs")[1].at("body").contains("morale"));
    CHECK_FALSE(person_page(L.w, theirOc->id, L.A).at("tabs")[1].at("body").contains("morale"));
    // the owner: standing and goals for your own club's owner, nothing for another's
    auto standing = [&](const std::string& owner) {
        const OJson page = person_page(L.w, owner, L.A);
        for (const auto& t : page.at("tabs"))
            if (t.at("id") == "standing") return t.at("body");
        return OJson();
    };
    CHECK(standing("owner:" + L.A).contains("standing"));
    CHECK_FALSE(standing("owner:" + L.B).contains("standing"));
    // relationships: another club's player shows only his ties with your people; memories once each
    for (const auto& p : L.w.st.players) {
        if (p.teamId != L.B || p.status != Status::Roster) continue;
        const OJson page = person_page(L.w, p.id, L.A);
        for (const auto& t : page.at("tabs")[1].at("body").at("relationships")) {
            const std::string o = t.at("other").get<std::string>();
            const Player* op = L.w.player(o);
            const Staff* os = find_staff(L.w, o);
            CHECK_MESSAGE((o == decision_maker(L.w, L.A) || (op && op->teamId == L.A) || (os && os->teamId == L.A)), std::string(p.id + " shows " + o));
            std::set<std::string> m;
            for (const auto& x : t.at("memories")) CHECK(m.insert(x.get<std::string>()).second);
        }
    }
}

TEST_CASE("#71 your tie in #5's words: None until you've dealt, then the word with its memories")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    REQUIRE(p);
    const std::string dm = decision_maker(L.w, L.A);
    bool fresh = !L.w.ties.count(p->id + "|" + dm) && !L.w.ties.count(dm + "|" + p->id) && !L.w.ties.count(p->id + "|" + person_team(L.A));
    if (fresh) CHECK(person_page(L.w, p->id, L.A).at("header").at("tie").at("word") == "None");
    tie_reason(L.w, p->id, dm, "test", 40, "Signed him as a rookie", {}, 3);
    const OJson tie = person_page(L.w, p->id, L.A).at("header").at("tie");
    CHECK(tie.at("word") == tie_word(L.w, tie_score(L.w, p->id, dm)));
    CHECK(tie.at("word") != "None");
    bool memory = false;
    for (const auto& r : tie.at("reasons")) memory = memory || r == "Signed him as a rookie";
    CHECK(memory);
    static const std::set<std::string> words = {"Hostile", "Wary", "Neutral", "Good", "Close", "None"};
    CHECK(words.count(tie.at("word").get<std::string>()));
}

TEST_CASE("#71 two jobs at once: a head coach who calls plays; a director acting as interim GM shows the GM tabs too")
{
    Lab L;
    // the play-calling head coach (if any club has one)
    bool found = false;
    for (const auto& t : L.w.L.teams) {
        const Staff* hc = L.staff_on(t.id, "Head coach");
        if (!hc) continue;
        const Staff* off = play_caller(L.w, t.id, true);
        const Staff* def = play_caller(L.w, t.id, false);
        if ((off && off->id == hc->id) || (def && def->id == hc->id)) {
            const auto jobs = person_jobs(L.w, hc->id);
            CHECK(jobs.size() == 2);
            CHECK(std::count(jobs.begin(), jobs.end(), "coach") == 2);
            const auto tabs = person_tabs(L.w, hc->id);
            CHECK(std::count(tabs.begin(), tabs.end(), "duties") == 1);
            found = true;
            break;
        }
    }
    MESSAGE("a play-calling head coach found: " << found);
    // the interim: fire B's GM; its director runs the club until the hire
    L.w.teams.at(L.B).owner.spellWarned = true;
    fire_gm(L.w, L.B, "test");
    const SeatSearch* s = seat_search_of(L.w, L.B);
    REQUIRE(s);
    if (!s->interim.empty() && find_staff(L.w, s->interim) && find_staff(L.w, s->interim)->role != "General manager") {
        const auto jobs = person_jobs(L.w, s->interim);
        CHECK(std::count(jobs.begin(), jobs.end(), "gm") == 1);
        const auto tabs = person_tabs(L.w, s->interim);
        CHECK(std::count(tabs.begin(), tabs.end(), "philosophy") == 1);
        CHECK(std::count(tabs.begin(), tabs.end(), "assignments") == 1);
    }
}

TEST_CASE("#71 a quick card for every person; the page of every kind builds")
{
    Lab L;
    start_your_career(L.w, L.A);
    const auto ids = people_ids(L.w);
    CHECK(ids.size() > L.w.st.players.size());
    std::set<std::string> kinds;
    for (const auto& id : ids) {
        const OJson c = quick_card(L.w, id, L.A);
        REQUIRE_MESSAGE(!c.empty(), id);
        CHECK(c.at("lines").size() <= 6);
        kinds.insert(c.at("kind").get<std::string>());
    }
    for (const char* k : {"player", "staff", "agent", "owner", "you"}) CHECK_MESSAGE(kinds.count(k), k);
}

TEST_CASE("#71 retired people keep their page: the shared tabs only, their career and season lines [slow]")
{
    Lab L;
    std::set<std::string> before;
    for (const auto& p : L.w.st.players) before.insert(p.id);
    L.f.run_until(L.w.year.nextStart + 1); // the league year: retirements
    REQUIRE_FALSE(L.w.retiredPeople.empty());
    int players = 0, withSeasons = 0;
    for (const auto& r : L.w.retiredPeople) {
        CAPTURE(r.id);
        CHECK(person_kind(L.w, r.id) == "retired");
        CHECK(person_jobs(L.w, r.id).empty());
        const auto tabs = person_tabs(L.w, r.id);
        // the shared four; a former head of football also keeps his Legacy tab (#100: AI GMs get it when they retire)
        const bool exec = std::any_of(L.w.seatTerms.begin(), L.w.seatTerms.end(), [&](const SeatTerm& t) { return t.person == r.id; });
        CHECK(tabs.size() == (exec ? 5u : 4u));
        const OJson page = person_page(L.w, r.id, L.A);
        check_shape(page);
        CHECK(page.at("header").at("team") == "Retired");
        if (r.kind == "player") {
            ++players;
            if (!page.at("tabs")[2].at("body").at("seasons").empty()) ++withSeasons;
        }
        CHECK_FALSE(quick_card(L.w, r.id, L.A).empty());
    }
    MESSAGE("retired: " << L.w.retiredPeople.size() << " (players " << players << ", with season lines " << withSeasons << ")");
    CHECK(players > 0);
    // a former player who went into coaching is staff, not retired, with his playing years on his timeline
    for (const auto& s : L.w.st.staff)
        if (s.seasonsPlayed > 0 && before.count(s.id)) {
            CHECK(person_kind(L.w, s.id) == "staff");
            CHECK_FALSE(retired_person(L.w, s.id));
            bool played = false;
            const OJson page = person_page(L.w, s.id, L.A);
            for (const auto& j : page.at("tabs")[2].at("body").at("timeline")) played = played || j.at("role").get<std::string>().rfind("Player", 0) == 0;
            CHECK(played);
        }
}

TEST_CASE("#71 your player's unrest shows on his page (audit F10: it checked words pressure_word never says)")
{
    Lab L;
    const Player* cp = L.player_on(L.A);
    REQUIRE(cp);
    Player* p = L.w.player(cp->id);
    for (int i = 0; i < 8; ++i) add_mood_reason(L.w, p->id, "promise_broken", "test");
    const std::string pw = pressure_word(L.w, L.A, *p);
    REQUIRE(pw != "Settled");
    bool shown = false;
    const OJson page = person_page(L.w, p->id, L.A);
    for (const auto& f : page.at("header").at("flags")) shown = shown || f.get<std::string>() == "Unrest: " + pw;
    CHECK_MESSAGE(shown, pw << " / " << page.at("header").at("flags").dump());
}

TEST_CASE("#71 the morale Why reads the coaches' estimate: a guarded player's small bad news stays hidden (audit F11)")
{
    Lab L;
    Player* p = L.w.player(L.player_on(L.A)->id);
    REQUIRE(p);
    p->personality[static_cast<std::size_t>(L.w.pd.trait("professionalism"))] = 20; // guarded
    L.w.files[p->id].mood.clear();
    add_mood_reason(L.w, p->id, "promise_broken", "F11 small", 0.25); // -2: under the 3 a guarded player hides
    add_mood_reason(L.w, p->id, "promise_broken", "F11 big", 1.0);    // -8: shows
    std::set<std::string> causes;
    const OJson page = person_page(L.w, p->id, L.A);
    for (const auto& tab : page.at("tabs"))
        if (tab.at("body").contains("moraleWhy"))
            for (const auto& x : tab.at("body").at("moraleWhy")) causes.insert(x.at("cause").get<std::string>());
    CHECK(causes.count("F11 big") == 1);
    CHECK(causes.count("F11 small") == 0);
}
