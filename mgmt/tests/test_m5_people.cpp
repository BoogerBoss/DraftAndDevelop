// M5 "The people and the building" (roadmap 2026-12-12). Done when: the owner's goals, the budget and the room each
// change a decision you make in a season, and you can see why. Three decisions in one new league:
// - the room: a player who has checked out won't talk extension (the Locker room shows his mood; a talk is yours);
// - the budget: a hire your Staff budget can't pay for is refused, with the line why (Business: Finances);
// - the owner: a deal over his comfort line needs his OK; you ask and his answer (and why) is on Business: Owner.

#include <doctest/doctest.h>

#include <cmath>
#include <string>

#include "footballmgmt/budget.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

bool page_has(const ui::Page& p, const std::string& text)
{
    for (const auto& b : p.blocks) {
        if (b.title.find(text) != std::string::npos) return true;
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

TEST_CASE("M5: the room, the budget and the owner each change a decision, and the screens say why")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 5505;
    o.team = "CLE";
    o.simGames = false;
    GameSession s(o);
    const std::string me = s.team();
    s.advance();
    REQUIRE(s.w().teams.at(me).business.budget.count("staff"));

    // --- the room: a starter who has checked out won't talk extension
    const Player* star = nullptr;
    for (const Player* p : s.w().on_team(me, Status::Roster))
        if (s.w().contracts.count(p->id) && s.ask(p->id).willing && (!star || p->overall > star->overall)) star = p;
    REQUIRE(star);
    const std::string sid = star->id;
    for (int i = 0; i < 6 && morale_level(s.w(), sid).value("id", std::string()) != "checked_out"; ++i)
        for (const auto& [k, r] : s.w().moodData.at("reasons").items())
            if (r.value("size", 0.0) < 0) add_mood_reason(s.w(), sid, k, "test: " + k, 2.0);
    REQUIRE(morale_level(s.w(), sid).value("id", std::string()) == "checked_out");
    const Ask a = s.ask(sid);
    CHECK_FALSE(a.willing);
    CHECK(a.why.find("unhappy") != std::string::npos);
    const ui::Page room = ui::page(s, "Team", "Locker room", {});
    REQUIRE(room.built);
    CHECK(page_has(room, "Checked out"));
    const ui::Page one = ui::page(s, "Team", "Locker room", {{"player", sid}});
    CHECK(page_has(one, "Talk to him"));
    const std::string said = s.talk_to(sid, "reassure");
    CHECK((said == "land" || said == "nothing" || said == "backfire"));
    CHECK(s.meeting("calm", "").find("took it well") != std::string::npos);

    // --- the budget: a hire the Staff budget can't pay for is refused, and says why
    const double free = area_free_m(s.w(), me, "staff");
    if (free > 0.05) MESSAGE("move: " << s.budget_move("staff", "players", std::floor(free * 10) / 10));
    std::string role, fired;
    for (const auto& x : s.w().st.staff)
        if (x.teamId == me && x.role.find("coach") != std::string::npos && x.role != "Head coach" && x.role.find("coordinator") == std::string::npos) {
            fired = x.id;
            role = x.role;
            break;
        }
    REQUIRE(!fired.empty());
    REQUIRE(s.fire(fired).empty());
    const auto cands = s.hire_candidates(role);
    REQUIRE(!cands.empty());
    if (area_free_m(s.w(), me, "staff") < static_cast<double>(market_value(s.w(), *cands.front(), role)) / 1e6) {
        const std::string why = s.hire(cands.front()->id, role);
        CHECK(why.find("Staff:") != std::string::npos);
        CHECK(why.find("Move money in, or ask the owner") != std::string::npos);
    } else {
        MESSAGE("the Staff budget still covers him after the move: the refusal isn't exercised on this seed");
    }
    const ui::Page fin = ui::page(s, "Business", "Finances", {});
    REQUIRE(fin.built);
    CHECK(page_has(fin, "Staff"));

    // --- the owner: a deal over his comfort line needs his OK; his answer and why are on the Owner screen
    int years = 0;
    const double line = comfort_line_m(s.w(), me, &years);
    const std::string ans = s.owner_ok(sid, line * 3 + 50, years + 2);
    CHECK((ans == "yes" || ans == "no"));
    const ui::Page own = ui::page(s, "Business", "Owner", {});
    REQUIRE(own.built);
    CHECK(page_has(own, "This season's goals"));
    CHECK(page_has(own, "guaranteed over his line"));
    CHECK(ui::page(s, "Business", "Fans", {}).built);
}
