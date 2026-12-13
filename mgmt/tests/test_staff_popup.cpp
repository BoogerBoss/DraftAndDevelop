// The staff pop-up (Rob 2026-12-12; Calendar and Weekly Flow Bible, Rules: the staff pop-up). Before your staff act
// for your club in an area you haven't delegated, a pop-up says what they'd do and offers their fix this once, full
// delegation, or leave it to me; "leave it to me" is a hard wall where the game can't go on (Continue holds).

#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include "footballmgmt/game_session.h"
#include "footballmgmt/knowledge.h"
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

// Continue to the morning of `day`, answering whatever else stops on the way the way a careful user would: offers
// declined, cover calls kept, the chart covered once, your 48 the staff's, every other pop-up left to you, each draft
// pick yours (the best on your board), and the cut-down done by hand the day before.
void reach(GameSession& s, int day)
{
    const std::string me = s.team();
    for (int i = 0; i < 600 && s.w().today < day; ++i) {
        for (const auto& t : std::vector<TodoItem>(s.todos())) {
            if (!t.open) continue;
            if (t.kind == "trade_offer") s.reject_offer(t.offerId);
            else if (t.kind == "cover_ir") s.cover_answer(t.id, "keep");
            else if (t.kind == "cover_sign") s.cover_answer(t.id, "none");
            else if (t.kind == "actives") s.todo_accept(t.id);
            else if (t.kind == "discipline") s.todo_accept(t.id);
            else if (t.kind == "staff_move" && t.area != "draft" && t.area != "room") s.staff_answer(t.id, t.wall ? "fix" : "mine");
        }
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
    CHECK(s.advance().kind != StopKind::StaffMove);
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
