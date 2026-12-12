#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/consensus.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

// #38 the draft board (proposals/38-draft-board.md): the rolled-gap consensus, the shown top 200, the director's marks,
// reach or steal.

namespace {

// the class's true ranks (draft value)
std::map<std::string, int> true_ranks(const World& w, int year)
{
    std::vector<std::pair<double, std::string>> v;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == year) v.push_back({draft_value(w.pd, p, p.overall, p.potential(w.pd)), p.id});
    std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    std::map<std::string, int> r;
    for (std::size_t i = 0; i < v.size(); ++i) r[v[i].second] = static_cast<int>(i) + 1;
    return r;
}

} // namespace

TEST_CASE("consensus (#38): the rolled gaps - most close, a few way off, never past 200; draft day tighter than August; top talents read closer")
{
    // two classes ahead give enough prospects for the shares
    Franchise f(DataDir(), {"default-32", 2027});
    const World& w = f.w();
    int n = 0, augClose = 0, dayClose = 0, topN = 0, topClose = 0, lowN = 0, lowClose = 0;
    for (int year : {w.upcoming_draft_year(), w.upcoming_draft_year() + 1}) {
        for (const auto& [id, tr] : true_ranks(w, year)) {
            const auto [aug, dd] = consensus_gaps(w, *w.player(id), tr);
            CHECK(std::abs(aug) <= 200);
            CHECK(std::abs(dd) <= 200);
            ++n;
            augClose += std::abs(aug) <= 2;
            dayClose += std::abs(dd) <= 2;
            if (tr <= 10) { ++topN; topClose += std::abs(dd) <= 2; }
            if (tr >= 129) { ++lowN; lowClose += std::abs(dd) <= 2; }
        }
    }
    REQUIRE(n > 300);
    CHECK(dayClose > augClose);                                   // the crowd learns
    CHECK(static_cast<double>(dayClose) / n == doctest::Approx(0.2).epsilon(0.5)); // about the table's 20 % (talent shifts it)
    CHECK(static_cast<double>(topClose) / topN > static_cast<double>(lowClose) / lowN); // x0.4 against x1.1 on the far bands
}

TEST_CASE("consensus (#38): progress steps on the public calendar; the board at any day ranks the whole class once")
{
    Franchise f(DataDir(), {"default-32", 2028});
    const World& w = f.w();
    const int year = w.upcoming_draft_year() + 1; // a class still a year out: its whole path lies ahead
    const PublicCalendar cal = public_calendar(w, year);
    CHECK(cal.august < cal.allStar);
    CHECK(cal.allStar < cal.combine);
    CHECK(cal.combine < cal.proDays);
    CHECK(cal.proDays < cal.draft);
    CHECK(consensus_progress(w, year, cal.august) == doctest::Approx(0.0));
    double last = -1;
    for (int d = cal.august; d <= cal.draft; d += 7) {
        const double p = consensus_progress(w, year, d);
        CHECK(p >= last - 1e-12);
        last = p;
    }
    CHECK(consensus_progress(w, year, cal.combine) > consensus_progress(w, year, cal.allStar));
    CHECK(consensus_progress(w, year, cal.draft) == doctest::Approx(1.0));
    const auto board = consensus_on(w, year, cal.combine);
    std::set<std::string> ids;
    for (std::size_t i = 0; i < board.size(); ++i) {
        CHECK(board[i].rank == static_cast<int>(i) + 1);
        ids.insert(board[i].playerId);
        if (i > 0) CHECK(board[i].value <= board[i - 1].value); // the class's value scale, in public order
    }
    CHECK(ids.size() == board.size());
}

TEST_CASE("consensus (#38): the shown board is the top 200; everyone else Unranked, alphabetical")
{
    Franchise f(DataDir(), {"default-32", 2029});
    const World& w = f.w();
    const auto rows = public_board_view(w);
    int ranked = 0;
    std::string lastName;
    bool sorted = true;
    for (const auto& r : rows) {
        if (r.rank > 0) {
            ++ranked;
            CHECK(r.rank <= 200);
            continue;
        }
        const std::string ln = w.player(r.playerId)->last;
        sorted = sorted && ln >= lastName;
        lastName = ln;
    }
    CHECK(ranked == std::min<int>(200, static_cast<int>(rows.size())));
    CHECK(sorted);
    for (const auto& r : public_board_view(w, "QB")) CHECK(r.group == "QB");
}

TEST_CASE("draft board (#38): tiers, pins and don't-draft marks; reach or steal")
{
    Franchise f(DataDir(), {"default-32", 2030});
    World& w = f.w();
    const std::string team = w.L.teams[3].id;
    const auto rows0 = director_rows(w, team);
    REQUIRE(rows0.size() > 10);
    for (const auto& r : rows0) {
        CHECK(r.tier >= 1);
        CHECK(r.tier <= 9);
    }
    const std::string a = rows0[5].playerId, b = rows0[0].playerId;
    CHECK(pin_prospect(w, team, a, true).empty());
    CHECK(set_dont_draft(w, team, b, true).empty());
    CHECK(set_board_tier(w, team, rows0[2].playerId, 4).empty());
    CHECK_FALSE(set_board_tier(w, team, rows0[2].playerId, 12).empty());
    CHECK_FALSE(pin_prospect(w, team, "nobody", true).empty());
    const auto rows = director_rows(w, team);
    CHECK(rows.front().playerId == a); // pins first
    CHECK(rows.front().pinned);
    for (const auto& r : rows) {
        if (r.playerId == b) { CHECK(r.dontDraft); CHECK(r.tier == 9); }
        if (r.playerId == rows0[2].playerId) CHECK(r.tier == 4);
    }
    CHECK(reach_or_steal(w, 10, 40) == "reach");
    CHECK(reach_or_steal(w, 40, 10) == "steal");
    CHECK(reach_or_steal(w, 20, 22).empty());
    CHECK(reach_or_steal(w, 150, 0) == "Unranked");
    CHECK(reach_or_steal(w, 150, 250) == "Unranked");
    CHECK(tier_of_value(w, 99) == 1);
    CHECK(tier_of_value(w, 0) == 9);
}

TEST_CASE("draft board (#38) [slow]: a league year - refreshes, the soak check, every pick made, a don't-draft flag respected")
{
    Franchise f(DataDir(), {"default-32", 2031});
    World& w = f.w();
    const int year = w.upcoming_draft_year();
    // the team on the clock first flags its own top prospect: its director must not take him
    auto order = draft_order(w, year);
    REQUIRE_FALSE(order.empty());
    f.run_until(w.year.day_of("draft") - 1);
    order = draft_order(w, year);
    const std::string first = order.front()->owner;
    const auto rows = director_rows(w, first);
    REQUIRE_FALSE(rows.empty());
    const std::string flagged = rows.front().playerId;
    CHECK(set_dont_draft(w, first, flagged, true).empty());
    f.run_league_year();
    for (const auto& r : w.draftHistory)
        if (r.year == year && r.team == first) CHECK(r.playerId != flagged);
    int picks = 0;
    for (const auto& pk : w.picks) picks += pk.year == year && !pk.usedOn.empty();
    int total = 0;
    for (const auto& pk : w.picks) total += pk.year == year;
    CHECK(picks == total); // every pick made
    CHECK(w.consensusChecks.count(year));
    // next year's class has refreshes by now (August on)
    CHECK(w.consensusSnaps.count(year + 1));
    if (w.consensusSnaps.count(year + 1) && w.consensusSnaps.at(year + 1).size() >= 2) {
        const auto up = risers_fallers(w, true);
        for (const auto& m : up) CHECK_FALSE(m.reason.empty());
    }
}
