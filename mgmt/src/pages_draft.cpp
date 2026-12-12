#include "footballmgmt/knowledge.h"
// The Draft batch's pages (plan step 6, batch 5): Scouting's Draft room and Draft results. Moved from the UI
#include "footballmgmt/knowledge.h"
// prototype's screens (tools/proto: draft_room, draft_results), the same content and wording.
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
#include <algorithm>
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
#include "pages_common.h"
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
namespace fmgmt::ui::pg {
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
namespace {
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
bool draft_today(const GameSession& s) { return s.stop().kind == StopKind::Draft && s.stop().day == s.w().today; }
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
void draft_room(const GameSession& s, Page& p)
#include "footballmgmt/knowledge.h"
{
#include "footballmgmt/knowledge.h"
    const World& w = s.w();
#include "footballmgmt/knowledge.h"
    const std::string me = s.team();
#include "footballmgmt/knowledge.h"
    stop_banner(s, p);
#include "footballmgmt/knowledge.h"
    const DraftClock c = draft_today(s) ? s.draft_clock() : DraftClock{};
#include "footballmgmt/knowledge.h"
    const int year = w.upcoming_draft_year();
#include "footballmgmt/knowledge.h"
    bool any = false;
#include "footballmgmt/knowledge.h"
    for (const auto& d : w.draftHistory) any = any || d.year == year;
#include "footballmgmt/knowledge.h"
    p.blocks.push_back(text_block("", {span("Draft room", Tone::Plain, true)}));
#include "footballmgmt/knowledge.h"
    if (!c.live) {
#include "footballmgmt/knowledge.h"
        p.blocks.push_back(text_block("", {span(draft_today(s) ? "Today's picks are all made. Continue goes on to the next day."
#include "footballmgmt/knowledge.h"
                                                               : "The draft room opens on draft days (the Draft stops: round 1, then rounds 2-3, then the rest).",
#include "footballmgmt/knowledge.h"
                                                Tone::Muted)}));
#include "footballmgmt/knowledge.h"
        if (!any) return;
#include "footballmgmt/knowledge.h"
    } else {
#include "footballmgmt/knowledge.h"
        const std::string rounds = c.firstRound == c.lastRound ? std::to_string(c.firstRound) : fmt("%d-%d", c.firstRound, c.lastRound);
#include "footballmgmt/knowledge.h"
        p.blocks.push_back(text_block("", {span(fmt("Round %d, pick %d: %s %s", c.round, c.number, team_name(w, c.owner).c_str(), c.yours ? "- you're on the clock" : "on the clock"),
#include "footballmgmt/knowledge.h"
                                                c.yours ? Tone::Accent : Tone::Plain, true),
#include "footballmgmt/knowledge.h"
                                           span(fmt("%d picks left today (round%s %s), %d of them yours. Next pick makes one pick; Finish today lets every team, yours "
#include "footballmgmt/knowledge.h"
                                                    "included, make the rest.",
#include "footballmgmt/knowledge.h"
                                                    c.left, c.firstRound == c.lastRound ? "" : "s", rounds.c_str(), c.yoursLeft),
#include "footballmgmt/knowledge.h"
                                                Tone::Muted)}));
#include "footballmgmt/knowledge.h"
        std::vector<Button> bs;
#include "footballmgmt/knowledge.h"
        if (!c.yours && c.yoursLeft > 0) bs.push_back({"To my pick", "draft\tmine", false, true, true});
#include "footballmgmt/knowledge.h"
        if (!c.yours) bs.push_back({"Next pick", "draft\tnext"});
#include "footballmgmt/knowledge.h"
        if (c.yours) bs.push_back({"Let my staff pick", "draft\tnext"});
#include "footballmgmt/knowledge.h"
        bs.push_back({"Finish today (staff pick for you)", "draft\tfinish"});
#include "footballmgmt/knowledge.h"
        p.blocks.push_back(buttons_block(bs));
#include "footballmgmt/knowledge.h"
        if (!c.yours && c.yoursLeft > 0) p.face = {{"To my pick", "draft\tmine"}, {"Next pick", "draft\tnext"}};
#include "footballmgmt/knowledge.h"
        else p.face = {{c.yours ? "Let my staff pick" : "Next pick", "draft\tnext"}};
#include "footballmgmt/knowledge.h"
    }
#include "footballmgmt/knowledge.h"
    // your board (main column), the picks so far (side)
#include "footballmgmt/knowledge.h"
    p.side = 0.42f;
#include "footballmgmt/knowledge.h"
    Block board = table_block("Your board", {col("#", 44, true), col("Player", 0), col("Pos", 130), col("Age", 50, true), col("Ovr", 60, true), col("Pot", 60, true)});
#include "footballmgmt/knowledge.h"
    if (c.yours) board.cols.push_back(col("", 110));
#include "footballmgmt/knowledge.h"
    board.empty = "Nobody left on your board.";
#include "footballmgmt/knowledge.h"
    int shown = 0;
#include "footballmgmt/knowledge.h"
    for (const auto& b : s.draft_board()) {
#include "footballmgmt/knowledge.h"
        const Player* pl = w.player(b.playerId);
#include "footballmgmt/knowledge.h"
        if (!pl) continue;
#include "footballmgmt/knowledge.h"
        if (++shown > 80) break;
#include "footballmgmt/knowledge.h"
        std::vector<Cell> row{cell(std::to_string(b.rank), Tone::Muted), player_cell(w, pl->id), cell(pl->position), cell(std::to_string(pl->age)), cell(std::to_string(shown_overall(w, *pl))),
#include "footballmgmt/knowledge.h"
                              cell(std::to_string(shown_potential(w, *pl)))}; // M1: your scouts' read, not the truth
#include "footballmgmt/knowledge.h"
        if (c.yours) {
#include "footballmgmt/knowledge.h"
            Cell pick;
#include "footballmgmt/knowledge.h"
            pick.buttons = {{"Draft", act({"draft", "pick", pl->id}), false, true, true}};
#include "footballmgmt/knowledge.h"
            row.push_back(pick);
#include "footballmgmt/knowledge.h"
        }
#include "footballmgmt/knowledge.h"
        board.rows.push_back(row);
#include "footballmgmt/knowledge.h"
    }
#include "footballmgmt/knowledge.h"
    p.blocks.push_back(text_block("", {span("Your scouts' order; players still there.", Tone::Muted)}));
#include "footballmgmt/knowledge.h"
    p.blocks.push_back(board);
#include "footballmgmt/knowledge.h"
    Block picks = table_block("The picks", {col("Pick", 60, true), col("Rd", 40, true), col("Team", 60), col("Player", 0), col("Pos", 120)}, 1);
#include "footballmgmt/knowledge.h"
    picks.empty = "No picks yet.";
#include "footballmgmt/knowledge.h"
    for (auto it = w.draftHistory.rbegin(); it != w.draftHistory.rend(); ++it) {
#include "footballmgmt/knowledge.h"
        const auto& d = *it;
#include "footballmgmt/knowledge.h"
        if (d.year != year) continue;
#include "footballmgmt/knowledge.h"
        const Player* pl = w.player(d.playerId);
#include "footballmgmt/knowledge.h"
        const bool ours = d.team == me;
#include "footballmgmt/knowledge.h"
        std::vector<Cell> row{cell(std::to_string(d.number), ours ? Tone::Accent : Tone::Plain, ours), cell(std::to_string(d.round)), cell(d.team, ours ? Tone::Accent : Tone::Plain),
#include "footballmgmt/knowledge.h"
                              player_cell(w, d.playerId), cell(pl ? pl->position : "")};
#include "footballmgmt/knowledge.h"
        for (auto& x : row) x.mark = ours;
#include "footballmgmt/knowledge.h"
        picks.rows.push_back(row);
#include "footballmgmt/knowledge.h"
    }
#include "footballmgmt/knowledge.h"
    p.blocks.push_back(picks);
#include "footballmgmt/knowledge.h"
}
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
void draft_results(const GameSession& s, Page& p)
#include "footballmgmt/knowledge.h"
{
#include "footballmgmt/knowledge.h"
    const World& w = s.w();
#include "footballmgmt/knowledge.h"
    const std::string me = s.team();
#include "footballmgmt/knowledge.h"
    stop_banner(s, p);
#include "footballmgmt/knowledge.h"
    int year = 0;
#include "footballmgmt/knowledge.h"
    for (const auto& d : w.draftHistory) year = std::max(year, d.year);
#include "footballmgmt/knowledge.h"
    if (!year) {
#include "footballmgmt/knowledge.h"
        p.blocks.push_back(text_block("", {span("Draft results", Tone::Plain, true), span("No draft yet.", Tone::Muted)}));
#include "footballmgmt/knowledge.h"
        return;
#include "footballmgmt/knowledge.h"
    }
#include "footballmgmt/knowledge.h"
    p.blocks.push_back(text_block("", {span("Draft results", Tone::Plain, true), span(fmt("The %d draft: the first round and your picks", year), Tone::Muted)}));
#include "footballmgmt/knowledge.h"
    Block t = table_block("", {col("Pick", 60, true), col("Round", 70, true), col("Team", 70), col("Player", 0), col("Pos", 140), col("Note", 0)});
#include "footballmgmt/knowledge.h"
    for (const auto& d : w.draftHistory) {
#include "footballmgmt/knowledge.h"
        if (d.year != year || (d.team != me && d.round > 1)) continue;
#include "footballmgmt/knowledge.h"
        const Player* pl = w.player(d.playerId);
#include "footballmgmt/knowledge.h"
        const bool ours = d.team == me;
#include "footballmgmt/knowledge.h"
        std::vector<Cell> row{cell(std::to_string(d.number), ours ? Tone::Accent : Tone::Plain, ours), cell(std::to_string(d.round)), cell(d.team, ours ? Tone::Accent : Tone::Plain),
#include "footballmgmt/knowledge.h"
                              player_cell(w, d.playerId), cell(pl ? pl->position : ""), cell(d.note, Tone::Muted)};
#include "footballmgmt/knowledge.h"
        for (auto& x : row) x.mark = ours;
#include "footballmgmt/knowledge.h"
        t.rows.push_back(row);
#include "footballmgmt/knowledge.h"
    }
#include "footballmgmt/knowledge.h"
    p.blocks.push_back(t);
#include "footballmgmt/knowledge.h"
}
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
} // namespace
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
bool draft_page(const GameSession& s, Page& p, const PageArgs&)
#include "footballmgmt/knowledge.h"
{
#include "footballmgmt/knowledge.h"
    if (p.section != "Scouting") return false;
#include "footballmgmt/knowledge.h"
    if (p.screen == "Draft room") draft_room(s, p);
#include "footballmgmt/knowledge.h"
    else if (p.screen == "Draft results") draft_results(s, p);
#include "footballmgmt/knowledge.h"
    else return false;
#include "footballmgmt/knowledge.h"
    return true;
#include "footballmgmt/knowledge.h"
}
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
// draft next | mine | finish | pick <player>
#include "footballmgmt/knowledge.h"
bool draft_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
#include "footballmgmt/knowledge.h"
{
#include "footballmgmt/knowledge.h"
    if (screen != "Draft room" || f.size() < 2 || f[0] != "draft") return false;
#include "footballmgmt/knowledge.h"
    if (!draft_today(s) || !s.draft_clock().live) {
#include "footballmgmt/knowledge.h"
        msg = "No pick is on the clock today.";
#include "footballmgmt/knowledge.h"
        return true;
#include "footballmgmt/knowledge.h"
    }
#include "footballmgmt/knowledge.h"
    const std::string& v = f[1];
#include "footballmgmt/knowledge.h"
    if (v == "next" || v == "mine") {
#include "footballmgmt/knowledge.h"
        msg = v == "next" ? s.draft_next() : s.draft_to_mine();
#include "footballmgmt/knowledge.h"
        if (msg.empty() && !s.w().draftHistory.empty()) { // the last pick made
#include "footballmgmt/knowledge.h"
            const DraftRecord& d = s.w().draftHistory.back();
#include "footballmgmt/knowledge.h"
            const Player* pl = s.w().player(d.playerId);
#include "footballmgmt/knowledge.h"
            msg = fmt("Pick %d: %s took %s.", d.number, team_name(s.w(), d.team).c_str(), pl ? pl->name().c_str() : d.playerId.c_str());
#include "footballmgmt/knowledge.h"
        }
#include "footballmgmt/knowledge.h"
    } else if (v == "finish") {
#include "footballmgmt/knowledge.h"
        int guard = 0;
#include "footballmgmt/knowledge.h"
        while (s.draft_clock().live && guard++ < 1000) s.draft_next();
#include "footballmgmt/knowledge.h"
        msg = "Today's picks are made.";
#include "footballmgmt/knowledge.h"
    } else if (v == "pick" && f.size() > 2) {
#include "footballmgmt/knowledge.h"
        const std::string err = s.draft_pick(f[2]);
#include "footballmgmt/knowledge.h"
        msg = err.empty() ? "" : "Pick failed: " + err;
#include "footballmgmt/knowledge.h"
        if (err.empty())
#include "footballmgmt/knowledge.h"
            if (const Player* pl = s.w().player(f[2])) msg = "You drafted " + pl->name() + ".";
#include "footballmgmt/knowledge.h"
    } else msg = "Unknown draft command.";
#include "footballmgmt/knowledge.h"
    return true;
#include "footballmgmt/knowledge.h"
}
#include "footballmgmt/knowledge.h"

#include "footballmgmt/knowledge.h"
} // namespace fmgmt::ui::pg
