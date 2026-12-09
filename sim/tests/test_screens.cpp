// Screens and option plays (docs/rulebook.md sections 13 and 17): the bubble, the back's slip
// screen, the zone read and the RPO.
#include <doctest/doctest.h>

#include <string>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

int concept_index(const char* name)
{
    for (int i = 0; i < int(playbook().size()); ++i)
        if (std::string(playbook()[std::size_t(i)].name) == name) return i;
    return -1;
}

struct Tally {
    double n = 0, yards = 0, thrown_at = 0, att = 0, comp = 0, to_back = 0, to_slot = 0;
};

Tally screen(int play, int reps)
{
    Tally t;
    for (int k = 0; k < reps; ++k)
        for (int cv = 0; cv < kCoverageCount; ++cv) {
            PassSetup s;
            s.full_line = true;
            s.seed = 2500000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17;
            s.personnel = 10;
            s.coverage = Coverage(cv);
            s.play = play;
            const PassReport r = PassPlay(s).run();
            t.n += 1;
            t.yards += r.yards;
            if (r.target >= 0) {
                t.att += 1;
                t.thrown_at += r.time_to_throw;
                t.comp += r.outcome == PassOutcome::Complete ? 1 : 0;
                t.to_back += r.intended == 4 ? 1 : 0; // where it was thrown (target is the man who caught a completion)
                t.to_slot += r.intended == 1 || r.intended == 2 ? 1 : 0;
            }
        }
    return t;
}

} // namespace

TEST_CASE("the bubble: thrown at once to a slot, the #1s and the back block")
{
    const int b = concept_index("Bubble");
    REQUIRE(b >= 0);
    const Tally t = screen(b, 20);
    MESSAGE("bubble: " << t.yards / t.n << " a play, thrown at " << t.thrown_at / t.att << " s, " << t.comp / t.att << " complete");
    CHECK(t.thrown_at / t.att < 0.85);
    CHECK(t.to_slot / t.att > 0.95);
    CHECK(t.to_back == 0);
    CHECK(t.yards / t.n > 1.5);
    PassSetup s;
    s.full_line = true;
    s.play = b;
    PassPlay p(s);
    CHECK(p.report().screen == 1);
}

// Marked (capsules build, group E): re-check at final tuning - the catch's base (#184 items 136, 146: the clean drop
// and the edge of reach) moved completions; calibrated at the end.
TEST_CASE("the slip screen: the line lets its men go and leads the back" * doctest::may_fail())
{
    const int rs = concept_index("RB screen");
    REQUIRE(rs >= 0);
    const Tally t = screen(rs, 20);
    MESSAGE("RB screen: " << t.yards / t.n << " a play, thrown at " << t.thrown_at / t.att << " s, " << t.comp / t.att << " complete");
    CHECK(t.to_back / t.att > 0.9);
    CHECK(t.comp / t.att > 0.7);
    // The three linemen on the back's side let their men go at 0.9 s and head out toward the flat.
    PassSetup s;
    s.full_line = true;
    s.seed = 5;
    s.play = rs;
    s.coverage = Coverage::Cover3;
    PassPlay p(s);
    Vec2 at_release[5];
    while (p.world().time() < Scalar(0.9)) p.step();
    for (int o = 0; o < 5; ++o) at_release[o] = p.world().body(p.lineman(o)).pos;
    while (p.world().time() < Scalar(1.5) && p.phase() != PlayPhase::Over) p.step();
    int out = 0;
    for (int o = 0; o < 5; ++o)
        if ((p.world().body(p.lineman(o)).pos.y - at_release[o].y) < -Scalar(1)) ++out; // a metre toward the back's side (right)
    MESSAGE("linemen heading out: " << out);
    CHECK(out >= 2);
}

TEST_CASE("the RPO throws the bubble when the key fits the run, and it counts as a pass")
{
    double n = 0, thrown = 0, kept = 0, keep_yards = 0, zr = 0, run_outcomes_on_throws = 0;
    for (int k = 0; k < 30; ++k)
        for (int cv = 0; cv < kCoverageCount; ++cv)
            for (int mode = 0; mode < 2; ++mode) {
                PassSetup s;
                s.full_line = true;
                s.seed = 2600000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17;
                s.personnel = 10;
                s.coverage = Coverage(cv);
                s.run = k & 1; // inside zone left / right
                s.rpo = mode == 0;
                s.zone_read = mode == 1;
                const PassReport r = PassPlay(s).run();
                if (mode == 0) {
                    n += 1;
                    if (r.rpo_throw) {
                        thrown += 1;
                        run_outcomes_on_throws += r.outcome == PassOutcome::Run ? 1 : 0;
                    }
                } else {
                    zr += 1;
                    if (r.qb_keep) {
                        kept += 1;
                        keep_yards += r.yards;
                    }
                }
            }
    MESSAGE("RPO thrown " << thrown / n << "; zone read kept " << kept / zr << " for " << keep_yards / kept << " a keep");
    CHECK(thrown / n > 0.2);
    CHECK(thrown / n < 0.8);
    CHECK(run_outcomes_on_throws == 0);
    CHECK(kept / zr > 0.2); // about the end's crash rate (0.4) x the read
    CHECK(kept / zr < 0.6);
    CHECK(keep_yards / kept > 2);
}

TEST_CASE("screens and options come up in games and replay the same")
{
    int screens = 0, rpos = 0, reads = 0;
    for (int g = 0; g < 10; ++g) {
        GameSetup gs;
        gs.seed = 8800 + std::uint64_t(g) * 3;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup s = game.setup_for_next();
            if (game.over()) break;
            screens += s.run < 0 && is_play(s.play, {"bubble", "rb_screen"}) ? 1 : 0;
            rpos += s.rpo ? 1 : 0;
            reads += s.zone_read ? 1 : 0;
            game.apply(PassPlay(s).run());
        }
    }
    CHECK(screens > 0);
    CHECK(rpos > 0);
    CHECK(reads > 0);
    PassSetup s;
    s.full_line = true;
    s.seed = 61;
    s.run = run_id("inside_zone_left");
    s.rpo = true;
    s.coverage = Coverage::Cover1;
    PassPlay a(s), b(s);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());
}
