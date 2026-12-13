// M6 "The long game" (roadmap 2026-12-12): the League History screen (League > History, records and almanac): season by
// season, the record book, the Hall of Fame, the clubs' histories and the set history, read from what the league
// recorded. History is public: no rating pills. The honours (Pro Bowl, All-League) read the sim's stats once it plays.

#include <doctest/doctest.h>

#include <algorithm>
#include <string>

#include "footballmgmt/almanac.h"
#include "footballmgmt/analytics.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

int rows_in(const ui::Page& p)
{
    int n = 0;
    for (const auto& b : p.blocks) n += static_cast<int>(b.rows.size());
    return n;
}

bool any_rating(const ui::Page& p)
{
    for (const auto& b : p.blocks)
        for (const auto& r : b.rows)
            for (const auto& c : r)
                if (c.rating) return true;
    return false;
}

ui::Page history(const GameSession& s, const std::string& tab, ui::PageArgs a = {})
{
    a["tab"] = tab;
    return ui::page(s, "League", "History", a);
}

const char* const kTabs[] = {"Season by season", "Record book", "Hall of Fame", "Clubs", "Set history"};

} // namespace

TEST_CASE("M6: League > History is a page in both windows; before a season it shows the set history and the hall's seeded classes")
{
    CHECK(ui::page_built("League", "History"));
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 6606;
    o.simGames = false;
    GameSession s(o);
    for (const char* t : kTabs) {
        const ui::Page p = history(s, t);
        CHECK(p.built);
        CHECK(!p.blocks.empty());
        CHECK_FALSE(any_rating(p)); // history is public: no ratings, fogged or true
    }
    CHECK(rows_in(history(s, "Set history")) >= static_cast<int>(s.w().L.teams.size()));
    CHECK(rows_in(history(s, "Hall of Fame")) > 0); // the set history's classes (#119 Q6)
    CHECK(almanac_seasons(s.w()).empty());
}

TEST_CASE("M6: two sim seasons - the almanac's champions, honours from the sim's stats, the record book from its counts, every tab filled [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 6607;
    GameSession s(o);
    for (int k = 0; k < 2; ++k) s.fast_forward(s.w().year.nextStart);
    const World& w = s.w();
    const auto seasons = almanac_seasons(w);
    REQUIRE(seasons.size() == 2);
    for (const auto& x : seasons) {
        CHECK(!x.champion.empty());
        CHECK(!x.runnerUp.empty());
        CHECK(x.review);
        CHECK(!x.allLeague.empty());
        // the honours read the sim's real stats: every All-League pick played that season in the sim
        for (const auto& id : x.allLeague) {
            const auto ss = w.analytics.players.find(x.season);
            REQUIRE(ss != w.analytics.players.end());
            const auto it = ss->second.find(id);
            CHECK(it != ss->second.end());
            if (it != ss->second.end()) CHECK(at(it->second.c, PC::games) > 0);
        }
    }
    // each finished season's best games were folded the day of its review (the logs go a league year later)
    CHECK(w.gameMarksThrough == seasons.front().season);
    CHECK(!w.gameMarks.empty());
    // the record book is the sim's counts: the season record is the largest season count; the game record is at least
    // the largest game still logged (the oldest season's logs are pruned; its best games live on in gameMarks)
    const auto& stats = almanac_stats();
    for (std::size_t k = 0; k < stats.size(); ++k) {
        double season = 0, game = 0;
        for (const auto& [y, m] : w.analytics.players)
            for (const auto& [id, ps] : m) {
                season = std::max(season, static_cast<double>(ps.c[static_cast<std::size_t>(stats[k].count)]));
                for (const auto& g : ps.log) game = std::max(game, static_cast<double>(g.c[static_cast<std::size_t>(stats[k].count)]));
            }
        const auto sm = almanac_player_marks(w, "season", static_cast<int>(k), "", 1);
        const auto gm = almanac_player_marks(w, "game", static_cast<int>(k), "", 1);
        CHECK((sm.empty() ? 0.0 : sm.front().value) == doctest::Approx(season));
        CHECK((gm.empty() ? 0.0 : gm.front().value) >= game);
        double marked = 0;
        for (const auto& g : w.gameMarks)
            if (g.stat == stats[k].name) marked = std::max(marked, g.value);
        CHECK((gm.empty() ? 0.0 : gm.front().value) == doctest::Approx(std::max(game, marked)));
    }
    // every tab has rows, a season's page opens with its review, a club's history lists its seasons; no ratings anywhere
    for (const char* t : kTabs) {
        const ui::Page p = history(s, t);
        CHECK(rows_in(p) > 0);
        CHECK_FALSE(any_rating(p));
    }
    const ui::Page one = history(s, "Season by season", {{"season", std::to_string(seasons.front().season)}});
    CHECK(rows_in(one) > 0);
    bool review = false;
    for (const auto& b : one.blocks) review = review || b.title == "The season in review";
    CHECK(review);
    const auto club = almanac_team_seasons(w, s.team());
    CHECK(club.size() == 2);
    for (const char* scope : {"game", "season", "career"}) {
        CHECK(!almanac_team_marks(w, scope, "").empty());
        CHECK(rows_in(history(s, "Record book", {{"scope", scope}})) > 0);
        CHECK(rows_in(history(s, "Record book", {{"scope", scope}, {"who", "clubs"}})) > 0);
    }
}
