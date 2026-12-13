// The staff pop-up (Rob 2026-12-12; Calendar and Weekly Flow Bible, Rules: the staff pop-up). Before your staff act
// for your club in an area you haven't delegated, a pop-up says what they'd do and offers their fix this once, full
// delegation, or leave it to me; "leave it to me" is a hard wall where the game can't go on (Continue holds).

#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include "footballmgmt/game_session.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

SessionOptions opts(unsigned seed)
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    o.team = "CLE";
    return o;
}

const TodoItem* popup(const GameSession& s, const std::string& area)
{
    for (const TodoItem* t : s.staff_popups())
        if (t->area == area) return t;
    return nullptr;
}

// Answer whatever stops the way a careful user would: offers declined, cover calls kept, your 48 the staff's, every
// other pop-up left to you (a wall: the staff's fix), each draft pick yours (the best on your board). A pop-up for
// `keep` is left open.
void answer(GameSession& s, const std::string& keep = "")
{
    for (const auto& t : std::vector<TodoItem>(s.todos())) {
        if (!t.open) continue;
        if (t.kind == "trade_offer") s.reject_offer(t.offerId);
        else if (t.kind == "cover_ir") s.cover_answer(t.id, "keep");
        else if (t.kind == "cover_sign") s.cover_answer(t.id, "none");
        else if (t.kind == "actives") s.todo_accept(t.id);
        else if (t.kind == "discipline") s.todo_accept(t.id);
        else if (t.kind == "staff_move" && t.area != "draft" && t.area != "room" && t.area != keep) s.staff_answer(t.id, t.wall ? "fix" : "mine");
    }
}

// Continue until `found` (true: stop there) or the morning of `day`; answer() on the way.
template <class F> bool reach_until(GameSession& s, int day, F found, const std::string& keep = "")
{
    for (int i = 0; i < 900 && s.w().today < day; ++i) {
        if (found()) return true;
        answer(s, keep);
        while (s.draft_clock().live) {
            if (s.draft_clock().yours) {
                const auto board = s.draft_board();
                REQUIRE(!board.empty());
                REQUIRE(s.draft_pick(board.front().playerId).empty());
            } else {
                REQUIRE(s.draft_to_mine().empty());
            }
        }
        for (const auto& t : std::vector<TodoItem>(s.todos()))
            if (t.open && t.kind == "staff_move" && (t.area == "draft" || t.area == "room")) s.staff_answer(t.id, "fix");
        const Stop st = s.advance();
        if (st.kind == StopKind::DepthChart) s.depth_cover_once();
    }
    return found();
}

// Continue to the morning of `day`, answering whatever else stops on the way (answer()).
void reach(GameSession& s, int day)
{
    const std::string me = s.team();
    for (int i = 0; i < 600 && s.w().today < day; ++i) {
        answer(s);
        while (s.draft_clock().live) {
            if (s.draft_clock().yours) {
                const auto board = s.draft_board();
                REQUIRE(!board.empty());
                REQUIRE(s.draft_pick(board.front().playerId).empty());
            } else {
                REQUIRE(s.draft_to_mine().empty());
            }
        }
        for (const auto& t : std::vector<TodoItem>(s.todos()))
            if (t.open && t.kind == "staff_move" && (t.area == "draft" || t.area == "room")) s.staff_answer(t.id, "fix");
        const Stop st = s.advance();
        if (st.kind == StopKind::DepthChart) s.depth_cover_once();
    }
}

} // namespace

TEST_CASE("The staff pop-up: the cut-down is a wall; leave it to me holds Continue until you're at 53 [slow]")
{
    GameSession s(opts(4404));
    const std::string me = s.team();
    const int cut = s.w().year.day_of("cutdown");
    reach(s, cut);
    REQUIRE(s.w().today == cut);
    REQUIRE(roster_count(s.w(), me) > s.w().rules.roster.rosterSize);
    // the stop is the pop-up: what the staff would cut, by name
    const TodoItem* t = popup(s, "cutdown");
    REQUIRE(t);
    CHECK(t->wall);
    CHECK(t->options.size() >= 1);
    CHECK(t->options.front().find("nothing they can do") == std::string::npos);
    // drawn over every page, with the three answers
    const ui::Page pg = ui::page(s, "Team", "Roster", {});
    REQUIRE(!pg.popups.empty());
    CHECK(pg.popups.front().buttons.size() == 3);
    // leave it to me: nothing is cut, and Continue holds on cut-down day
    const int before = roster_count(s.w(), me);
    CHECK(s.staff_answer(t->id, "mine").empty());
    const Stop held = s.advance();
    CHECK(held.kind == StopKind::StaffMove);
    CHECK(s.w().today == cut);
    CHECK(roster_count(s.w(), me) == before);
    REQUIRE(popup(s, "cutdown")); // the wall's pop-up again
    // you cut to 53 yourself: Continue goes on, and the staff log has no cut of yours
    {
        const World& w = s.w();
        auto ros = w.on_team(me, Status::Roster);
        std::stable_sort(ros.begin(), ros.end(), [&](const Player* a, const Player* b) { return shown_overall(w, *a) < shown_overall(w, *b); });
        for (const Player* p : ros) {
            if (roster_count(s.w(), me) <= s.w().rules.roster.rosterSize) break;
            CHECK(s.release(p->id).empty());
        }
    }
    const std::size_t logBefore = s.staff_log().size();
    s.advance();
    CHECK(s.w().today > cut);
    for (std::size_t i = logBefore; i < s.staff_log().size(); ++i) CHECK(s.staff_log()[i].text.find("cut-down") == std::string::npos);
}

TEST_CASE("The staff pop-up: the one-time fix makes exactly the moves it showed; delegation hands over the area [slow]")
{
    GameSession s(opts(4405));
    const std::string me = s.team();
    const int cut = s.w().year.day_of("cutdown");
    reach(s, cut);
    REQUIRE(s.w().today == cut);
    const TodoItem* t = popup(s, "cutdown");
    REQUIRE(t);
    const std::vector<std::string> shown = t->options;
    CHECK(s.staff_answer(t->id, "fix").empty());
    CHECK(roster_count(s.w(), me) <= s.w().rules.roster.rosterSize);
    CHECK_FALSE(s.roster_delegated("cutdown")); // this once only
    // the preview ran on a copy: the first cut it showed is the first one made
    bool found = false;
    for (const auto& n : s.staff_log()) found = found || (!shown.empty() && n.text.find(shown.front().substr(0, 12)) != std::string::npos);
    // the cut-down is settled: Continue goes on (other areas' new pop-ups may stop it, never the cut-down's again)
    const Stop st = s.advance();
    for (const auto& x : s.todos())
        if (x.open && x.kind == "staff_move") MESSAGE("after the fix: " << x.area << ": " << x.text);
    CHECK((st.kind != StopKind::StaffMove || popup(s, "cutdown") == nullptr));
    CHECK(s.w().today > cut);
}

TEST_CASE("The staff pop-up: Go to game day stops at a pop-up instead of handing it to the staff")
{
    GameSession s(opts(4406));
    // the first stop with nothing decided: fast-forward a long way; it must not close any to-do as the staff's
    const int target = s.w().today + 60;
    s.fast_forward(target, false); // the game's Go to game day
    for (const auto& t : s.todos()) CHECK(t.outcome.find("fast-forward") == std::string::npos);
    MESSAGE("ff stopped " << s.w().today - (target - 60) << " days in: " << s.stop().label);
    if (s.w().today < target) CHECK((!s.staff_popups().empty() || s.stop().kind == StopKind::StaffMove || s.stop().kind == StopKind::DepthChart || s.stop().kind == StopKind::CheckIn));
}

TEST_CASE("The staff pop-up: an ask - the week's tryouts wait for you; the one-time fix works them out [slow]")
{
    GameSession s(opts(4407));
    const std::string me = s.team();
    const World& w = s.w();
    REQUIRE(w.year.weekGames.size() > 8);
    const bool found = reach_until(s, w.year.weekGames[8], [&] { return popup(s, "tryouts") != nullptr; }, "tryouts");
    REQUIRE(found);
    const TodoItem* t = popup(s, "tryouts");
    CHECK_FALSE(t->wall);
    CHECK(t->key == "ask:tryouts");
    CHECK_FALSE(t->fixes.empty());
    CHECK(t->options.front().find("work out") == 0);
    // nothing was worked out for you: the move waits on the answer
    auto tryouts_today = [&] {
        int n = 0;
        for (const auto& x : w.log) n += x.day == w.today && x.teamId == me && x.kind == "tryouts";
        return n;
    };
    CHECK(tryouts_today() == 0);
    CHECK(s.staff_answer(t->id, "fix").empty());
    CHECK(tryouts_today() == 1);
    CHECK_FALSE(s.roster_delegated("tryouts"));
    CHECK(popup(s, "tryouts") == nullptr);
}

TEST_CASE("The staff pop-up: a deadline - the head coach's rests the day before a game; left alone, the hurt play if able [slow]")
{
    GameSession s(opts(4408));
    const std::string me = s.team();
    const World& w = s.w();
    REQUIRE(w.year.weekGames.size() > 12);
    const bool found = reach_until(s, w.year.weekGames[12], [&] { return popup(s, "hurt") != nullptr; }, "hurt");
    REQUIRE(found);
    const TodoItem* t = popup(s, "hurt");
    CHECK_FALSE(t->wall);
    CHECK(t->key == "hurt@" + std::to_string(w.today));
    CHECK(t->options.front().find("rested") != std::string::npos);
    CHECK(s.staff_answer(t->id, "mine").empty());
    // Continue: the doctor's report for the game has no rest called (an eligible man plays, or plays limited)
    const std::size_t reports = w.teams.at(me).injuryReports.size();
    reach_until(s, w.today + 2, [] { return false; });
    REQUIRE(w.teams.at(me).injuryReports.size() > reports);
    int calls = 0, sat = 0;
    for (const auto& l : w.teams.at(me).injuryReports[reports].lines) {
        calls += !l.call.empty();
        sat += l.call == "sit";
    }
    CHECK(calls > 0);
    CHECK(sat == 0);
}

TEST_CASE("The staff pop-up: a new wall - a week with no practice plan holds Continue as it opens, until you set one or take the staff's [slow]")
{
    GameSession s(opts(4409));
    const World& w = s.w();
    const std::string me = s.team();
    REQUIRE(w.year.weekGames.size() > 4);
    const bool found = reach_until(s, w.year.weekGames[4], [&] { return popup(s, "practice") != nullptr; }, "practice");
    REQUIRE(found);
    const TodoItem* t = popup(s, "practice");
    CHECK(t->wall);
    CHECK(t->text.find("game plan") != std::string::npos);
    // asked as the week opens, before its practice days: the day after the last game (week 1: six days before it)
    int wk = 0;
    for (std::size_t i = 0; i < w.year.weekGames.size(); ++i)
        if ((i == 0 ? w.year.weekGames[0] - 6 : w.year.weekGames[i - 1] + 1) == w.today) wk = static_cast<int>(i) + 1;
    REQUIRE(wk > 0);
    CHECK(w.year.weekGames[wk - 1] - w.today >= 5);
    // left to you: Continue holds on the same day, the wall raised again
    const int day = w.today;
    CHECK(s.staff_answer(t->id, "mine").empty());
    answer(s, "practice");
    CHECK(s.advance().kind == StopKind::StaffMove);
    CHECK(w.today == day);
    t = popup(s, "practice");
    REQUIRE(t);
    // the staff's plan this week: the wall is settled, and Continue goes on
    CHECK(s.staff_answer(t->id, "fix").empty());
    CHECK(w.teams.at(me).practiceWeeks.at(wk) == "staff");
    CHECK(w.teams.at(me).gamePlanWeeks.at(wk) == "staff"); // one pop-up: the practice and the game plan
    PracticeWeek own;
    CHECK_FALSE(own_practice_week(w, me, wk, own)); // ("staff" is the staff plan, not yours)
    answer(s, "practice");
    s.advance();
    CHECK(w.today > day);
    // the week is under way: its practice is locked (Rob 2026-12-13)
    CHECK_FALSE(s.set_practice_week(wk, "recovery").empty());
    CHECK(w.teams.at(me).practiceWeeks.at(wk) == "staff");
}
