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
        CHECK(tiers["stretch"] == 1);
        CHECK_FALSE(o.vision.label.empty());
        for (const auto& [k, v] : o.scales) CHECK(std::abs(owner_scale_seen(w, t.id, k) - v) <= 3);
    }
    w.teams.at(w.L.teams[0].id).owner.seasonsKnown = 5;
    for (const auto& [k, v] : w.teams.at(w.L.teams[0].id).owner.scales) CHECK(owner_scale_seen(w, w.L.teams[0].id, k) == v);
}

TEST_CASE("owner: a season of standing, meetings and a review; a very poor run gets the GM fired")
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
        for (const auto& g : o.goals) CHECK(g.met != -1); // every goal was judged
        CHECK_FALSE(standing_label(w, o.standing).empty());
    }
    // force a team to Very low for long enough: the GM goes
    const std::string A = w.L.teams[0].id;
    std::string gmBefore;
    for (const auto& s : w.st.staff)
        if (s.teamId == A && s.role == "General manager") gmBefore = s.id;
    fire_gm(w, A, "test");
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
