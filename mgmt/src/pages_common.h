#pragma once

// Shared by the page builders (pages_*.cpp): small helpers to word values and build blocks. Private to management.

#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

#include "footballmgmt/game_session.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/world.h"

namespace fmgmt::ui::pg {

inline std::string fmt(const char* f, ...)
{
    char b[1024];
    va_list a;
    va_start(a, f);
    std::vsnprintf(b, sizeof b, f, a);
    va_end(a);
    return b;
}

inline std::string money(long long m) { return fmt("$%.2fM", static_cast<double>(m) / 1e6); }

inline std::string arg(const PageArgs& a, const std::string& k, const std::string& def = "")
{
    auto it = a.find(k);
    return it == a.end() || it->second.empty() ? def : it->second;
}
inline int arg_int(const PageArgs& a, const std::string& k, int def = 0)
{
    const std::string v = arg(a, k);
    if (v.empty()) return def;
    try {
        return std::stoi(v);
    } catch (...) {
        return def;
    }
}

// An action's fields: "verb\targ1\targ2" (tab-separated).
inline std::vector<std::string> fields(const std::string& action)
{
    std::vector<std::string> out(1);
    for (char c : action) {
        if (c == '\t') out.emplace_back();
        else out.back() += c;
    }
    return out;
}
inline std::string act(std::initializer_list<std::string> parts)
{
    std::string s;
    for (const auto& p : parts) s += (s.empty() ? "" : "\t") + p;
    return s;
}

inline Span span(std::string t, Tone tone = Tone::Plain, bool bold = false) { return {std::move(t), tone, bold}; }
inline Cell cell(std::string t, Tone tone = Tone::Plain, bool bold = false)
{
    Cell c;
    c.lines.push_back({std::move(t), tone, bold});
    return c;
}
inline Column col(std::string t, float w = 0, bool right = false) { return {std::move(t), w, right}; }

inline Block text_block(std::string title, std::vector<Span> lines, int lane = 0)
{
    Block b;
    b.kind = Block::Kind::Text;
    b.title = std::move(title);
    b.text = std::move(lines);
    b.lane = lane;
    return b;
}
inline Block table_block(std::string title, std::vector<Column> cols, int lane = 0)
{
    Block b;
    b.kind = Block::Kind::Table;
    b.title = std::move(title);
    b.cols = std::move(cols);
    b.lane = lane;
    return b;
}
inline Block buttons_block(std::vector<Button> bs, std::string title = "")
{
    Block b;
    b.kind = Block::Kind::Buttons;
    b.title = std::move(title);
    b.buttons = std::move(bs);
    return b;
}
// A row of tabs: each sets the page's `key` to its label.
inline Block tabs(const std::string& key, const std::vector<std::string>& labels, const std::string& cur)
{
    std::vector<Button> bs;
    for (const auto& l : labels) bs.push_back({l, "arg:" + key + "=" + l, l == cur});
    return buttons_block(std::move(bs));
}

const std::string& team_name(const World& w, const std::string& id);
// M7: a team's name cell with its logo (`before` goes ahead of the name: "at ")
Cell team_cell(const World& w, const std::string& id, const std::string& before = "", Tone tone = Tone::Plain, bool bold = false);
// A player's name cell: rating pill, name; position chip when `group`.
Cell player_cell(const World& w, const std::string& playerId, bool group = false, const std::string& after = "");
// The stop on top of the screens that show it (the prototype's stop banner).
void stop_banner(const GameSession& s, Page& p);

// The batches' builders (pages_week.cpp, pages_team.cpp, ...): each fills p for its screens; false = not its screen.
bool week_page(const GameSession& s, Page& p, const PageArgs& a);
bool team_page(const GameSession& s, Page& p, const PageArgs& a);
bool moves_page(const GameSession& s, Page& p, const PageArgs& a);
bool league_page(const GameSession& s, Page& p, const PageArgs& a);
bool draft_page(const GameSession& s, Page& p, const PageArgs& a);
bool home_page(const GameSession& s, Page& p, const PageArgs& a); // pages_home.cpp: the to-do list
bool you_page(const GameSession& s, Page& p, const PageArgs& a);
// pages_you.cpp: the game-day 48, your career, the person page, contract options
bool roster_page(const GameSession& s, Page& p, const PageArgs& a); // pages_roster.cpp: M3, every roster move yours
bool running_page(const GameSession& s, Page& p, const PageArgs& a); // pages_running.cpp: M4, practice, training, staff
bool people_page(const GameSession& s, Page& p, const PageArgs& a); // pages_people.cpp: M5, the room and the business
bool history_page(const GameSession& s, Page& p, const PageArgs& a); // pages_history.cpp: M6, the league's history
bool handbook_page(const GameSession& s, Page& p, const PageArgs& a); // pages_handbook.cpp: M7, the Front Office Handbook
bool why_page(const GameSession& s, Page& p, const PageArgs& a);      // pages_why.cpp: M7, the Why? panel
bool settings_act(GameSession& s, const std::vector<std::string>& f, std::string& msg); // pages_settings.cpp: M7
void hint_popup(const GameSession& s, std::vector<Popup>& out);                         // M7 first-season guidance
std::string team_bar(const GameSession& s, Page& p, const PageArgs& a); // pages_league.cpp: the < team > picker
// Their commands: true when it was theirs (msg says what happened).
bool week_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool team_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool moves_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool league_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool draft_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool home_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool you_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool roster_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool running_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);
bool people_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg);

// The box score as blocks (Recap's Our game, the schedule's box scores).
void box_score_blocks(const GameSession& s, const std::string& gameId, Page& p);

} // namespace fmgmt::ui::pg
