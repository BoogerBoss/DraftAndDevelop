// FS2-FS8: the knowledge layer (#25, #36): three tracks per team per player, public floors, gains on top, joins (your
// physical, the arrival band), the league-year fall, the migration from one %, own-player bands and the AI's beliefs.
#include <doctest/doctest.h>

#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
};

Player* someone(World& w, const std::string& team, bool starter)
{
    for (auto& p : w.st.players)
        if (on_team(p, team) && p.yearsPro >= 1 && p.overall < 85 && (p.snapsLastSeason >= 500) == starter) return &p;
    return nullptr;
}

} // namespace

TEST_CASE("knowledge: public floors by player type (#25 section 4, #36 section 4)")
{
    Lab L;
    const Json& F = L.w.fog.tracks.at("floors");
    // prospects by the consensus board; international or new to the game the lowest
    int r1 = 0, late = 0, unknown = 0;
    for (const Player* p : L.w.st.draft_class()) {
        const int rank = consensus_rank(L.w, p->id);
        const double fl = public_floor(L.w, *p, TrFootball);
        if (p->international || p->bg.newToGame) { CHECK(fl == F.at("football").value("prospectUnknown", 0.0)); ++unknown; }
        else if (rank > 0 && rank <= 32) { CHECK(fl == F.at("football").value("prospectR1", 0.0)); ++r1; }
        else if (rank == 0 || rank > 128) { CHECK(fl == F.at("football").value("prospectLate", 0.0)); ++late; }
        CHECK(public_floor(L.w, *p, TrCharacter) <= F.at("character").value("prospectR1", 0.0));
    }
    CHECK(r1 > 20);
    CHECK(late > 50);
    // pros: a backup 40, a starter 50 at the league year, an established starter 80
    const Player* backup = someone(L.w, L.B, false);
    REQUIRE(backup);
    CHECK(public_floor(L.w, *backup, TrFootball) == doctest::Approx(F.at("football").value("backup", 0.0)));
    CHECK(public_floor(L.w, *backup, TrCharacter) == doctest::Approx(F.at("character").value("pro", 0.0)));
    CHECK(public_floor(L.w, *backup, TrMedical) == doctest::Approx(F.at("medical").value("pro", 0.0)));
}

TEST_CASE("knowledge: others' players at the floor plus your work; own players fully known after a year; medical needs your physical")
{
    Lab L;
    Player* p = someone(L.w, L.B, false);
    REQUIRE(p);
    const double floor = public_floor(L.w, *p, TrFootball);
    CHECK(known_pct(L.w, L.A, *p, TrFootball) == doctest::Approx(floor));
    knowledge_gain(L.w, L.A, *p, {10, 5, 80});
    CHECK(known_pct(L.w, L.A, *p, TrFootball) == doctest::Approx(floor + 10));
    CHECK(known_pct(L.w, L.A, *p, TrMedical) == doctest::Approx(L.w.fog.medicalCap)); // records alone stop at 90
    knowledge_gain(L.w, L.A, *p, {500, 0, 0});
    CHECK(known_pct(L.w, L.A, *p, TrFootball) == doctest::Approx(100));
    // his own team: a veteran of the team is fully known
    if (p->yearsWithTeam >= 1) {
        CHECK(known_pct(L.w, L.B, *p, TrFootball) == doctest::Approx(100));
        CHECK(known_pct(L.w, L.B, *p, TrMedical) == doctest::Approx(100));
    }
}

TEST_CASE("knowledge: a join starts from your read (the arrival band), your physical gives medical 100; the league year falls")
{
    Lab L;
    Player* p = someone(L.w, L.B, true);
    REQUIRE(p);
    knowledge_gain(L.w, L.A, *p, {20, 0, 0});
    const double had = known_pct(L.w, L.A, *p, TrFootball);
    p->teamId = L.A; // he joins A (as a trade would)
    p->yearsWithTeam = 0;
    knowledge_daily(L.w);
    const Known* k = known_of(L.w, L.A, p->id);
    REQUIRE(k);
    CHECK(k->physical);
    CHECK(known_pct(L.w, L.A, *p, TrMedical) == doctest::Approx(100));
    CHECK(known_pct(L.w, L.A, *p, TrFootball) == doctest::Approx(had));
    CHECK(k->arrivalBand == doctest::Approx(others_half_width(L.w.fog, had)));
    CHECK(L.w.files.at(p->id).knownTeam == L.A);
    // B now sees him as another team's player; at the league year B's read falls (never below the floor)
    knowledge_gain(L.w, L.B, *p, {0, 0, 0});
    Known& kb = known(L.w, L.B, p->id);
    kb.pct = {100, 100, 100};
    knowledge_new_league_year(L.w);
    const Json& fall = L.w.fog.tracks.at("fall");
    CHECK(known_of(L.w, L.B, p->id)->pct[TrFootball] == doctest::Approx(100 - fall.value("football", 0.0)));
    CHECK(known_of(L.w, L.B, p->id)->pct[TrCharacter] == doctest::Approx(100 - fall.value("character", 0.0)));
    CHECK(known_pct(L.w, L.B, *p, TrFootball) >= public_floor(L.w, *p, TrFootball));
    // A's own read doesn't fall
    CHECK(known_pct(L.w, L.A, *p, TrFootball) == doctest::Approx(had));
}

TEST_CASE("knowledge: the migration - the old single % becomes football; character and medical start at their floors")
{
    Lab L;
    Player* other = someone(L.w, L.B, false);
    Player* mine = someone(L.w, L.A, false);
    REQUIRE(other);
    REQUIRE(mine);
    L.w.know.clear();
    migrate_knowledge(L.w, {{L.A, {{other->id, 63}, {mine->id, 88}}}});
    CHECK(known_pct(L.w, L.A, *other, TrFootball) == doctest::Approx(std::max(63.0, public_floor(L.w, *other, TrFootball))));
    CHECK(known_pct(L.w, L.A, *other, TrCharacter) == doctest::Approx(public_floor(L.w, *other, TrCharacter)));
    CHECK(known_pct(L.w, L.A, *other, TrMedical) == doctest::Approx(public_floor(L.w, *other, TrMedical)));
    CHECK(known_pct(L.w, L.A, *mine, TrFootball) == doctest::Approx(88));
    CHECK(known_pct(L.w, L.A, *mine, TrMedical) == doctest::Approx(100));
}
