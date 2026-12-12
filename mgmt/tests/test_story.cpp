// MG30: the storyteller (events with causes, pacing, core cast), press conferences, news and recaps.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/story.h"

using namespace fmgmt;

TEST_CASE("story: a season makes stories with causes, a news feed, recaps and press conferences [slow]")
{
    Franchise f{DataDir(), {"default-32", 3030}};
    f.run_league_year();
    const World& w = f.w();
    std::map<std::string, int> kinds;
    for (const auto& e : w.stories) {
        kinds[e.kind]++;
        CHECK_FALSE(e.cause.empty()); // every event has a traceable cause
    }
    MESSAGE("stories " << w.stories.size() << " (speaks out " << kinds["speaks_out"] << ", hot seat " << kinds["hot_seat"] << ", streaks " << kinds["streak"]
                       << ", blowouts " << kinds["blowout_loss"] << ", star extensions " << kinds["star_extension"] << ", trade requests " << kinds["trade_request"]
                       << ", holdouts " << kinds["holdout"] << "); news " << w.news.size() << ", press conferences " << w.pressers.size() << ", recaps " << w.recaps.size());
    CHECK(w.stories.size() > 20);
    CHECK(w.news.size() > 100);
    CHECK(w.recaps.size() == w.year.weekGames.size());
    CHECK(w.pressers.size() > 10);
    CHECK(w.cast.size() == 10);
    // a major event's decision card was answered
    for (const auto& e : w.stories)
        if (!e.card.empty()) CHECK_FALSE(e.choice.empty());
}

TEST_CASE("story: pacing spaces a team's major events [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 3131}};
    World& w = f.w();
    w.storyData["settings"]["pacing"] = 1; // calm: four weeks apart
    f.run_league_year();
    std::map<std::string, int> last;
    for (const auto& e : w.stories) {
        if (!e.major) continue;
        if (last.count(e.team)) CHECK(e.day - last[e.team] >= 28);
        last[e.team] = e.day;
    }
}

TEST_CASE("story: boiling point builds from bad mood and thin skin")
{
    Franchise f{DataDir(), {"stage4-8", 3232}};
    World& w = f.w();
    Player* p = w.on_team(w.L.teams[0].id, Status::Roster).front();
    const double calm = boiling_point(w, *p);
    for (int i = 0; i < 3; ++i) add_mood_reason(w, p->id, "promise_broken", "test");
    CHECK(boiling_point(w, *p) > calm + 5);
}

TEST_CASE("story: the hot seat names the head coach (audit F9)")
{
    Franchise f{DataDir(), {"stage4-8", 3232}};
    World& w = f.w();
    w.storyData["events"]["hot_seat"]["chance"] = 1.0;
    w.storyData["settings"]["personality"] = "steady";
    const std::string team = w.L.teams[0].id, other = w.L.teams[1].id;
    for (int g = 0; g < 3; ++g) w.season.results.push_back({"F9-" + std::to_string(g), g + 1, team, other, 3, 30});
    std::string hc;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Head coach") hc = s.id;
    REQUIRE_FALSE(hc.empty());
    bool named = false;
    for (int week = 4; week < 12 && !named; ++week) {
        story_week(w, week);
        for (const auto& e : w.stories)
            if (e.kind == "hot_seat" && e.team == team)
                for (const std::string& id : e.people) named = named || id == hc;
    }
    CHECK(named);
}
