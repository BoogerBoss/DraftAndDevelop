#pragma once

// The built screens as pages (docs/design/unreal-ui-plan.md, step 6): every screen past the overviews (Depth chart,
// Game plan, Roster, Trades, Standings, the Draft room ...) is worked out here as one Page - plain blocks of text,
// tables, buttons and a chart, each value already worded with its Tone - so a UI draws all of them with one renderer
// and the screen's content and rules live in management, tested. What you can do on a page is in its buttons and
// cells as an action string, which page_act() carries out (or the UI itself: "go:" and "arg:" actions).
//
// A page is a read of the session as it stands for one screen, with the screen's own settings (PageArgs: the tab,
// the month, the package, the sort ...). Pages are what the prototype's screens show (tools/proto), the same numbers.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/screen_views.h"

namespace fmgmt {

class GameSession;

namespace ui {

// A piece of text with its meaning.
struct Span {
    std::string text;
    Tone tone = Tone::Plain;
    bool bold = false;
};

// A button. Its action is one of:
//   "go:<Section>/<Screen>"     the UI opens that screen
//   "arg:<key>=<value>[;...]"   the UI sets the page's own settings and asks for the page again
//   anything else               a command: Front::page_act runs it on this page (page_act below)
struct Button {
    std::string label, action;
    bool on = false;      // the selected one of a set (a tab, a choice)
    bool enabled = true;
    bool primary = false; // the page's main action (filled in accent)
};

// A table cell: lines stacked (usually one), a rating pill before them, a share bar under them, buttons after them.
struct Cell {
    std::vector<Span> lines;
    int rating = 0;       // a rating pill (0: none)
    std::string group;    // a position chip before the text ("QB")
    double bar = -1;      // a 0..1 bar (-1: none)
    Tone barTone = Tone::Accent;
    std::vector<Button> buttons;
    std::string action;   // a click on the cell (a player's name, a game's score)
    bool dim = false;     // a day gone by, a row that's out
    bool mark = false;    // today, your team: the cell is lit
};

struct Column {
    std::string title;
    float width = 0;      // px; 0 = takes a share of what's left
    bool right = false;   // numbers line up right
};

// A chart: one value per point on a 0..1 scale, the middle line at 0.5; marks under the line (quarters) and points
// numbered along it (the key plays).
struct Chart {
    std::vector<double> ys;
    std::vector<std::pair<int, std::string>> marks;  // (point, label): a vertical line and its label
    std::vector<std::pair<int, std::string>> points; // (point, label): a numbered dot on the line
    std::vector<std::string> axis;                   // labels at 1, 0.5, 0
    float height = 160;
};

struct Block {
    enum class Kind { Text, Table, Buttons, Chart, Kpis };
    Kind kind = Kind::Text;
    std::string title;          // a panel's title (small caps); "" = no panel of its own, it joins the panel above
    int lane = 0;               // 0 the main column, 1 the side column (Page::side)
    std::vector<Span> text;     // Text: one line (or paragraph) each
    std::vector<Column> cols;   // Table
    std::vector<std::vector<Cell>> rows;
    float rowHeight = 0;        // 0: a line's height
    bool header = true;
    std::string empty;          // said when there are no rows
    std::vector<Button> buttons;// Buttons: a row of them (tabs, filters, actions)
    Chart chart;
    std::vector<Kpi> kpis;
};

// The staff pop-up (Rob 2026-12-12): before your staff act for your club in an area you haven't handed them, it
// comes up over every page until answered: what they'd do, their fix this once, hand them the area, or leave it to
// you (a wall: Continue holds until it's settled). Its buttons run through page_act like any other.
struct Popup {
    std::string title;
    std::vector<Span> lines;
    std::vector<Button> buttons;
    bool wall = false;
    int more = 0;               // other pop-ups waiting behind this one
};

struct Page {
    std::string section, screen;
    std::string banner;         // the stop's line on top ("Sun Oct 10: game day vs New York")
    std::vector<Span> bannerText;
    Tone bannerTone = Tone::Accent;
    std::vector<Block> blocks;
    float side = 0;             // the side column's share of the width (0: one column)
    std::vector<Button> face;   // the controller's face buttons on this page: X then Y (label + action)
    bool built = true;          // false: the screen isn't one of the pages yet
    std::vector<Popup> popups;  // the staff pop-up (the first one is drawn; the rest wait)
};

using PageArgs = std::map<std::string, std::string>;

// The staff pop-ups waiting (the first is drawn over any screen, hubs too; its buttons go through page_act).
std::vector<Popup> staff_popups(const GameSession& s);

// The page for a screen (section and screen as the prototype names them).
Page page(const GameSession& s, const std::string& section, const std::string& screen, const PageArgs& args);
// Runs a page's command (a button's or a cell's action); returns what happened, worded for a toast ("" = nothing to
// say). Commands that can't run say why. Throws nothing.
std::string page_act(GameSession& s, const std::string& section, const std::string& screen, const std::string& action);

// The screens this file builds ("Home/Calendar", ...). "Home/Saves" is the front's (saves_page below).
bool page_built(const std::string& section, const std::string& screen);

// A save in the saves folder, as the load list shows it (the front reads the folder; GameSession::peek).
struct SaveRow {
    std::string name, path;     // the file's name without .json; its full path
    bool ok = false;            // a readable save
    std::string team, date, config;
    std::string teamId, summary; // the badge's team; where the season stood ("" in older saves)
};
// Save and load (the prototype's save / load popup) as a page: "Save as <name>" (canSave: a team is picked), the saves
// newest first with Load and Overwrite. Commands: "save\t<name>" and "load\t<path>" (the front runs them: loading
// swaps the whole league).
Page saves_page(const std::vector<SaveRow>& saves, bool canSave, const std::string& defaultName, const std::string& dir);

} // namespace ui
} // namespace fmgmt
