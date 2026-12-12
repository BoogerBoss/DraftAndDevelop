#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/franchise.h"
#include "footballmgmt/scout_review.h"
#include "footballmgmt/staff_career.h"

using namespace fmgmt;

// #111 scouting staff review (proposals/111-scouting-staff-review.md).

namespace {

std::vector<std::string> scouts_of(const World& w, const std::string& team, const std::string& role)
{
    std::vector<std::string> out;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) out.push_back(s.id);
    return out;
}

// n settled college reads for a scout, `hits` of them true within a step
void reads(World& w, const std::string& team, const std::string& scout, int n, int hits)
{
    for (int i = 0; i < n; ++i) {
        ScoutRead r;
        r.year = 2020;
        r.team = team;
        r.scoutId = scout;
        r.playerId = "p" + std::to_string(i);
        r.group = i % 2 ? "WR" : "CB";
        r.settled = true;
        r.hit = i < hits;
        r.round = 3;
        r.became = r.hit ? 3 : 6;
        r.miss = r.became - r.round;
        w.scoutReads.push_back(r);
    }
}

} // namespace

TEST_CASE("scout review (#111): the table - hit rates, a league percentile, too early under 15 reads; the record moves pay")
{
    Franchise f(DataDir(), {"default-32", 111});
    World& w = f.w();
    const std::string team = w.L.teams[0].id, other = w.L.teams[1].id;
    const auto mine = scouts_of(w, team, "College scout"), theirs = scouts_of(w, other, "College scout");
    REQUIRE(mine.size() >= 2);
    REQUIRE_FALSE(theirs.empty());
    reads(w, team, mine[0], 20, 18);
    reads(w, team, mine[1], 20, 4);
    reads(w, other, theirs[0], 20, 10);
    const auto rows = scout_review_table(w, team);
    const ScoutRow *sharp = nullptr, *poor = nullptr, *fresh = nullptr;
    for (const auto& r : rows) {
        if (r.scoutId == mine[0]) sharp = &r;
        if (r.scoutId == mine[1]) poor = &r;
        if (r.settled == 0) fresh = &r;
    }
    REQUIRE(sharp);
    REQUIRE(poor);
    CHECK(sharp->hitRate == doctest::Approx(0.9));
    CHECK_FALSE(sharp->tooEarly);
    CHECK(sharp->percentile > poor->percentile);
    CHECK(sharp->byGroup.size() == 2u);
    if (fresh) { CHECK(fresh->tooEarly); CHECK(fresh->percentile == -1); }
    const Staff* s0 = find_staff(w, mine[0]);
    const Staff* s1 = find_staff(w, mine[1]);
    CHECK(scout_pay_factor(w, *s0) > 1.0);
    CHECK(scout_pay_factor(w, *s1) < 1.0);
    CHECK(market_value(w, *s0, s0->role) > 0);
}

TEST_CASE("scout review (#111): season end - your review opens with the director's advice; AI clubs act; you answer")
{
    Franchise f(DataDir(), {"default-32", 1111});
    World& w = f.w();
    const std::string team = w.L.teams[2].id;
    w.userTeam = team;
    const auto mine = scouts_of(w, team, "College scout");
    REQUIRE(mine.size() >= 2);
    reads(w, team, mine[0], 20, 19);
    reads(w, team, mine[1], 20, 2);
    // a poor and a sharp scout on every AI club, so some poor ones go (by odds, through each director's own read)
    for (const auto& t : w.L.teams)
        if (t.id != team) {
            const auto s = scouts_of(w, t.id, "College scout");
            if (!s.empty()) reads(w, t.id, s.front(), 20, 0);
            if (s.size() > 1) reads(w, t.id, s[1], 20, 19);
        }
    scout_review_season_end(w);
    const ScoutReview* rev = open_scout_review(w, team);
    REQUIRE(rev);
    CHECK(rev->season == w.year.season);
    CHECK(w.scoutReviewStats.count(w.year.season));
    CHECK(w.scoutReviewStats.at(w.year.season).at("letGo").get<int>() >= 1);
    // nothing happens to yours without you
    CHECK(find_staff(w, mine[1])->teamId == team);
    CHECK_FALSE(answer_scout_review(w, team, mine[0], "promote").empty());
    CHECK(answer_scout_review(w, team, mine[0], "extend").empty());
    CHECK(answer_scout_review(w, team, mine[0], "to_pro").empty());
    CHECK(find_staff(w, mine[0])->role == "Pro scout");
    CHECK(accept_scout_review(w, team).empty());
    CHECK(open_scout_review(w, team) == nullptr);
    CHECK_FALSE(accept_scout_review(w, team).empty());
    CHECK_FALSE(scout_market_line(w, mine[0]).empty());
}

TEST_CASE("scout review (#111): a pro scout's read when his club looks at a pro")
{
    Franchise f(DataDir(), {"default-32", 1112});
    World& w = f.w();
    const std::string team = w.L.teams[4].id;
    REQUIRE_FALSE(scouts_of(w, team, "Pro scout").empty());
    const Player* pro = nullptr;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster && p.teamId != team) { pro = &p; break; }
    REQUIRE(pro);
    const std::size_t before = w.scoutReads.size();
    record_pro_read(w, team, *pro);
    REQUIRE(w.scoutReads.size() == before + 1);
    const ScoutRead& r = w.scoutReads.back();
    CHECK(r.kind == "pro");
    CHECK(r.expected > 0);
    CHECK(r.value > 0);
}
