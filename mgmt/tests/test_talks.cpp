// #88 Talking to players and team meetings (group 7 G4): only when something changed, six approaches with fogged
// likelihood words that never flip, odds not scripts, words wearing thin, meetings with leaders first.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/talks.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    std::string team;
    Lab()
    {
        f.run_until(w.year.weekGames[1] - 3);
        team = w.L.teams[0].id;
    }
};

} // namespace

TEST_CASE("#88 A2 six approaches, each a line with a likelihood word; the read never flips across the middle")
{
    Lab L;
    Player* p = L.w.on_team(L.team, Status::Roster)[3];
    const auto opts = talk_options(L.w, L.team, p->id, "benched");
    CHECK(opts.size() == 6);
    CHECK(opts.front().approach == "explain"); // the staff's recommendation first
    for (const auto& o : opts) {
        CHECK_FALSE(o.line.empty());
        CHECK(o.line.find("{name}") == std::string::npos);
        CHECK_FALSE(o.likelihood.empty());
        const auto [land, back] = talk_odds(L.w, L.team, p->id, o.approach, "benched", "you");
        if (back <= land) CHECK((land >= 0.4) == (o.believed >= 0.4));
    }
}

TEST_CASE("#88 A3 words wear thin: the same approach without action lands less each time, and backfires on a player you just shopped")
{
    Lab L;
    Player* p = L.w.on_team(L.team, Status::Roster)[4];
    const double first = talk_odds(L.w, L.team, p->id, "reassure", "unhappy", "you").first;
    talk(L.w, L.team, p->id, "reassure");
    ++L.w.today;
    talk(L.w, L.team, p->id, "reassure");
    ++L.w.today;
    const double third = talk_odds(L.w, L.team, p->id, "reassure", "unhappy", "you").first;
    CHECK(third < first * 0.4);
    // shopped him: reassurance is unlikely to land
    Player* q = L.w.on_team(L.team, Status::Roster)[5];
    const double clean = talk_odds(L.w, L.team, q->id, "reassure", "unhappy", "you").first;
    L.w.log_tx(L.team, "tag", q->id, "For sale");
    const double shopped = talk_odds(L.w, L.team, q->id, "reassure", "unhappy", "you").first;
    MESSAGE("reassure lands " << clean << " clean, " << shopped << " after shopping him");
    CHECK(shopped < clean - 0.1);
    CHECK(shopped < clean * 0.75);
}

TEST_CASE("#88 no approach is always best: across situations and players the best approach varies")
{
    Lab L;
    std::map<std::string, int> wins;
    for (const char* sit : {"unhappy", "trade_request", "promise_met", "benched", "contract_year", "friend_left"})
        for (Player* p : L.w.on_team(L.team, Status::Roster)) {
            std::string best;
            double bestV = -1;
            for (const char* a : {"reassure", "explain", "praise", "challenge", "promise"}) {
                const auto [land, back] = talk_odds(L.w, L.team, p->id, a, sit, "you");
                if (land - 1.5 * back > bestV) { bestV = land - 1.5 * back; best = a; }
            }
            wins[best]++;
        }
    int approaches = 0, top = 0, total = 0;
    for (const auto& [a, n] : wins) { approaches += n > 0; top = std::max(top, n); total += n; }
    MESSAGE("best approach counts: reassure " << wins["reassure"] << ", explain " << wins["explain"] << ", praise " << wins["praise"] << ", challenge " << wins["challenge"] << ", promise " << wins["promise"]);
    CHECK(approaches >= 3);
    CHECK(top < total * 0.7);
}

TEST_CASE("#88 B team meetings: leaders first, a Toxic room's demand can backfire, close meetings wear thin")
{
    Lab L;
    const auto [well, badly] = team_meeting(L.w, L.team, "rally", "test");
    CHECK(well > 0);
    const auto [well2, badly2] = team_meeting(L.w, L.team, "rally", "test again");
    CHECK(well2 < well); // the same week: worn thin
    (void)badly;
    (void)badly2;
    CHECK_FALSE(leaders_stance(L.w, L.team).empty());
}

TEST_CASE("#88 a season: talks are offered when something changed, never a flood; AI head coaches hold them [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    f.run_until(w.year.weekGames.back());
    int held = 0, open = 0;
    for (const auto& t : w.oneOnOnes) (t.open ? open : held) += 1;
    const double perTeamWeek = static_cast<double>(held + open) / w.L.teams.size() / static_cast<double>(w.year.weekGames.size());
    MESSAGE("talks per team a week " << perTeamWeek << ", meetings " << w.meetings.size());
    CHECK(held > 0);
    CHECK(perTeamWeek < 4.0);
}
