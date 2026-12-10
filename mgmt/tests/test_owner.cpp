// MG31: the owner - personality (fogged), goals and vision, standing, meetings, reviews, talks, firing.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/owner.h"

using namespace fmgmt;

namespace {

int count_kind(const World& w, const std::string& k)
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == k;
    return n;
}

} // namespace

TEST_CASE("owner: personality on five scales, read through a fog that clears; tiered goals and a vision")
{
    Franchise f{DataDir(), {"stage4-8", 3131}};
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        const OwnerState& o = w.teams.at(t.id).owner;
        CHECK(o.scales.size() == 5);
        std::map<std::string, int> tiers;
        for (const auto& g : o.goals) tiers[g.tier]++;
        CHECK(tiers["primary"] == 1);
        CHECK(tiers["secondary"] == 1);
        CHECK(tiers["stretch"] == (o.expectation.share >= 0.40 ? 1 : 0)); // the ladder's "show progress" row (under 0.40) has none
        CHECK_FALSE(o.vision.label.empty());
        for (const auto& [k, v] : o.scales) CHECK(std::abs(owner_scale_seen(w, t.id, k) - v) <= 3);
    }
    w.teams.at(w.L.teams[0].id).owner.seasonsKnown = 5;
    for (const auto& [k, v] : w.teams.at(w.L.teams[0].id).owner.scales) CHECK(owner_scale_seen(w, w.L.teams[0].id, k) == v);
}

TEST_CASE("owner: a season of standing, meetings and a review; a very poor run gets the GM fired [slow]")
{
    Franchise f{DataDir(), {"default-32", 3232}};
    f.run_league_year();
    World& w = f.w();
    MESSAGE("reviews " << count_kind(w, "owner_review") << ", emergency meetings " << count_kind(w, "owner_meeting") << ", talks " << count_kind(w, "owner_talk")
                       << ", GMs fired " << count_kind(w, "gm_fired") << ", coaches fired " << count_kind(w, "hc_fired"));
    CHECK(count_kind(w, "owner_review") == 32);
    for (const auto& t : w.L.teams) {
        const OwnerState& o = w.teams.at(t.id).owner;
        CHECK(o.standing >= 0);
        CHECK(o.standing <= 100);
        for (const auto& g : o.lastGoals) CHECK(g.met != -1); // every goal was judged (#15: next season's are drawn at the review)
        CHECK_FALSE(o.lastGoals.empty());
        CHECK(o.expectation.season >= w.year.season);        // #15: the expectation's first read for next season
        CHECK_FALSE(standing_label(w, o.standing).empty());
    }
    // force a team to Very low for long enough: the GM goes
    const std::string A = w.L.teams[0].id;
    std::string gmBefore;
    for (const auto& s : w.st.staff)
        if (s.teamId == A && s.role == "General manager") gmBefore = s.id;
    fire_gm(w, A, "test");
    // #16: he stays on the books (fired) until the owner's search hires his successor (about a week in the offseason)
    f.run_until(w.today + 14);
    std::string gmAfter;
    for (const auto& s : w.st.staff)
        if (s.teamId == A && s.role == "General manager") gmAfter = s.id;
    CHECK_FALSE(gmAfter.empty());
    CHECK(gmAfter != gmBefore);
    CHECK_FALSE(w.firings.empty());
}

TEST_CASE("owner: at most two one-off talks a season; a conditional yes becomes a goal")
{
    Franchise f{DataDir(), {"stage4-8", 3333}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    const std::string a1 = owner_talk(w, A, "one"), a2 = owner_talk(w, A, "two"), a3 = owner_talk(w, A, "three");
    CHECK_FALSE(a1.empty());
    CHECK_FALSE(a2.empty());
    CHECK(a3.empty());
    int conditions = 0;
    for (const auto& g : w.teams.at(A).owner.goals) conditions += g.tier == "condition";
    CHECK(conditions == (a1.rfind("yes_if", 0) == 0) + (a2.rfind("yes_if", 0) == 0));
}

TEST_CASE("owner visions (#179): varied and staggered; seasons count by mode; a fired GM gets the fog and a fresh mandate")
{
    Franchise f{DataDir(), {"default-32", 3434}};
    World& w = f.w();
    std::map<std::string, int> ids, tenure, deadlines;
    for (const auto& t : w.L.teams) {
        const OwnerState& o = w.teams.at(t.id).owner;
        ids[o.vision.id]++;
        tenure[std::to_string(o.gmSeasons)]++;
        deadlines[std::to_string(o.visionDeadline)]++;
        CHECK(o.vision.label.find('{') == std::string::npos);
        CHECK(o.visionDeadline >= w.year.season);
        CHECK(o.seasonsKnown == o.gmSeasons);
    }
    MESSAGE(ids.size() << " visions, " << tenure.size() << " tenures, " << deadlines.size() << " deadlines");
    CHECK(ids.size() >= 6);       // not everyone wants a title in 3 years
    CHECK(tenure.size() >= 4);    // GMs start part-way through their time
    CHECK(deadlines.size() >= 2); // mandates don't all end together

    // modes: `every` fails on the first season that misses; `count` keeps counting
    const std::string A = w.L.teams[0].id, B2 = w.L.teams[1].id;
    OwnerState& a = w.teams.at(A).owner;
    OwnerState& b = w.teams.at(B2).owner;
    a.vision = OwnerGoal{};
    a.vision.tier = "vision"; a.vision.kind = "wins"; a.vision.mode = "every"; a.vision.threshold = 99; a.vision.label = "test every";
    a.visionDeadline = w.year.season + 2;
    b.vision = OwnerGoal{};
    b.vision.tier = "vision"; b.vision.kind = "wins"; b.vision.mode = "count"; b.vision.threshold = 0; b.vision.need = 2; b.vision.label = "test count";
    b.visionDeadline = w.year.season + 2;
    owner_review(w);
    CHECK(a.vision.met == 0);
    CHECK(a.visionDeadline == w.year.season); // settled: a new one next league year
    CHECK(b.vision.met == -1);
    CHECK(b.vision.progress == 1);

    // a fired GM: the fog returns and the mandate is redrawn at the next league year (#16: when his successor joins)
    fire_gm(w, A, "test");
    f.run_until(w.today + 14);
    CHECK(a.seasonsKnown == 0);
    CHECK(a.gmSeasons == 0);
    CHECK(a.visionDeadline == 0);
    for (const auto& [k, v] : a.scales) CHECK(std::abs(owner_scale_seen(w, A, k) - v) <= 3);
}

TEST_CASE("owner visions (#180): every kind in owner.json has a scoring rule; parked ones are never drawn [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 3535}};
    World& w = f.w();
    int parked = 0;
    for (const auto& v : w.ownerData.at("visions")) {
        OwnerGoal g;
        g.kind = v.at("kind").get<std::string>();
        bool known = false;
        owner_vision_metric(w, w.L.teams[0].id, g, known);
        INFO(v.at("id").get<std::string>());
        CHECK(known);
        if (g.kind == "parked") {
            ++parked;
            CHECK(v.value("weight", 1.0) == 0.0);
        }
    }
    CHECK(parked >= 3);
    f.run_league_year();
    for (const auto& t : w.L.teams) CHECK(w.teams.at(t.id).owner.vision.kind != "parked");
}
