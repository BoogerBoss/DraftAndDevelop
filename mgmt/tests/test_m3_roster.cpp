// M3 "Build the roster yourself" (roadmap 2026-12-12). Done when: you run one offseason with every roster move yours
// and the staff touch nothing. A new 8-team league from its first day to the day after the practice squads form: you
// answer every trade offer and roster-cover call, draft every pick, bid in the undrafted scramble, cut down to 53
// yourself and form your practice squad; the staff log then has no roster move of your club in it.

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

// Every to-do that is a roster decision, answered by you (never left for the staff's deadline).
void answer_todos(GameSession& s)
{
    for (const auto& t : std::vector<TodoItem>(s.todos())) {
        if (!t.open) continue;
        if (t.kind == "trade_offer") s.reject_offer(t.offerId);
        else if (t.kind == "cover_ir") s.cover_answer(t.id, "keep");
        else if (t.kind == "cover_sign") s.cover_answer(t.id, "none");
        else if (t.kind == "actives") s.todo_accept(t.id);
        // the staff pop-up's walls outside the roster (the camp programme, a week's practice): the staff's, this once
        else if (t.kind == "staff_move" && t.wall && (t.area == "camp_programme" || t.area == "practice")) s.staff_answer(t.id, "fix");
    }
    for (const auto& o : std::vector<World::ThreeTeamOffer>(s.w().threeTeamOffers)) s.three_team_answer(o.id, false);
}

// Today's draft rounds, every pick of yours made by you (the best on your board).
int draft_today(GameSession& s)
{
    int mine = 0;
    for (int i = 0; i < 2000 && s.draft_clock().live; ++i) {
        const DraftClock c = s.draft_clock();
        if (c.yours) {
            const auto board = s.draft_board();
            REQUIRE(!board.empty());
            REQUIRE(s.draft_pick(board.front().playerId).empty());
            ++mine;
        } else {
            REQUIRE(s.draft_to_mine().empty());
        }
    }
    CHECK_FALSE(s.draft_clock().live);
    return mine;
}

} // namespace

TEST_CASE("M3: one offseason with every roster move yours - the staff touch nothing [slow]")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 3303;
    o.team = "CLE";
    GameSession s(o);
    const std::string me = s.team();
    const int start = s.w().today;
    const int psDay = s.w().year.day_of("waivers_ps");
    int drafted = 0, bids = 0, cuts = 0, psSigned = 0;
    bool claimed = false;
    for (int i = 0; i < 400 && s.w().today <= psDay + 1; ++i) {
        answer_todos(s);
        const World& w = s.w();
        // the draft: every pick of yours by you
        if (s.draft_clock().live) drafted += draft_today(s);
        // the undrafted scramble: your bids on the best left on your board, before it runs
        if (w.today >= w.year.day_of("draft_day3") && w.today <= w.year.day_of("udfa") && !s.draft_clock().live && bids == 0) {
            std::vector<const Player*> left;
            for (const auto& p : w.st.players)
                if (p.status == Status::DraftProspect && p.classYear <= w.year.season) left.push_back(&p);
            std::stable_sort(left.begin(), left.end(), [&](const Player* a, const Player* b) { return shown_overall(w, *a) > shown_overall(w, *b); });
            for (std::size_t k = 0; k < left.size() && k < 6; ++k) bids += s.udfa_bid(left[k]->id, 25000).empty();
        }
        // the cut-down: down to 53 yourself (your lowest reads go) before the deadline
        if (w.today >= w.year.day_of("cutdown") - 1 && w.today <= w.year.day_of("cutdown")) {
            auto ros = w.on_team(me, Status::Roster);
            std::stable_sort(ros.begin(), ros.end(), [&](const Player* a, const Player* b) { return shown_overall(w, *a) < shown_overall(w, *b); });
            for (const Player* p : ros) {
                if (roster_count(s.w(), me) <= s.w().rules.roster.rosterSize) break;
                cuts += s.release(p->id).empty();
            }
        }
        // a waiver claim on the best player waived by someone else
        if (!claimed && w.today > w.year.day_of("cutdown")) {
            const Player* best = nullptr;
            for (const auto& p : w.st.players)
                if (p.status == Status::Waivers && w.files.at(p.id).waivedBy != me && (!best || shown_overall(w, p) > shown_overall(w, *best))) best = &p;
            if (best) claimed = s.claim_waiver(best->id).empty();
        }
        const Stop st = s.advance();
        if (st.kind == StopKind::DepthChart) s.delegate_depth(true); // the chart (not a roster move) to the head coach
    }
    REQUIRE(s.w().today >= psDay + 1);
    {
        const World& w = s.w();
        // the practice squad: young free agents, now the squads are open
        std::vector<const Player*> fa;
        for (const auto& p : w.st.players)
            if (p.status == Status::FreeAgent && p.yearsPro <= 2) fa.push_back(&p);
        std::stable_sort(fa.begin(), fa.end(), [&](const Player* a, const Player* b) { return shown_overall(w, *a) > shown_overall(w, *b); });
        for (const Player* p : fa) {
            if (psSigned >= 6) break;
            psSigned += s.ps_sign(p->id).empty();
        }
    }
    // you made the moves
    CHECK(drafted > 0);
    CHECK(bids > 0);
    CHECK(cuts > 0);
    CHECK(psSigned > 0);
    CHECK(roster_count(s.w(), me) <= s.w().rules.roster.rosterSize);
    // the staff touched nothing: no roster move of your club in the staff log over the whole offseason
    int staffMoves = 0;
    for (const auto& n : s.staff_log()) {
        if (n.day < start) continue;
        if (n.text.rfind("You ", 0) == 0 || n.text.rfind("Staff idea", 0) == 0) continue; // your own notes; ideas the staff didn't act on
        MESSAGE("staff log: " << n.text);
        ++staffMoves;
    }
    CHECK(staffMoves == 0);
    // and every new page reads (fog: no page is built from a hidden rating; built here so a throw fails the test)
    for (const char* scr : {"Cap", "Waivers", "Practice squad", "Undrafted"}) CHECK(ui::page(s, "Transactions", scr, {}).built);
    for (const char* scr : {"Board", "Combine", "College", "Pro", "Shortlists"}) CHECK(ui::page(s, "Scouting", scr, {}).built);
}
