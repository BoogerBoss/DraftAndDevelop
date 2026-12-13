// M4 "Run the team week to week" (roadmap 2026-12-12). Done when: you play a season with practice and staff set by
// you, and a player's page shows why they grew. A new 8-team league from its first day through the regular season:
// you set your standing practice week (and one week's own), the camp programme, a coaching duty, fire a position
// coach and hire his replacement yourself; every regular-season week runs your practice, your staff hire nobody for
// you, and a young player's Growth tab says what lifted him.

#include <doctest/doctest.h>

#include <string>
#include <vector>

#include "footballmgmt/duties.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

bool page_has(const ui::Page& p, const std::string& text)
{
    for (const auto& b : p.blocks) {
        for (const auto& sp : b.text)
            if (sp.text.find(text) != std::string::npos) return true;
        for (const auto& r : b.rows)
            for (const auto& c : r)
                for (const auto& l : c.lines)
                    if (l.text.find(text) != std::string::npos) return true;
    }
    return false;
}

} // namespace

TEST_CASE("M4: a season with practice and staff set by you; the player's page says why he grew [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 4404;
    o.team = "CLE";
    o.simGames = false;
    GameSession s(o);
    const std::string me = s.team();
    // the roster areas (M3) go to the staff here: this test is about practice and the staff
    for (const char* a : {"contracts", "tags", "waivers", "practice_squad", "udfa", "cutdown"}) REQUIRE(s.delegate_roster(a, true).empty());
    REQUIRE(s.delegate_cover(true).empty());
    // practice: a standing week, the camp programme, reps
    REQUIRE(s.set_practice("standard").empty());
    REQUIRE(s.set_camp_programme("development").empty());
    CHECK(!s.set_practice("nonsense").empty());
    // a duty of yours
    const auto& defs = duty_defs(s.w());
    REQUIRE(!defs.empty());
    std::string coach;
    for (const auto& x : s.w().st.staff)
        if (x.teamId == me && is_coach(s.w(), x) && x.role != "Head coach") { coach = x.id; break; }
    REQUIRE(!coach.empty());
    std::string duty;
    for (const auto& d : defs)
        if (d.only.empty() && d.side.empty()) { duty = d.id; break; }
    if (duty.empty()) duty = defs.front().id;
    const std::string dutyErr = s.set_duty(duty, {coach});
    REQUIRE_MESSAGE(dutyErr.empty(), dutyErr);
    CHECK(s.w().teams.at(me).userDuties.count(duty));
    // fire a position coach; his seat stays open until you hire
    std::string fired, role;
    for (const auto& x : s.w().st.staff)
        if (x.teamId == me && x.role.find("coach") != std::string::npos && x.role != "Head coach" && x.role.find("coordinator") == std::string::npos && x.id != coach) {
            fired = x.id;
            role = x.role;
            break;
        }
    REQUIRE(!fired.empty());
    REQUIRE(s.fire(fired).empty());
    REQUIRE(s.open_seats().size() == 1);
    for (int i = 0; i < 5; ++i) s.advance();
    CHECK(s.open_seats().size() == 1); // nobody filled it for you
    bool seatTodo = false;
    for (const auto& t : s.todos()) seatTodo = seatTodo || (t.open && t.kind == "staff_seat");
    CHECK(seatTodo);
    const auto cands = s.hire_candidates(role);
    REQUIRE(!cands.empty());
    const std::string hired = cands.front()->id;
    std::string hireErr = s.hire(hired, role);
    if (hireErr.rfind("Staff:", 0) == 0) { // the Staff budget (M5) can't pay him: move money in from Players, then hire
        MESSAGE(hireErr);
        MESSAGE("move: " << s.budget_move("players", "staff", 3.0));
        hireErr = s.hire(hired, role);
    }
    REQUIRE_MESSAGE(hireErr.empty(), hireErr);
    CHECK(s.open_seats().empty());
    // through the regular season
    const World& w = s.w();
    const int last = w.year.weekGames.back();
    bool weekSet = false;
    for (int i = 0; i < 600 && s.w().today <= last; ++i) {
        if (!weekSet && s.w().today >= s.w().year.weekGames.front() - 6) weekSet = s.set_practice_week(3, "recovery").empty();
        for (const auto& t : std::vector<TodoItem>(s.todos())) {
            if (!t.open) continue;
            if (t.kind == "trade_offer") s.reject_offer(t.offerId);
            else if (t.kind == "actives" || t.kind == "staff_move" || t.kind == "discipline") s.todo_accept(t.id); // the 48, a pop-up, a card
        }
        const Stop st = s.advance();
        if (st.kind == StopKind::DepthChart) s.delegate_depth(true);
        if (s.draft_clock().live) s.draft_to_mine();
    }
    REQUIRE(s.w().today > last);
    CHECK(weekSet);
    // every regular-season week ran your practice (no staff plan)
    const TeamFile& tf = s.w().teams.at(me);
    int weeks = 0;
    for (const auto& l : tf.practiceLog) {
        if (l.week <= 0) continue;
        ++weeks;
        CHECK_MESSAGE((l.kind == "standard" || l.kind == "bye" || (l.week == 3 && l.kind == "recovery")), "week " << l.week << " ran " << l.kind);
    }
    CHECK(weeks >= 10);
    int staffPractice = 0;
    for (const auto& t : s.w().log)
        if (t.teamId == me && t.kind == "practice_plan") ++staffPractice;
    CHECK(staffPractice == 0);
    // your staff: the man you hired holds the seat; the staff hired nobody for you
    const Staff* h = find_staff(s.w(), hired);
    REQUIRE(h);
    CHECK(h->teamId == me);
    CHECK(s.w().teams.at(me).campProgramme == "development");
    for (const auto& n : s.staff_log()) CHECK_MESSAGE(n.text.find("hired") == std::string::npos, n.text);
    // a young player's page says why he grew
    const Player* young = nullptr;
    for (const Player* p : s.w().on_team(me, Status::Roster))
        if (p->age <= 24 && !s.w().files.at(p->id).devSources.empty() && (!young || p->age < young->age)) young = p;
    REQUIRE(young);
    const ui::Page g = ui::page(s, "People", "Person", {{"id", young->id}, {"tab", "growth"}});
    CHECK(g.built);
    CHECK(page_has(g, "Lifted by"));
    // the M4 screens build
    for (const char* scr : {"Practice", "Training", "Camp", "Offseason plans"}) CHECK(ui::page(s, "Home", scr, {}).built);
    CHECK(ui::page(s, "Team", "Development", {}).built);
    for (const char* scr : {"Hiring", "Duties"}) CHECK(ui::page(s, "Staff", scr, {}).built);
}
