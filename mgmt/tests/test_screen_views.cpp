// Screen views (screen_views.h): each screen's content from the session, the same for any UI. Built with the sim
// (footballmgmt_play). One league into its regular season, read the way the screens read it.
#include <algorithm>
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/screen_views.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

// A league two weeks into the season, Cleveland yours (the prototype's check league is the same config).
GameSession& season_two()
{
    static GameSession* s = [] {
        SessionOptions o;
        o.config = "stage4-8";
        o.seed = 2027;
        o.team = "CLE";
        auto* g = new GameSession(o);
        const auto& wg = g->w().year.weekGames;
        REQUIRE(wg.size() >= 3);
        g->fast_forward(wg[1] + 1);
        return g;
    }();
    return *s;
}

std::string dump(const ui::HomeWeek& h)
{
    std::string t = h.game.heading + "|" + h.game.lastWeek + "|" + h.game.us.record + "|" + h.game.them.id;
    for (const auto& c : h.checklist) t += "|" + c.item + ":" + c.state;
    for (const auto& n : h.needs) t += "|" + n.section + ":" + n.chip;
    for (const auto& d : h.practice) t += "|" + d.kind;
    for (const auto& st : h.starters) t += "|" + st.slot + ":" + st.plays.id + ":" + st.forHurt;
    for (const auto& p : h.injuries) t += "|" + p.id + ":" + p.right;
    for (const auto& a : h.add) t += "|" + a.label + ":" + a.state;
    return t;
}

} // namespace

TEST_CASE("screen views: Home's week reads the next game, the starters and the week [slow]")
{
    GameSession& s = season_two();
    const World& w = s.w();
    const auto h = ui::home_week(s);
    const auto ng = s.next_game();

    // the game
    REQUIRE(h.game.hasGame);
    CHECK(h.game.them.id == ng.opponent);
    CHECK(h.game.us.id == "CLE");
    CHECK(h.game.daysToGo == ng.day - w.today);
    CHECK(h.game.gameDay == (ng.day <= w.today));
    CHECK(h.game.heading.find("WEEK " + std::to_string(ng.week)) == 0);
    CHECK(h.game.lastWeek.rfind("last week: ", 0) == 0); // two weeks in: there was a game

    // the checklist, needs you (every other section once, Home's own to-dos aren't there), seven practice days
    REQUIRE(h.checklist.size() == 6);
    CHECK(h.checklist[2].item == "Game-day 48");
    CHECK(h.checklist[1].item == "Depth chart");
    REQUIRE(h.needs.size() == 6);
    std::set<std::string> secs;
    for (const auto& n : h.needs) {
        secs.insert(n.section);
        CHECK(n.decisions <= n.items);
        CHECK(n.tone == (n.decisions ? ui::Tone::Warn : n.items ? ui::Tone::Muted : ui::Tone::Good));
    }
    CHECK(secs.size() == 6);
    CHECK(!secs.count("Home"));
    REQUIRE(h.practice.size() == 7);
    CHECK(h.practice.front().today);
    int games = 0;
    for (std::size_t i = 0; i < h.practice.size(); ++i) {
        CHECK(h.practice[i].day == w.today + static_cast<int>(i));
        games += h.practice[i].game;
        if (h.practice[i].game) CHECK(h.practice[i].day == ng.day);
    }
    CHECK(games == (ng.day - w.today < 7 ? 1 : 0));

    // the starters (Rob 2026-12-12): your depth chart's base spots and the kicker and punter, each the first healthy
    // player in the spot's order; a stand-in names the hurt starter at the top of the order; an open spot has nobody
    const TeamDepth& td = w.teams.at("CLE").depth;
    std::set<std::string> spots;
    int out = 0, kickers = 0;
    for (const auto& st : h.starters) {
        CHECK(spots.insert(st.side + "/" + st.slot).second);
        kickers += st.slot == "K" || st.slot == "P";
        const std::vector<std::string>* order = nullptr;
        if (td.chart.count(st.package) && td.chart.at(st.package).count(st.slot)) order = &td.chart.at(st.package).at(st.slot);
        if (st.open) { CHECK(st.plays.id.empty()); continue; }
        const Player* p = w.player(st.plays.id);
        REQUIRE(p);
        REQUIRE(order);
        CHECK(p->group == st.group);
        CHECK(p->teamId == "CLE");
        CHECK(w.files.at(p->id).injuryGames <= 0);
        for (const auto& id : *order) { // everyone above him in the order is out
            if (id == p->id) break;
            if (const Player* q = w.player(id); q && q->teamId == "CLE") CHECK(w.files.at(q->id).injuryGames > 0);
        }
        if (!st.forHurt.empty()) {
            ++out;
            CHECK(w.player(order->front())->last == st.forHurt);
        }
    }
    CHECK(kickers == 2);
    CHECK(spots.size() >= 22);
    CHECK(h.checklist[1].ok == (out == 0));

    // the injury report is your hurt players, and nobody else
    for (const auto& p : h.injuries) {
        const PlayerFile& f = w.files.at(p.id);
        CHECK((f.injuryGames > 0 || f.playingThrough));
        CHECK(w.player(p.id)->teamId == "CLE");
    }

    // a read changes nothing: the same view twice
    CHECK(dump(ui::home_week(s)) == dump(h));
}

TEST_CASE("screen views: the section overviews read your team and the league [slow]")
{
    GameSession& s = season_two();
    const World& w = s.w();

    const auto t = ui::team_overview(s);
    CHECK(t.top.section == "Team");
    REQUIRE(t.top.kpis.size() == 5);
    CHECK(t.top.kpis[0].value == std::to_string(w.on_team("CLE", Status::Roster).size()));
    CHECK(t.happy + t.settled + t.unsettled == static_cast<int>(w.on_team("CLE", Status::Roster).size()));
    for (std::size_t i = 1; i < t.development.size(); ++i)
        CHECK(t.development[i - 1].potential - t.development[i - 1].overall >= t.development[i].potential - t.development[i].overall);

    const auto tr = ui::transactions_overview(s);
    CHECK(tr.weakSpots.size() <= 3);
    for (std::size_t i = 1; i < tr.bestUnsigned.size(); ++i) CHECK(tr.bestUnsigned[i - 1].overall >= tr.bestUnsigned[i].overall);
    for (const auto& p : tr.bestUnsigned) CHECK(w.player(p.id)->status == Status::FreeAgent);
    for (const auto& p : tr.block) CHECK(p.age >= 30);
    CHECK(tr.cap.used >= 0.0);

    const auto l = ui::league_overview(s);
    REQUIRE(!l.power.empty());
    int mine = 0;
    for (std::size_t i = 0; i < l.power.size(); ++i) {
        CHECK(l.power[i].rank == static_cast<int>(i) + 1);
        mine += l.power[i].mine;
    }
    CHECK(mine == 1);
    CHECK(l.playoff.size() <= 11);

    const auto st = ui::staff_overview(s);
    CHECK(!st.keyPeople.empty());
    for (const auto& k : st.keyPeople) CHECK((k.fit >= 1 && k.fit <= 99));

    const auto sc = ui::scouting_overview(s);
    for (std::size_t i = 1; i < sc.board.size(); ++i) CHECK(sc.board[i - 1].potential >= sc.board[i].potential);
    for (const auto& p : sc.upcomingFreeAgents) CHECK(w.player(p.id)->teamId != "CLE");

    const auto b = ui::business_overview(s);
    CHECK(b.sample);
    for (const auto& td : ui::section_todos(s, "Business")) CHECK(td.sample);
}

TEST_CASE("screen views: the shell reads your club, the date and the next stop [slow]")
{
    GameSession& s = season_two();
    const World& w = s.w();
    const auto sh = ui::shell(s);
    CHECK(sh.teamId == "CLE");
    CHECK(sh.teamName == w.L.team("CLE").fullName);
    CHECK(sh.primary == w.L.team("CLE").primary);
    CHECK(sh.standing.find(s.standings_now().of("CLE").record()) == 0);
    CHECK(sh.dateLine.find(date_label(w.today)) != std::string::npos);
    CHECK(sh.nextLine.rfind("Next stop: ", 0) == std::string::npos);
    CHECK(sh.daysToNext == s.next_stop().day - w.today);
    CHECK(sh.openTodos == s.open_todos());
    CHECK(sh.openDecisions == s.open_decisions());
    CHECK(sh.stopKind == to_string(s.stop().kind));
    CHECK(!sh.stopScreen.section.empty());
}
