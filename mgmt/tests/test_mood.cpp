// MG27: mood reasons that fade, personality and coaches shaping reactions, five morale levels with on-field
// hooks, the coaches' estimate, and mood's effects (Topic 5 A, L1-L5, S1-S3).
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2727}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

void set_trait(World& w, Player& p, const char* k, int v) { p.personality[static_cast<std::size_t>(w.pd.trait(k))] = v; }

} // namespace

TEST_CASE("mood: reasons fade; personality sizes the bad news")
{
    Lab L;
    auto roster = L.w.on_team(L.A, Status::Roster);
    Player* a = roster[0];
    Player* b = roster[1];
    set_trait(L.w, *a, "ego", 18);
    set_trait(L.w, *a, "resilience", 4);
    set_trait(L.w, *a, "professionalism", 6);
    set_trait(L.w, *b, "ego", 4);
    set_trait(L.w, *b, "resilience", 17);
    set_trait(L.w, *b, "professionalism", 16);
    add_mood_reason(L.w, a->id, "promise_broken", "test");
    add_mood_reason(L.w, b->id, "promise_broken", "test");
    const double sa = mood_score(L.w, a->id), sb = mood_score(L.w, b->id);
    MESSAGE("a broken promise: thin-skinned " << sa << ", resilient pro " << sb);
    CHECK(sa < sb);
    CHECK(sb < 0);
    const MoodReason r = L.w.files.at(a->id).mood.back();
    L.w.today += r.fadeDays / 2;
    CHECK(reason_now(L.w, r) == doctest::Approx(r.size / 2).epsilon(0.05));
    L.w.today += r.fadeDays;
    CHECK(reason_now(L.w, r) == 0.0);
}

TEST_CASE("mood: five levels; a checked-out player plays worse, may loaf, and won't extend")
{
    Lab L;
    Player* p = L.w.on_team(L.A, Status::Roster)[2];
    set_trait(L.w, *p, "professionalism", 6);
    for (int i = 0; i < 6; ++i) add_mood_reason(L.w, p->id, "promise_broken", "test");
    CHECK(morale_level(L.w, p->id).at("id").get<std::string>() == "checked_out");
    CHECK(morale_rating_delta(L.w, *p) <= -10.0);
    CHECK(loaf_chance(L.w, *p) > 0);
    CHECK_FALSE(player_ask(L.w, p->id, L.A).willing);
    set_trait(L.w, *p, "professionalism", 17);
    CHECK(loaf_chance(L.w, *p) == 0.0);        // professionalism blocks loafing
    CHECK(morale_rating_delta(L.w, *p) > -10.0); // and limits the dip
    // the coaches' estimate keeps the sign
    for (const auto& r : L.w.files.at(p->id).mood) CHECK(coach_estimate(L.w, L.A, *p, r) <= 0.0);
}

TEST_CASE("mood: transactions become reasons; a season leaves most players content [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2828}};
    f.run_league_year();
    World& w = f.w();
    std::map<std::string, int> levels;
    int reasons = 0;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            levels[morale_level(w, p->id).at("id").get<std::string>()]++;
            reasons += static_cast<int>(w.files.at(p->id).mood.size());
        }
    MESSAGE("levels: happy " << levels["happy"] << ", content " << levels["content"] << ", unsettled " << levels["unsettled"] << ", unhappy " << levels["unhappy"]
                             << ", checked out " << levels["checked_out"] << "; live reasons " << reasons);
    CHECK(reasons > 100);
    CHECK(levels["happy"] + levels["content"] > levels["unhappy"] + levels["checked_out"]);
    // every transaction before the last day has become a reason (one logged after the last day's scan, a waiver
    // clearing say, is read the next morning)
    std::size_t before = 0;
    while (before < w.log.size() && w.log[before].day < w.today - 1) ++before;
    CHECK(w.moodLogCursor >= before);
}

TEST_CASE("mood: mid-season spread across the levels [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2929}};
    f.run_until(f.w().year.weekGames.at(8) + 1);
    World& w = f.w();
    std::map<std::string, int> levels;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) levels[morale_level(w, p->id).at("id").get<std::string>()]++;
    MESSAGE("week 9: happy " << levels["happy"] << ", content " << levels["content"] << ", unsettled " << levels["unsettled"] << ", unhappy " << levels["unhappy"]
                             << ", checked out " << levels["checked_out"]);
    CHECK(levels["happy"] > 0);
    CHECK(levels["unsettled"] + levels["unhappy"] + levels["checked_out"] > 0);
    CHECK(levels["checked_out"] < 20);
}
