// #118 news filters (proposals/118-news-filters.md, approved 2026-12-01): ten groups covering every news kind the
// league pushes (and every rumour kind), new kinds placed by name, Following, remembered filters with Reset, headline
// muting that never mutes your own team, and one search over news, transactions and history.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/follow.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/news_filters.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 11818}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    Lab() { w.userTeam = A; }
    void news(const std::string& team, const std::string& kind, const std::string& text, const std::string& tier = "feed", const std::string& player = "")
    {
        NewsItem n{w.today, team, kind, player, text};
        n.tier = tier;
        w.news.push_back(n);
    }
};

} // namespace

TEST_CASE("#118 ten groups; every news kind the league pushes sits in a listed group")
{
    Lab L;
    const auto groups = news_groups(L.w);
    CHECK(groups.size() == 10);
    std::set<std::string> ids, listed;
    for (const auto& g : groups) {
        ids.insert(g.id);
        for (const auto& k : g.kinds) {
            CHECK_MESSAGE(listed.insert(k).second, k); // one group a kind
        }
    }
    CHECK(ids.count("voices") == 1);
    // the kinds pushed into World::news across mgmt/src (2026-12-11) and the transaction kinds the feed reports
    // (story.json news.kinds), plus #65's agency kinds, #107's benchings, #124's season review and the trade-talks and staff-interview rumours
    const std::vector<std::string> pushed = {"analytics", "hot_take", "brand", "budget", "draft_riser", "draft_faller", "deal_grade", "deal_turned",
                                             "draft_grades", "redraft", "facility", "community", "fans", "schedule", "odds", "post", "brawl",
                                             "spring", "stadium", "relocation", "story", "rollup", "agent_switch", "agency_move", "discipline_bench",
                                             "season_review", "rumour:trade_talks", "rumour:staff_interview"};
    for (const auto& k : pushed) CHECK_MESSAGE(listed.count(k) == 1, k);
    for (const auto& [k, v] : L.w.storyData.at("news").at("kinds").items()) CHECK_MESSAGE(listed.count(k) == 1, k);
    // rumours with their topic
    CHECK(news_group_of(L.w, "rumour:shopping") == "trades");
    CHECK(news_group_of(L.w, "rumour:cut_candidate") == "cuts");
    CHECK(news_group_of(L.w, "rumour:cryptic_post") == "voices");
    // Voices: posts, fans, community
    for (const char* k : {"post", "fans", "community"}) CHECK(news_group_of(L.w, k) == "voices");
    // a kind not listed yet lands by its name, else the fallback: never lost
    CHECK(news_group_of(L.w, "hof_something_new") == "results");
    CHECK(news_group_of(L.w, "staff_new_kind") == "staff");
    CHECK(ids.count(news_group_of(L.w, "zz_unheard_of")) == 1);
}

TEST_CASE("#118 filters: group, team, Following; remembered; Reset")
{
    Lab L;
    L.news(L.B, "post", "a post");
    L.news(L.B, "budget", "a budget story");
    L.news(L.A, "injury", "a hurt player");
    NewsPrefs p;
    p.groups = {"voices"};
    CHECK(set_news_prefs(L.w, p).empty());
    auto rows = news_feed(L.w, L.w.newsPrefs, 50);
    REQUIRE_FALSE(rows.empty());
    for (const auto& r : rows) CHECK(r.group == "voices");
    p.groups = {"nonsense"};
    CHECK_FALSE(set_news_prefs(L.w, p).empty());
    CHECK(L.w.newsPrefs.groups.count("voices") == 1); // a bad set changes nothing
    // Following: only the followed club's items
    NewsPrefs f;
    f.following = true;
    CHECK(news_feed(L.w, f, 50).empty());
    follow(L.w, L.B);
    rows = news_feed(L.w, f, 50);
    REQUIRE_FALSE(rows.empty());
    for (const auto& r : rows) CHECK(r.team == L.B);
    // Reset keeps the muting
    L.w.newsPrefs.muted = {"business"};
    reset_news_filters(L.w);
    CHECK(L.w.newsPrefs.groups.empty());
    CHECK(L.w.newsPrefs.muted.count("business") == 1);
}

TEST_CASE("#118 muting keeps groups out of the headline spots, never your own team's news")
{
    Lab L;
    L.news(L.B, "budget", "their budget", "headline");
    L.news(L.A, "budget", "our budget", "headline");
    L.news(L.B, "champion", "they won", "headline");
    CHECK(set_headline_mute(L.w, {"business"}).empty());
    const auto h = headline_news(L.w, L.w.newsPrefs, L.w.today - 7, 20);
    bool ours = false, theirs = false;
    for (const auto& r : h) {
        ours = ours || r.headline == "our budget";
        theirs = theirs || r.headline == "their budget";
    }
    CHECK(ours);
    CHECK_FALSE(theirs);
    // the feed still has it
    bool inFeed = false;
    for (const auto& r : news_feed(L.w, L.w.newsPrefs, 50)) inFeed = inFeed || r.headline == "their budget";
    CHECK(inFeed);
}

TEST_CASE("#118 search: people, teams, news, grouped")
{
    Lab L;
    const Player& p = L.w.st.players.front();
    L.news(L.B, "post", "Zyxwv says hello");
    const auto byName = news_search(L.w, p.last, L.A);
    bool person = false;
    for (const auto& h : byName) person = person || (h.group == "people" && h.id == p.id);
    CHECK(person);
    const auto byTeam = news_search(L.w, L.w.L.team(L.B).name, L.A);
    bool team = false;
    for (const auto& h : byTeam) team = team || (h.group == "teams" && h.id == L.B);
    CHECK(team);
    const auto byNews = news_search(L.w, "zyxwv", L.A);
    REQUIRE_FALSE(byNews.empty());
    CHECK(byNews.front().group == "news");
    CHECK(news_search(L.w, "z", L.A).empty()); // too short
}
