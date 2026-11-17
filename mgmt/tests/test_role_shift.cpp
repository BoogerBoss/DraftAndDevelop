// MG22B: per-role draft value shifts on top of the group shift (Rob, review decisions "Role shifts in draft value").
#include <doctest/doctest.h>

#include "footballmgmt/generator.h"

using namespace fmgmt;

TEST_CASE("draft value: a prospect is valued at his best role after role shifts")
{
    const PlayerDefs defs = load_player_defs(DataDir());
    const GeneratorData data = load_generator_data(DataDir(), defs);
    const GroupDef& wr = defs.group("WR");
    CHECK(wr.role_shift("Slot") == -2);
    CHECK(wr.role_shift("Gadget") == -4);
    CHECK(defs.group("S").role_shift("Single high") == -1);
    CHECK(defs.group("OL").role_shift("C") == -1);
    CHECK(defs.group("RB").role_shift("HB") == -1);
    CHECK(defs.group("QB").role_shift("QB") == 0);
    PlayerGenerator g(defs, data);
    int slotOnly = 0, n = 0;
    for (std::uint64_t s = 1; s <= 40; ++s) {
        Rng rng(s);
        PlayerSpec sp;
        sp.group = "WR";
        sp.role = "Slot";
        sp.targetOverall = 66;
        sp.age = 21;
        sp.status = Status::DraftProspect;
        const Player p = g.make(sp, rng);
        const DraftRole dr = draft_role(defs, p);
        const double sl = role_overall(defs, p, "Slot"), bo = role_overall(defs, p, "Boundary"), ga = role_overall(defs, p, "Gadget");
        const double top = std::max({sl, bo, ga}); // unrounded best grade
        CHECK(dr.adj == doctest::Approx(std::max({0.6 * (sl - top) - 2, 0.6 * (bo - top), 0.6 * (ga - top) - 4})));
        CHECK(dr.shift == doctest::Approx(wr.draftValueShift + dr.roleShift));
        CHECK(draft_value(defs, p, p.overall, 70) == doctest::Approx(draft_value(defs, "WR", p.overall, 70) + dr.adj));
        CHECK(dr.adj <= 0); // no WR role has a positive shift
        slotOnly += dr.role == "Slot";
        ++n;
    }
    MESSAGE("slot prospects still valued as slot receivers: " << slotOnly << " of " << n);
    // an offensive tackle is worth more than the same player at guard
    CHECK(defs.group("OL").role_shift("LT") > defs.group("OL").role_shift("LG"));
}
