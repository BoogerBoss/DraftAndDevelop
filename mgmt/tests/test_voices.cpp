// #56 players' posts, #121 the fans' voice, #122 community work (group 13): a post is the public face of something that
// happened, with small effects through existing channels; the Q6 social media line; fan lines only on a notable mood
// move; Monday talk radio; players' community work, the club programme, goodwill and the Community club identity.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/business.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/news.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/relations.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    std::string team;
    Lab()
    {
        f.run_until(w.year.weekGames[1] - 3);
        team = w.L.teams[0].id;
        w.social.logCursor = w.log.size(); // the run's transactions are read; each test logs its own
    }
    void set_trait(Player& p, const char* k, int v) { p.personality[static_cast<std::size_t>(w.pd.trait(k))] = v; }
    Player* top_profile()
    {
        Player* best = nullptr;
        for (Player* p : w.on_team(team, Status::Roster))
            if (!best || public_profile(w, *p) > public_profile(w, *best)) best = p;
        return best;
    }
};

std::string level(const World& w, const std::string& id) { return morale_level(w, id).value("id", std::string("")); }

} // namespace

TEST_CASE("#56 a post's tone comes from his morale: content posts positive, unhappy and high-media posts cryptic (a #63 hint)")
{
    Lab L;
    Player* p = L.w.on_team(L.team, Status::Roster)[3];
    L.set_trait(*p, "media", 18);
    PostSpec s{p->id, L.team, "benched", "a benching"};
    s.force = true;
    // a happy player stays quiet after a benching; make him unhappy and he goes cryptic
    for (int i = 0; i < 6; ++i) add_mood_reason(L.w, p->id, "promise_broken", "test");
    REQUIRE((level(L.w, p->id) == "unhappy" || level(L.w, p->id) == "checked_out"));
    const std::size_t rumours = L.w.rumours.size();
    const Post* post = make_post(L.w, s);
    REQUIRE(post != nullptr);
    CHECK(post->tone == "cryptic");
    CHECK(post->cause == "a benching");
    CHECK_FALSE(post->text.empty());
    REQUIRE(L.w.rumours.size() == rumours + 1); // cryptic_post always leaks: it is already public
    CHECK(L.w.rumours.back().source == "player");
    CHECK(L.w.social.soak["neg_untraced"] == 0);
    // the same man after a signing: no words for a cryptic signing (negative neither), so he stays quiet
    PostSpec t{p->id, L.team, "signed", "sign"};
    t.force = true;
    CHECK(make_post(L.w, t) == nullptr);
}

TEST_CASE("#56 a #6 public break is the post: a headline, #6's effects only (no hint, no fan nudge)")
{
    Lab L;
    Player* p = L.w.on_team(L.team, Status::Roster)[5];
    const std::size_t rumours = L.w.rumours.size(), news = L.w.news.size();
    const double fanMoves = L.w.social.soak["post_fan_abs"];
    L.w.log_tx(L.team, "break_major", p->id, "speaks out");
    L.w.log_tx(L.team, "break_minor", p->id, "sulks at practice"); // a private form: no post
    posts_daily(L.w);
    std::vector<const Post*> mine;
    for (const Post* x : player_posts(L.w, p->id))
        if (x->trigger == "break") mine.push_back(x);
    REQUIRE(mine.size() == 1);
    CHECK(mine.front()->trigger == "break");
    CHECK(mine.front()->tone == "negative");
    CHECK(mine.front()->major);
    CHECK(mine.front()->cause == "speaks out");
    CHECK(L.w.rumours.size() == rumours);
    CHECK(L.w.social.soak["post_fan_abs"] == fanMoves);
    REQUIRE(L.w.news.size() > news);
    CHECK(L.w.news.back().kind == "post");
    CHECK(L.w.news.back().tier == "headline");
}

TEST_CASE("#56 Q6 the social media line: set before the season; Locked down makes a post against the team an infraction and chafes")
{
    Lab L; // in season
    CHECK(social_line(L.w, L.team) == "careful");
    CHECK_FALSE(set_social_line(L.w, L.team, "locked").empty()); // announced at camp: not mid-season
    CHECK_FALSE(set_social_line(L.w, L.team, "loud").empty());
    L.w.social.line[L.team] = "locked";
    Player* p = L.w.on_team(L.team, Status::Roster)[4];
    L.set_trait(*p, "media", 18);
    PostSpec s{p->id, L.team, "benched", "a benching"};
    s.force = true;
    s.tone = "cryptic";
    REQUIRE(make_post(L.w, s) != nullptr);
    bool fined = false;
    for (auto it = L.w.log.rbegin(); it != L.w.log.rend() && it->day == L.w.today; ++it)
        fined = fined || (it->kind == "conduct_fine" && it->playerId == p->id && it->detail.rfind("social_media", 0) == 0);
    CHECK(fined);
    CHECK(L.w.social.soak["infractions"] == 1);
    // the fine itself is internal: the daily scan doesn't turn it into a complaint post (no loop)
    const std::size_t posts = L.w.social.posts.size();
    L.set_trait(*p, "ego", 20);
    posts_daily(L.w);
    CHECK(L.w.social.posts.size() == posts);
    // a high-media player chafes under Locked down (a standing reason)
    posts_week(L.w, L.team);
    bool chafes = false;
    for (const auto& m : L.w.files.at(p->id).mood) chafes = chafes || m.kind == "social_line_locked";
    CHECK(chafes);
}

TEST_CASE("#56 praise is a small Good reason on the praised man's tie; a star's post nudges fan confidence")
{
    Lab L;
    auto roster = L.w.on_team(L.team, Status::Roster);
    Player* a = roster[6];
    Player* b = roster[7];
    const double before = tie_score(L.w, b->id, a->id);
    PostSpec s{a->id, L.team, "friend_moved", "a friend traded", b->id};
    s.force = true;
    s.tone = "positive";
    const Post* post = make_post(L.w, s);
    REQUIRE(post != nullptr);
    CHECK(post->text.find(b->name()) != std::string::npos); // the {friend} line names him
    CHECK(tie_score(L.w, b->id, a->id) > before);
    // a star (public profile 8+) moves the fans a little, through MG32's fan confidence
    Player* star = L.top_profile();
    if (!star || public_profile(L.w, *star) < 8) return;
    const double conf = fan_confidence(L.w, L.team);
    PostSpec t{star->id, L.team, "award", "pro_bowl"};
    t.force = true;
    t.tone = "positive";
    REQUIRE(make_post(L.w, t) != nullptr);
    CHECK(fan_confidence(L.w, L.team) > conf);
    CHECK(fan_confidence(L.w, L.team) - conf < 1.0); // small
}

TEST_CASE("#56 a teammate's move: his friends on the old team say goodbye")
{
    Lab L;
    auto roster = L.w.on_team(L.team, Status::Roster);
    Player* moved = roster[8];
    Player* pal = roster[9];
    L.set_trait(*pal, "media", 20);
    tie_reason(L.w, moved->id, pal->id, "test", 60, "test");
    tie_reason(L.w, pal->id, moved->id, "test", 60, "test");
    // log the cut (the post reads the log; the move itself is not needed for the post), a day at a time until the odds
    // (friend_moved x his media) come up
    int farewells = 0;
    for (int day = 0; day < 40 && farewells == 0; ++day) {
        ++L.w.today;
        L.w.log_tx(L.team, "release", moved->id, "released");
        posts_daily(L.w);
        for (const Post* p : player_posts(L.w, pal->id)) farewells += p->trigger == "friend_moved" && p->about == moved->id;
    }
    CHECK(farewells >= 1);
}

TEST_CASE("#121 a fan type speaks only when its mood moves notably, naming the cause; talk radio gives 3-5 calls, loudest first")
{
    Lab L;
    BusinessState& b = L.w.teams.at(L.team).business;
    REQUIRE_FALSE(b.sat.empty());
    fans_voice_week(L.w, L.team); // sets the baselines
    const std::size_t lines = L.w.social.fanLines.size();
    for (auto& [k, v] : b.sat) L.w.social.fanBase[L.team][k] = v; // quiet: nothing moved
    fans_voice_week(L.w, L.team);
    CHECK(L.w.social.fanLines.size() == lines);
    // the hardcore fans' mood moves 6 points up: one line, a positive cause
    b.sat["hardcore"] = std::min(100.0, L.w.social.fanBase[L.team]["hardcore"] + 6.0);
    L.w.social.fanBase[L.team]["hardcore"] = b.sat["hardcore"] - 6.0;
    fans_voice_week(L.w, L.team);
    REQUIRE(L.w.social.fanLines.size() == lines + 1);
    const FanLine& f = L.w.social.fanLines.back();
    CHECK(f.type == "hardcore");
    CHECK(f.moved == doctest::Approx(6.0));
    CHECK((f.cause == "results_up" || f.cause == "big_signing" || f.cause == "winning_streak"));
    CHECK_FALSE(f.text.empty());
    CHECK(L.w.social.fanBase[L.team]["hardcore"] == doctest::Approx(b.sat["hardcore"]));
    CHECK(L.w.social.soak["fan_lines_untraced"] == 0);
    // talk radio
    b.sat["family"] = 15; // the loudest by far
    const RadioShow show = talk_radio(L.w, L.team);
    CHECK(show.calls.size() >= 3);
    CHECK(show.calls.size() <= 5);
    REQUIRE_FALSE(show.calls.empty());
    CHECK(show.calls.front().first == "family");
    CHECK(show.day == L.w.today + 1);
}

TEST_CASE("#122 a player's community event: news, his post, goodwill for a season or two")
{
    Lab L;
    Player* p = L.w.on_team(L.team, Status::Roster)[2];
    CHECK(goodwill(L.w, p->id) == 0);
    const std::size_t news = L.w.news.size();
    community_event(L.w, L.team, p->id, "hospital_visit");
    REQUIRE(L.w.news.size() > news);
    bool seen = false;
    for (std::size_t i = news; i < L.w.news.size(); ++i) seen = seen || (L.w.news[i].kind == "community" && L.w.news[i].playerId == p->id);
    CHECK(seen);
    const auto ev = community_events(L.w, L.team, L.w.year.season);
    REQUIRE_FALSE(ev.empty());
    CHECK(ev.back()->kind == "hospital_visit");
    CHECK(goodwill(L.w, p->id) > 0);
    const auto posts = player_posts(L.w, p->id);
    REQUIRE_FALSE(posts.empty());
    CHECK(posts.front()->trigger == "community");
    // it fades after two seasons
    L.w.social.goodwillSeason[p->id] = L.w.year.season - 2;
    CHECK(goodwill(L.w, p->id) == 0);
}

TEST_CASE("#122 goodwill softens the fans' reaction to a community star's own negative post (never hides it)")
{
    Lab L;
    Player* star = L.top_profile();
    if (!star || public_profile(L.w, *star) < 8) return;
    L.w.teams.at(L.team).business.confidence = 50; // away from the clamps
    auto drop = [&](bool community) {
        if (community) L.w.social.goodwillSeason[star->id] = L.w.year.season;
        const double before = fan_confidence(L.w, L.team);
        PostSpec x{star->id, L.team, "benched", "a benching"};
        x.force = true;
        x.tone = "cryptic";
        REQUIRE(make_post(L.w, x) != nullptr);
        return before - fan_confidence(L.w, L.team);
    };
    const double plain = drop(false), kind = drop(true);
    CHECK(plain > 0);
    CHECK(kind > 0);     // still a drop
    CHECK(kind < plain); // a smaller one
}

TEST_CASE("#122 the club programme: run lifts Family and Core fans and earns Community club fit; skip does nothing")
{
    Lab L;
    const std::string other = L.w.L.teams[1].id;
    CHECK(community_programme_choice(L.w, L.team) == "staff");
    CHECK_FALSE(set_community_programme(L.w, L.team, "maybe").empty());
    REQUIRE(set_community_programme(L.w, L.team, "run").empty());
    REQUIRE(set_community_programme(L.w, other, "skip").empty());
    BusinessState& b = L.w.teams.at(L.team).business;
    b.sat["family"] = 50;
    b.sat["core"] = 50;
    // the Lab is in season: the staff already ran this year's programme at the offseason programme's start (day 35);
    // drop those club events so this call is the season's only programme
    auto& ev = L.w.social.community;
    ev.erase(std::remove_if(ev.begin(), ev.end(), [&](const auto& e) { return e.playerId.empty() && e.season == L.w.year.season; }), ev.end());
    const double fitBefore = community_identity_fit(L.w, L.team);
    voices_programme(L.w);
    CHECK(b.sat["family"] > 50);
    CHECK(b.sat["core"] > 50);
    int mine = 0, theirs = 0;
    for (const auto* e : community_events(L.w, "", L.w.year.season)) {
        if (e->playerId.empty() && e->team == L.team) ++mine;
        if (e->playerId.empty() && e->team == other) ++theirs;
    }
    CHECK(mine >= 1);
    CHECK(theirs == 0);
    CHECK(community_identity_fit(L.w, L.team) > fitBefore);
    CHECK(community_identity_fit(L.w, L.team) <= 1.0);
}

TEST_CASE("#56 #121 #122 a season of voices: posts, fan lines and community work, every one traced to a reason [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    f.run_until(w.year.weekGames.back() + 1);
    auto& k = w.social.soak;
    const double tw = std::max(1.0, k["team_weeks"]);
    MESSAGE("posts/team-week " << k["posts_in_season"] / tw << ", negative " << (k["posts_in_season"] > 0 ? 100.0 * k["neg_in_season"] / k["posts_in_season"] : 0.0)
                               << "%, fan lines/team-week " << k["fan_lines"] / tw << ", community events " << k["community_player"] << " + programme "
                               << k["community_programme_events"] << ", hints " << k["hints"] << ", fan share from posts "
                               << (k["fan_move_abs"] > 0 ? 100.0 * k["post_fan_abs"] / k["fan_move_abs"] : 0.0) << "%");
    CHECK(k["posts_in_season"] > 0);
    CHECK(k["fan_lines"] > 0);
    CHECK(k["neg_untraced"] == 0);
    CHECK(k["fan_lines_untraced"] == 0);
    for (const auto& p : w.social.posts) CHECK_FALSE(p.cause.empty());
    for (const auto& l : w.social.fanLines) CHECK(std::abs(l.moved) >= 4.0);
}
