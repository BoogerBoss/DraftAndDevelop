// The booth over whole AI games (#110 C checks): the line files load cleanly; every scrimmage snap gets its set-up and
// live call; every spotted number brackets the truth; the same seed says the same thing; the analyst speaks on some
// snaps, not all; the crowd gets room.
#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <set>

#include "footballcall/broadcast.h"

using namespace fcall;

namespace {
BoothInfo info(std::uint64_t seed)
{
    BoothInfo b;
    b.team = {"Freedom", "Founders"};
    b.city = {"Boston", "Philadelphia"};
    b.seed = seed;
    b.full_name = [](int t, int p) { return std::string(t == 0 ? "Home" : "Away") + " Player" + std::to_string(p + 3); };
    b.last_name = [](int t, int p) { return std::string(t == 0 ? "H" : "A") + std::to_string(p + 3); };
    return b;
}
fsim::GameSetup setup(std::uint64_t seed)
{
    fsim::GameSetup s;
    s.seed = seed;
    s.teams[0].name = "Home";
    s.teams[1].name = "Away";
    return s;
}
} // namespace

TEST_CASE("the line files load with no problems")
{
    const RuleSet rs = load_rules();
    for (const std::string& e : rs.errors()) MESSAGE(e);
    CHECK(rs.errors().empty());
    CHECK(rs.rules().size() > 100);
}

TEST_CASE("a called game: every snap gets its set-up and its live call, the numbers are true, the analyst picks his spots")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    int snaps = 0, analyst = 0, angle = 0, lines = 0;
    double silent = 0, gaps = 0;
    for (std::uint64_t seed : {41ull, 42ull, 43ull}) {
        const Broadcast b = broadcast_game(setup(seed), rs, info(seed));
        const auto& plays = b.game->plays();
        std::map<int, std::set<std::string>> by_snap;
        std::map<int, double> spoken;
        for (const Line& l : b.booth->lines()) {
            by_snap[l.snap].insert(l.slot);
            spoken[l.snap] += l.seconds;
            ++lines;
            CHECK(!l.text.empty());
            CHECK(l.text.find('{') == std::string::npos);
        }
        for (std::size_t i = 0; i < plays.size(); ++i) {
            const fsim::PlayKind k = plays[i].kind;
            if (k != fsim::PlayKind::Pass && k != fsim::PlayKind::Run && k != fsim::PlayKind::Scramble && k != fsim::PlayKind::Sack) continue;
            ++snaps;
            const auto& s = by_snap[int(i)];
            CHECK_MESSAGE(s.count("set-up") == 1, "snap " << i);
            CHECK_MESSAGE(s.count("live") == 1, "snap " << i);
            analyst += s.count("analyst") > 0;
            angle += s.count("angle") > 0;
            gaps += 38;
            silent += std::max(0.0, 38 - spoken[int(i)]);
        }
        for (const Booth::Said& sd : b.booth->spotted()) CHECK_MESSAGE(sd.spoken.contains(sd.truth), sd.truth << " said as " << sd.spoken.text);
    }
    MESSAGE("snaps " << snaps << ", lines " << lines << ", analyst on " << 100.0 * analyst / snaps << "% of snaps, angles " << angle
                     << ", quiet " << 100.0 * silent / gaps << "% of the time between snaps");
    CHECK(analyst > snaps / 10);
    CHECK(analyst < snaps * 3 / 4);
    CHECK(silent / gaps > 0.4);
}

TEST_CASE("the same seed calls the same game")
{
    const RuleSet rs = load_rules();
    const Broadcast a = broadcast_game(setup(7), rs, info(7)), b = broadcast_game(setup(7), rs, info(7));
    REQUIRE(a.booth->lines().size() == b.booth->lines().size());
    for (std::size_t i = 0; i < a.booth->lines().size(); ++i) CHECK(a.booth->lines()[i].text == b.booth->lines()[i].text);
}

TEST_CASE("live set-up: the set-up line comes before the snap, once, and the rest of the snap follows")
{
    const RuleSet rs = load_rules();
    REQUIRE(rs.errors().empty());
    const Broadcast b = broadcast_game(setup(19), rs, info(19), true);
    const auto& plays = b.game->plays();
    std::map<int, std::vector<std::string>> slots;
    for (const Line& l : b.booth->lines()) slots[l.snap].push_back(l.slot);
    int snaps = 0;
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const fsim::PlayKind k = plays[i].kind;
        if (k != fsim::PlayKind::Pass && k != fsim::PlayKind::Run && k != fsim::PlayKind::Scramble && k != fsim::PlayKind::Sack) continue;
        ++snaps;
        const auto& s = slots[int(i)];
        CHECK_MESSAGE(std::count(s.begin(), s.end(), std::string("set-up")) == 1, "snap " << i);
        // The set-up before the live call.
        const auto su = std::find(s.begin(), s.end(), std::string("set-up")), lv = std::find(s.begin(), s.end(), std::string("live"));
        CHECK(su < lv);
    }
    CHECK(snaps > 100);
}
