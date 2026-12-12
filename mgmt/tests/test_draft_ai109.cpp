#include <doctest/doctest.h>

#include <algorithm>
#include <set>

#include "footballmgmt/draft.h"
#include "footballmgmt/draft_ai.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

// #109 AI draft logic and mock drafts (proposals/109-ai-draft-logic.md).

namespace {

struct DraftYear109 {
    Franchise f{DataDir(), {"default-32", 2109}};
    int year = 0;
    DraftYear109()
    {
        year = f.w().upcoming_draft_year();
        f.run_league_year();
    }
};
DraftYear109& drafted()
{
    static DraftYear109 y;
    return y;
}

} // namespace

TEST_CASE("draft AI (#109): slots - the one-starter positions by name, everyone else by group")
{
    Franchise f(DataDir(), {"stage4-8", 109});
    const World& w = f.w();
    for (const char* s : {"QB", "C", "TE", "K", "P", "LS"}) CHECK(one_starter_slot(w, s));
    for (const char* s : {"WR", "CB", "OL", "DL", "Edge", "LB", "S"}) CHECK_FALSE(one_starter_slot(w, s));
    Player p;
    p.group = "OL";
    p.position = "C";
    CHECK(slot_key(p) == "C");
    p.position = "LT";
    CHECK(slot_key(p) == "OL");
    p.group = "ST";
    p.position = "K";
    CHECK(slot_key(p) == "K");
}

TEST_CASE("draft AI (#109): the score's parts add up; need is capped at a tier; a settled position only in rounds 1-3")
{
    Franchise f(DataDir(), {"default-32", 1091});
    const World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const auto board = team_board(w, team);
    REQUIRE_FALSE(board.empty());
    for (std::size_t i = 0; i < board.size() && i < 60; ++i) {
        const ScoreParts s = pick_score(w, team, board[i]);
        CHECK(s.total == doctest::Approx(s.board + s.lean + s.need + s.scarcity - s.settled - s.picked - s.character - s.smallSchool + s.cliff + s.age));
        CHECK(s.need <= 3.0 + 1e-9); // ai.json needCap (placeholder #109)
        CHECK(s.settled >= 0);
        CHECK_FALSE(s.reason.empty());
        const Player* p = w.player(board[i].playerId);
        CHECK(settled_minus(w, team, *p, 4) == 0.0);
    }
}

TEST_CASE("draft AI (#109) [slow]: a draft - every AI pick has a reason, needs before the draft, the report, mocks graded")
{
    auto& d = drafted();
    const World& w = d.f.w();
    int n = 0;
    for (const auto& r : w.draftHistory)
        if (r.year == d.year) {
            ++n;
            CHECK_FALSE(r.reason.empty());
        }
    CHECK(n >= 7 * 32);
    REQUIRE(w.draftPre.count(d.year));
    CHECK(w.draftPre.at(d.year).size() == w.L.teams.size());
    REQUIRE(w.draftReports.count(d.year));
    const Json& rep = w.draftReports.at(d.year);
    CHECK(rep.at("needHitPct").get<double>() >= 0);
    CHECK(rep.at("needHitPct").get<double>() <= 100);
    CHECK(rep.at("doubledTeamsPct").get<double>() <= 100);
    CHECK(rep.at("picks").get<int>() == n);
    CHECK(rep.contains("mixPer32"));
    CHECK(rep.contains("oddPicks"));
    // QBs onto a young starter or a recent high pick in rounds 1-2: the big minus keeps it rare (a check, not a cap)
    CHECK(rep.at("qbOntoSettled").get<int>() <= 3);
    // the post-draft page: every need before the draft is filled or left
    for (const auto& t : w.L.teams) {
        const PostDraftPage pg = post_draft_page(w, t.id, d.year);
        CHECK(pg.needsFilled.size() + pg.needsLeft.size() == pg.needsBefore.size());
    }
    // the next class: mocks from October on, three outlets, 32 picks each, no player twice
    const auto& next = w.mocks.count(d.year + 1) ? w.mocks.at(d.year + 1) : std::vector<MockDraft>{};
    REQUIRE_FALSE(next.empty());
    std::set<std::string> outlets;
    for (const auto& m : next) {
        outlets.insert(m.outlet);
        std::set<std::string> ids;
        for (const auto& p : m.picks) ids.insert(p.playerId);
        CHECK(ids.size() == m.picks.size());
        CHECK(m.picks.size() == 32u);
    }
    CHECK(outlets.size() == 3u);
    // this class's mocks (made before the draft) were graded on draft day
    if (w.mocks.count(d.year))
        for (const auto& m : w.mocks.at(d.year)) {
            CHECK(m.right >= 0);
            CHECK(m.exact <= m.right);
        }
}

TEST_CASE("draft AI (#109): a mock is the score on public information - same day, same outlet, same mock; outlets differ")
{
    Franchise f(DataDir(), {"default-32", 1092});
    const World& w = f.w();
    const MockDraft a = run_mock(w, "analyst", "test"), b = run_mock(w, "analyst", "test"), c = run_mock(w, "network", "test");
    REQUIRE(a.picks.size() == 32u);
    for (std::size_t i = 0; i < a.picks.size(); ++i) CHECK(a.picks[i].playerId == b.picks[i].playerId);
    int same = 0;
    for (std::size_t i = 0; i < a.picks.size() && i < c.picks.size(); ++i) same += a.picks[i].playerId == c.picks[i].playerId;
    CHECK(same < 32);
    CHECK(run_mock(w, "nobody", "test").picks.empty());
}
