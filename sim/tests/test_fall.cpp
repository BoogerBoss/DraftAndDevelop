// Falling forward (docs/rulebook.md section 18): the ball goes down ahead of the carrier by the
// collision's momentum - his speed, weight, trucking and balance against the tacklers' weight, hit
// power, tackling and willingness - and he may reach it out for the line to gain.
#include <doctest/doctest.h>

#include "footballsim/passplay.h"

using namespace fsim;

namespace {

struct Carry {
    double after = 0, fall = 0, n = 0, reached = 0, conv = 0;
};

// Designed runs from 11 personnel across the coverages; `edit` changes the setup.
template <class F>
Carry carries(F edit, int reps = 40, int down = 1, int to_go = 10)
{
    Carry c;
    for (int k = 0; k < reps; ++k) {
        for (int cv = 0; cv < kCoverageCount; ++cv) {
            for (int r = 0; r < int(run_book().size()); ++r) {
                PassSetup s;
                s.full_line = true;
                s.seed = 610000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17 + std::uint64_t(r);
                s.personnel = 11;
                s.te_side = (k & 1) ? 1 : -1;
                s.coverage = Coverage(cv);
                s.run = r;
                s.down = down;
                s.to_go = to_go;
                edit(s);
                PassPlay p(s);
                const PassReport rep = p.run();
                if (!rep.run || rep.scramble || rep.touchdown || rep.out_of_bounds || rep.fumbled || rep.contact_yards < -50 || !p.contact()) continue;
                c.n += 1;
                c.after += rep.yards - rep.contact_yards;
                c.fall += p.contact()->stats().fall / kMetresPerYard;
                c.reached += p.contact()->stats().reached ? 1 : 0;
                c.conv += rep.yards >= to_go ? 1 : 0;
            }
        }
    }
    return c;
}

} // namespace

TEST_CASE("a big, trucking back falls forward further than a small one" * doctest::test_suite("slow"))
{
    const Carry avg = carries([](PassSetup&) {});
    const Carry power = carries([](PassSetup& s) {
        s.receivers[4].weight = 108;
        s.receivers[4].leg_drive = 95;
        s.receivers[4].balance = 90;
    });
    const Carry scat = carries([](PassSetup& s) {
        s.receivers[4].weight = 86;
        s.receivers[4].leg_drive = 45;
        s.receivers[4].balance = 60;
    });
    MESSAGE("yards after contact / fall: average " << avg.after / avg.n << " / " << avg.fall / avg.n << ", power " << power.after / power.n << " / "
                                                    << power.fall / power.n << ", scat " << scat.after / scat.n << " / " << scat.fall / scat.n);
    // NFL ~2.9; 2.07 before falling forward, 2.75 with the pile measured at the first grip, 2.3 with
    // it measured at the down and gang tackles stopping him (Rob 2026-11-19).
    CHECK(avg.after / avg.n > 2.15);
    CHECK(avg.after / avg.n < 3.3);
    CHECK(power.after / power.n > scat.after / scat.n + 0.5);
    CHECK(power.fall / power.n > scat.fall / scat.n + 0.15);
}

TEST_CASE("trucking alone moves the pile; a square, willing tackler stops it" * doctest::test_suite("slow"))
{
    const Carry lo = carries([](PassSetup& s) { s.receivers[4].leg_drive = 40; });
    const Carry hi = carries([](PassSetup& s) { s.receivers[4].leg_drive = 99; });
    MESSAGE("fall: trucking 40 " << lo.fall / lo.n << ", 99 " << hi.fall / hi.n);
    CHECK(hi.fall / hi.n > lo.fall / lo.n + 0.08);
    const Carry ankles = carries([](PassSetup& s) {
        for (auto& d : s.defenders) d.willingness = 5;
    });
    const Carry square = carries([](PassSetup& s) {
        for (auto& d : s.defenders) {
            d.willingness = 95;
            d.hit_power = 95;
        }
    });
    MESSAGE("fall: ankle tacklers " << ankles.fall / ankles.n << ", square hitters " << square.fall / square.n);
    CHECK(ankles.fall / ankles.n > square.fall / square.n + 0.1);
}

TEST_CASE("balance keeps him up and falling forward" * doctest::test_suite("slow"))
{
    const Carry lo = carries([](PassSetup& s) { s.receivers[4].balance = 40; });
    const Carry hi = carries([](PassSetup& s) { s.receivers[4].balance = 99; });
    MESSAGE("yards after contact: balance 40 " << lo.after / lo.n << ", 99 " << hi.after / hi.n);
    CHECK(hi.after / hi.n > lo.after / lo.n + 0.08); // about 0.13: most tackles are settled before balance matters
}

TEST_CASE("a gang tackle stops his fall")
{
    double gang = 0, ng = 0, one = 0, n1 = 0;
    for (int k = 0; k < 40; ++k) {
        for (int cv = 0; cv < kCoverageCount; ++cv) {
            for (int r = 0; r < int(run_book().size()); ++r) {
                PassSetup s;
                s.full_line = true;
                s.seed = 620000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17 + std::uint64_t(r);
                s.personnel = 11;
                s.coverage = Coverage(cv);
                s.run = r;
                PassPlay p(s);
                const PassReport rep = p.run();
                if (!rep.run || rep.touchdown || rep.out_of_bounds || rep.fumbled || !p.contact()) continue;
                const ContactStats& st = p.contact()->stats();
                if (st.pile >= 2) {
                    gang += st.fall / kMetresPerYard;
                    ++ng;
                } else if (st.pile == 1) {
                    one += st.fall / kMetresPerYard;
                    ++n1;
                }
            }
        }
    }
    MESSAGE("fall: one tackler " << one / n1 << " yd (" << n1 << "), two or more " << gang / ng << " yd (" << ng << ")");
    REQUIRE(ng > 50);
    CHECK(gang / ng < one / n1 - 0.25);
}

TEST_CASE("he reaches for the line to gain on 3rd and short, by his tendency" * doctest::test_suite("slow"))
{
    const Carry never = carries([](PassSetup& s) { s.receivers[4].reach_for_it = 0; }, 40, 3, 2);
    const Carry always = carries([](PassSetup& s) { s.receivers[4].reach_for_it = 100; }, 40, 3, 2);
    MESSAGE("3rd and 2: reached " << always.reached / always.n << ", converted " << always.conv / always.n << " vs " << never.conv / never.n);
    CHECK(never.reached == 0);
    CHECK(always.reached > 0);
    CHECK(always.conv > never.conv);
}
