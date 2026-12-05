// Home's own pages past This week: the to-do list (the bell) and save / load (the front's: saves_page), moved from
// the UI prototype's To-do screen and save / load popup (tools/proto) with its wording.

#include <string>
#include <vector>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "pages_common.h"

namespace fmgmt::ui {

namespace pg {

namespace {

// Where an item's "Go to" leads: a trade offer to Trades, a player to his card.
std::string todo_goto(const TodoItem& t)
{
    if (t.kind == "trade_offer") return "go:Transactions/Trades";
    if (!t.playerId.empty()) return "go:League/Advanced?tab=Player card;player=" + t.playerId;
    return "";
}

void todo_list(const GameSession& s, Page& p, const PageArgs& a)
{
    stop_banner(s, p);
    const bool all = arg(a, "show") == "all";
    const int open = s.open_todos();
    p.blocks.push_back(buttons_block({{fmt("Open (%d)", open), "arg:show=open", !all}, {"All", "arg:show=all", all}}));
    p.face.push_back({all ? "Open only" : "Show all", all ? "arg:show=open" : "arg:show=all"});

    Block t = table_block("To-do", {col("", 86), col("Item"), col("Staff recommend", 330), col("", 250), col("Status", 170)});
    const auto& items = s.todos();
    int closed = 0;
    for (std::size_t i = items.size(); i > 0; --i) { // newest first
        const TodoItem& x = items[i - 1];
        if (!x.open && (!all || ++closed > 40)) continue;
        Cell kind = cell(x.decision ? "Decision" : "FYI", x.open ? (x.decision ? Tone::Bad : Tone::Accent) : Tone::Muted, x.open);
        Cell what = cell(x.text, x.open ? Tone::Plain : Tone::Muted);
        Cell rec = cell(x.recommendation, Tone::Muted);
        Cell acts;
        if (x.open) {
            const std::string id = std::to_string(x.id);
            acts.buttons.push_back({x.decision ? "Accept" : "OK", act({"todo", "accept", id})});
            acts.buttons.push_back({"Delegate", act({"todo", "delegate", id})});
            if (const std::string go = todo_goto(x); !go.empty()) acts.buttons.push_back({"Go to", go});
        }
        Cell status = x.open ? cell(x.expires > 0 ? "staff decide " + date_label(x.expires).substr(0, 6) : "open", Tone::Muted)
                             : cell(x.outcome, Tone::Muted);
        if (!x.open)
            for (Cell* c : {&kind, &what, &rec, &status}) c->dim = true;
        t.rows.push_back({kind, what, rec, acts, status});
    }
    t.empty = all ? "Nothing on your list yet." : "Nothing open on your list.";
    p.blocks.push_back(t);
    p.blocks.push_back(text_block("", {span("Accept takes your staff's recommendation (OK clears an FYI). Delegate hands this item and every later one "
                                            "of its kind to your staff.",
                                            Tone::Muted)}));
}

} // namespace

bool home_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Home" && p.screen == "To-do") todo_list(s, p, a);
    else return false;
    return true;
}

bool home_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    if (f[0] != "todo" || f.size() < 3) return false;
    int id = -1;
    try {
        id = std::stoi(f[2]);
    } catch (...) {
        msg = "No such item";
        return true;
    }
    msg = f[1] == "delegate" ? s.todo_delegate(id) : s.todo_accept(id);
    if (msg.empty()) msg = f[1] == "delegate" ? "Handed to your staff" : "Done";
    return true;
}

} // namespace pg

Page saves_page(const std::vector<SaveRow>& saves, bool canSave, const std::string& defaultName, const std::string& dir)
{
    using namespace pg;
    Page p;
    p.section = "Home";
    p.screen = "Saves";
    if (canSave) {
        p.blocks.push_back(text_block("Save", {span("A save keeps the league's seed and every command since; loading replays them (about as long as "
                                                    "simming those days took).",
                                                    Tone::Muted)}));
        Button b{"Save as " + defaultName, act({"save", defaultName})};
        b.primary = true;
        p.blocks.push_back(buttons_block({b}));
        p.face.push_back({"Save", b.action});
    }
    Block t = table_block("Load", {col("Save", 380), col("Team", 260), col("Date", 150), col("League", 140), col("")});
    for (const SaveRow& r : saves) {
        if (!r.ok) {
            t.rows.push_back({cell(r.name), cell("not a readable save", Tone::Bad), cell(""), cell(""), cell("")});
            continue;
        }
        Cell acts;
        acts.buttons.push_back({"Load", act({"load", r.path})});
        if (canSave) acts.buttons.push_back({"Overwrite", act({"save", r.name})});
        t.rows.push_back({cell(r.name, Tone::Plain, true), cell(r.team), cell(r.date, Tone::Muted), cell(r.config, Tone::Muted), acts});
    }
    t.empty = "No saves yet (they go in " + dir + ").";
    p.blocks.push_back(t);
    if (!saves.empty()) p.blocks.push_back(text_block("", {span("Loading replaces the league on screen; save it first to keep it. Saves are in " + dir + ".", Tone::Muted)}));
    return p;
}

} // namespace fmgmt::ui
