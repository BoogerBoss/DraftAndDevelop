// Queue 20 nagging injuries (#33 addition): rolled at the injury for lingering Minor / Moderate types, by proneness and
// healing; each game played on one may add a game, separate from aggravation; the tag and the doctor's note, no odds;
// no endless loop over a season.
#include <doctest/doctest.h>

#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"

using namespace fmgmt;

namespace {

Player* first_healthy(World& w, const std::string& team)
{
    for (Player* p : w.on_team(team, Status::Roster))
        if (w.files.at(p->id).injuryGames == 0) return p;
    return nullptr;
}

} // namespace

TEST_CASE("queue 20: nagging is rolled only for lingering Minor / Moderate types, more often for the injury-prone")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    Player* p = first_healthy(w, w.L.teams[0].id);
    REQUIRE(p);
    const std::size_t pr = static_cast<std::size_t>(w.pd.hidden_index("injury_proneness"));
    const std::size_t he = static_cast<std::size_t>(w.pd.hidden_index("recovery"));
    Rng r(2027, 20);
    auto rate = [&](const std::string& type, const std::string& tier) {
        int n = 0;
        for (int i = 0; i < 4000; ++i) n += roll_nagging(w, *p, type, tier, r);
        return n / 4000.0;
    };
    p->hidden[pr] = 18;
    p->hidden[he] = 3;
    const double prone = rate("hamstring_strain", "Minor");
    p->hidden[pr] = 3;
    p->hidden[he] = 18;
    const double sturdy = rate("hamstring_strain", "Minor");
    CHECK(prone > sturdy + 0.15);
    CHECK(sturdy > 0.0);
    CHECK(rate("hamstring_strain", "Serious") == 0.0); // only Minor and Moderate
    CHECK(rate("concussion", "Minor") == 0.0);         // not a lingering type
    CHECK(rate("acl_tear", "Moderate") == 0.0);
}

TEST_CASE("queue 20: each game played on a nagging injury may add a game; the tag and the doctor's note, never odds")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string team = w.L.teams[1].id;
    Player* p = first_healthy(w, team);
    REQUIRE(p);
    const std::string id = p->id;
    int extended = 0, plain = 0;
    const auto seed0 = w.seed;
    for (int i = 0; i < 400; ++i) {
        w.seed = seed0 + static_cast<decltype(w.seed)>(i); // a fresh roll each trial (the RNG is seed + day + purpose)
        PlayerFile& fl = w.file(id);
        fl.injuryGames = 2;
        fl.injuryHi = 3;
        fl.injuryTier = "Minor";
        fl.injuryType = "hamstring_strain";
        fl.playingThrough = true;
        fl.hurtLimited = false;
        fl.injuryNagging = i % 2 == 0;
        fl.injuryNagExt = 0;
        const int before = w.nagExtensions;
        health_after_game(w, team, {{id, 0.8}});
        (fl.injuryNagging ? extended : plain) += w.nagExtensions - before;
        if (w.nagExtensions > before) {
            CHECK(fl.injuryNagExt == 1);
            CHECK(fl.injuryPlayedOn);
        }
    }
    w.seed = seed0;
    CHECK(plain == 0);                          // only a nagging injury lingers this way
    CHECK(extended > 40);                       // about half the games it wasn't aggravated in
    CHECK(extended < 200);
    // the week's report: the tag, and the note after the first extension
    PlayerFile& fl = w.file(id);
    fl.injuryGames = 2;
    fl.injuryTier = "Minor";
    fl.injuryType = "hamstring_strain";
    fl.injuryNagging = true;
    fl.injuryNagExt = 1;
    health_week(w, team, w.current_week());
    const auto& lines = w.teams.at(team).injuryReports.back().lines;
    bool found = false;
    for (const auto& l : lines)
        if (l.playerId == id) {
            found = true;
            CHECK(l.nagging);
            CHECK(l.note.find("nagging") != std::string::npos);
        }
    CHECK(found);
}

TEST_CASE("queue 20: over a season nobody is stuck in an endless Minor / Moderate injury [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames.back());
    CHECK(w.minorModInjuries > 50);
    CHECK(w.nagRolled > 0);
    CHECK(w.nagRolled * 2 < w.minorModInjuries); // a minority
    CHECK(w.longestMinorModSpell < 20);
    for (const auto& [id, fl] : w.files)
        if (fl.injuryGames > 0 && (fl.injuryTier == "Minor" || fl.injuryTier == "Moderate")) {
            INFO(id);
            CHECK(fl.injuryNagExt < 10);
        }
}
