// #7 Promises with conditions (group 7 G3): windows, close enough, conditions on visible measures, the costs as
// reasons, belief instead of caps, the depth chart honouring them, tags as messages only.
#include <doctest/doctest.h>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/relations.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    std::string team;
    Player* p = nullptr;
    Lab()
    {
        f.run_until(w.year.weekGames[1] - 3);
        team = w.L.teams[0].id;
        // only this test's promise moves the team's credibility (the lead-in's own promises would resolve too)
        std::erase_if(w.promises, [&](const Promise& x) { return x.team == team; });
        for (Player* q : w.on_team(team, Status::Roster))
            if (!w.injured(*q) && q->group != "ST" && q->group != "QB") { p = q; break; }
    }
    // this test's promise: the newest one to its player (an AI extension at season end can add its own after it)
    Promise& last()
    {
        for (auto it = w.promises.rbegin(); it != w.promises.rend(); ++it)
            if (it->team == team && it->playerId == p->id) return *it;
        return w.promises.back();
    }
    void played(int active, int started)
    {
        SeasonLine& l = w.file(p->id).line(w.year.season, team);
        l.gamesActive = last().baseActive + active;
        l.gamesStarted = last().baseStarted + started;
    }
};

PromiseSpec start() { PromiseSpec s; s.commitment = "start"; return s; }

} // namespace

TEST_CASE("#7 R4/R9 a start promise is judged over the window: close enough is kept, a bigger shortfall a partial break, far short the full break [slow]")
{
    for (const auto& [started, want] : std::vector<std::pair<int, std::string>>{{15, "kept"}, {11, "broken"}, {2, "broken"}}) {
        Lab L;
        REQUIRE(L.p);
        REQUIRE(make_promise(L.w, L.team, L.p->id, start()).empty());
        const int cred = L.w.teams.at(L.team).reputation.credibility;
        L.played(16, started);
        resolve_promises(L.w);
        CHECK(L.last().status == want);
        if (started == 15) CHECK(L.w.teams.at(L.team).reputation.credibility > cred);
        if (started == 11) { CHECK(L.last().partial < 1.0); CHECK(L.last().partial > 0.0); }
        if (started == 2) CHECK(L.last().partial == doctest::Approx(1.0));
    }
}

TEST_CASE("#7 injuries never decide a promise: no games available makes it void")
{
    Lab L;
    REQUIRE(make_promise(L.w, L.team, L.p->id, start()).empty());
    const int cred = L.w.teams.at(L.team).reputation.credibility;
    L.played(0, 0);
    resolve_promises(L.w);
    CHECK(L.last().status == "void");
    CHECK(L.w.teams.at(L.team).reputation.credibility == cred);
}

TEST_CASE("#7 conditions: missing his own target costs nothing; breaking it after he met it costs 1.5x [slow]")
{
    // missed
    {
        Lab L;
        PromiseSpec s = start();
        s.measure = "grade";
        s.target = 101; // can't be met
        s.windowGames = 2;
        REQUIRE(make_promise(L.w, L.team, L.p->id, s).empty());
        const int cred = L.w.teams.at(L.team).reputation.credibility;
        for (int g = 0; g < 2; ++g) {
            L.w.file(L.p->id).gameGrades.push_back({L.w.today, 60});
            promises_week(L.w, L.team);
            ++L.w.today;
        }
        CHECK(L.last().status == "missed");
        CHECK(L.w.teams.at(L.team).reputation.credibility == cred);
    }
    // met, then not delivered: broken after he met it
    {
        Lab L;
        PromiseSpec s = start();
        s.measure = "grade";
        s.target = 50;
        s.windowGames = 2;
        REQUIRE(make_promise(L.w, L.team, L.p->id, s).empty());
        for (int g = 0; g < 2; ++g) {
            L.w.file(L.p->id).gameGrades.push_back({L.w.today, 80});
            promises_week(L.w, L.team);
            ++L.w.today;
        }
        CHECK(L.last().status == "met");
        CHECK(promised_start(L.w, L.team, L.p->id));
        CHECK_FALSE(promise_warning(L.w, L.team, L.p->id).empty());
        const int cred = L.w.teams.at(L.team).reputation.credibility;
        L.played(10, 1); // the staff sat him anyway
        resolve_promises(L.w);
        CHECK(L.last().status == "broken_met");
        CHECK(cred - L.w.teams.at(L.team).reputation.credibility == 18);
        CHECK(tie_score(L.w, L.p->id, decision_maker(L.w, L.team)) < -25); // the heavier schedule on his tie with you
    }
}

TEST_CASE("#7 R6 no caps: belief (and the worth in talks) falls as you promise more")
{
    Lab L;
    const double first = promise_value(L.w, L.team, L.p->id, start());
    CHECK(first > 0);
    int made = 0;
    for (Player* q : L.w.on_team(L.team, Status::Roster))
        if (q != L.p && q->group == L.p->group && made < 2) { REQUIRE(make_promise(L.w, L.team, q->id, start()).empty()); ++made; }
    for (Player* q : L.w.on_team(L.team, Status::Roster))
        if (q != L.p && q->group != L.p->group && made < 12) { REQUIRE(make_promise(L.w, L.team, q->id, start()).empty()); ++made; }
    CHECK(promise_value(L.w, L.team, L.p->id, start()) < first * 0.6);
}

TEST_CASE("#7 the staff start a promised player; trading him breaks a no-trade promise; tags cost nothing")
{
    Lab L;
    REQUIRE(make_promise(L.w, L.team, L.p->id, start()).empty());
    build_all_depth_charts(L.w);
    bool starts = false;
    for (const char* pk : {"base_off", "base_def"})
        if (auto it = L.w.teams.at(L.team).depth.chart.find(pk); it != L.w.teams.at(L.team).depth.chart.end())
            for (const auto& [slot, ids] : it->second) starts = starts || (!ids.empty() && ids.front() == L.p->id);
    CHECK(starts);
    for (const auto& t : L.w.depthData.tags) {
        CHECK(t.breakCost == 0);
        CHECK(t.promise == "none");
    }
    PromiseSpec nt;
    nt.commitment = "no_trade";
    Player* q = nullptr;
    for (Player* x : L.w.on_team(L.team, Status::Roster))
        if (x != L.p) { q = x; break; }
    REQUIRE(make_promise(L.w, L.team, q->id, nt).empty());
    const int cred = L.w.teams.at(L.team).reputation.credibility;
    promise_traded(L.w, L.team, q->id);
    CHECK(L.w.promises.back().status == "broken"); // (q's promise, not the Lab player's)
    CHECK(L.w.teams.at(L.team).reputation.credibility == cred - 12);
}

TEST_CASE("#7 a season: placeholder grades are stored, open promises show progress words [slow]")
{
    Lab L;
    PromiseSpec s = start();
    s.measure = "grade";
    s.target = 60;
    s.windowGames = 4;
    REQUIRE(make_promise(L.w, L.team, L.p->id, s).empty());
    L.f.run_until(L.w.year.weekGames[6]);
    CHECK_FALSE(L.w.file(L.p->id).gameGrades.empty());
    const Promise& pr = L.w.promises.back();
    MESSAGE(promise_status_word(L.w, pr) << " / " << promise_progress(L.w, pr));
    CHECK_FALSE(promise_status_word(L.w, pr).empty());
}
