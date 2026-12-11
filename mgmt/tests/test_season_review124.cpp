// #124 Season in review: the pure pieces (career marks, the upset list, the champion's turning point) and the page
// built from a recorded season (tabs, sections from recorded data only, empty sections left out, the Your team tab and
// its picker, the news headline and the almanac's copy).
#include <doctest/doctest.h>

#include "footballmgmt/analytics.h"
#include "footballmgmt/analytics_types.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/season_review.h"

using namespace fmgmt;

TEST_CASE("season_review124: career marks crossed, the biggest upsets and the longest winning run")
{
    CHECK(marks_crossed(9500, 10400, {5000, 10000, 15000}) == std::vector<double>{10000});
    CHECK(marks_crossed(10000, 10400, {10000}).empty()); // reached last season
    CHECK(marks_crossed(4000, 15000, {5000, 10000, 15000}).size() == 3);

    std::vector<ReviewGame> g = {{"a", "X", "Y", 20, 17, 3, 0.31}, {"b", "X", "Y", 20, 17, 1, 0.12}, {"c", "X", "Y", 20, 17, 2, 0.55},
                                 {"d", "X", "Y", 20, 17, 4, -1},   {"e", "X", "Y", 20, 17, 5, 0.12}, {"f", "X", "Y", 20, 17, 6, 0.38}};
    const auto u = biggest_upsets(g, 0.40, 3);
    REQUIRE(u.size() == 3);
    CHECK(u[0].gameId == "b"); // the lowest chance first; a tie by week
    CHECK(u[1].gameId == "e");
    CHECK(u[2].gameId == "a");
    CHECK(biggest_upsets(g, 0.10, 3).empty()); // nothing under the line; unknown chances never count

    CHECK(longest_win_streak({false, true, true, false, true, true, true, false}) == std::pair<int, int>{3, 4});
    CHECK(longest_win_streak({false, false}) == std::pair<int, int>{0, -1});
}

namespace {

std::string with_group(World& w, const std::string& team, const std::string& group, const std::string& besides = "")
{
    for (const Player* p : w.on_team(team, Status::Roster))
        if (an_group(*p) == group && p->id != besides) return p->id;
    return "";
}
const OJson* find_id(const OJson& list, const std::string& id)
{
    for (const auto& x : list)
        if (x.value("id", "") == id) return &x;
    return nullptr;
}
bool has_player(const OJson& section, const std::string& id)
{
    for (const auto& c : section.at("cards"))
        if (c.value("player", "") == id) return true;
    return false;
}

} // namespace

TEST_CASE("season_review124: the page from a recorded season - tabs, sections, the Your team tab, news and the almanac [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 12401});
    World& w = f.w();
    REQUIRE(w.L.teams.size() >= 4);
    std::vector<std::string> ids;
    for (const auto& t : w.L.teams) ids.push_back(t.id);
    const std::string champ = ids[0], riser = ids[3];
    w.userTeam = champ;
    const int s0 = 3001;

    // two recorded seasons: the riser 4-13 then 12-5; the champion 10-7 both years
    for (int s = s0 - 1; s <= s0; ++s) {
        SeasonResult sr;
        sr.season = s;
        for (std::size_t i = 0; i < ids.size(); ++i) {
            TeamRecord r;
            r.teamId = ids[i];
            r.w = ids[i] == riser ? (s == s0 ? 12 : 4) : 10 - static_cast<int>(i % 3);
            r.l = 17 - r.w;
            r.pf = 300 + 10 * r.w;
            r.pa = 400 - 10 * r.w;
            r.divRank = 1 + static_cast<int>(i % 4);
            r.seed = i < 2 ? static_cast<int>(i) + 1 : 0;
            sr.standings.teams.push_back(r);
        }
        if (s == s0) {
            // the champion: lost week 1, then won four straight; the highest-scoring game 45-42 in week 4
            const int scores[][2] = {{17, 20}, {24, 10}, {31, 14}, {45, 42}, {27, 3}};
            for (int k = 0; k < 5; ++k) {
                GameResult g;
                g.gameId = "G" + std::to_string(k);
                g.week = k + 1;
                g.home = champ;
                g.away = ids[1 + k % 3];
                g.homeScore = scores[k][0];
                g.awayScore = scores[k][1];
                sr.results.push_back(g);
            }
            PlayoffRound rd{"Divisional round", "East", {}};
            rd.games.push_back({"Divisional round", "East", champ, ids[2], 28, 21, false, champ, ""});
            PlayoffRound fin{"Championship", "", {}};
            fin.games.push_back({"Championship", "", champ, ids[1], 24, 23, true, champ, "Neutral Field"});
            sr.bracket.rounds = {rd, fin};
            sr.bracket.champion = champ;
        }
        sr.complete = true;
        w.history.push_back(sr);
    }

    // WAR (#14): a quarterback breaks out on the champion; a defender on the riser; a disappointment on the champion
    const std::string qb = with_group(w, champ, "QB"), lb = with_group(w, riser, "LB"), wr = with_group(w, champ, "WR");
    REQUIRE(!qb.empty());
    REQUIRE(!lb.empty());
    REQUIRE(!wr.empty());
    w.analytics.war[s0 - 1] = {{qb, 0.8f}, {lb, 1.5f}, {wr, 3.0f}};
    w.analytics.war[s0] = {{qb, 5.2f}, {lb, 1.1f}, {wr, 0.6f}};
    for (const auto& [id, team] : std::vector<std::pair<std::string, std::string>>{{qb, champ}, {lb, riser}, {wr, champ}}) {
        AnPlayerSeason a;
        a.team = team;
        at(a.c, PC::games) = 17;
        at(a.c, PC::pass_yards) = id == qb ? 4300.0f : 0.0f;
        at(a.c, PC::pass_td) = id == qb ? 33.0f : 0.0f;
        w.analytics.players[s0][id] = a;
    }
    // the all-league ballot
    w.file(lb).line(s0, riser).allPro = 1;
    // #72 season grades: a steal and a miss on the champion
    DealRecord steal, miss;
    steal.id = 9001;
    steal.team = champ;
    steal.kind = "veteran";
    steal.playerId = qb;
    steal.apy = 2000000;
    steal.seasons[s0] = {"A", 0.9};
    miss.id = 9002;
    miss.team = champ;
    miss.kind = "veteran";
    miss.playerId = wr;
    miss.apy = 20000000;
    miss.seasons[s0] = {"F", -1.1};
    w.deals.push_back(steal);
    w.deals.push_back(miss);
    // #76: a rookie on the riser
    const std::string rookie = with_group(w, riser, "LB", lb);
    REQUIRE(!rookie.empty());
    PickGrade pg;
    pg.year = s0;
    pg.round = 1;
    pg.number = 7;
    pg.team = riser;
    pg.playerId = rookie;
    pg.night.push_back({"media", "B+", "", 0});
    pg.seasons[s0] = 0.012;
    w.pickGrades.push_back(pg);

    const OJson R = season_review_build(w, s0);
    REQUIRE(R.is_object());
    std::vector<std::string> tabIds;
    for (const auto& t : R.at("tabs")) tabIds.push_back(t.at("id").get<std::string>());
    CHECK(tabIds == std::vector<std::string>{"season", "players", "coaches", "records", "farewells", "trends", "predictions"});
    const OJson* season = find_id(R.at("tabs"), "season");
    REQUIRE(season);
    // the champion's story: record, the turning point (4 straight from week 2), the playoff run, the final
    const OJson* story = find_id(season->at("sections"), "champion");
    REQUIRE(story);
    std::string storyText;
    for (const auto& c : story->at("cards")) storyText += c.at("title").get<std::string>() + ": " + c.at("blurb").get<std::string>() + "\n";
    CHECK(storyText.find("The turning point: 4 straight wins from week 2 to week 5, from 0-1") != std::string::npos);
    CHECK(storyText.find("Divisional round: 28-21") != std::string::npos);
    CHECK(storyText.find("The final: ") != std::string::npos);
    CHECK(storyText.find("24") != std::string::npos);
    // the highest-scoring game; no upsets without closing lines (the section is left out)
    const OJson* high = find_id(season->at("sections"), "highest_scoring");
    REQUIRE(high);
    CHECK(high->at("cards")[0].at("blurb").get<std::string>().find("87 points") != std::string::npos);
    CHECK(find_id(season->at("sections"), "upsets") == nullptr);
    // stand-out teams: the riser against last season's pace
    const OJson* teams = find_id(season->at("sections"), "teams");
    REQUIRE(teams);
    CHECK(teams->at("cards")[0].at("team") == riser);
    CHECK(teams->at("cards")[0].at("blurb").get<std::string>().find("last season's pace") != std::string::npos);

    // players: stand-outs by WAR with a defender, the all-league pick, the breakout and the disappointment, the rookie
    const OJson* players = find_id(R.at("tabs"), "players");
    REQUIRE(players);
    const OJson* so = find_id(players->at("sections"), "standouts");
    REQUIRE(so);
    CHECK(has_player(*so, qb));
    CHECK(has_player(*so, lb));
    CHECK(so->at("cards")[0].at("blurb").get<std::string>().find("5.2 WAR; 4,300 passing yards, 33 TD") != std::string::npos);
    REQUIRE(find_id(players->at("sections"), "breakouts"));
    CHECK(has_player(*find_id(players->at("sections"), "breakouts"), qb));
    REQUIRE(find_id(players->at("sections"), "disappointments"));
    CHECK(has_player(*find_id(players->at("sections"), "disappointments"), wr));
    REQUIRE(find_id(players->at("sections"), "rookies"));
    CHECK(find_id(players->at("sections"), "rookies")->at("cards")[0].at("blurb").get<std::string>().find("draft night: the media's B+") != std::string::npos);

    // coaches and front offices: #72's best and worst moves
    const OJson* coaches = find_id(R.at("tabs"), "coaches");
    REQUIRE(coaches);
    REQUIRE(find_id(coaches->at("sections"), "best_moves"));
    CHECK(find_id(coaches->at("sections"), "best_moves")->at("cards")[0].at("deal") == 9001);
    REQUIRE(find_id(coaches->at("sections"), "worst_moves"));
    CHECK(find_id(coaches->at("sections"), "worst_moves")->at("cards")[0].at("deal") == 9002);

    // the Your team tab for every club: the champion's season, moves and its questions
    REQUIRE(R.at("teams").contains(champ));
    const OJson& yt = R.at("teams").at(champ);
    CHECK(find_id(yt.at("sections"), "season"));
    CHECK(find_id(yt.at("sections"), "best_moves"));
    CHECK(find_id(yt.at("sections"), "rookies") == nullptr); // empty: left out
    CHECK(R.at("picker").size() == ids.size());
    bool goty = false;
    for (const auto& n : R.at("notBuilt")) goty = goty || n.get<std::string>().find("game of the year") != std::string::npos;
    CHECK(goty);

    // the day after the awards: stored for the almanac, the headline, the timeline
    const std::size_t news = w.news.size();
    season_review_day(w);
    REQUIRE(w.seasonReviews.count(s0));
    REQUIRE(w.news.size() == news + 1);
    CHECK(w.news.back().kind == "season_review");
    CHECK(w.news.back().tier == "headline");
    CHECK(!league_events(w, -1, "season_review").empty());
    season_review_day(w); // once a season
    CHECK(w.news.size() == news + 1);
    CHECK(season_review_seasons(w) == std::vector<int>{s0});

    // the page: your team first ("Your team"), the picker reads another club's; empty tabs (Predictions) left out
    OJson v = season_review_view(w);
    REQUIRE(v.is_object());
    CHECK(v.at("tabs")[0].at("id") == "your_team");
    CHECK(v.at("tabs")[0].at("title") == "Your team");
    CHECK(v.at("yours") == true);
    for (const auto& t : v.at("tabs")) {
        CHECK(t.at("id") != "predictions");
        CHECK(!t.at("sections").empty());
    }
    v = season_review_view(w, s0, riser);
    CHECK(v.at("team") == riser);
    CHECK(v.at("yours") == false);
    CHECK(v.at("tabs")[0].at("title") == w.L.team(riser).fullName);
    CHECK(season_review_view(w, s0 + 5).is_null());
}
