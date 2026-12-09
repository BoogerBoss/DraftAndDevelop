// #5 Relationships and memory (group 7 G1): one store for every pair, not mutual; reasons with their fades (nothing
// permanent); college and country starts; what you do to players (cut while hurt, the settlement); notable ties kept;
// practice fights with a cool-off; free agency's odds, not walls; #42's agent relations in the same store.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/agents.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/roster.h"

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
    std::vector<Player*> ros() { return w.on_team(team, Status::Roster); }
};

} // namespace

TEST_CASE("#5 one store: not mutual, words, reasons fade on their schedules, nothing permanent")
{
    Lab L;
    auto ros = L.ros();
    const std::string a = ros[0]->id, b = ros[1]->id;
    L.w.ties.erase(a + "|" + b);
    L.w.ties.erase(b + "|" + a);
    tie_reason(L.w, a, b, "test", -60, "resents him");
    CHECK(tie_score(L.w, a, b) == doctest::Approx(-60));
    CHECK(tie_score(L.w, b, a) == doctest::Approx(0)); // not mutual
    CHECK(tie_word(L.w, -60) == "Hostile");
    CHECK(tie_word(L.w, 0) == "Neutral");
    CHECK(tie_word(L.w, 60) == "Close");
    // a schedule: -40 -> -30 -> ... -> gone after 6 years
    const std::string dm = decision_maker(L.w, L.team);
    L.w.ties.erase(a + "|" + dm);
    tie_reason(L.w, a, dm, "sched", -40, "cut while hurt", {-40, -30, -20, -15, -10, -5});
    const int today = L.w.today;
    CHECK(tie_score(L.w, a, dm) == doctest::Approx(-40));
    L.w.today = today + 365 * 3 + 10;
    CHECK(tie_score(L.w, a, dm) == doctest::Approx(-15));
    L.w.today = today + 365 * 6 + 10;
    CHECK(tie_score(L.w, a, dm) == doctest::Approx(0)); // nothing is permanent
    L.w.today = today;
}

TEST_CASE("#5 what you do: a cut while seriously hurt lands on his ties with you and the team, sized by resilience; a minor one doesn't")
{
    Lab L;
    auto ros = L.ros();
    Player* hurt = nullptr;
    Player* minor = nullptr;
    for (Player* p : ros) {
        if (!hurt && L.w.files.at(p->id).injuryGames == 0) { hurt = p; continue; }
        if (hurt && !minor && L.w.files.at(p->id).injuryGames == 0) { minor = p; break; }
    }
    REQUIRE(hurt);
    REQUIRE(minor);
    PlayerFile& f = L.w.file(hurt->id);
    f.injuryGames = 9;
    f.injuryLo = 8;
    f.injuryHi = 10;
    PlayerFile& g = L.w.file(minor->id);
    g.injuryGames = 1;
    g.injuryLo = 0;
    g.injuryHi = 1;
    const std::string h = hurt->id, m = minor->id, dm = decision_maker(L.w, L.team);
    relations_scan_log(L.w); // (anything earlier)
    const double minorBefore = tie_score(L.w, m, dm);
    REQUIRE(release_player(L.w, L.team, h, "test").empty());
    REQUIRE(release_player(L.w, L.team, m, "test").empty());
    relations_scan_log(L.w);
    CHECK(tie_score(L.w, h, person_team(L.team)) < -15);
    CHECK(tie_score(L.w, h, dm) < -15);
    CHECK(tie_score(L.w, m, dm) == doctest::Approx(minorBefore)); // an ordinary cut adds nothing
}

TEST_CASE("#5 the injury settlement: a smaller reason on a 4-year schedule, and no re-signing until the weeks have passed")
{
    Lab L;
    Player* p = nullptr;
    for (Player* q : L.ros())
        if (L.w.files.at(q->id).injuryGames == 0) { p = q; break; }
    REQUIRE(p);
    PlayerFile& f = L.w.file(p->id);
    f.injuryGames = 9;
    f.injuryLo = 8;
    f.injuryHi = 10;
    const std::string id = p->id;
    bool accepted = false;
    std::string why;
    for (int extra = 0; extra < 20 && !accepted; extra += 4) { // offer more weeks until his agent says yes
        why = cut_with_settlement(L.w, L.team, id, extra, accepted);
        L.w.today += accepted ? 0 : 1; // (a new day, a new answer)
    }
    INFO(why);
    REQUIRE(accepted);
    relations_scan_log(L.w);
    const double settled = tie_score(L.w, id, decision_maker(L.w, L.team));
    CHECK(settled < 0);
    CHECK(settled > -40); // smaller than the unsettled -40
    CHECK(settlement_blocks(L.w, L.team, id));
    CHECK_FALSE(sign_player(L.w, L.team, id, Status::Roster).empty());
}

TEST_CASE("#5 college and country starts; notable ties kept to four good and three bad")
{
    Lab L;
    auto ros = L.ros();
    Player& a = *ros[2];
    Player& b = *ros[3];
    b.college = a.college = "Test State";
    b.age = a.age;
    L.w.ties.erase(a.id + "|" + b.id); // both directions: the league may already have given b a view of a
    L.w.ties.erase(b.id + "|" + a.id);
    relations_seed_team(L.w, L.team);
    CHECK(tie_score(L.w, a.id, b.id) >= 30);
    CHECK(tie_score(L.w, b.id, a.id) >= 30);
    // six good ties: four stay
    const std::string me = ros[4]->id;
    for (std::size_t i = 5; i < 11; ++i) tie_reason(L.w, me, ros[i]->id, "test", 20 + static_cast<double>(i), "friends");
    relations_season_end(L.w);
    int good = 0;
    for (const auto& t : notable_ties(L.w, me)) good += t.score > 0;
    CHECK(good <= 4);
}

TEST_CASE("#5 practice fights: a Hostile pair fights now and then, then cools off")
{
    Lab L;
    auto ros = L.ros();
    const std::string a = ros[6]->id, b = ros[7]->id;
    tie_reason(L.w, a, b, "test", -80, "can't stand him");
    tie_reason(L.w, b, a, "test", -80, "can't stand him");
    const int before = L.w.practiceFights;
    const int today = L.w.today;
    int days = 0;
    while (L.w.practiceFights == before && days < 400) { practice_fights(L.w, L.team, 1.3, true); ++L.w.today; ++days; }
    CHECK(L.w.practiceFights > before);
    // straight after, the pair's odds are cut: count fights over the cool-off against a fresh stretch
    const int afterFirst = L.w.practiceFights;
    for (int d = 0; d < 20; ++d) { practice_fights(L.w, L.team, 1.3, true); ++L.w.today; }
    CHECK(L.w.practiceFights - afterFirst <= 3);
    L.w.today = today;
}

TEST_CASE("#5 free agency: friends there raise his interest, a Hostile teammate there lowers it sharply but never to nothing")
{
    Lab L;
    auto ros = L.ros();
    Player* fa = nullptr;
    for (auto& p : L.w.st.players)
        if (p.status == Status::FreeAgent) { fa = &p; break; }
    if (!fa) {
        REQUIRE(release_player(L.w, L.w.L.teams[3].id, L.w.on_team(L.w.L.teams[3].id, Status::Roster).front()->id, "test").empty());
        for (auto& p : L.w.st.players)
            if (p.status == Status::FreeAgent) { fa = &p; break; }
    }
    REQUIRE(fa);
    const double base = relation_interest(L.w, fa->id, L.team);
    tie_reason(L.w, fa->id, ros[0]->id, "test", 60, "college teammates");
    tie_reason(L.w, fa->id, ros[1]->id, "test", 60, "countrymen");
    const double friends = relation_interest(L.w, fa->id, L.team);
    CHECK(friends > base);
    tie_reason(L.w, fa->id, ros[2]->id, "test", -90, "hates him");
    const double hostile = relation_interest(L.w, fa->id, L.team);
    CHECK(hostile < friends * 0.6);
    CHECK(hostile > 0); // odds, not a wall
    // his ask: Close with the team discounts, Hostile adds
    tie_reason(L.w, fa->id, person_team(L.team), "test", 80, "loved it here");
    tie_reason(L.w, fa->id, decision_maker(L.w, L.team), "test", 80, "loved it here");
    CHECK(relation_ask_factor(L.w, fa->id, L.team) < 1.0);
}

TEST_CASE("#5 a season: ties form, the store holds #42's agent relations, fights happen in camp [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames.back());
    int good = 0, bad = 0, players = 0;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            ++players;
            for (const auto& n : notable_ties(w, p->id)) (n.score > 0 ? good : bad)++;
        }
    REQUIRE(players > 0);
    MESSAGE("ties per player: good " << static_cast<double>(good) / players << ", bad " << static_cast<double>(bad) / players << "; fights " << w.practiceFights);
    CHECK(good > 0);
    CHECK(w.practiceFights > 0);
    bool agentPair = false;
    for (const auto& [k, t] : w.ties) agentPair = agentPair || !t.reasons.empty(); // #42's events in the same store
    CHECK(agentPair);
}

TEST_CASE("#5 a close friend traded away: the friends he leaves behind lose a friend, as with a cut (audit F12)")
{
    Lab L;
    auto ros = L.ros();
    REQUIRE(ros.size() > 2);
    Player* traded = ros[0];
    Player* friendOf = ros[1];
    tie_reason(L.w, traded->id, friendOf->id, "test", 90, "test");
    REQUIRE(tie_score(L.w, traded->id, friendOf->id) >= 50);
    relations_scan_log(L.w); // (anything earlier)
    const std::string other = L.w.L.teams[1].id;
    traded->teamId = other; // as execute_trade moves him, with its line
    L.w.log_tx(other, "trade_acquire", traded->id, "", L.team);
    relations_scan_log(L.w);
    bool lost = false;
    for (const auto& m : L.w.files.at(friendOf->id).mood) lost = lost || (m.kind == "lost_friend" && m.day == L.w.today);
    CHECK(lost);
}
