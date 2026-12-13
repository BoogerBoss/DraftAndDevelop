// Home's own pages past This week: the to-do list (the bell) and save / load (the front's: saves_page), moved from
// the UI prototype's To-do screen and save / load popup (tools/proto) with its wording.

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/preseason.h"
#include "pages_common.h"

namespace fmgmt::ui {

namespace pg {

namespace {

// Where an item's "Go to" leads: a trade offer to Trades, a player to his card.
std::string todo_goto(const TodoItem& t)
{
    if (t.kind == "trade_offer") return "go:Transactions/Trades";
    if (t.kind == "depth_holes") return "go:Team/Depth chart";
    if (t.kind == "actives") return "go:Team/Game-day 48";
    if (t.kind == "cover_ir" || t.kind == "cover_sign") return "go:Team/Roster";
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
    if (s.cover_delegated()) // the roster cover calls handed over: say so, and how to take them back
        p.blocks.push_back(buttons_block({{"Take back the roster cover calls", act({"cover", "delegate", "0"})}},
                                         "Your staff make the IR and cover-signing calls"));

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
            if (x.kind == "cover_ir") { // IR now, or keep him on the 53 (Rob 2026-12-09)
                acts.buttons.push_back({"Place on IR", act({"cover", "answer", id, "ir"})});
                acts.buttons.push_back({"Keep on the 53", act({"cover", "answer", id, "keep"})});
                acts.buttons.push_back({"Delegate", act({"cover", "delegate", "1"})});
            } else if (x.kind == "cover_sign") { // a promotion or a signing: the options, the staff's pick first
                const World& w = s.w();
                for (std::size_t k = 0; k < x.options.size() && k < 4; ++k) {
                    const Player* pl = w.player(x.options[k]);
                    const std::string who = pl ? (pl->status == Status::PracticeSquad ? "Promote " : "Sign ") + pl->name() + " (" + pl->position + fmt(" %d)", pl->overall)
                                               : x.options[k];
                    acts.buttons.push_back({who, act({"cover", "answer", id, x.options[k]}), false, true, k == 0});
                }
                acts.buttons.push_back({"No move", act({"cover", "answer", id, "none"})});
                acts.buttons.push_back({"Delegate", act({"cover", "delegate", "1"})});
            } else if (x.kind == "staff_move") { // the staff pop-up (Rob 2026-12-12)
                acts.buttons.push_back({"Staff's fix, once", act({"staffpop", id, "fix"}), false, true, true});
                acts.buttons.push_back({"Hand to staff", act({"staffpop", id, "delegate"})});
                acts.buttons.push_back({"Leave it to me", act({"staffpop", id, "mine"})});
            } else if (x.decision) { // the same three choices as the staff pop-up
                acts.buttons.push_back({"Staff's call, once", act({"todo", "accept", id})});
                acts.buttons.push_back({"Hand to staff", act({"todo", "delegate", id})});
            } else {
                acts.buttons.push_back({"OK", act({"todo", "accept", id})});
                acts.buttons.push_back({"Delegate", act({"todo", "delegate", id})});
            }
            if (const std::string go = todo_goto(x); !go.empty()) acts.buttons.push_back({"Go to", go});
        }
        Cell status = x.open ? cell(x.expires > 0 ? (x.wall || x.kind == "discipline" ? "holds " : "lapses ") + date_label(x.expires).substr(0, 6) : "open", Tone::Muted)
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

// ---- The Preseason plan (Rob 2026-12-07; rulebook 59): your joint practices and preseason games, booked with any club;
// the head coaches book the rest at the end of the offseason programme's first day. The camp focus (#127, #128) joins
// it here when built.
void preseason_plan(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const TeamFile& tf = w.teams.at(me);
    const bool open = preseason_plan_open(w);
    const int planDay = preseason_plan_day(w);
    const int weeks = static_cast<int>(w.year.preseasonGames.size());
    const int camp = w.year.day_of("camp");
    const bool picked = tf.preseasonPlanSeason == w.year.season;
    auto short_day = [](int d) { return date_label(d).substr(0, 6); };

    if (open) {
        p.blocks.push_back(text_block("", {span("Open until the end of " + date_label(planDay) + ". ", Tone::Accent, true),
                                           span("Book with any club: the other club doesn't refuse. ", Tone::Plain),
                                           span(picked ? "You've made picks; the head coach fills only what you leave open." : "No picks yet: the head coach books it all unless you do.", Tone::Muted)}));
        p.blocks.push_back(buttons_block({{"Hand the plan to the head coach", act({"preseason", "delegate"})}}));
    } else
        p.blocks.push_back(text_block("", {span(w.today < planDay ? "The plan opens with the new league year." : "Closed: the head coaches have booked everything you left open.", Tone::Muted)}));

    p.blocks.push_back(text_block("Camp focus", {span("Coming: the camp theme and the offseason plans join the Preseason plan here.", Tone::Muted)}));

    // the joint practices
    Block j = table_block("Joint practices: camp opens " + short_day(camp) + "; up to 2 partners, hosting at most 1",
                          {col("Where", 120), col("Club"), col("Days", 220), col("Coaches", 140), col("", 140)});
    for (const auto& b : tf.joint) {
        std::string days;
        for (int d : b.days) days += (days.empty() ? "" : ", ") + short_day(camp + d);
        const std::string rel = head_coach_relation(w, me, b.partner);
        Cell c;
        if (open) c.buttons.push_back({"Cancel", act({"preseason", "nojointwith", b.partner})});
        j.rows.push_back({cell(b.host ? "Hosting" : "Visiting", Tone::Plain, true), cell(team_name(w, b.partner)), cell(days.empty() ? "set when camp opens" : days, Tone::Muted),
                          cell(rel, rel == "liked" ? Tone::Good : rel == "hostile" ? Tone::Bad : Tone::Muted), c});
    }
    j.empty = tf.jointDelegated ? "None booked: the head coach books them at the end of the plan's day." : "None this year.";
    p.blocks.push_back(j);
    if (open) p.blocks.push_back(buttons_block({{"No joint practices this year", act({"preseason", "nojoint"}), !tf.jointDelegated && tf.joint.empty()}}));

    // the games
    const int week = std::clamp(arg_int(a, "week", 1), 1, std::max(1, weeks));
    const bool home = arg(a, "where", "home") == "home";
    Block g = table_block("Preseason games", {col("Week", 80), col("Date", 140), col("Game"), col("Booked by", 150), col("", 190)});
    for (int k = 1; k <= weeks; ++k) {
        const PreseasonGame* x = preseason_game_of(w, me, k);
        Cell game, by, c;
        if (!x) {
            game = cell("open", Tone::Muted);
            if (open) c.buttons.push_back({"Book this week", fmt("arg:week=%d", k), k == week});
        } else {
            const bool h = x->home == me;
            std::string line = (h ? "vs " : "at ") + team_name(w, h ? x->away : x->home) + (x->joint ? "  (joint practices)" : "");
            if (x->played) {
                const int us = h ? x->homeScore : x->awayScore, them = h ? x->awayScore : x->homeScore;
                line += fmt("   %s %d-%d", us > them ? "W" : us < them ? "L" : "T", us, them);
            }
            game = cell(line);
            by = cell(x->picked ? "you" : "head coaches", Tone::Muted);
            if (open && x->picked) c.buttons.push_back({"Cancel", act({"preseason", "cancel", std::to_string(k)})});
        }
        g.rows.push_back({cell(std::to_string(k), Tone::Plain, true), cell(date_label(w.year.preseasonGames[static_cast<std::size_t>(k - 1)]), Tone::Muted), game, by, c});
    }
    g.empty = "This league plays no preseason.";
    p.blocks.push_back(g);
    if (!open) return;

    // every club: book a game in the chosen week (home or away), or joint practices
    std::vector<Button> wk;
    for (int k = 1; k <= weeks; ++k) wk.push_back({fmt("Week %d", k), fmt("arg:week=%d", k), k == week});
    wk.push_back({"Home", "arg:where=home", home});
    wk.push_back({"Away", "arg:where=away", !home});
    p.blocks.push_back(buttons_block(wk, "Book a game in"));
    p.face = {{"Previous week", fmt("arg:week=%d", week > 1 ? week - 1 : weeks)}, {home ? "Away" : "Home", home ? "arg:where=away" : "arg:where=home"}};
    Block c = table_block("Every club, nearest first", {col("Club"), col("", 150), col("Miles", 80, true), col("Coaches", 110), col("Their preseason", 230), col("Game", 170), col("Joint practices", 190)});
    std::vector<std::pair<double, std::string>> clubs;
    for (const auto& t : w.L.teams)
        if (t.id != me) clubs.push_back({w.L.distance_km(me, t.id), t.id});
    std::sort(clubs.begin(), clubs.end());
    for (const auto& [km, id] : clubs) {
        std::string theirs;
        for (int k = 1; k <= weeks; ++k)
            if (const PreseasonGame* x = preseason_game_of(w, id, k)) theirs += fmt("%sW%d %s", theirs.empty() ? "" : ", ", k, (x->home == id ? x->away : x->home).c_str());
        const std::string rel = head_coach_relation(w, me, id);
        Cell gm, jp;
        if (weeks > 0) gm.buttons.push_back({fmt("Week %d %s", week, home ? "home" : "away"), act({"preseason", "book", std::to_string(week), id, home ? "1" : "0"})});
        bool booked = false;
        for (const auto& b : tf.joint) booked |= b.partner == id;
        if (booked) jp = cell("booked", Tone::Good);
        else {
            jp.buttons.push_back({"Host", act({"preseason", "joint", id, "1"})});
            jp.buttons.push_back({"Visit", act({"preseason", "joint", id, "0"})});
        }
        c.rows.push_back({cell(team_name(w, id), Tone::Plain, true),
                          cell(w.L.same_division(me, id) ? "division" : w.L.same_conference(me, id) ? "conference" : "other conference", Tone::Muted),
                          cell(fmt("%d", static_cast<int>(std::lround(km * 0.621371)))), cell(rel, rel == "liked" ? Tone::Good : rel == "hostile" ? Tone::Bad : Tone::Muted),
                          cell(theirs.empty() ? "-" : theirs, Tone::Muted), gm, jp});
    }
    p.blocks.push_back(c);
}

bool plan_act(GameSession& s, const std::vector<std::string>& f, std::string& msg)
{
    if (f[0] != "preseason" || f.size() < 2) return false;
    const World& w = s.w();
    if (f[1] == "delegate") {
        msg = s.preseason_delegate();
        if (msg.empty()) msg = "The head coach books the whole plan at the end of the day";
    } else if (f[1] == "nojoint") {
        msg = s.preseason_no_joint();
        if (msg.empty()) msg = "No joint practices this year";
    } else if (f[1] == "nojointwith" && f.size() >= 3) {
        msg = s.preseason_cancel_joint(f[2]);
        if (msg.empty()) msg = "Joint practices with " + team_name(w, f[2]) + " cancelled";
    } else if (f[1] == "joint" && f.size() >= 4) {
        msg = s.preseason_book_joint(f[2], f[3] == "1");
        if (msg.empty()) msg = (f[3] == "1" ? "Joint practices: " + team_name(w, f[2]) + " come to you" : "Joint practices at " + team_name(w, f[2]));
    } else if (f[1] == "cancel" && f.size() >= 3) {
        msg = s.preseason_cancel_game(std::stoi(f[2]));
        if (msg.empty()) msg = "Week " + f[2] + " is open";
    } else if (f[1] == "book" && f.size() >= 5) {
        msg = s.preseason_book_game(std::stoi(f[2]), f[3], f[4] == "1");
        if (msg.empty()) msg = "Week " + f[2] + ": " + (f[4] == "1" ? "vs " : "at ") + team_name(w, f[3]) + " booked";
    } else return false;
    return true;
}

} // namespace

bool home_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Home" && p.screen == "To-do") todo_list(s, p, a);
    else if (p.section == "Home" && p.screen == "Preseason plan") preseason_plan(s, p, a);
    else return false;
    return true;
}

bool home_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    if (plan_act(s, f, msg)) return true;
    if (f[0] == "cover" && f.size() >= 3) { // roster cover: "cover	answer	<todo>	<choice>" | "cover	delegate	1|0"
        if (f[1] == "delegate") {
            msg = s.delegate_cover(f[2] == "1");
            if (msg.empty()) msg = f[2] == "1" ? "Your staff make the roster cover calls from now on" : "The roster cover calls come to you";
        } else if (f[1] == "answer" && f.size() >= 4) {
            int id = -1;
            try {
                id = std::stoi(f[2]);
            } catch (...) {
            }
            msg = s.cover_answer(id, f[3]);
            if (msg.empty()) msg = "Done";
        } else {
            return false;
        }
        return true;
    }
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

Page saves_page(const std::vector<SaveRow>& saves, bool canSave, const std::string& defaultName, const std::string& dir, const PageArgs& a)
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
        Block named; // M7: or under a name of your own
        named.kind = Block::Kind::Input;
        named.input = defaultName;
        named.buttons.push_back({"Save with this name", "save\t"});
        p.blocks.push_back(named);
    }
    // M7 (7c): "are you sure?" before a delete; a rename box for the save picked
    const std::string confirm = arg(a, "confirm"), renaming = arg(a, "rename");
    for (const SaveRow& r : saves) {
        if (r.path == confirm) {
            p.blocks.push_back(text_block("Delete " + r.name + "?", {span("Are you sure? The save file is deleted for good: it can't be undone.", Tone::Bad)}));
            Button del{"Delete " + r.name, act({"delete", r.path})};
            del.primary = true;
            p.blocks.push_back(buttons_block({del, {"Keep it", "arg:confirm="}}));
        }
        if (r.path == renaming) {
            Block rn;
            rn.kind = Block::Kind::Input;
            rn.title = "Rename " + r.name;
            rn.input = r.name;
            rn.buttons.push_back({"Rename", "rename\t" + r.path + "\t"});
            rn.buttons.push_back({"Cancel", "arg:rename="});
            p.blocks.push_back(rn);
        }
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
        acts.buttons.push_back({"Rename", "arg:rename=" + r.path + ";confirm="});
        acts.buttons.push_back({"Delete", "arg:confirm=" + r.path + ";rename="});
        t.rows.push_back({cell(r.name, Tone::Plain, true), cell(r.team), cell(r.date, Tone::Muted), cell(r.config, Tone::Muted), acts});
    }
    t.empty = "No saves yet (they go in " + dir + ").";
    p.blocks.push_back(t);
    if (!saves.empty()) p.blocks.push_back(text_block("", {span("Loading replaces the league on screen; save it first to keep it. Saves are in " + dir + ".", Tone::Muted)}));
    return p;
}

} // namespace fmgmt::ui
