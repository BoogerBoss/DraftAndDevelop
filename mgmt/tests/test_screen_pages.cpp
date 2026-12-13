// The built screens as pages (screen_pages.h): every page builds from a live league, its numbers are the session's,
// and its commands do what they say. Built with the sim (footballmgmt_play). One league into its regular season.
#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <string>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

// A league two weeks into the season, Cleveland yours (the prototype's check league).
GameSession& league()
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

// Every button and cell action of a page.
void each_action(const ui::Page& p, const std::function<void(const std::string&)>& fn)
{
    for (const auto& b : p.blocks) {
        for (const auto& x : b.buttons) fn(x.action);
        for (const auto& r : b.rows)
            for (const auto& c : r) {
                fn(c.action);
                for (const auto& x : c.buttons) fn(x.action);
            }
    }
    for (const auto& x : p.face) fn(x.action);
}

bool has_text(const ui::Page& p, const std::string& t)
{
    for (const auto& b : p.blocks) {
        if (b.title.find(t) != std::string::npos) return true;
        for (const auto& s : b.text)
            if (s.text.find(t) != std::string::npos) return true;
        for (const auto& r : b.rows)
            for (const auto& c : r)
                for (const auto& l : c.lines)
                    if (l.text.find(t) != std::string::npos) return true;
    }
    return false;
}

// A table's columns and every row's cells agree.
void check_tables(const ui::Page& p)
{
    for (const auto& b : p.blocks)
        if (b.kind == ui::Block::Kind::Table)
            for (const auto& r : b.rows) CHECK(r.size() == b.cols.size());
}

} // namespace

TEST_CASE("screen pages: the Game week screens build, and their tables are whole [slow]")
{
    GameSession& s = league();
    struct S { const char* sec; const char* scr; ui::PageArgs a; };
    const S all[] = {{"Home", "Calendar", {}}, {"Home", "Calendar", {{"month", "1"}}}, {"Home", "Recap", {}}, {"Home", "Recap", {{"view", "Win probability"}}},
                     {"Home", "Recap", {{"view", "Scores"}}}, {"Home", "Recap", {{"view", "Standings"}}}, {"Home", "Recap", {{"view", "Around the league"}}},
                     {"Home", "Game plan", {}}, {"Home", "Reports", {}}, {"Home", "Reports", {{"view", "Practice"}}}, {"Team", "Depth chart", {}},
                     {"Team", "Depth chart", {{"pkg", "3"}}}};
    for (const S& x : all) {
        CAPTURE(x.scr);
        REQUIRE(ui::page_built(x.sec, x.scr));
        const ui::Page p = ui::page(s, x.sec, x.scr, x.a);
        CHECK(p.built);
        CHECK(!p.blocks.empty());
        check_tables(p);
        // every action is a navigation, a setting, or a command this page knows
        each_action(p, [&](const std::string& a) {
            if (a.empty() || a.rfind("go:", 0) == 0 || a.rfind("arg:", 0) == 0) return;
            const std::string verb = a.substr(0, a.find('\t'));
            CHECK((verb == "plan" || verb == "depth" || verb == "advice"));
        });
    }
    CHECK(ui::page(s, "Business", "Owner", {}).built); // M5 (2026-12-12): built
    CHECK_FALSE(ui::page(s, "Business", "Nowhere", {}).built);
}

TEST_CASE("screen pages: the calendar's month shows our games with their results [slow]")
{
    GameSession& s = league();
    const World& w = s.w();
    // the month of week 1's game
    const int g1 = w.year.weekGames[0];
    const CivilDate today = civil(w.today), then = civil(g1);
    const int off = (then.year - today.year) * 12 + then.month - today.month;
    const ui::Page p = ui::page(s, "Home", "Calendar", {{"month", std::to_string(off)}});
    const ui::Block* grid = nullptr;
    for (const auto& b : p.blocks)
        if (b.kind == ui::Block::Kind::Table) grid = &b;
    REQUIRE(grid);
    CHECK(grid->cols.size() == 7);
    // week 1's game: played, so it has a result and opens its box score
    bool found = false;
    for (const auto& r : grid->rows)
        for (const auto& c : r)
            if (!c.lines.empty() && c.lines[0].text.rfind(std::to_string(then.day), 0) == 0 && c.action.rfind("arg:box=", 0) == 0) found = true;
    CHECK(found);
    // its box score
    std::string box;
    for (const auto& r : grid->rows)
        for (const auto& c : r)
            if (c.action.rfind("arg:box=", 0) == 0 && box.empty()) box = c.action.substr(8);
    const ui::Page b = ui::page(s, "Home", "Calendar", {{"box", box}});
    CHECK(has_text(b, "Total yards"));
}

TEST_CASE("screen pages: the depth chart places a player at a spot, empties one (a hole), and hands the chart over [slow]")
{
    GameSession& s = league();
    const World& w = s.w();
    const std::string me = s.team();
    auto chart_at = [&](const std::string& pkg, const std::string& slot, std::size_t k) {
        const auto& c = w.teams.at(me).depth.chart;
        auto pc = c.find(pkg);
        if (pc == c.end()) return std::string();
        auto it = pc->second.find(slot);
        return it == pc->second.end() || k >= it->second.size() ? std::string() : it->second[k];
    };
    REQUIRE(w.teams.at(me).depth.owned);
    const ui::Page p = ui::page(s, "Team", "Depth chart", {});
    check_tables(p);
    CHECK(has_text(p, "You run the depth chart"));
    // the first slot's starter button opens the pick: "arg:pick=<slot>/0/<occupant>"
    std::string pickArg;
    for (const auto& b : p.blocks)
        for (const auto& r : b.rows)
            if (r.size() == 4 && !r[2].buttons.empty() && pickArg.empty()) pickArg = r[2].buttons[0].action;
    REQUIRE(pickArg.rfind("arg:pick=", 0) == 0);
    const std::string pick = pickArg.substr(9);
    const std::string slot = pick.substr(0, pick.find('/'));
    // the pick lists the roster with "Put him here": choose the last one (a different player from the starter)
    const ui::Page q = ui::page(s, "Team", "Depth chart", {{"pick", pick}});
    std::vector<std::string> puts;
    each_action(q, [&](const std::string& a) {
        if (a.rfind("depth\tset\t", 0) == 0) puts.push_back(a);
    });
    REQUIRE(puts.size() >= 2);
    const std::string put = puts.back();
    std::vector<std::string> f(1);
    for (char c : put) {
        if (c == '\t') f.emplace_back();
        else f.back() += c;
    }
    REQUIRE(f.size() == 6);
    const std::string pkg = f[2];
    const std::string putMsg = ui::page_act(s, "Team", "Depth chart", put);
    CHECK(putMsg.find(" is #1 at ") != std::string::npos);
    CHECK(chart_at(pkg, slot, 0) == f[5]);
    // the pick closes once the spot holds someone else
    CHECK_FALSE(has_text(ui::page(s, "Team", "Depth chart", {{"pick", pick}}), "Put a player at"));
    // Empty: a hole in a starting spot, listed and shown
    ui::page_act(s, "Team", "Depth chart", "depth\tblank\t" + pkg + "\t" + slot + "\t0");
    CHECK(chart_at(pkg, slot, 0).empty());
    bool listed = false;
    for (const auto& h : s.depth_holes()) listed |= h.first == pkg && h.second == slot;
    CHECK(listed);
    const ui::Page holes = ui::page(s, "Team", "Depth chart", {});
    CHECK(has_text(holes, "empty starting spot"));
    CHECK(has_text(holes, "open starting spot"));
    // the head coach takes it (no holes), shown read-only; taking it back keeps it as it stands
    CHECK_FALSE(ui::page_act(s, "Team", "Depth chart", "depth\tdelegate\t1").empty());
    CHECK_FALSE(w.teams.at(me).depth.owned);
    CHECK(s.depth_holes().empty());
    const ui::Page hc = ui::page(s, "Team", "Depth chart", {});
    CHECK(has_text(hc, "The head coach runs the depth chart"));
    bool editable = false;
    each_action(hc, [&](const std::string& a) { editable |= a.rfind("depth\tset", 0) == 0 || a.rfind("depth\tblank", 0) == 0 || a.rfind("arg:pick=", 0) == 0 && a.size() > 9; });
    CHECK_FALSE(editable);
    ui::page_act(s, "Team", "Depth chart", "depth\tdelegate\t0");
    CHECK(w.teams.at(me).depth.owned);
}

TEST_CASE("screen pages: the Preseason plan books a game and joint practices with any club, cancels, and hands it back [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2027;
    o.team = "CLE";
    GameSession g(o);
    for (int i = 0; i < 6 && g.stop().kind != StopKind::PreseasonPlan; ++i) g.advance();
    REQUIRE(g.stop().kind == StopKind::PreseasonPlan);
    const World& w = g.w();
    const ui::Page p = ui::page(g, "Home", "Preseason plan", {});
    check_tables(p);
    CHECK(has_text(p, "Open until the end of"));
    CHECK(has_text(p, "Camp focus"));
    // a game in week 2, away, with the first club listed (nearest)
    const ui::Page q = ui::page(g, "Home", "Preseason plan", {{"week", "2"}, {"where", "away"}});
    std::string book, host;
    each_action(q, [&](const std::string& a) {
        if (book.empty() && a.rfind("preseason\tbook\t2\t", 0) == 0) book = a;
        if (host.empty() && a.rfind("preseason\tjoint\t", 0) == 0 && a.back() == '1') host = a;
    });
    REQUIRE(!book.empty());
    REQUIRE(!host.empty());
    CHECK(book.back() == '0'); // away
    CHECK(ui::page_act(g, "Home", "Preseason plan", book).find("booked") != std::string::npos);
    const PreseasonGame* x = preseason_game_of(w, "CLE", 2);
    REQUIRE(x);
    CHECK(x->picked);
    CHECK(x->away == "CLE");
    // the same club again: no rematches (the refusal comes back as the message)
    const std::string again = "preseason\tbook\t3\t" + x->home + "\t1";
    CHECK(ui::page_act(g, "Home", "Preseason plan", again).find("already") != std::string::npos);
    // joint practices, hosting: booked, and the head coach no longer books them
    CHECK(ui::page_act(g, "Home", "Preseason plan", host).find("come to you") != std::string::npos);
    REQUIRE(w.teams.at("CLE").joint.size() == 1);
    CHECK(w.teams.at("CLE").joint[0].host);
    CHECK_FALSE(w.teams.at("CLE").jointDelegated);
    CHECK(has_text(ui::page(g, "Home", "Preseason plan", {}), "Hosting"));
    // cancel both, then hand the plan back
    ui::page_act(g, "Home", "Preseason plan", "preseason\tcancel\t2");
    CHECK(preseason_game_of(w, "CLE", 2) == nullptr);
    ui::page_act(g, "Home", "Preseason plan", "preseason\tnojointwith\t" + w.teams.at("CLE").joint[0].partner);
    CHECK(w.teams.at("CLE").joint.empty());
    CHECK(ui::page_act(g, "Home", "Preseason plan", "preseason\tdelegate").find("head coach") != std::string::npos);
    // after the plan's day it's closed: the page says so and offers no booking
    g.advance();
    const ui::Page closed = ui::page(g, "Home", "Preseason plan", {});
    CHECK(has_text(closed, "Closed"));
    bool booking = false;
    each_action(closed, [&](const std::string& a) { booking |= a.rfind("preseason\t", 0) == 0; });
    CHECK_FALSE(booking);
}

TEST_CASE("screen pages: the game plan's buttons set your parts and hand them back [slow]")
{
    GameSession& s = league();
    ui::page_act(s, "Home", "Game plan", "plan\treset");
    REQUIRE(s.plan_choice().empty());
    ui::page_act(s, "Home", "Game plan", "plan\tblitzRate\tmine");
    REQUIRE(s.plan_choice().blitzRate.has_value());
    const double b0 = *s.plan_choice().blitzRate;
    ui::page_act(s, "Home", "Game plan", "plan\tblitzRate\tstep\t1");
    CHECK(*s.plan_choice().blitzRate == doctest::Approx(std::min(0.60, b0 + 0.05)).epsilon(0.02)); // to the whole percent
    for (int i = 0; i < 20; ++i) ui::page_act(s, "Home", "Game plan", "plan\tblitzRate\tstep\t1");
    CHECK(*s.plan_choice().blitzRate == doctest::Approx(0.60)); // the top of its range
    ui::page_act(s, "Home", "Game plan", "plan\tqb\tmine");
    ui::page_act(s, "Home", "Game plan", "plan\tqb\tstep\t-1");
    CHECK(*s.plan_choice().qb <= 0);
    ui::page_act(s, "Home", "Game plan", "plan\trot\tRB\tgrind");
    CHECK(s.plan_choice().rotation.at("RB") == "grind");
    ui::page_act(s, "Home", "Game plan", "plan\tfeatured\tmine"); // the staff's featured players to start from
    REQUIRE(s.plan_choice().featured.has_value());
    const auto before = *s.plan_choice().featured;
    ui::page_act(s, "Home", "Game plan", "plan\tfeat\t0\t1");
    REQUIRE(!s.plan_choice().featured->empty());
    if (!before.empty()) CHECK(s.plan_choice().featured->front() != before.front());
    // slot 1 round to (none): one featured player left
    if (s.plan_choice().featured->size() == 2) {
        for (int i = 0; i < 80 && s.plan_choice().featured->size() == 2; ++i) ui::page_act(s, "Home", "Game plan", "plan\tfeat\t1\t1");
        CHECK(s.plan_choice().featured->size() == 1);
    }
    const ui::Page p = ui::page(s, "Home", "Game plan", {});
    CHECK(has_text(p, "Pass rate"));
    CHECK(ui::page_act(s, "Home", "Game plan", "plan\treset") == "Game plan: your staff decide everything");
    CHECK(s.plan_choice().empty());
}

TEST_CASE("screen pages: the Team and Staff screens build, and their tables are whole [slow]")
{
    GameSession& s = league();
    struct S { const char* sec; const char* scr; ui::PageArgs a; };
    const S all[] = {{"Team", "Roster", {}}, {"Team", "Roster", {{"group", "QB"}}}, {"Team", "Injuries", {{"reserve", "1"}}}, {"Staff", "Staff chart", {}},
                     {"Staff", "Staff log", {}}, {"Staff", "Staff log", {{"more", "1"}}}};
    for (const S& x : all) {
        CAPTURE(x.scr);
        const ui::Page p = ui::page(s, x.sec, x.scr, x.a);
        CHECK(p.built);
        CHECK(!p.blocks.empty());
        check_tables(p);
        each_action(p, [&](const std::string& a) {
            if (a.empty() || a.rfind("go:", 0) == 0 || a.rfind("arg:", 0) == 0) return;
            CHECK(a.substr(0, a.find('	')) == "release");
        });
    }
    // the roster's group filter keeps only that group
    const ui::Page qb = ui::page(s, "Team", "Roster", {{"group", "QB"}});
    for (const auto& b : qb.blocks)
        if (b.kind == ui::Block::Kind::Table) CHECK(b.title.rfind("QB", 0) == 0);
}

TEST_CASE("screen pages: the Moves screens build, and their tables are whole [slow]")
{
    GameSession& s = league();
    struct S { const char* sec; const char* scr; ui::PageArgs a; };
    const S all[] = {{"Transactions", "Free agency", {}}, {"Transactions", "Free agency", {{"fkey", "0"}}},
                     {"Transactions", "Trades", {{"finder", "1"}, {"fkey", "0"}}}, {"Transactions", "Expiring contracts", {}},
                     {"Transactions", "Negotiation", {}}, {"Transactions", "Transaction log", {}}};
    for (const S& x : all) {
        CAPTURE(x.scr);
        const ui::Page p = ui::page(s, x.sec, x.scr, x.a);
        CHECK(p.built);
        CHECK(!p.blocks.empty());
        check_tables(p);
        each_action(p, [&](const std::string& a) {
            if (a.empty() || a.rfind("go:", 0) == 0 || a.rfind("arg:", 0) == 0) return;
            const std::string verb = a.substr(0, a.find('	'));
            CHECK((verb == "fa" || verb == "trade" || verb == "expiring" || verb == "neg"));
        });
    }
}

TEST_CASE("screen pages: negotiation's offer starts at his ask, and Check says whether he'd sign [slow]")
{
    GameSession& s = league();
    const World& w = s.w();
    const Player* pl = w.on_team(s.team(), Status::Roster).front();
    const ui::Page p = ui::page(s, "Transactions", "Negotiation", {{"player", pl->id}});
    std::string check;
    for (const auto& b : p.blocks)
        for (const auto& x : b.buttons)
            if (x.label == "Check") check = x.action;
    REQUIRE(!check.empty());
    const std::string msg = ui::page_act(s, "Transactions", "Negotiation", check);
    CHECK((msg.rfind("He'd sign", 0) == 0 || msg.rfind("He wouldn't", 0) == 0));
    // more money in the args: the button carries it
    const ui::Page q = ui::page(s, "Transactions", "Negotiation", {{"player", pl->id}, {"apy", "5000"}, {"years", "3"}});
    bool found = false;
    for (const auto& b : q.blocks)
        for (const auto& x : b.buttons)
            if (x.label == "Offer") found = x.action.find("\t5000\t3\t") != std::string::npos;
    CHECK(found);
}

TEST_CASE("screen pages: a trade proposal says what the other club thinks [slow]")
{
    GameSession& s = league();
    const World& w = s.w();
    const auto mine = w.on_team(s.team(), Status::Roster);
    std::string other;
    for (const auto& t : w.L.teams)
        if (t.id != s.team()) { other = t.id; break; }
    const auto theirs = w.on_team(other, Status::Roster);
    // our worst for their best: they say no, and say why
    const Player* worst = *std::min_element(mine.begin(), mine.end(), [](const Player* a, const Player* b) { return a->overall < b->overall; });
    const Player* best = *std::max_element(theirs.begin(), theirs.end(), [](const Player* a, const Player* b) { return a->overall < b->overall; });
    const std::string msg = ui::page_act(s, "Transactions", "Trades", "trade\tpropose\t" + other + "\t" + worst->id + "\t" + best->id);
    CHECK(msg.find("they value it") != std::string::npos);
    CHECK(best->teamId == other);
}

TEST_CASE("screen pages: the League screens build, every tab, and their tables are whole [slow]")
{
    GameSession& s = league();
    struct S { const char* sec; const char* scr; ui::PageArgs a; };
    const S all[] = {{"League", "Standings", {}}, {"League", "Schedule and results", {}}, {"League", "Schedule and results", {{"week", "1"}}},
                     {"League", "News", {}}, {"League", "News", {{"mine", "1"}}}, {"League", "Stats", {}}, {"League", "Stats", {{"season", "career"}}},
                     {"League", "Stats", {{"tab", "Team stats"}, {"sort", "3"}}}, {"League", "Stats", {{"tab", "Splits"}, {"team", "PIT"}}},
                     {"League", "Stats", {{"tab", "Game logs"}}}, {"League", "Stats", {{"tab", "Records"}, {"game", "1"}}}, {"League", "Stats", {{"tab", "Box scores"}}},
                     {"League", "Advanced", {}}, {"League", "Advanced", {{"tab", "Team dashboard"}}}, {"League", "Advanced", {{"tab", "Leaderboards"}, {"metric", "3"}}},
                     {"League", "Advanced", {{"tab", "Leaderboards"}, {"small", "1"}, {"mine", "1"}}}, {"League", "Advanced", {{"tab", "Tidbits"}, {"tag", "Scouting"}}}};
    for (const S& x : all) {
        CAPTURE(x.scr);
        CAPTURE(x.a.empty() ? std::string() : x.a.begin()->second);
        REQUIRE(ui::page_built(x.sec, x.scr));
        const ui::Page p = ui::page(s, x.sec, x.scr, x.a);
        CHECK(p.built);
        CHECK(!p.blocks.empty());
        check_tables(p);
        each_action(p, [&](const std::string& a) {
            if (a.empty() || a.rfind("go:", 0) == 0 || a.rfind("arg:", 0) == 0) return;
            const std::string verb = a.substr(0, a.find('\t'));
            CHECK((verb == "draft" || verb == "news")); // the draft board; the News filters (M3)
        });
    }
}

TEST_CASE("screen pages: the schedule's week shows our result and opens its box score [slow]")
{
    GameSession& s = league();
    const World& w = s.w();
    const GameResult* ours = nullptr;
    for (const auto& r : w.season.results)
        if (r.week == 1 && (r.home == "CLE" || r.away == "CLE")) ours = &r;
    REQUIRE(ours);
    const ui::Page p = ui::page(s, "League", "Schedule and results", {{"week", "1"}});
    std::string box;
    for (const auto& b : p.blocks)
        for (const auto& row : b.rows)
            if (!row.empty() && row[0].mark)
                for (const auto& c : row)
                    for (const auto& x : c.buttons) box = x.action;
    CHECK(box == "arg:box=" + ours->gameId);
    const ui::Page bp = ui::page(s, "League", "Schedule and results", {{"week", "1"}, {"box", ours->gameId}});
    CHECK(bp.blocks.front().buttons.front().label == "Back");
    CHECK(has_text(bp, "Passing"));
}

TEST_CASE("screen pages: the leaders and team stats read the box scores, and the sort orders the table [slow]")
{
    GameSession& s = league();
    const ui::Page p = ui::page(s, "League", "Stats", {});
    bool passing = false;
    for (const auto& b : p.blocks)
        if (b.title == "Passing yards") {
            passing = true;
            CHECK(!b.rows.empty());
            CHECK(b.rows.size() <= 10); // the top ten (the check league has eight teams)
        }
    CHECK(passing);
    for (int sort : {0, 6}) {
        const ui::Page t = ui::page(s, "League", "Stats", {{"tab", "Team stats"}, {"sort", std::to_string(sort)}});
        const ui::Block* table = nullptr;
        for (const auto& b : t.blocks)
            if (b.kind == ui::Block::Kind::Table) table = &b;
        REQUIRE(table);
        CHECK(table->rows.size() == s.w().L.teams.size());
        // the sorted column's rank runs 1st, 2nd, ...
        const auto& first = table->rows.front()[static_cast<std::size_t>(2 + sort)];
        REQUIRE(first.lines.size() == 2);
        CHECK(first.lines[1].text == "1st");
    }
}

TEST_CASE("screen pages: the draft room off a draft day says when it opens, and its commands refuse [slow]")
{
    GameSession& s = league();
    for (const char* scr : {"Draft room", "Draft results"}) {
        CAPTURE(scr);
        const ui::Page p = ui::page(s, "Scouting", scr, {});
        CHECK(p.built);
        CHECK(!p.blocks.empty());
        check_tables(p);
    }
    const ui::Page p = ui::page(s, "Scouting", "Draft room", {});
    CHECK(has_text(p, "opens on draft days"));
    CHECK(ui::page_act(s, "Scouting", "Draft room", "draft\tnext") == "No pick is on the clock today.");
}

TEST_CASE("screen pages: on draft day the draft room runs to your pick, and Draft takes the player [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2027;
    o.team = "CLE";
    GameSession g(o);
    for (int i = 0; i < 5 && g.stop().kind != StopKind::Draft; ++i) g.advance();
    REQUIRE(g.stop().kind == StopKind::Draft);
    const ui::Page p = ui::page(g, "Scouting", "Draft room", {});
    CHECK(has_text(p, "on the clock"));
    check_tables(p);
    if (!g.draft_clock().yours) {
        const std::string msg = ui::page_act(g, "Scouting", "Draft room", "draft\tmine");
        CHECK(msg.rfind("Pick ", 0) == 0);
    }
    REQUIRE(g.draft_clock().yours);
    // your board's first Draft button takes him
    const ui::Page q = ui::page(g, "Scouting", "Draft room", {});
    std::string pick;
    for (const auto& b : q.blocks)
        for (const auto& row : b.rows)
            for (const auto& c : row)
                for (const auto& x : c.buttons)
                    if (pick.empty() && x.label == "Draft") pick = x.action;
    REQUIRE(!pick.empty());
    const std::string id = pick.substr(pick.rfind('\t') + 1);
    CHECK(ui::page_act(g, "Scouting", "Draft room", pick).rfind("You drafted", 0) == 0);
    CHECK(g.w().draftHistory.back().playerId == id);
    CHECK(g.w().draftHistory.back().team == "CLE");
    // Finish today makes the rest of today's picks
    CHECK(ui::page_act(g, "Scouting", "Draft room", "draft\tfinish") == "Today's picks are made.");
    CHECK_FALSE(g.draft_clock().live);
}

TEST_CASE("pages: the to-do list (the bell) shows the open items; Accept and Delegate act on them; Go to leads on")
{
    GameSession& s = league();
    const ui::Page p = ui::page(s, "Home", "To-do", {});
    REQUIRE(p.built);
    check_tables(p);
    const ui::Block* t = nullptr;
    for (const auto& b : p.blocks)
        if (b.title == "To-do") t = &b;
    REQUIRE(t);
    CHECK(static_cast<int>(t->rows.size()) == s.open_todos());
    const ui::Page all = ui::page(s, "Home", "To-do", {{"show", "all"}});
    for (const auto& b : all.blocks)
        if (b.title == "To-do") CHECK(b.rows.size() >= t->rows.size());
    each_action(p, [&](const std::string& a) {
        if (a.rfind("go:", 0) == 0) CHECK((a.rfind("go:Transactions/Trades", 0) == 0 || a.rfind("go:League/Advanced?", 0) == 0));
    });
    if (s.open_todos() == 0) return;
    std::string accept;
    for (const auto& x : t->rows.front()[3].buttons)
        if (x.label == "Accept" || x.label == "OK" || x.label == "Staff's call, once" || x.label == "Staff's fix, once") accept = x.action;
    REQUIRE(!accept.empty());
    const int before = s.open_todos();
    CHECK_FALSE(ui::page_act(s, "Home", "To-do", accept).empty());
    CHECK(s.open_todos() < before);
}

TEST_CASE("pages: save and load lists the saves; Save as and Overwrite only once a team is yours")
{
    std::vector<ui::SaveRow> rows{{"Cleveland Iron Oct 10 2027", "C:/saves/a.json", true, "Cleveland Iron", "Oct 10 2027", "stage4-8"},
                                  {"broken", "C:/saves/b.json", false, "", "", ""}};
    const ui::Page p = ui::saves_page(rows, true, "Cleveland Iron Oct 11 2027", "C:/saves");
    check_tables(p);
    std::vector<std::string> acts;
    each_action(p, [&](const std::string& a) { if (!a.empty()) acts.push_back(a); });
    auto has = [&](const std::string& a) { return std::find(acts.begin(), acts.end(), a) != acts.end(); };
    CHECK(has("save\tCleveland Iron Oct 11 2027"));
    CHECK(has("load\tC:/saves/a.json"));
    CHECK(has("save\tCleveland Iron Oct 10 2027")); // Overwrite
    CHECK_FALSE(has("load\tC:/saves/b.json"));     // unreadable: no Load
    CHECK(has_text(p, "not a readable save"));
    const ui::Page q = ui::saves_page(rows, false, "", "C:/saves");
    acts.clear();
    each_action(q, [&](const std::string& a) { if (!a.empty()) acts.push_back(a); });
    for (const auto& a : acts) CHECK(a.rfind("save", 0) != 0);
    const ui::Page none = ui::saves_page({}, true, "x", "C:/saves");
    bool said = false;
    for (const auto& b : none.blocks) said = said || b.empty.find("No saves yet") != std::string::npos;
    CHECK(said);
}

TEST_CASE("screen pages: the game-day 48 sits a man, sets the 48, clears the check-in and hands the 48 to the head coach [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 2027;
    o.team = "CLE";
    GameSession g(o);
    const auto& wg = g.w().year.weekGames;
    REQUIRE(wg.size() >= 4);
    g.fast_forward(wg[2] + 1); // past week 2's games: the next stop with a hold is week 3's morning
    for (int i = 0; i < 8 && g.stop().kind != StopKind::CheckIn; ++i) {
        if (g.stop().kind == StopKind::DepthChart) g.delegate_depth(true);
        for (const auto& t : std::vector<TodoItem>(g.todos())) // the staff pop-up's walls (a week's practice): the staff's
            if (t.open && t.kind == "staff_move" && t.wall) g.staff_answer(t.id, "fix");
        g.advance();
    }
    REQUIRE(g.stop().kind == StopKind::CheckIn);
    const ui::Page p = ui::page(g, "Team", "Game-day 48", {});
    check_tables(p);
    CHECK(has_text(p, "Game-day check-in"));
    CHECK(has_text(p, "The doctor's report"));
    CHECK(has_text(p, "Active today"));
    // the staff's 48, less the first man: one fewer in the set action
    const auto staff = g.actives_proposal();
    REQUIRE(staff.size() >= 46);
    const ui::Page q = ui::page(g, "Team", "Game-day 48", {{"sit", staff.front()}});
    std::string set;
    each_action(q, [&](const std::string& a) {
        if (set.empty() && a.rfind("actives\tset\t", 0) == 0) set = a;
    });
    REQUIRE(!set.empty());
    CHECK(set.find(staff.front()) == std::string::npos);
    CHECK(ui::page_act(g, "Team", "Game-day 48", set).find("Your 48 are set") != std::string::npos);
    const TeamFile& tf = g.w().teams.at("CLE");
    CHECK(tf.actives.size() == staff.size() - 1);
    CHECK(g.stop().kind != StopKind::CheckIn); // the hold is gone: today's game-day stop
    CHECK(has_text(ui::page(g, "Team", "Game-day 48", {}), "Your 48 are set"));
    // handed to the head coach
    ui::page_act(g, "Team", "Game-day 48", "actives\tdelegate\t1");
    CHECK_FALSE(tf.activesOwned);
    CHECK(has_text(ui::page(g, "Team", "Game-day 48", {}), "The head coach sets your 48"));
}

TEST_CASE("screen pages: Career, a player's Contract options and the person page (body and drills) build [slow]")
{
    GameSession& g = league();
    const World& w = g.w();
    const ui::Page c = ui::page(g, "Home", "Career", {});
    check_tables(c);
    CHECK(c.built);
    CHECK((has_text(c, "Head of football at") || has_text(c, "No career")));
    // the starting quarterback's deal and what you can do with it
    const Player* qb = nullptr;
    for (const Player* pl : w.on_team("CLE", Status::Roster))
        if (pl->group == "QB" && w.contracts.count(pl->id) && (!qb || pl->overall > qb->overall)) qb = pl;
    REQUIRE(qb);
    const ui::Page k = ui::page(g, "Transactions", "Contract", {{"player", qb->id}});
    check_tables(k);
    CHECK(has_text(k, "His deal"));
    CHECK(has_text(k, "What you can do"));
    CHECK(has_text(k, "Extension"));
    // his page: the body (height as feet and inches) and the drills
    const ui::Page pp = ui::page(g, "People", "Person", {{"id", qb->id}});
    check_tables(pp);
    CHECK(has_text(pp, qb->name()));
    CHECK(has_text(pp, "Body"));
    CHECK(has_text(pp, "Drills"));
    CHECK(has_text(pp, "Height"));
    bool tabs = false;
    each_action(pp, [&](const std::string& a) { tabs = tabs || a == "arg:tab=career"; });
    CHECK(tabs);
    for (const char* t : {"personality", "career", "reports", "stats", "game_log", "health", "contract", "development"}) check_tables(ui::page(g, "People", "Person", {{"id", qb->id}, {"tab", t}}));
    CHECK(has_text(ui::page(g, "People", "Person", {{"id", qb->id}, {"tab", "game_log"}}), "Wk 1"));
    CHECK(has_text(ui::page(g, "People", "Person", {{"id", qb->id}, {"tab", "health"}}), "Season wear"));
    CHECK(has_text(ui::page(g, "League", "Advanced", {{"tab", "Player card"}, {"team", qb->teamId}, {"player", qb->id}}), qb->name())); // the person page's Analytics card link
    // a coach's page has a body too; nobody: says so
    const ui::Page st = ui::page(g, "People", "Person", {{"id", w.st.staff.front().id}});
    check_tables(st);
    CHECK(has_text(st, "Body"));
    CHECK(has_text(ui::page(g, "People", "Person", {{"id", "nobody"}}), "Nobody by that id"));
    // the roster links each man to his page and his contract
    bool person = false, contract = false;
    each_action(ui::page(g, "Team", "Roster", {}), [&](const std::string& a) {
        person = person || a.rfind("go:People/Person?id=", 0) == 0;
        contract = contract || a.rfind("go:Transactions/Contract?player=", 0) == 0;
    });
    CHECK(person);
    CHECK(contract);
}
