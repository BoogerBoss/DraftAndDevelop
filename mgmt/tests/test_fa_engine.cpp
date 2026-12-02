// #40 A5: free agency's engine pieces: opening day in hours, verbal fall-through, the considering list, visits,
// signing reasons, comp-pick projection, the pre-window interest word.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {
// one league year to the third day of free agency (shared)
Franchise& fa_lab()
{
    static Franchise f(DataDir(), {"stage4-8", 2027});
    static bool ran = false;
    if (!ran) {
        f.run_until(f.w().year.nextStart + 2);
        ran = true;
    }
    return f;
}
} // namespace

TEST_CASE("#40 A5 opening day ran in hours; verbal agreements fall through more with a big rival gap [slow]")
{
    Franchise& f = fa_lab();
    World& w = f.w();
    CHECK(w.hour == 0); // back to the start of the day after the opening's hours
    int signings = 0;
    for (const auto& s : w.faLog) signings += s.day == w.year.start;
    CHECK(signings > 0);
    // the fall-through chance: a rival offer that pulls far more raises it
    const Player* fa = nullptr;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && p.overall >= 65) { fa = &p; break; }
    REQUIRE(fa);
    FaOffer verbal{w.L.teams[0].id, fa->id, 2, market_apy(w, *fa, cap_season(w)), w.today, true, false};
    const double alone = verbal_fall_through_chance(w, verbal);
    w.faOffers.push_back(verbal);
    w.faOffers.push_back({w.L.teams[1].id, fa->id, 2, verbal.apy * 2, w.today, false, false});
    const double rival = verbal_fall_through_chance(w, verbal);
    CHECK(rival > alone);
    CHECK((alone >= 0 && rival <= 0.6));
    // breaking your own verbal costs: his agent remembers
    const int before = agent_relationship(w, fa->id, w.L.teams[0].id);
    CHECK(break_verbal(w, w.L.teams[0].id, fa->id).empty());
    CHECK(agent_relationship(w, fa->id, w.L.teams[0].id) <= before);
    CHECK_FALSE(break_verbal(w, w.L.teams[0].id, fa->id).empty());
    // the considering list: your own offer always shown, the leader marked
    const auto list = teams_considering(w, w.L.teams[1].id, fa->id);
    REQUIRE_FALSE(list.empty());
    CHECK(list.front().word == "leading");
    bool mine = false;
    for (const auto& c : list) mine = mine || c.team == w.L.teams[1].id;
    CHECK(mine);
}

TEST_CASE("#40 A5 visits: a few a day, some declined, a visit raises his interest")
{
    Franchise& f = fa_lab();
    World& w = f.w();
    const std::string team = w.L.teams[2].id;
    int accepted = 0, declined = 0, full = 0;
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent) continue;
        const std::string why = invite_visit(w, team, p.id);
        if (why.empty()) ++accepted;
        else if (why.find("declined") != std::string::npos) ++declined;
        else if (why.find("no more visits") != std::string::npos) ++full;
        if (full > 0) break;
    }
    CHECK(accepted + declined <= w.faData.at("engine").at("visits").value("perDay", 3));
    CHECK(full > 0);
    for (const auto& p : w.st.players)
        if (visited(w, team, p.id)) {
            CHECK(signing_reasons_factor(w, team, p) > 0);
            break;
        }
}

TEST_CASE("#40 A5 signing reasons, comp-pick projection and the pre-window interest word")
{
    Franchise& f = fa_lab();
    World& w = f.w();
    const std::string team = w.L.teams[3].id;
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent) continue;
        const double r = signing_reasons_factor(w, team, p);
        CHECK((r > 0.8 && r < 1.25));
        const std::string word = interest_word(w, team, p.id);
        CHECK((word == "Open to you" || word == "Interested" || word == "Unsure" || word == "Unlikely"));
        break;
    }
    // comp-pick projections: rounds 3-7, at most four a team
    for (const auto& t : w.L.teams) {
        int kept = 0;
        for (const auto& c : projected_comp_picks(w, t.id)) {
            CHECK((c.round >= 3 && c.round <= 7));
            kept += !c.cancelled;
        }
        CHECK(kept <= w.draftData.compMaxPerTeam);
    }
    CHECK(comp_pick_points(w, 3) > comp_pick_points(w, 7));
    CHECK(comp_pick_points(w, 0) == 0);
}
