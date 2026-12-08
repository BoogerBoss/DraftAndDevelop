// The fog and the debug split (Rob 2026-12-06): why the AI decided (its reason, lean, label, hot seat) is debug only;
// the public move line is the facts. Player screens read only what a front office could see: the cut-down's claim and
// come-back odds are the staff's estimates, another club's GM shows his labels only once his record does (never his
// scales), and another club's staff's make-up is "Not known" unless you've dealt with them.
#include <doctest/doctest.h>

#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/news.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/roster_games.h"
#include "footballmgmt/roster_view.h"

using namespace fmgmt;

namespace {

const OJson* tab_body(const OJson& page, const std::string& id)
{
    for (const auto& t : page.at("tabs"))
        if (t.at("id").get<std::string>() == id) return &t.at("body");
    return nullptr;
}

} // namespace

TEST_CASE("fog: a move's public line is the facts; the GM's lean and hot seat go only into the debug why")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    const std::string team = w.L.teams[0].id;
    const Player* p = w.on_team(team, Status::Roster).front();
    // a Ruthless GM's cap cut
    w.teams.at(team).philosophy.scale["ruthless"] = 18;
    Transaction t;
    t.teamId = team;
    t.kind = "release";
    t.playerId = p->id;
    t.detail = "cap room";
    describe_transaction(w, t);
    CHECK(t.reason == "cap_savings");
    CHECK(t.lean == "Ruthless");
    CHECK(!t.line.empty());
    CHECK(t.line.find("Ruthless") == std::string::npos);
    CHECK(t.why.find("Ruthless") != std::string::npos);
    // a GM on the hot seat going all in: his trade's line doesn't say so
    TeamFile& tf = w.teams.at(team);
    tf.hotSeat.gm = gm_of(w, team);
    tf.hotSeat.response = "all_in";
    tf.hotSeat.lean = 1.0;
    tf.hotSeat.pressure = 1.0;
    Transaction a;
    a.teamId = team;
    a.kind = "trade_acquire";
    a.playerId = p->id;
    describe_transaction(w, a);
    CHECK(a.lean == "All in");
    CHECK(a.line.find("hot seat") == std::string::npos);
    CHECK(a.line.find("ll in") == std::string::npos);
    CHECK(a.why.find("hot seat") != std::string::npos);
}

TEST_CASE("fog: the cut-down's odds and takers are the staff's estimates, never another team's own read")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    f.run_until(f.w().year.start + 2);
    World& w = f.w();
    const std::string me = w.L.teams[0].id, other = w.L.teams[1].id;
    const auto before = cutdown_table(w, me);
    REQUIRE(!before.empty());
    // change how the other team reads players (its GM goes all in: horizon and risk move)
    const Player* probe = w.on_team(me, Status::Roster).front();
    const double v0 = w.value(*probe, other);
    TeamFile& tf = w.teams.at(other);
    tf.hotSeat.gm = gm_of(w, other);
    tf.hotSeat.response = "all_in";
    tf.hotSeat.lean = 1.0;
    tf.hotSeat.pressure = 1.0;
    REQUIRE(w.value(*probe, other) != doctest::Approx(v0)); // its read really moved
    const auto after = cutdown_table(w, me);
    REQUIRE(after.size() == before.size());
    for (std::size_t i = 0; i < before.size(); ++i) {
        CHECK(after[i].claimChance == doctest::Approx(before[i].claimChance));
        CHECK(after[i].comeBackChance == doctest::Approx(before[i].comeBackChance));
        CHECK(after[i].takers == before[i].takers);
        if (before[i].psEligible) {
            CHECK(before[i].comeBackChance >= 0.15 - 1e-9);
            CHECK(before[i].comeBackChance <= 0.95 + 1e-9);
        }
    }
}

TEST_CASE("fog: another club's GM shows no scales (labels only once his record does); its staff's make-up is not known")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    f.run_until(f.w().year.start + 2);
    World& w = f.w();
    const std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    const std::string gmA = gm_of(w, A), gmB = gm_of(w, B);
    REQUIRE(!gmA.empty());
    REQUIRE(!gmB.empty());
    // your own GM: everything
    const OJson mine = person_page(w, gmA, A);
    const OJson* pm = tab_body(mine, "philosophy");
    REQUIRE(pm);
    CHECK(pm->contains("scales"));
    // another club's GM, to you and to the public: never his scales or drift
    for (const std::string viewer : {A, std::string()}) {
        const OJson theirs = person_page(w, gmB, viewer);
        const OJson* pt = tab_body(theirs, "philosophy");
        REQUIRE(pt);
        CHECK(!pt->contains("scales"));
        CHECK(!pt->contains("drift"));
        CHECK(pt->contains("labels") == philosophy_seen(w, gmB, viewer));
    }
    // another club's staff: "Not known" unless you've dealt with them; your own: known
    int checked = 0;
    for (const auto& s : w.st.staff) {
        if (s.personality.empty() || s.id == gmA) continue;
        const OJson page = person_page(w, s.id, A);
        if (page.empty()) continue;
        const OJson& h = page.at("header");
        if (s.teamId == A) CHECK(h.at("personality").get<std::string>() != "Not known");
        else if (h.at("tie").value("word", std::string("None")) == "None") {
            CHECK(h.at("personality").get<std::string>() == "Not known");
            ++checked;
        }
        if (checked >= 10) break;
    }
    CHECK(checked > 0);
}
