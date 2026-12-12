#pragma once

// #124 Season in review (docs/design/proposals/124-season-in-review.md, approved 2026-12-02; rulebook 71; data
// league/season_review.json). Nothing new is simulated: a tabbed page read from what the season already recorded
// (results, the bracket, #14's WAR and EPA, #72's season grades, #76's pick grades, the all-league ballot, #126's
// closing lines and futures, #18's scheme seasons and State of the League report, #123's eras, #119's vote, the
// retirements). Never a true rating; every blurb is built from the card's own facts.
//   - Built the day after the awards (year.json "season_review") and kept for the almanac's season page
//     (World::seasonReviews); a news headline (#118's Results and awards group) links to it; the session stops there.
//   - Eight tabs, Your team first with a team picker: Your team, The season, Players, Coaches and front offices,
//     Records and milestones, Farewells, Trends, Predictions. A section with nothing notable is left out, and so is a
//     tab with no sections.
//   - Sections whose source isn't built are left out and listed in the page's "notBuilt" (#55's bylines, beat writers
//     and preseason picks; the game of the year needs every game's win-probability swing stored).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- pure pieces (exposed for tests)

// The career marks a total crossed this season: every mark m in `marks` with before < m <= after.
std::vector<double> marks_crossed(double before, double after, const std::vector<double>& marks);

// One finished game as the upset list reads it: the winner's pre-game win chance (-1 unknown).
struct ReviewGame {
    std::string gameId, winner, loser;
    int winnerScore = 0, loserScore = 0, week = 0;
    double winnerChance = -1;
};
// The biggest upsets: the lowest pre-game win chance that won, below `under`, at most n (lowest first; ties by week).
std::vector<ReviewGame> biggest_upsets(std::vector<ReviewGame> games, double under, int n);

// A team's longest run of straight wins in its games (in order, true = a win): {length, first index}; {0, -1} none.
std::pair<int, int> longest_win_streak(const std::vector<bool>& wins);

// ---- the review

// Builds a finished season's review from the recorded data (season = a season in World::history). Every team's Your
// team tab is under "teams"; the league tabs under "tabs".
OJson season_review_build(const World& w, int season);
// The "season_review" day (franchise.cpp, the day after the awards): builds the finished season's review, stores it
// (World::seasonReviews) and puts its headline in the news and on the league timeline (kind "season_review").
void season_review_day(World& w);

// The page for a season (0 = the latest review) as `team` reads it ("" = your team, else the first): the team picker,
// the Your team tab for `team` first, then the league tabs. The Farewells tab is read again from the record, so the
// retirements announced at the new league year join it on the almanac's page. Null when there is no review.
OJson season_review_view(const World& w, int season = 0, const std::string& team = "");
// The seasons with a review (the almanac's season pages), oldest first.
std::vector<int> season_review_seasons(const World& w);

} // namespace fmgmt
