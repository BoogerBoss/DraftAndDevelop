// FS1: coaching duties (04 A4; #28; sim-integration-notes 3.7): who holds each duty, loads and sharing, the stretch,
// the AI layout (who calls each side's plays, optional duties within capacity) and the per-team coaching record.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/staff_career.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

Staff* role_of(World& w, const std::string& team, const char* role, int index = 0)
{
    int k = 0;
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && k++ == index) return &s;
    return nullptr;
}

void set_rating(World& w, Staff& s, const char* key, int v) { s.ratings[static_cast<std::size_t>(w.sd.rating(key))] = v; }

} // namespace

TEST_CASE("duties: every team's required duties are held, single-holder duties have one coach, loads add up")
{
    Lab L;
    for (const auto& t : L.w.L.teams) {
        for (const char* d : {"hc_base", "calls_offence", "calls_defence", "plan_offence", "plan_defence", "practice_offence", "practice_defence",
                              "special_teams", "strength"}) {
            const auto h = duty_holders(L.w, t.id, d);
            REQUIRE_MESSAGE(h.size() == 1, t.id << " " << d);
        }
        CHECK(duty_holders(L.w, t.id, "hc_base").front()->role == "Head coach");
        // every coach's load is the sum of his duties' shares, rounded up
        for (const auto& s : L.w.st.staff) {
            if (s.teamId != t.id || !is_coach(L.w, s)) continue;
            double sum = 0;
            for (const auto& id : duties_of(L.w, s)) {
                const DutyDef* d = duty_def(L.w, id);
                sum += std::ceil(d->load / static_cast<double>(duty_holders(L.w, t.id, id).size()));
            }
            CHECK(coach_load(L.w, s) == doctest::Approx(sum));
            // the AI layout never pushes a coach over capacity with optional duties
            for (const auto& id : duties_of(L.w, s)) {
                const DutyDef* d = duty_def(L.w, id);
                if (d->defaultRole.empty() && id.rfind("group_", 0) == 0) CHECK(coach_load(L.w, s) <= coach_capacity(L.w, s) + 1e-9);
            }
        }
    }
}

TEST_CASE("duties: validation - coaches only, calling plays takes one, the head coach base is his, up to 3 share")
{
    Lab L;
    Staff* oc = role_of(L.w, L.A, "Offensive coordinator");
    Staff* pc = role_of(L.w, L.A, "Position coach");
    Staff* pc2 = role_of(L.w, L.A, "Position coach", 1);
    Staff* scout = role_of(L.w, L.A, "College scout");
    REQUIRE(oc);
    REQUIRE(pc);
    REQUIRE(pc2);
    REQUIRE(scout);
    CHECK_FALSE(set_duty(L.w, L.A, "group_WR", {scout->id}).empty());
    CHECK_FALSE(set_duty(L.w, L.A, "calls_offence", {oc->id, pc->id}).empty());
    CHECK_FALSE(set_duty(L.w, L.A, "hc_base", {oc->id}).empty());
    CHECK(set_duty(L.w, L.A, "group_OL", {oc->id, pc->id, pc2->id}).empty());
    CHECK_FALSE(set_duty(L.w, L.A, "group_OL", {oc->id, pc->id, pc2->id, role_of(L.w, L.A, "Head coach")->id}).empty());
    // a 3-load duty shared by 3 costs each 1; by 2, 2 each (rounded up)
    REQUIRE(set_duty(L.w, L.A, "group_OL", {}).empty());
    const double before = coach_load(L.w, *pc);
    REQUIRE(set_duty(L.w, L.A, "group_OL", {pc->id, pc2->id}).empty());
    CHECK(coach_load(L.w, *pc) == doctest::Approx(before + 2));
    REQUIRE(set_duty(L.w, L.A, "group_OL", {pc->id, pc2->id, oc->id}).empty());
    CHECK(coach_load(L.w, *pc) == doctest::Approx(before + 1));
}

TEST_CASE("duties: the stretch scales a duty's rating; a shared duty averages its coaches; uncovered situational = -1")
{
    Lab L;
    Staff* oc = role_of(L.w, L.A, "Offensive coordinator");
    Staff* pc = role_of(L.w, L.A, "Position coach");
    REQUIRE(oc);
    REQUIRE(pc);
    for (auto& t : L.w.teams.at(L.A).duties) // a clean slate: only the required duties
        if (!duty_def(L.w, t.first)->defaultRole.empty()) continue;
        else t.second.clear();
    set_rating(L.w, *oc, "offence", 16);
    set_rating(L.w, *oc, "game_preparation", 12);
    set_rating(L.w, *oc, "organisation", 10); // capacity 10
    const double eff = coach_effectiveness(L.w, *oc);
    CHECK(duty_rating(L.w, L.A, "plan_offence") == doctest::Approx(14.0 * (0.6 + 0.4 * eff) * staff_morale_mult(L.w, *oc))); // #13 S11: then his morale
    // overload him: effectiveness falls below 1 and the plan with it, never under 60 %
    REQUIRE(set_duty(L.w, L.A, "group_OL", {oc->id}).empty());
    REQUIRE(set_duty(L.w, L.A, "group_QB", {oc->id}).empty());
    REQUIRE(set_duty(L.w, L.A, "group_WR", {oc->id}).empty());
    CHECK(coach_effectiveness(L.w, *oc) < 1.0);
    CHECK(load_word(L.w, *oc) != "Light");
    CHECK(duty_rating(L.w, L.A, "plan_offence") < 14.0);
    CHECK(duty_rating(L.w, L.A, "plan_offence") >= 14.0 * 0.6 - 1e-9);
    // shared: the average of their effective ratings
    REQUIRE(set_duty(L.w, L.A, "situational_offence", {oc->id, pc->id}).empty());
    const double a = effective_rating(L.w, *oc, "offence"), b = effective_rating(L.w, *pc, "offence");
    CHECK(duty_rating(L.w, L.A, "situational_offence") == doctest::Approx((a + b) / 2));
    // nobody on it: the plan holder covers at 75 % (for management's own placeholder), and the sim's record says -1
    REQUIRE(set_duty(L.w, L.A, "situational_offence", {}).empty());
    bool covered = false;
    CHECK(duty_rating(L.w, L.A, "situational_offence", &covered) == doctest::Approx(duty_rating(L.w, L.A, "plan_offence") * 0.75));
    CHECK(covered);
    CHECK(coaching_record(L.w, L.A).situationalOff == doctest::Approx(-1));
}

TEST_CASE("duties: the head coach calls a side's plays when he out-calls its coordinator; the record follows the caller")
{
    Lab L;
    Staff* hc = role_of(L.w, L.A, "Head coach");
    Staff* oc = role_of(L.w, L.A, "Offensive coordinator");
    Staff* dc = role_of(L.w, L.A, "Defensive coordinator");
    REQUIRE(hc);
    REQUIRE(oc);
    REQUIRE(dc);
    for (auto& s : L.w.st.staff) // the other coaches can call too (Answers 4): keep them out of it here
        if (s.teamId == L.A) set_rating(L.w, s, "play_calling", 5);
    set_rating(L.w, *hc, "play_calling", 10);
    set_rating(L.w, *oc, "play_calling", 12);
    set_rating(L.w, *dc, "play_calling", 12);
    duties_ai_layout(L.w, L.A);
    CoachingRecord r = coaching_record(L.w, L.A);
    CHECK_FALSE(r.hcCallsOffence);
    CHECK_FALSE(r.hcCallsDefence);
    CHECK(r.offCaller.staffId == oc->id);
    CHECK(r.offCaller.playCalling == doctest::Approx(12));
    set_rating(L.w, *hc, "play_calling", 18);
    duties_ai_layout(L.w, L.A);
    r = coaching_record(L.w, L.A);
    CHECK(r.hcCallsOffence != r.hcCallsDefence); // one side only
    CHECK((r.hcCallsOffence ? r.offCaller : r.defCaller).staffId == hc->id);
    CHECK(r.hcGameManagement == doctest::Approx(hc->ratings[static_cast<std::size_t>(L.w.sd.rating("game_management"))]));
    CHECK(r.effectHc <= 1.0);
    CHECK(r.schemeOff >= 1.0);
    CHECK(r.schemeOff <= 20.0);
    // the export carries the chart and the record
    const Json chart = staff_chart_json(L.w, L.A);
    CHECK(chart.at("duties").size() == duty_defs(L.w).size());
    CHECK(chart.at("coaching").contains("planOff"));
}
