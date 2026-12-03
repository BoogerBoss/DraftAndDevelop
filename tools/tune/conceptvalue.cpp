// The concept value table (#97 tuning, Rob 2026-12-03: "a good play caller picks the play that actually does best
// against the coverage he expects"; rulebook section 45). N AI games with league-like coordinator dials (as the
// notebook soak rolls them); every dropback (passes, sacks, scrambles; not 2-point tries or plays a flag wiped out)
// scored in expected points added (ep.h: the games' own next-score table), by pass concept x the coverage it met x
// the distance (1-3, 4-6, 7+). Thin cells shrink toward the concept's own value at that distance (k dropbacks of it),
// and that toward the distance's (k again). Also the league's coverage mix by the notebook's five situations - the
// prior a play-caller expects before scouting and today's film. Writes docs/tuning-conceptvalue.txt and the table
// the sim reads, sim/src/concept_value.inc (rebuild after).
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "ep.h"
#include "footballsim/game.h"
#include "footballsim/playbook.h"
#include "footballsim/rng.h"

using namespace fsim;
using namespace tunetools;

namespace {

constexpr double kShrink = 150; // T: dropbacks of prior in a cell (EPA's spread ~1.5 a play: +-0.12 at 150)

int roll_tendency(Pcg32& r)
{
    const Scalar z = r.next_unit() + r.next_unit() + r.next_unit() - Scalar(1.5);
    return std::clamp(int(std::lround(Scalar(10.5) + z * Scalar(10))), 1, 20);
}

int group_of(int dist) { return dist <= 3 ? 0 : dist <= 6 ? 1 : 2; }

} // namespace

int run_conceptvalue(int games)
{
    std::vector<std::vector<PlayRecord>> recs(static_cast<std::size_t>(games));
    par_for_p(games, [&](int g) {
        GameSetup gs;
        gs.seed = 0xC0FFEEULL + std::uint64_t(g) * 7919ULL;
        Pcg32 dials(gs.seed * 0x2545F4914F6CDD1DULL + 97, 0x97d1a1ULL);
        for (Team& t : gs.teams) {
            t.dc.man_lean = 20 + int(dials.next_below(61));
            t.dc.aggression = 20 + int(dials.next_below(61));
            t.oc.tend.pass_first = roll_tendency(dials);
            t.dc.tend.pass_first = roll_tendency(dials);
        }
        Game game(gs);
        game.play_all();
        recs[std::size_t(g)] = game.plays();
    });
    EpTable ep;
    for (const auto& v : recs) add_game(ep, v);

    const PlayLibrary& lib = play_library();
    const int np = int(lib.pass.size());
    // sum / n by [play][group][coverage]; the league's coverage mix by bucket.
    std::vector<double> s(std::size_t(np) * 3 * kCoverageCount), n(s.size());
    std::array<std::array<double, kCoverageCount>, 5> mix{};
    for (const auto& v : recs)
        for (const PlayRecord& p : v) {
            if (!scrimmage(p.kind) || p.down < 1) continue;
            mix[std::size_t(notebook_bucket(p.down, p.distance))][p.coverage] += 1;
            if (p.kind == PlayKind::Run || p.play_id < 0 || p.play_id >= np || !p.counted) continue;
            const std::size_t i = (std::size_t(p.play_id) * 3 + std::size_t(group_of(p.distance))) * kCoverageCount + p.coverage;
            s[i] += epa_of(ep, p);
            n[i] += 1;
        }

    std::string out;
    auto pr = [&out](const char* fmt, auto... a) {
        char buf[512];
        std::snprintf(buf, sizeof buf, fmt, a...);
        out += buf;
    };
    pr("Concept value (#97, rulebook 45): %d AI games, league-like coordinator dials; expected points added a dropback\n", games);
    pr("by concept x coverage x distance (shrunk toward the concept's value with %g dropbacks; n = dropbacks seen).\n", kShrink);
    const char* gname[3] = {"distance 1-3", "distance 4-6", "distance 7+"};
    std::vector<double> val(s.size());
    for (int g = 0; g < 3; ++g) {
        double gs_ = 0, gn = 0;
        for (int c = 0; c < np; ++c)
            for (int k = 0; k < kCoverageCount; ++k) {
                const std::size_t i = (std::size_t(c) * 3 + std::size_t(g)) * kCoverageCount + std::size_t(k);
                gs_ += s[i], gn += n[i];
            }
        const double gmean = gn > 0 ? gs_ / gn : 0;
        pr("\n%s: every dropback %+.3f (n %.0f)\n  %-16s %7s %6s", gname[g], gmean, gn, "concept", "all", "n");
        for (int k = 0; k < kCoverageCount; ++k) pr(" %9s", to_string(Coverage(k)));
        pr("\n");
        for (int c = 0; c < np; ++c) {
            double cs = 0, cn = 0;
            for (int k = 0; k < kCoverageCount; ++k) {
                const std::size_t i = (std::size_t(c) * 3 + std::size_t(g)) * kCoverageCount + std::size_t(k);
                cs += s[i], cn += n[i];
            }
            const double cmean = (cs + kShrink * gmean) / (cn + kShrink);
            for (int k = 0; k < kCoverageCount; ++k) {
                const std::size_t i = (std::size_t(c) * 3 + std::size_t(g)) * kCoverageCount + std::size_t(k);
                val[i] = (s[i] + kShrink * cmean) / (n[i] + kShrink);
            }
            if (cn < 1) continue;
            pr("  %-16s %+7.3f %6.0f", lib.pass_info[std::size_t(c)].id.c_str(), cmean, cn);
            for (int k = 0; k < kCoverageCount; ++k) {
                const std::size_t i = (std::size_t(c) * 3 + std::size_t(g)) * kCoverageCount + std::size_t(k);
                pr(" %+5.2f/%-3.0f", val[i], std::min(999.0, n[i]));
            }
            pr("\n");
        }
    }
    pr("\nThe league's coverage mix by situation (the caller's prior):\n  %-22s", "");
    for (int k = 0; k < kCoverageCount; ++k) pr(" %9s", to_string(Coverage(k)));
    pr("\n");
    const char* bname[5] = {"1st down", "2nd and 1-6", "2nd and 7+", "3rd/4th and 1-3", "3rd/4th and 4+"};
    std::array<std::array<double, kCoverageCount>, 5> share{};
    for (int b = 0; b < 5; ++b) {
        double t = 0;
        for (double v : mix[std::size_t(b)]) t += v;
        pr("  %-22s", bname[b]);
        for (int k = 0; k < kCoverageCount; ++k) {
            share[std::size_t(b)][std::size_t(k)] = t > 0 ? mix[std::size_t(b)][std::size_t(k)] / t : 0;
            pr(" %8.1f%%", 100 * share[std::size_t(b)][std::size_t(k)]);
        }
        pr("\n");
    }
    std::fputs(out.c_str(), stdout);
    if (FILE* f = std::fopen("docs/tuning-conceptvalue.txt", "w")) {
        std::fputs(out.c_str(), f);
        std::fclose(f);
    }
    // The sim's table.
    FILE* f = std::fopen("sim/src/concept_value.inc", "w");
    if (!f) {
        std::printf("(could not write sim/src/concept_value.inc: run from the repo root)\n");
        return 1;
    }
    std::fprintf(f, "// Generated by `tune --conceptvalue %d` (tools/tune/conceptvalue.cpp; docs/tuning-conceptvalue.txt): do not edit.\n", games);
    std::fprintf(f, "// Each pass concept's expected points added a dropback against each coverage (Coverage order), at distance 1-3,\n");
    std::fprintf(f, "// 4-6 and 7+; and the league's coverage mix by the notebook's five situations. Rulebook section 45.\n");
    std::fprintf(f, "static const ConceptValueRow kConceptValue[] = {\n");
    for (int c = 0; c < np; ++c) {
        std::fprintf(f, "    {\"%s\", {", lib.pass_info[std::size_t(c)].id.c_str());
        for (int g = 0; g < 3; ++g) {
            std::fprintf(f, "%s{", g ? ", " : "");
            for (int k = 0; k < kCoverageCount; ++k)
                std::fprintf(f, "%s%.3f", k ? ", " : "", val[(std::size_t(c) * 3 + std::size_t(g)) * kCoverageCount + std::size_t(k)]);
            std::fprintf(f, "}");
        }
        std::fprintf(f, "}},\n");
    }
    std::fprintf(f, "};\nstatic const double kLeagueCoverage[5][%d] = {\n", kCoverageCount);
    for (int b = 0; b < 5; ++b) {
        std::fprintf(f, "    {");
        for (int k = 0; k < kCoverageCount; ++k) std::fprintf(f, "%s%.4f", k ? ", " : "", share[std::size_t(b)][std::size_t(k)]);
        std::fprintf(f, "},\n");
    }
    std::fprintf(f, "};\n");
    std::fclose(f);
    std::printf("\nWrote docs/tuning-conceptvalue.txt and sim/src/concept_value.inc\n");
    return 0;
}
