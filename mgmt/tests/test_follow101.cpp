// #101 follow anyone and #102 compare staff (proposals/101-small-extras.md, approved 2026-12-01): the bell on players,
// staff and teams; alerts read public records only ("no alert fires for something that wasn't public"); a follow
// counts from its day; reminders; the shortlist setting; a team's direction in the media's read; compare takes two
// people of the same kind, fogged as their pages are.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/fa_pool.h"
#include "footballmgmt/follow.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/staff_career.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 10101}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    Lab() { w.userTeam = A; }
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
    std::vector<FollowAlert> scan()
    {
        const std::size_t from = w.follow.alerts.size();
        follow_scan(w);
        return std::vector<FollowAlert>(w.follow.alerts.begin() + static_cast<long>(from), w.follow.alerts.end());
    }
};

} // namespace

TEST_CASE("#101 follow: players, staff and teams can be followed; nothing else")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    const Staff* hc = L.staff_on(L.B, "Head coach");
    REQUIRE(p);
    REQUIRE(hc);
    CHECK(follow_kind(L.w, p->id) == "player");
    CHECK(follow_kind(L.w, hc->id) == "staff");
    CHECK(follow_kind(L.w, L.B) == "team");
    CHECK(follow_kind(L.w, "nobody") == "");
    CHECK(follow(L.w, p->id).empty());
    CHECK(follow(L.w, p->id).empty()); // twice is fine, one entry
    CHECK(L.w.follow.entries.size() == 1);
    CHECK_FALSE(follow(L.w, "nobody").empty());
    CHECK(is_following(L.w, p->id));
    CHECK(unfollow(L.w, p->id).empty());
    CHECK_FALSE(is_following(L.w, p->id));
    CHECK_FALSE(unfollow(L.w, p->id).empty());
}

TEST_CASE("#101 a followed player's public moves alert; private records never do")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    REQUIRE(p);
    follow(L.w, p->id);
    L.scan(); // catch up
    L.w.log_tx(L.B, "release", p->id);
    auto a = L.scan();
    REQUIRE(a.size() == 1);
    CHECK(a[0].kind == "released");
    CHECK(a[0].playerId == p->id);
    // private records about him: a promise, a mentor flag, a raise request - nothing
    L.w.log_tx(L.B, "promise", p->id, "a starting role");
    L.w.log_tx(L.B, "mentor_flag", p->id);
    L.w.log_tx(L.B, "expiring_decision", p->id, "let walk");
    CHECK(L.scan().empty());
    // every alert the log raised came from a public kind
    for (const auto& x : L.w.follow.alerts) CHECK(x.kind != "");
    CHECK(public_kind(L.w, "release"));
    CHECK_FALSE(public_kind(L.w, "promise"));
    CHECK_FALSE(public_kind(L.w, "staff_raise_request"));
}

TEST_CASE("#101 a followed coach: available, new job, retires; a private request stays private")
{
    Lab L;
    const Staff* oc = L.staff_on(L.B, "Offensive coordinator");
    REQUIRE(oc);
    follow(L.w, oc->id);
    L.scan();
    L.w.log_tx(L.B, "staff_raise_request", oc->id, "a raise");
    L.w.log_tx(L.B, "staff_promise", oc->id, "play_calling");
    CHECK(L.scan().empty());
    L.w.log_tx(L.B, "staff_fired", oc->id, "Offensive coordinator: results");
    L.w.log_tx(L.A, "staff_hired", oc->id, "Head coach (search)");
    L.w.log_tx("", "staff_retired", oc->id);
    auto a = L.scan();
    REQUIRE(a.size() == 3);
    CHECK(a[0].kind == "available");
    CHECK(a[1].kind == "new_job");
    CHECK(a[2].kind == "retired");
}

TEST_CASE("#101 a follow counts from its day; unfollowed, nothing")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    REQUIRE(p);
    L.w.log_tx(L.B, "release", p->id); // the day before the follow
    L.w.today += 1;
    follow(L.w, p->id);
    CHECK(L.scan().empty());
    unfollow(L.w, p->id);
    L.w.log_tx(L.B, "sign", p->id);
    CHECK(L.scan().empty());
}

TEST_CASE("#101 a followed team: trades, a new head coach, its direction in the media's read")
{
    Lab L;
    follow(L.w, L.B);
    L.scan();
    L.w.log_tx(L.A, "trade", "", "player trade with " + L.B, L.B); // B on the other side
    const Staff* hc = L.staff_on(L.A, "Head coach");
    REQUIRE(hc);
    L.w.log_tx(L.B, "staff_hired", hc->id, "Head coach (search)");
    L.w.log_tx(L.B, "staff_raise_request", hc->id); // private
    auto a = L.scan();
    REQUIRE(a.size() == 2);
    CHECK(a[0].kind == "trade");
    CHECK(a[0].subject == L.B);
    CHECK(a[1].kind == "new_head_coach");
    // the media's read changes: an alert; the same read again: none
    L.w.follow.directionRead[L.B] = "retool";
    L.w.teams.at(L.B).directionRead = "rebuild";
    auto d = L.scan();
    REQUIRE(d.size() == 1);
    CHECK(d[0].kind == "direction");
    CHECK(L.scan().empty());
}

TEST_CASE("#101 remind me in X days; the shortlist setting")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    const Player* q = nullptr;
    for (const auto& x : L.w.st.players)
        if (x.teamId == L.B && x.status == Status::Roster && x.id != p->id) q = &x;
    REQUIRE(p);
    REQUIRE(q);
    CHECK_FALSE(follow_remind(L.w, p->id, 0).empty());
    CHECK(follow_remind(L.w, p->id, 7).empty());
    CHECK(is_following(L.w, p->id));
    CHECK(L.scan().empty());
    L.w.today += 7;
    auto r = L.scan();
    REQUIRE(r.size() == 1);
    CHECK(r[0].kind == "remind");
    CHECK(L.scan().empty()); // once
    // shortlists: not followed, on your list, the setting on
    Shortlist& list = new_shortlist(L.w, L.A, "watch");
    shortlist_add(L.w, list.id, q->id);
    L.w.log_tx(L.B, "release", q->id);
    CHECK(L.scan().empty()); // setting off
    follow_shortlists(L.w, true);
    L.w.log_tx(L.B, "sign", q->id);
    auto s = L.scan();
    REQUIRE(s.size() == 1);
    CHECK(s[0].shortlist);
    CHECK(followed_people(L.w).count(q->id) == 1);
}

TEST_CASE("#101 rumours and news reach a follower; a rumour is public with its word")
{
    Lab L;
    const Player* p = L.player_on(L.B);
    REQUIRE(p);
    follow(L.w, p->id);
    L.scan();
    Rumour x;
    x.day = L.w.today;
    x.team = L.B;
    x.playerId = p->id;
    x.kind = "shopping";
    x.text = "shopping him: likely";
    L.w.rumours.push_back(x);
    NewsItem n{L.w.today, L.B, "post", p->id, "a post"};
    L.w.news.push_back(n);
    auto a = L.scan();
    REQUIRE(a.size() == 2);
    std::set<std::string> kinds;
    for (const auto& y : a) kinds.insert(y.kind);
    CHECK(kinds.count("trade_block") == 1);
    CHECK(kinds.count("news") == 1);
    CHECK(L.scan().empty()); // told once
}

TEST_CASE("#102 compare: two of a kind, fogged as their pages; different kinds can't")
{
    Lab L;
    const Staff* mine = L.staff_on(L.A, "Head coach");
    const Staff* theirs = L.staff_on(L.B, "Head coach");
    const Staff* scout = L.staff_on(L.B, "College scout");
    REQUIRE(mine);
    REQUIRE(theirs);
    REQUIRE(scout);
    CHECK(compare_kind(L.w, "Head coach") == "coach");
    CHECK(compare_kind(L.w, "Offensive coordinator") == "coach");
    CHECK(compare_kind(L.w, "College scout") == "scout");
    CHECK(compare_kind(L.w, "General manager") == "executive");
    const OJson bad = compare_staff(L.w, mine->id, scout->id, L.A);
    CHECK(bad.contains("error"));
    CHECK(compare_staff(L.w, mine->id, mine->id, L.A).contains("error"));
    const OJson c = compare_staff(L.w, mine->id, theirs->id, L.A);
    REQUIRE_FALSE(c.contains("error"));
    CHECK(c.at("kind") == "coach");
    int ratings = 0;
    for (const auto& r : c.at("rows")) {
        const std::string better = r.at("better").get<std::string>();
        CHECK((better.empty() || better == "a" || better == "b"));
        if (r.at("section") == "Ratings") {
            ++ratings;
            CHECK(r.at("a").is_number()); // your own coach: numbers
            CHECK(r.at("b").is_string()); // theirs: words
        }
    }
    CHECK(ratings > 0);
    // two coaches of different jobs are the same kind
    const Staff* dc = L.staff_on(L.B, "Defensive coordinator");
    REQUIRE(dc);
    CHECK_FALSE(compare_staff(L.w, mine->id, dc->id, L.A).contains("error"));
}
