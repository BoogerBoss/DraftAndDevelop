#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/fog.h"
#include "footballmgmt/generator.h"

using namespace fmgmt;

namespace {

struct Fx {
    PlayerDefs defs = load_player_defs(DataDir());
    GeneratorData gen = load_generator_data(DataDir(), defs);
    FogSettings fog = load_fog_settings(DataDir(), defs);
    std::vector<Player> cls;
    std::vector<Player> pros;
    Fx()
    {
        PlayerGenerator g(defs, gen);
        Rng r(2027);
        cls = g.draft_class(32, 2027, r);
        pros = g.roster("NY", 0, 2027, r);
    }
};
const Fx& fx()
{
    static const Fx f;
    return f;
}

ScoutSkills scout(double all, const std::string& id = "S1")
{
    ScoutSkills s;
    s.staffId = id;
    s.athleticism = s.technique = s.mental = s.potential = s.character = s.organisation = all;
    return s;
}

// mean absolute error of the scout's letters (in letter steps) or bands (miss rate) over many players
double letter_error(const std::vector<Player>& ps, const ScoutSkills& sc, int pct)
{
    const auto& f = fx();
    double err = 0;
    int n = 0;
    for (const auto& p : ps) {
        AssessContext ctx{"BOS", &sc, pct, false, true, 7, 2027};
        const auto k = assess(f.fog, f.defs, p, ctx);
        for (const auto& [i, l] : k.letters) {
            err += std::abs(f.fog.letter_index(l.grade) - f.fog.letter_index(f.fog.letter(p.ratings[static_cast<std::size_t>(i)])));
            ++n;
        }
    }
    return n ? err / n : 0;
}

} // namespace

TEST_CASE("fog: assessing every player never changes the truth")
{
    const auto& f = fx();
    const auto before = truth_hash(f.cls) ^ truth_hash(f.pros);
    const ScoutSkills sc = scout(12);
    for (int pct : {0, 20, 40, 60, 80, 100}) {
        for (const auto& p : f.cls) assess(f.fog, f.defs, p, {"NY", &sc, pct, false, true, 1, 2027});
        for (const auto& p : f.pros) assess(f.fog, f.defs, p, {"NY", &sc, pct, true, true, 1, 2027});
    }
    CHECK((truth_hash(f.cls) ^ truth_hash(f.pros)) == before);
}

TEST_CASE("fog: unscouted means nothing — potential 1-99, no verdict, no letters")
{
    const auto& f = fx();
    const ScoutSkills sc = scout(12);
    const auto k = assess(f.fog, f.defs, f.cls[0], {"NY", &sc, 0, false, true, 1, 2027});
    CHECK(k.potentialBand == std::pair<int, int>{1, 99});
    CHECK_FALSE(k.verdict.has_value());
    CHECK_FALSE(k.overallBand.has_value());
    CHECK(k.letters.empty());
    CHECK(k.archetypeGuess.empty());
}

TEST_CASE("fog: no verdict under 25 %; the verdict hones in as % rises (F1)")
{
    const auto& f = fx();
    const ScoutSkills sc = scout(12);
    for (const auto& p : f.cls) {
        const auto lo = assess(f.fog, f.defs, p, {"NY", &sc, 20, false, true, 1, 2027});
        CHECK_FALSE(lo.verdict.has_value());
        const auto mid = assess(f.fog, f.defs, p, {"NY", &sc, 60, false, true, 1, 2027});
        REQUIRE(mid.verdict.has_value());
        CHECK(mid.verdictHistory.size() == 2);
        const auto hi = assess(f.fog, f.defs, p, {"NY", &sc, 90, false, true, 1, 2027});
        CHECK(hi.verdictHistory.size() == 3);
        const std::string& v0 = hi.verdictHistory[0].second;
        CHECK((v0.rfind("Day", 0) == 0 || v0 == "Priority free agent"));
        const std::string& v2 = hi.verdictHistory[2].second;
        CHECK((v2.find("round") != std::string::npos || v2 == "Priority free agent"));
    }
    const auto pro = assess(f.fog, f.defs, f.pros[0], {"BOS", &sc, 80, false, true, 1, 2027});
    REQUIRE(pro.verdict.has_value());
    CHECK(pro.verdict->find("(est.") != std::string::npos);
}

TEST_CASE("fog: more scouting = more letters and truer reads; better scouts read truer at the same %")
{
    const auto& f = fx();
    const ScoutSkills avg = scout(10), poor = scout(3), elite = scout(19);
    std::size_t n30 = 0, n80 = 0;
    for (const auto& p : f.cls) {
        n30 += assess(f.fog, f.defs, p, {"NY", &avg, 30, false, true, 1, 2027}).letters.size();
        n80 += assess(f.fog, f.defs, p, {"NY", &avg, 80, false, true, 1, 2027}).letters.size();
    }
    CHECK(n80 > n30 * 2);
    const double e30 = letter_error(f.cls, avg, 30), e90 = letter_error(f.cls, avg, 90);
    CHECK(e90 < e30);
    const double ePoor = letter_error(f.cls, poor, 60), eElite = letter_error(f.cls, elite, 60);
    MESSAGE("letter error (steps) at 60%: poor " << ePoor << ", elite " << eElite << "; avg scout at 30% " << e30 << ", at 90% " << e90);
    CHECK(eElite < ePoor * 0.75);
}

TEST_CASE("fog: poor scouts are confidently wrong — same band width, more misses")
{
    const auto& f = fx();
    const ScoutSkills poor = scout(2), elite = scout(19);
    double wPoor = 0, wElite = 0;
    int missPoor = 0, missElite = 0, n = 0;
    for (std::uint64_t seed = 1; seed <= 8; ++seed) // eight leagues' noise: misses are rare, one roster is too few (#184)
    for (const auto& p : f.pros) {
        const auto a = assess(f.fog, f.defs, p, {"BOS", &poor, 70, false, true, seed, 2027});
        const auto b = assess(f.fog, f.defs, p, {"BOS", &elite, 70, false, true, seed, 2027});
        // another team's player shows letters (#36); the overall band behind them is the same width for any scout
        REQUIRE(a.overallBand);
        REQUIRE(b.overallBand);
        const double o = p.overall;
        wPoor += a.overallBand->second - a.overallBand->first;
        missPoor += o < a.overallBand->first - 0.5 || o > a.overallBand->second + 0.5;
        wElite += b.overallBand->second - b.overallBand->first;
        missElite += o < b.overallBand->first - 0.5 || o > b.overallBand->second + 0.5;
        ++n;
    }
    CHECK(std::abs(wPoor - wElite) / wElite < 0.05);
    MESSAGE("misses: poor " << missPoor << ", elite " << missElite << " of " << n);
    CHECK(missPoor > missElite * 1.5);
}

TEST_CASE("fog: potential bands - the year width by projection difficulty, the S-curve margin, never under the floor (#25)")
{
    const auto& f = fx();
    const ScoutSkills sc = scout(20);
    for (const auto& p : f.cls) {
        const auto k = assess(f.fog, f.defs, p, {"NY", &sc, 100, false, true, 1, 2027});
        // fully scouted: exactly his year width (about 18 for the easiest at 21, about 30 for the hardest)
        CHECK(k.potentialBand.second - k.potentialBand.first == std::min(98, std::max(1, roundi(potential_year_width(f.fog, p, false)))));
        CHECK(k.potentialBand.second - k.potentialBand.first >= f.fog.bands.potFloor);
        CHECK(k.potentialBand.first >= 1);
        CHECK(k.potentialBand.second <= 99);
        // 0 % shows "?" (no band)
        CHECK_FALSE(assess(f.fog, f.defs, p, {"NY", &sc, 0, false, true, 1, 2027}).potentialKnown);
    }
    // #25 section 4's table (average difficulty): rookie 100 % 24, 50 % 32, 10 % about 40
    Player avg = f.cls.front();
    avg.readability = 0.5;
    avg.age = 21;
    CHECK(potential_year_width(f.fog, avg, false) == doctest::Approx(24));
    CHECK(potential_width(f.fog, avg, 50, false, false) == doctest::Approx(32));
    CHECK(potential_width(f.fog, avg, 10, false, false) == doctest::Approx(40).epsilon(0.02));
    CHECK(potential_width(f.fog, avg, 100, false, true) == doctest::Approx(30)); // an injury that can cost potential: +6
}

TEST_CASE("fog: own players read through their seasonal band; exact only when it has closed (#25 section 2)")
{
    const auto& f = fx();
    const ScoutSkills coach = scout(11, "S9");
    for (const auto& p : f.pros) {
        AssessContext ctx{"NY", &coach, 100, true, true, 1, 2027};
        ctx.ownHalfWidth = 0;
        const auto k = assess(f.fog, f.defs, p, ctx);
        CHECK(k.source == "practice");
        CHECK(k.exact);
        CHECK(k.overallMeter == 4);
        CHECK(k.bands.size() == f.defs.ratings.size());
        for (const auto& [i, b] : k.bands) CHECK(b.first == b.second);
        for (const auto& [i, b] : k.bands) CHECK(b.first == roundi(p.ratings[static_cast<std::size_t>(i)]));
        ctx.ownHalfWidth = 3; // still open: every rating a band 6 wide holding the truth
        const auto open = assess(f.fog, f.defs, p, ctx);
        CHECK_FALSE(open.exact);
        CHECK(open.overallMeter == 3);
        for (const auto& [i, b] : open.bands) {
            CHECK(b.second - b.first <= 6);
            CHECK(b.first <= p.ratings[static_cast<std::size_t>(i)] + 0.5);
            CHECK(b.second >= p.ratings[static_cast<std::size_t>(i)] - 0.5);
        }
        CHECK(open.potentialKnown); // potential is never exact: always a band
        CHECK(open.potentialBand.second - open.potentialBand.first >= f.fog.bands.potOwnFloor);
    }
}

TEST_CASE("fog: deterministic; letters for everyone not on your team, number bands for your own (#36 section 1)")
{
    const auto& f = fx();
    const ScoutSkills sc = scout(12);
    const auto a = assess(f.fog, f.defs, f.cls[3], {"NY", &sc, 55, false, true, 9, 2027});
    const auto b = assess(f.fog, f.defs, f.cls[3], {"NY", &sc, 55, false, true, 9, 2027});
    CHECK(a.verdict == b.verdict);
    CHECK(a.potentialBand == b.potentialBand);
    CHECK(a.letters.size() == b.letters.size());
    CHECK(a.bands.empty());
    const auto c = assess(f.fog, f.defs, f.pros[3], {"BOS", &sc, 55, false, true, 9, 2027});
    CHECK(c.bands.empty()); // another team's pro: letters, and potential as a letter range
    CHECK_FALSE(c.letters.empty());
    CHECK_FALSE(c.potentialLetters.empty());
    AssessContext own{"BOS", &sc, 55, true, true, 9, 2027};
    own.ownHalfWidth = 4;
    const auto o = assess(f.fog, f.defs, f.pros[3], own);
    CHECK(o.letters.empty());
    CHECK_FALSE(o.bands.empty());
    CHECK(o.potentialLetters.empty());
    // another team sees the same player differently
    const auto d = assess(f.fog, f.defs, f.cls[3], {"BOS", &sc, 55, false, true, 9, 2027});
    CHECK((d.overallBand != a.overallBand || d.letters.size() != a.letters.size() || d.potentialBand != a.potentialBand));
}

TEST_CASE("fog: scout bias nudges only the overall grades of the players it fits (P6)")
{
    const auto& f = fx();
    ScoutSkills plain = scout(12), sizeFan = scout(12);
    sizeFan.biases = {"size"};
    double diffHeavy = 0, diffLight = 0;
    int nh = 0, nl = 0;
    for (const auto& p : f.cls) {
        const double shift = bias_shift(f.fog, f.defs, p, sizeFan);
        const auto a = assess(f.fog, f.defs, p, {"NY", &plain, 70, false, true, 1, 2027});
        const auto b = assess(f.fog, f.defs, p, {"NY", &sizeFan, 70, false, true, 1, 2027});
        CHECK(std::abs(shift) <= f.fog.biasMagnitude + 1e-9);
        CHECK(a.letters.size() == b.letters.size()); // per-rating letters are unbiased
        const double d = b.draftValue - a.draftValue;
        if (shift > 0.5) { diffHeavy += d; ++nh; }
        if (shift < -0.5) { diffLight += d; ++nl; }
    }
    REQUIRE(nh > 0);
    REQUIRE(nl > 0);
    CHECK(diffHeavy / nh > 0.3);
    CHECK(diffLight / nl < -0.3);
}

TEST_CASE("boards: the public board ranks the whole class; a director's board disagrees with it")
{
    const auto& f = fx();
    std::vector<const Player*> ps;
    for (const auto& p : f.cls) ps.push_back(&p);
    const auto pub = public_board(f.fog, f.defs, ps, 2027);
    CHECK(pub.size() == ps.size());
    CHECK(pub.front().rank == 1);
    CHECK(pub.back().rank == static_cast<int>(ps.size()));
    const ScoutSkills sc = scout(11);
    std::vector<PlayerKnowledge> ks;
    for (const auto& p : f.cls) ks.push_back(assess(f.fog, f.defs, p, {"NY", &sc, 50, false, false, 3, 2027}));
    std::map<std::string, const PlayerKnowledge*> known;
    for (const auto& k : ks) known[k.playerId] = &k;
    const auto dir = director_board(ps, known, pub);
    CHECK(dir.size() == pub.size());
    int moved = 0;
    std::map<std::string, int> pubRank;
    for (const auto& e : pub) pubRank[e.playerId] = e.rank;
    for (const auto& e : dir) moved += std::abs(e.rank - pubRank[e.playerId]) >= 15;
    CHECK(moved > 10);
}
