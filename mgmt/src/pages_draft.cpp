// The Draft batch's pages (plan step 6, batch 5): Scouting's Draft room and Draft results. Moved from the UI
// prototype's screens (tools/proto: draft_room, draft_results), the same content and wording.

#include <algorithm>

#include "pages_common.h"

#include "footballmgmt/knowledge.h"

namespace fmgmt::ui::pg {

namespace {

bool draft_today(const GameSession& s) { return s.stop().kind == StopKind::Draft && s.stop().day == s.w().today; }

void draft_room(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const DraftClock c = draft_today(s) ? s.draft_clock() : DraftClock{};
    const int year = w.upcoming_draft_year();
    bool any = false;
    for (const auto& d : w.draftHistory) any = any || d.year == year;
    p.blocks.push_back(text_block("", {span("Draft room", Tone::Plain, true)}));
    if (!c.live) {
        p.blocks.push_back(text_block("", {span(draft_today(s) ? "Today's picks are all made. Continue goes on to the next day."
                                                               : "The draft room opens on draft days (the Draft stops: round 1, then rounds 2-3, then the rest).",
                                                Tone::Muted)}));
        if (!any) return;
    } else {
        const std::string rounds = c.firstRound == c.lastRound ? std::to_string(c.firstRound) : fmt("%d-%d", c.firstRound, c.lastRound);
        p.blocks.push_back(text_block("", {span(fmt("Round %d, pick %d: %s %s", c.round, c.number, team_name(w, c.owner).c_str(), c.yours ? "- you're on the clock" : "on the clock"),
                                                c.yours ? Tone::Accent : Tone::Plain, true),
                                           span(fmt("%d picks left today (round%s %s), %d of them yours. Next pick makes one pick; Finish today lets every team, yours "
                                                    "included, make the rest.",
                                                    c.left, c.firstRound == c.lastRound ? "" : "s", rounds.c_str(), c.yoursLeft),
                                                Tone::Muted)}));
        std::vector<Button> bs;
        if (!c.yours && c.yoursLeft > 0) bs.push_back({"To my pick", "draft\tmine", false, true, true});
        if (!c.yours) bs.push_back({"Next pick", "draft\tnext"});
        if (c.yours) bs.push_back({"Let my staff pick", "draft\tnext"});
        bs.push_back({"Finish today (staff pick for you)", "draft\tfinish"});
        p.blocks.push_back(buttons_block(bs));
        if (!c.yours && c.yoursLeft > 0) p.face = {{"To my pick", "draft\tmine"}, {"Next pick", "draft\tnext"}};
        else p.face = {{c.yours ? "Let my staff pick" : "Next pick", "draft\tnext"}};
    }
    // your board (main column), the picks so far (side)
    p.side = 0.42f;
    Block board = table_block("Your board", {col("#", 44, true), col("Player", 0), col("Pos", 130), col("Age", 50, true), col("Ovr", 60, true), col("Pot", 60, true)});
    if (c.yours) board.cols.push_back(col("", 110));
    board.empty = "Nobody left on your board.";
    int shown = 0;
    for (const auto& b : s.draft_board()) {
        const Player* pl = w.player(b.playerId);
        if (!pl) continue;
        if (++shown > 80) break;
        std::vector<Cell> row{cell(std::to_string(b.rank), Tone::Muted), player_cell(w, pl->id), cell(pl->position), cell(std::to_string(pl->age)), cell(std::to_string(shown_overall(w, *pl))),
                              cell(std::to_string(shown_potential(w, *pl)))}; // M1: your scouts' read, not the truth
        if (c.yours) {
            Cell pick;
            pick.buttons = {{"Draft", act({"draft", "pick", pl->id}), false, true, true}};
            row.push_back(pick);
        }
        board.rows.push_back(row);
    }
    p.blocks.push_back(text_block("", {span("Your scouts' order; players still there.", Tone::Muted)}));
    p.blocks.push_back(board);
    Block picks = table_block("The picks", {col("Pick", 60, true), col("Rd", 40, true), col("Team", 60), col("Player", 0), col("Pos", 120)}, 1);
    picks.empty = "No picks yet.";
    for (auto it = w.draftHistory.rbegin(); it != w.draftHistory.rend(); ++it) {
        const auto& d = *it;
        if (d.year != year) continue;
        const Player* pl = w.player(d.playerId);
        const bool ours = d.team == me;
        std::vector<Cell> row{cell(std::to_string(d.number), ours ? Tone::Accent : Tone::Plain, ours), cell(std::to_string(d.round)), cell(d.team, ours ? Tone::Accent : Tone::Plain),
                              player_cell(w, d.playerId), cell(pl ? pl->position : "")};
        for (auto& x : row) x.mark = ours;
        picks.rows.push_back(row);
    }
    p.blocks.push_back(picks);
}

void draft_results(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    int year = 0;
    for (const auto& d : w.draftHistory) year = std::max(year, d.year);
    if (!year) {
        p.blocks.push_back(text_block("", {span("Draft results", Tone::Plain, true), span("No draft yet.", Tone::Muted)}));
        return;
    }
    p.blocks.push_back(text_block("", {span("Draft results", Tone::Plain, true), span(fmt("The %d draft: the first round and your picks", year), Tone::Muted)}));
    Block t = table_block("", {col("Pick", 60, true), col("Round", 70, true), col("Team", 70), col("Player", 0), col("Pos", 140), col("Note", 0)});
    for (const auto& d : w.draftHistory) {
        if (d.year != year || (d.team != me && d.round > 1)) continue;
        const Player* pl = w.player(d.playerId);
        const bool ours = d.team == me;
        std::vector<Cell> row{cell(std::to_string(d.number), ours ? Tone::Accent : Tone::Plain, ours), cell(std::to_string(d.round)), cell(d.team, ours ? Tone::Accent : Tone::Plain),
                              player_cell(w, d.playerId), cell(pl ? pl->position : ""), cell(d.note, Tone::Muted)};
        for (auto& x : row) x.mark = ours;
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

} // namespace

bool draft_page(const GameSession& s, Page& p, const PageArgs&)
{
    if (p.section != "Scouting") return false;
    if (p.screen == "Draft room") draft_room(s, p);
    else if (p.screen == "Draft results") draft_results(s, p);
    else return false;
    return true;
}

// draft next | mine | finish | pick <player>
bool draft_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    if (screen != "Draft room" || f.size() < 2 || f[0] != "draft") return false;
    if (!draft_today(s) || !s.draft_clock().live) {
        msg = "No pick is on the clock today.";
        return true;
    }
    const std::string& v = f[1];
    if (v == "next" || v == "mine") {
        msg = v == "next" ? s.draft_next() : s.draft_to_mine();
        if (msg.empty() && !s.w().draftHistory.empty()) { // the last pick made
            const DraftRecord& d = s.w().draftHistory.back();
            const Player* pl = s.w().player(d.playerId);
            msg = fmt("Pick %d: %s took %s.", d.number, team_name(s.w(), d.team).c_str(), pl ? pl->name().c_str() : d.playerId.c_str());
        }
    } else if (v == "finish") {
        int guard = 0;
        while (s.draft_clock().live && guard++ < 1000) s.draft_next();
        msg = "Today's picks are made.";
    } else if (v == "pick" && f.size() > 2) {
        const std::string err = s.draft_pick(f[2]);
        msg = err.empty() ? "" : "Pick failed: " + err;
        if (err.empty())
            if (const Player* pl = s.w().player(f[2])) msg = "You drafted " + pl->name() + ".";
    } else msg = "Unknown draft command.";
    return true;
}

} // namespace fmgmt::ui::pg
