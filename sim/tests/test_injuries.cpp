// #93 in-game injuries (docs/design/proposals/93-in-game-injuries.md; rulebook section 42): the moment on a play from
// what he did, toughness and management's risk weight; the tent; the next man in; playing hurt and aggravating it.
#include <doctest/doctest.h>

#include <map>

#include "footballsim/game.h"

using namespace fsim;

namespace {

struct Tally {
    double games = 0, injuries = 0, returned = 0, aggravated = 0, concussions = 0;
    double rate() const { return games > 0 ? injuries / (2 * games) : 0; }
};

template <class F> Tally play(int n, std::uint64_t base, F set)
{
    Tally t;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = base + std::uint64_t(g);
        set(gs);
        Game game(gs);
        game.play_all();
        t.games += 1;
        for (const GameInjury& gi : game.injuries()) {
            t.injuries += 1;
            t.returned += gi.returned;
            t.aggravated += gi.aggravated;
            t.concussions += gi.severity == InjuryClass::Concussion;
        }
    }
    return t;
}

template <class F> void every_player(Team& t, F f)
{
    f(t.qb);
    f(t.backup_qb);
    for (auto& r : t.receivers) f(r);
    f(t.tight_end);
    for (auto& r : t.line) f(r);
    for (auto& r : t.rush) f(r);
    for (auto& r : t.defenders) f(r);
    for (auto& r : t.backers) f(r);
    f(t.bench.rb);
    f(t.bench.wr);
    f(t.bench.db);
    f(t.bench.lb);
    f(t.bench.ol);
    f(t.bench.edge);
    f(t.bench.tackle);
    for (auto& r : t.st_core) f(r);
}

} // namespace

TEST_CASE("#93 injuries happen on plays at about management's league rate; off, none" * doctest::test_suite("slow"))
{
    const Tally on = play(60, 93100, [](GameSetup&) {});
    MESSAGE("injuries a team-game " << on.rate() << "; back in hurt " << on.returned / on.injuries << ", aggravated " << on.aggravated / on.injuries
                                    << ", concussions " << on.concussions / on.injuries);
    CHECK(on.rate() > 1.9);
    CHECK(on.rate() < 3.2);
    const Tally off = play(10, 93100, [](GameSetup& gs) { gs.rules.injuries.on = false; });
    CHECK(off.injuries == 0);
}

TEST_CASE("#93 the risk weight moves the injury rate; toughness no longer does (#184 item 30)" * doctest::test_suite("slow"))
{
    auto tough = [](int v) {
        return play(80, 93200, [=](GameSetup& gs) {
            for (Team& t : gs.teams) every_player(t, [=](auto& r) { r.toughness = v; });
        });
    };
    auto risk = [](Scalar v) {
        return play(80, 93200, [=](GameSetup& gs) {
            for (Team& t : gs.teams) every_player(t, [=](auto& r) { r.injury_risk = v; });
        });
    };
    const Tally soft = tough(40), hard = tough(99), low = risk(Scalar(0.5)), high = risk(Scalar(2));
    MESSAGE("a team-game: toughness 40 " << soft.rate() << ", 99 " << hard.rate() << "; risk 0.5 " << low.rate() << ", 2 " << high.rate());
    // #184 item 30 (2026-12-07): toughness is out of the in-game injury chance (it keeps wear, the dip and playing hurt).
    CHECK(soft.rate() == doctest::Approx(hard.rate()).epsilon(0.15));
    CHECK(high.rate() > 2.5 * low.rate());
}

TEST_CASE("#93 the tent: Serious and concussions never come back; a man out plays no more snaps; the backup QB comes in" * doctest::test_suite("slow"))
{
    int checked = 0, back = 0, qb2 = 0;
    for (int g = 0; g < 30; ++g) {
        GameSetup gs;
        gs.seed = 93300 + std::uint64_t(g);
        gs.teams[0].qb.injury_risk = 300; // he'll go down early
        Game game(gs);
        std::map<std::pair<int, int>, int> snaps_out; // (team, person) -> his snaps when he went out for good
        std::size_t seen = 0;
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            game.play_next();
            for (int t = 0; t < 2; ++t)
                for (int p = 0; p < kPeople; ++p)
                    if (game.load(t, p).hurt == 2 && !snaps_out.count({t, p})) snaps_out[{t, p}] = game.load(t, p).snaps;
            seen = game.injuries().size();
        }
        (void)seen;
        for (const auto& [k, s] : snaps_out) {
            // (The backup QB hurt too plays on: no third quarterback in the sim - the fallback when nobody healthy is left.)
            if (k.second == kPersonQB2 && game.load(k.first, kPersonQB).hurt == 2) continue;
            // (Likewise the line: one swing lineman, so with another lineman hurt - the swing man himself or one he went
            // in for - the man out for good can be the one left to play on.)
            if ((k.second >= kPersonLine && k.second < kPersonLine + 5) || k.second == kPersonBenchOL) {
                bool other_ol = false;
                for (const GameInjury& gi : game.injuries())
                    if (gi.team == k.first && gi.person != k.second &&
                        ((gi.person >= kPersonLine && gi.person < kPersonLine + 5) || gi.person == kPersonBenchOL))
                        other_ol = true;
                if (other_ol) continue;
            }
            // (The defensive line the same: two bench men, edge and tackle, so with another lineman of his hurt the bench
            // can run dry and the man out for good is the one left to play on.)
            auto dl = [](int p) { return (p >= kPersonRush && p < kPersonRush + 4) || p == kPersonBenchEdge || p == kPersonBenchDT; };
            if (dl(k.second)) {
                bool other_dl = false;
                for (const GameInjury& gi : game.injuries())
                    if (gi.team == k.first && gi.person != k.second && dl(gi.person)) other_dl = true;
                if (other_dl) continue;
            }
            INFO("team " << k.first << " " << person_name(k.second) << " seed " << gs.seed);
            CHECK(game.load(k.first, k.second).snaps == s);
            ++checked;
        }
        for (const GameInjury& gi : game.injuries()) {
            if (gi.severity == InjuryClass::Serious || gi.severity == InjuryClass::Concussion) CHECK_FALSE(gi.returned);
            back += gi.returned;
        }
        qb2 += game.load(0, kPersonQB2).snaps > 0;
    }
    MESSAGE("men out for good checked " << checked << ", back in hurt " << back << ", games the backup QB played " << qb2 << " of 30");
    CHECK(checked > 30);
    CHECK(back > 10);
    CHECK(qb2 > 20);
}

TEST_CASE("#93 playing hurt: a man back in plays snaps hurt and can aggravate it" * doctest::test_suite("slow"))
{
    // Everyone fragile, so plenty come back hurt.
    const Tally t = play(40, 93400, [](GameSetup& gs) {
        for (Team& tm : gs.teams) every_player(tm, [](auto& r) { r.injury_risk = Scalar(3); });
    });
    int hurt_snaps = 0;
    for (int g = 0; g < 5; ++g) {
        GameSetup gs;
        gs.seed = 93400 + std::uint64_t(g);
        for (Team& tm : gs.teams) every_player(tm, [](auto& r) { r.injury_risk = Scalar(3); });
        Game game(gs);
        game.play_all();
        for (const GameInjury& gi : game.injuries())
            if (gi.returned) hurt_snaps += gi.hurt_snaps;
    }
    MESSAGE("injuries " << t.injuries << ", back in hurt " << t.returned << ", aggravated " << t.aggravated << "; hurt snaps in 5 games " << hurt_snaps);
    CHECK(t.returned > 0);
    CHECK(t.aggravated > 0);
    CHECK(t.aggravated < t.returned);
    CHECK(hurt_snaps > 0);
}

TEST_CASE("#93 a game with injuries replays exactly")
{
    for (std::uint64_t seed : {93501ull, 93502ull}) {
        GameSetup gs;
        gs.seed = seed;
        Game a(gs), b(gs);
        a.play_all();
        b.play_all();
        CHECK(a.hash() == b.hash());
        CHECK(a.injuries().size() == b.injuries().size());
    }
}

TEST_CASE("a hurt tight end's slot blocks with the man who plays it (audit F21)")
{
    // With the tight end out, the receiver in his slot blocks: his own card, not the tight end's less 10.
    Team t;
    t.te_block = LinemanRatings::overall(80, 115);
    auto slot_man = [](int block) {
        SkillRatings s;
        s.blocking = block;
        s.weight = 100;
        for (Rating r : {Rating::Strength, Rating::PassBlockPower, Rating::PassBlockTechnique, Rating::PassBlockFootwork, Rating::RunBlockPower,
                         Rating::RunBlockTechnique, Rating::RunBlockFootwork, Rating::Anchor})
            s.card.set(r, block);
        return s;
    };
    const LinemanRatings weak = slot_blocker(slot_man(30)), strong = slot_blocker(slot_man(90));
    const LinemanRatings stand_in = backup_of(t.te_block, 10); // what he blocked with before
    MESSAGE("slot man at 30: technique " << weak.technique << ", strength " << weak.strength << "; at 90: " << strong.technique << ", "
                                         << strong.strength << "; the old stand-in " << stand_in.technique);
    CHECK(weak.technique == 30);
    CHECK(strong.technique == 90);
    CHECK(weak.strength == 30);
    CHECK(strong.anchor == 90);
    CHECK(strong.run_power == 90);
    CHECK(weak.technique != stand_in.technique);
    CHECK(strong.technique != stand_in.technique);
    CHECK(weak.weight == doctest::Approx(100));
    // With no card (sim-only teams) his blocking rating sets the set.
    SkillRatings plain;
    plain.blocking = 45;
    CHECK(slot_blocker(plain).technique == 45);
}
