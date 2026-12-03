// Coverage scenario tests. The research (reports/NFL zone defender rules.md) names which receiver
// each coverage should leave open; these check that the rules produce it, with the QB holding the
// ball so only the routes and the coverage decide.
#include <doctest/doctest.h>

#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

// Mean separation (yards) of each receiver at `seconds`, over `reps` seeds.
std::array<double, 5> separation_at(const char* play, Coverage cov, double seconds, int reps = 24)
{
    std::array<double, 5> sum{};
    for (int k = 0; k < reps; ++k) {
        PassSetup s;
        s.play = play_id(play);
        s.coverage = cov;
        s.seed = 9100ULL + std::uint64_t(k) * 17ULL;
        PassPlay p(s);
        const Input hold{};
        while (!p.over() && p.world().time() < seconds) p.step(&hold);
        for (int i = 0; i < 5; ++i) sum[std::size_t(i)] += p.separation(i) / kMetresPerYard;
    }
    for (double& v : sum) v /= reps;
    return sum;
}

} // namespace

TEST_CASE("four verticals: spot-drop cover 3 loses a seam, the match call and two-high shells close it")
{
    const auto c3 = separation_at("four_verticals", Coverage::Cover3, 2.6);
    const auto c3m = separation_at("four_verticals", Coverage::Cover3Match, 2.6);
    const auto c2 = separation_at("four_verticals", Coverage::Cover2, 2.6);
    const auto t2 = separation_at("four_verticals", Coverage::Tampa2, 2.6);
    const auto c4 = separation_at("four_verticals", Coverage::Cover4, 1.8);
    const auto c3_early = separation_at("four_verticals", Coverage::Cover3, 1.8);
    MESSAGE("seams at 2.6 s: cover 3 " << c3[1] << "/" << c3[2] << ", match " << c3m[1] << "/" << c3m[2] << ", cover 2 " << c2[1]
                                       << ", tampa 2 " << t2[1] << "; at 1.8 s quarters " << c4[1] << " vs cover 3 " << c3_early[1]);
    CHECK(std::max(c3[1], c3[2]) > 5.0);          // one seam open by design
    CHECK(c3m[1] + c3m[2] < c3[1] + c3[2] - 2.0); // seam carry shrinks the windows
    CHECK(t2[1] + t2[2] < c2[1] + c2[2] - 2.0);   // the Mike runs the deep middle
    CHECK(c4[1] < c3_early[1] - 1.5);             // quarters safeties lock #2 vertical
    CHECK(c3[0] < c3[1] - 2.0);                   // deep-third corners stay on top of the outside go
}

TEST_CASE("smash: the hitch is soft against cover 3 and squatted on by cover 2's hard-flat corner")
{
    const auto c3 = separation_at("smash", Coverage::Cover3, 1.8);
    const auto c2 = separation_at("smash", Coverage::Cover2, 1.8);
    MESSAGE("hitch at 1.8 s: cover 3 " << c3[0] << ", cover 2 " << c2[0]);
    CHECK(c3[0] > 5.0);
    CHECK(c2[0] < 2.5);
}

TEST_CASE("the flat belongs to someone: no coverage leaves a flat route alone")
{
    for (int cov = 0; cov < kCoverageCount; ++cov) {
        const auto s = separation_at("slant_flat", static_cast<Coverage>(cov), 2.6);
        CAPTURE(to_string(static_cast<Coverage>(cov)));
        CHECK(s[1] < 5.0);
        CHECK(s[2] < 5.0);
    }
}

TEST_CASE("every coverage is deterministic: same seed, same play, same hash")
{
    for (int cov = 0; cov < kCoverageCount; ++cov) {
        for (int play = 0; play < static_cast<int>(playbook().size()); ++play) {
            PassSetup s;
            s.play = play;
            s.coverage = static_cast<Coverage>(cov);
            s.full_line = (play % 2) == 1;
            s.seed = 777 + std::uint64_t(play);
            PassPlay a(s), b(s);
            a.run();
            b.run();
            CAPTURE(to_string(s.coverage));
            CHECK(a.hash() == b.hash());
        }
    }
}

TEST_CASE("press: the jam is press rating against release rating")
{
    // Outside receivers' depth at 1.5 s against Cover 1 corners with a strong jam.
    auto depth = [](int release) {
        double sum = 0;
        int n = 0;
        for (int k = 0; k < 120; ++k) {
            PassSetup s;
            s.play = play_id("four_verticals"); // four verticals: a clean vertical release
            s.coverage = Coverage::Cover1;
            s.seed = 6100ULL + std::uint64_t(k) * 7ULL;
            for (auto& d : s.defenders) d.press = 90;
            for (auto& r : s.receivers) r.release = release;
            PassPlay p(s);
            const Input hold{};
            while (!p.over() && p.world().tick() < 90) p.step(&hold);
            sum += (p.world().body(p.receiver(0)).pos.x + p.world().body(p.receiver(3)).pos.x) / kMetresPerYard;
            n += 2;
        }
        return sum / n;
    };
    const double strong = depth(95);
    const double weak = depth(40);
    MESSAGE("outside receivers at 1.5 s vs a 90 press: release 95 -> " << strong << " yd, release 40 -> " << weak << " yd");
    CHECK(strong > weak + 0.1);
}
