#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

namespace {

// One franchise played through a whole league year once, shared by the tests (the year takes a few
// seconds). Every simulated day is checked for legality on the way.
struct YearRun {
    Franchise f{DataDir(), {"default-32", 2027}};
    std::vector<std::string> problems;
    int days = 0;
    int maxActive = 0, maxOffseason = 0;
    YearRun()
    {
        f.run_league_year([&](const World& w) {
            ++days;
            for (const auto& p : check_rosters(w))
                if (problems.size() < 20) problems.push_back(p);
            for (const auto& t : w.L.teams) {
                const int n = w.count(t.id, Status::Roster);
                if (w.offseason_roster()) maxOffseason = std::max(maxOffseason, n);
                else maxActive = std::max(maxActive, n);
            }
        });
    }
};
YearRun& run()
{
    static YearRun r;
    return r;
}

int count_kind(const World& w, const std::string& kind)
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == kind;
    return n;
}

} // namespace

TEST_CASE("dates: civil date maths and the league year")
{
    CHECK(day_number(1970, 1, 1) == 0);
    CHECK(civil(day_number(2027, 3, 11)).day == 11);
    CHECK(weekday(day_number(2026, 11, 17)) == 2); // a Tuesday
    CHECK(date_label(day_number(2027, 7, 15)) == "Jul 15 2027");
    const YearData yd = load_year_data(DataDir());
    const LeagueYearDates y = resolve_year(yd, 2027, 4, 17, 4, 8);
    CHECK(weekday(y.opener) == 0);
    CHECK(civil(y.opener).month == 9);
    CHECK(y.day_of("cutdown") == y.opener - 12);
    CHECK(weekday(y.day_of("cutdown")) == 2);              // a Tuesday
    CHECK(weekday(y.tradeDeadline) == 2);
    CHECK(y.weekGames.size() == 17);
    CHECK(y.preseasonGames.size() == 4);
    CHECK(y.preseasonGames.back() < y.day_of("cutdown"));
    CHECK(y.playoffRounds.size() == 4);
    CHECK(y.playoffRounds.back() - y.playoffRounds[2] == 14);
    CHECK(y.day_of("season_end") > y.playoffRounds.back());
    CHECK(y.nextStart - y.start == 366); // 2028 is a leap year
    // weekend dates with weekendToMonday move to Monday
    for (int s = 2027; s < 2040; ++s) {
        const LeagueYearDates z = resolve_year(yd, s, 3, 17, 4, 8);
        const int wd = weekday(z.day_of("tag_deadline"));
        CHECK(wd != 0);
        CHECK(wd != 6);
    }
}

TEST_CASE("roster: a full league year stays legal every day [slow]")
{
    auto& r = run();
    CHECK(r.days >= 365);
    for (const auto& p : r.problems) MESSAGE(p);
    CHECK(r.problems.empty());
    CHECK(r.maxActive <= 53);
    CHECK(r.maxOffseason <= 91); // 90 + the international exemption
    const World& w = r.f.w();
    CHECK(w.history.size() == 1);
    CHECK_FALSE(w.history[0].bracket.champion.empty());
    CHECK(w.today == w.year.nextStart);
}

TEST_CASE("roster: the year's transactions happen (draft, waivers, practice squads, IR, elevations, futures)")
{
    const World& w = run().f.w();
    CHECK(count_kind(w, "draft") == 7 * 32 + 32); // 7 rounds + 32 compensatory picks (topped up)
    CHECK(count_kind(w, "udfa") >= 50);
    CHECK(count_kind(w, "waive") > 500);
    CHECK(count_kind(w, "claim") > 0);
    CHECK(count_kind(w, "cleared_waivers") > 300);
    CHECK(count_kind(w, "sign_ps") >= 32 * 16);
    CHECK(count_kind(w, "protect") >= 32);
    CHECK(count_kind(w, "reserve_injured_reserve") > 32);
    CHECK(count_kind(w, "elevate") > 0);
    CHECK(count_kind(w, "futures") >= 32 * 4 /* #81: futures by value and need (5-12 a team in the soak); 4+ here */);
    MESSAGE("draft " << count_kind(w, "draft") << ", waived " << count_kind(w, "waive") << ", claims " << count_kind(w, "claim") << ", IR "
                     << count_kind(w, "reserve_injured_reserve") << ", activations " << count_kind(w, "activate") << ", elevations " << count_kind(w, "elevate")
                     << ", poached " << count_kind(w, "poach") << ", promoted " << count_kind(w, "promote") << ", injuries " << count_kind(w, "injury"));
}

TEST_CASE("roster: service time accrues (6 games on pay = an accrued season)")
{
    const World& w = run().f.w();
    int full = 0, credited = 0;
    for (const auto& [id, f] : w.files)
        if (const SeasonLine* l = f.line_of(2027)) {
            full += l->gamesOnPay >= 6;
            credited += l->gamesOnPay >= 3;
        }
    CHECK(full > 32 * 45);
    CHECK(credited >= full);
}

TEST_CASE("roster: the rules say no (limits, waivers, protections, elevations, IR)")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    // run into the regular season
    f.run_until(w.year.weekGames[1] + 1);
    // the team with the most cap room (the known cap-compliance gap leaves some teams with none; which ones is the roll's)
    std::string team = w.L.teams[0].id;
    for (const auto& t : w.L.teams)
        if (cap_room(w, t.id, cap_season(w)) > cap_room(w, team, cap_season(w))) team = t.id;
    // 53-man limit
    Player* fa = nullptr;
    for (auto& p : w.st.players)
        if (p.status == Status::FreeAgent) { fa = &p; break; }
    REQUIRE(fa);
    while (w.count(team, Status::Roster) < w.rules.roster.rosterSize) {
        Player* x = nullptr;
        for (auto& p : w.st.players)
            if (p.status == Status::FreeAgent && &p != fa) { x = &p; break; }
        const std::string why = sign_player(w, team, x->id, Status::Roster);
        INFO(why);
        REQUIRE(why.empty());
    }
    CHECK_FALSE(sign_player(w, team, fa->id, Status::Roster).empty());
    // a released non-vested player goes on waivers and can't be claimed by his own team
    Player* young = nullptr;
    for (Player* p : w.on_team(team, Status::Roster))
        if (!vested(w, p->id) && w.files.at(p->id).poachedLockUntil <= w.today) { young = p; break; }
    REQUIRE(young);
    const std::string yid = young->id;
    CHECK(release_player(w, team, yid).empty());
    CHECK(w.player(yid)->status == Status::Waivers);
    CHECK_FALSE(claim_player(w, team, yid).empty());
    // protected practice-squad players can't be poached
    std::string other;
    for (const auto& t : w.L.teams)
        if (t.id != team) { other = t.id; break; }
    Player* prot = nullptr;
    for (Player* p : w.on_team(other, Status::PracticeSquad))
        if (w.files.at(p->id).psProtected) { prot = p; break; }
    REQUIRE(prot);
    CHECK(poach_player(w, team, prot->id).find("protected") != std::string::npos);
    // elevations: 2 per game
    auto ps = w.on_team(team, Status::PracticeSquad);
    int ok = 0;
    for (Player* p : ps)
        if (elevate_player(w, team, p->id).empty()) ++ok;
    CHECK(ok <= w.rules.roster.elevationsPerGame);
    CHECK(check_rosters(w).empty());
    // IR: no return before the minimum games
    Player* hurt = w.on_team(team, Status::Roster).front();
    w.file(hurt->id).injuryGames = 5;
    CHECK(place_on_reserve(w, team, hurt->id, Reserve::IR, true).empty());
    w.file(hurt->id).injuryGames = 0;
    CHECK_FALSE(activate_from_reserve(w, team, hurt->id).empty());
}

TEST_CASE("roster: game-day actives are 48 with eight offensive linemen, else 47")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[0]);
    const std::string team = w.L.teams[0].id;
    GameDay gd = game_day_actives(w, team);
    // (preseason injuries, Rob 2026-12-07: a team can be short of healthy bodies on opening day, so at most its healthy count)
    std::size_t healthy = 0;
    for (Player* p : w.on_team(team, Status::Roster)) healthy += !w.injured(*p);
    CHECK(gd.actives.size() == std::min<std::size_t>(gd.offensiveLinemen >= 8 ? 48u : 47u, healthy));
    // hurt linemen until fewer than 8 are healthy
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == "OL" && game_day_actives(w, team).offensiveLinemen >= 8) w.file(p->id).injuryGames = 3;
    gd = game_day_actives(w, team);
    if (gd.offensiveLinemen < 8) CHECK(gd.actives.size() <= 47u);
    const Rules mp = load_rules(DataDir(), "modern-pro");
    CHECK(mp.roster.emergencyThirdQuarterback);
}

TEST_CASE("roster: waiver order is the draft order early, then the standings")
{
    auto& r = run();
    const World& w = r.f.w();
    const auto order = waiver_order(w);
    CHECK(order.size() == 32);
    CHECK(order.back() == w.history[0].bracket.champion); // the offseason order = next draft order: the champion last
}

TEST_CASE("roster: same seed, same year (determinism) [slow]")
{
    Franchise a(DataDir(), {"stage4-8", 99});
    Franchise b(DataDir(), {"stage4-8", 99});
    a.run_league_year();
    b.run_league_year();
    REQUIRE(a.w().log.size() == b.w().log.size());
    bool same = true;
    for (std::size_t i = 0; i < a.w().log.size(); ++i) {
        const auto& x = a.w().log[i];
        const auto& y = b.w().log[i];
        same = same && x.day == y.day && x.kind == y.kind && x.playerId == y.playerId && x.teamId == y.teamId;
    }
    CHECK(same);
    CHECK(season_hash(a.w().history[0]) == season_hash(b.w().history[0]));
}

TEST_CASE("roster: practice-squad protections follow the pro weekly rule (queue 7): up to 4, each with a length")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    REQUIRE(w.rules.roster.practiceSquadProtectionScope == "week");
    f.run_until(w.year.weekGames[1] + 1); // just after week 2's game day
    const int wk = w.current_week();
    // AI teams protected this week only, never more than the limit, and only players another team would poach
    int protectedNow = 0;
    for (const auto& t : w.L.teams) {
        int n = 0;
        for (const Player* p : w.on_team(t.id, Status::PracticeSquad))
            if (w.files.at(p->id).psProtected) {
                ++n;
                CHECK(w.files.at(p->id).psProtectThroughWeek >= wk - 1); // set on week 2's game day; the week has turned
            }
        CHECK(n <= w.rules.roster.practiceSquadProtected);
        protectedNow += n;
    }
    CHECK(protectedNow > 0);
    // the user's lengths: this week only, three weeks, indefinitely
    const std::string team = w.L.teams[0].id;
    auto ps = w.on_team(team, Status::PracticeSquad);
    REQUIRE(ps.size() >= 3);
    for (Player* p : ps) unprotect_player(w, team, p->id);
    CHECK(protect_player(w, team, ps[0]->id, 1).empty());
    CHECK(protect_player(w, team, ps[1]->id, 3).empty());
    CHECK(protect_player(w, team, ps[2]->id, 0).empty());
    CHECK(w.files.at(ps[0]->id).psProtectThroughWeek == wk);
    CHECK(w.files.at(ps[1]->id).psProtectThroughWeek == wk + 2);
    CHECK(w.files.at(ps[2]->id).psProtectThroughWeek == kProtectIndefinitely);
    // a fifth is over the limit
    for (std::size_t i = 3; i < ps.size(); ++i) protect_player(w, team, ps[i]->id, 1);
    int n = 0;
    for (Player* p : ps) n += w.files.at(p->id).psProtected;
    CHECK(n <= w.rules.roster.practiceSquadProtected);
    // two weeks on: "this week" has ended, three weeks and indefinitely still hold
    expire_protections(w, wk + 2);
    CHECK_FALSE(w.files.at(ps[0]->id).psProtected);
    CHECK(w.files.at(ps[1]->id).psProtected);
    CHECK(w.files.at(ps[2]->id).psProtected);
    expire_protections(w, wk + 3);
    CHECK_FALSE(w.files.at(ps[1]->id).psProtected);
    CHECK(w.files.at(ps[2]->id).psProtected);
    // only practice-squad players can be protected
    CHECK_FALSE(protect_player(w, team, w.on_team(team, Status::Roster).front()->id, 1).empty());
}
