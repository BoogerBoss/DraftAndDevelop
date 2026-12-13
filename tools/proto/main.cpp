// The UI prototype (docs/handoffs/ui-prototype.md): play a season of the management game through a window.
// A throwaway Dear ImGui window over the game session (footballmgmt/game_session.h): the frame from
// docs/design/09-ui-flow.md (top bar with the date, the next-stop box and Continue; the command sidebar; the main
// area with its screen row; the context column) and plain-table core screens. Every game is played by the sim
// (fast mode) on Continue.
//
//   proto.exe                       the new-league screen
//   proto.exe --config stage4-8 --seed 7 --team NY --stops 12 --screen Home/Recap --view Scores --shot out.png
//                                   (a screenshot check: builds the league, Continues 12 times, opens the screen,
//                                   saves a PNG and exits)

#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include "imgui_internal.h" // ShadeVertsLinearColorGradientKeepAlpha: the pill sheet's gradients
#include "extras/FA6FreeSolidFontData.h" // Font Awesome 6 (free, solid): the tiles' icons
#include "extras/IconsFontAwesome6.h"

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/hub_play.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/news.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/preseason.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/crash_report.h"
#include "footballmgmt/logo.h"
#include "footballmgmt/settings.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/screen_views.h"
#include "footballmgmt/trades.h"

using namespace fmgmt;
namespace ui = fmgmt::ui;

namespace {

// ---------------------------------------------------------------- small helpers

std::string money(Money m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.2fM", static_cast<double>(m) / 1e6);
    return b;
}

std::string fmt(const char* f, ...)
{
    char b[512];
    va_list a;
    va_start(a, f);
    std::vsnprintf(b, sizeof b, f, a);
    va_end(a);
    return b;
}

const ImVec4 kRed{0.90f, 0.35f, 0.30f, 1}, kGreen{0.45f, 0.80f, 0.45f, 1}, kDim{0.62f, 0.62f, 0.66f, 1}, kGold{0.95f, 0.78f, 0.35f, 1};

constexpr ImGuiTableFlags kTable = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_ScrollY;

// ---------------------------------------------------------------- the look (style mock-ups, 2026-12-02)
// Sleek, modern, organised: one dark ground, tiles a step lighter with a thin bevel (a light top edge, a dark
// bottom edge), one accent (violet) for "you / act here", small-caps tile titles, chips and pills for what you read
// by colour. Everything here is the mock-up's vocabulary; the screens use it through tile_begin / chip / tabs.
namespace look {
const ImVec4 ground{0.051f, 0.059f, 0.082f, 1}, tile{0.086f, 0.098f, 0.133f, 1}, raised{0.118f, 0.133f, 0.176f, 1};
const ImVec4 edge{0.176f, 0.196f, 0.255f, 1}, text{0.91f, 0.92f, 0.95f, 1}, muted{0.56f, 0.58f, 0.66f, 1};
// the accent (--accent picks another for the mock-ups); onAccent: text on a filled accent
ImVec4 accent{0.26f, 0.47f, 0.96f, 1}, accentSoft{0.60f, 0.73f, 1.0f, 1}, accentDeep{0.12f, 0.21f, 0.46f, 1}, onAccent{1, 1, 1, 1}; // cobalt (Rob, 2026-12-02)
// the stoplight (Rob, 2026-12-02): red bad, yellow average, green good; one more colour for elite. Ratings, health,
// contracts and every status read by these; the accent stays out of all four.
const ImVec4 good{0.27f, 0.72f, 0.44f, 1}, warn{0.93f, 0.77f, 0.22f, 1}, bad{0.88f, 0.33f, 0.33f, 1};
ImVec4 elite{0.62f, 0.86f, 0.98f, 1}; // the diamond's ice (Rob, 2026-12-02); --elite picks a flat colour instead
bool eliteDiamond = true;             // elite pills drawn as the diamond: icy white to ice, a cyan edge
ImFont* body = nullptr; // Segoe UI (+ Font Awesome icons merged)
ImFont* semi = nullptr; // Segoe UI Semibold
ImFont* bold = nullptr; // Segoe UI Bold
} // namespace look

ImU32 u32(const ImVec4& c, float a = -1) { return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, a < 0 ? c.w : a)); }
ImVec4 mix(const ImVec4& a, const ImVec4& b, float t) { return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, 1); }

void push_font(ImFont* f, float size) { ImGui::PushFont(f ? f : ImGui::GetFont(), size); }
void pop_font() { ImGui::PopFont(); }

// "#A23B2C" -> a colour (the team's primary)
ImVec4 hex_colour(const std::string& h, ImVec4 fallback = look::accentDeep)
{
    if (h.size() != 7 || h[0] != '#') return fallback;
    const unsigned v = static_cast<unsigned>(std::strtoul(h.c_str() + 1, nullptr, 16));
    return ImVec4(((v >> 16) & 255) / 255.f, ((v >> 8) & 255) / 255.f, (v & 255) / 255.f, 1);
}

// A tile: a bevelled panel with a small-caps title. Always pair with tile_end().
void tile_begin(const char* id, const char* title, ImVec2 size, const char* icon = nullptr)
{
    ImGui::PushStyleColor(ImGuiCol_ChildBg, look::tile);
    ImGui::PushStyleColor(ImGuiCol_Border, look::edge);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 10));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6);
    ImGui::BeginChild(id, size, ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    ImDrawList* d = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetWindowPos(), s = ImGui::GetWindowSize();
    d->PushClipRect(p, ImVec2(p.x + s.x, p.y + s.y), false);
    d->AddLine(ImVec2(p.x + 5, p.y + 1.5f), ImVec2(p.x + s.x - 5, p.y + 1.5f), IM_COL32(255, 255, 255, 26)); // the bevel's light edge
    d->AddLine(ImVec2(p.x + 5, p.y + s.y - 1.5f), ImVec2(p.x + s.x - 5, p.y + s.y - 1.5f), IM_COL32(0, 0, 0, 150));
    d->PopClipRect();
    if (title) {
        std::string t = title;
        for (auto& ch : t) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        push_font(look::semi, 13);
        if (icon) {
            ImGui::TextColored(look::accent, "%s", icon);
            ImGui::SameLine(0, 7);
        }
        ImGui::TextColored(look::accentSoft, "%s", t.c_str());
        pop_font();
        ImGui::Dummy(ImVec2(0, 2));
    }
}
void tile_end()
{
    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(2);
}

// A rounded chip with centred text (a pill when `round`).
void chip(const char* text, ImVec4 bg, ImVec4 fg = look::text, float minW = 0, bool round = true)
{
    const ImVec2 ts = ImGui::CalcTextSize(text);
    const float h = ts.y + 4, w = std::max(ts.x + 14, minW);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* d = ImGui::GetWindowDrawList();
    d->AddRectFilled(p, ImVec2(p.x + w, p.y + h), u32(bg), round ? h * 0.5f : 4);
    d->AddText(ImVec2(p.x + (w - ts.x) * 0.5f, p.y + 2), u32(fg), text);
    ImGui::Dummy(ImVec2(w, h));
}

// A rating's colour: the stoplight (below 60 red, 60-69 yellow, 70-84 green) and the elite colour at 85+.
ImVec4 rating_colour(int v)
{
    if (v >= 85) return look::elite; // elite
    if (v >= 70) return look::good;  // good: a starter
    if (v >= 60) return look::warn;  // average
    return look::bad;                // below the bar
}
// the elite pill: icy white fading to ice from the top, a thin cyan edge, dark number
void diamond_pill(const char* text, float minW)
{
    const ImVec2 ts = ImGui::CalcTextSize(text);
    const float h = ts.y + 4, w = std::max(ts.x + 14, minW), r = h * 0.5f;
    const ImVec2 p = ImGui::GetCursorScreenPos(), q(p.x + w, p.y + h);
    ImDrawList* d = ImGui::GetWindowDrawList();
    const int v0 = d->VtxBuffer.Size;
    d->AddRectFilled(p, q, IM_COL32_WHITE, r);
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(d, v0, d->VtxBuffer.Size, p, ImVec2(p.x, q.y), IM_COL32(242, 252, 255, 255), IM_COL32(158, 219, 250, 255));
    d->AddRect(p, q, IM_COL32(115, 224, 255, 255), r, 0, 1.5f);
    d->AddText(ImVec2(p.x + (w - ts.x) * 0.5f, p.y + 2), IM_COL32(20, 24, 31, 255), text);
    ImGui::Dummy(ImVec2(w, h));
}

void rating_pill(int v, float w = 40)
{
    char b[8];
    std::snprintf(b, sizeof b, "%d", v);
    if (v >= 85 && look::eliteDiamond) {
        diamond_pill(b, w);
        return;
    }
    chip(b, rating_colour(v), v >= 60 && v < 70 ? ImVec4(0.12f, 0.10f, 0.02f, 1) : ImVec4(1, 1, 1, 1), w); // dark text on yellow
}

// A position group's chip colour: quiet slates (offence cool, defence warm, kicking grey); red and green mean good and bad.
ImVec4 group_colour(const std::string& g)
{
    static const std::set<std::string> off = {"QB", "RB", "FB", "WR", "TE", "OL", "OT", "OG", "C"};
    static const std::set<std::string> st = {"K", "P", "LS", "ST"};
    if (off.count(g)) return ImVec4(0.20f, 0.26f, 0.36f, 1);
    if (st.count(g)) return ImVec4(0.26f, 0.27f, 0.30f, 1);
    return ImVec4(0.33f, 0.26f, 0.29f, 1);
}

// A dot and a word (health, morale).
void status_dot(ImVec4 c, const char* word)
{
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = ImGui::GetTextLineHeight();
    ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2(p.x + 5, p.y + h * 0.5f), 4.5f, u32(c));
    ImGui::Dummy(ImVec2(13, h));
    ImGui::SameLine(0, 2);
    ImGui::TextUnformatted(word);
}

// A thin bar (wear, a share).
void thin_bar(float t, ImVec4 c, float w, float h = 5)
{
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* d = ImGui::GetWindowDrawList();
    d->AddRectFilled(p, ImVec2(p.x + w, p.y + h), u32(look::raised), h * 0.5f);
    d->AddRectFilled(p, ImVec2(p.x + w * std::clamp(t, 0.f, 1.f), p.y + h), u32(c), h * 0.5f);
    ImGui::Dummy(ImVec2(w, h));
}

// Underlined tabs: the current one bright with a violet bar under it. True when `cur` changed.
bool tabs(const std::vector<const char*>& items, std::string& cur)
{
    bool changed = false;
    push_font(look::semi, 0);
    for (std::size_t i = 0; i < items.size(); ++i) {
        const bool on = cur == items[i];
        if (i) ImGui::SameLine(0, 22);
        const ImVec2 p = ImGui::GetCursorScreenPos();
        const ImVec2 ts = ImGui::CalcTextSize(items[i]);
        ImGui::PushStyleColor(ImGuiCol_Text, on ? look::text : look::muted);
        if (ImGui::InvisibleButton(items[i], ImVec2(ts.x, ts.y + 8))) {
            cur = items[i];
            changed = true;
        }
        const bool hov = ImGui::IsItemHovered();
        ImDrawList* d = ImGui::GetWindowDrawList();
        d->AddText(p, u32(on || hov ? look::text : look::muted), items[i]);
        if (on) d->AddRectFilled(ImVec2(p.x, p.y + ts.y + 4), ImVec2(p.x + ts.x, p.y + ts.y + 7), u32(look::accent), 1.5f);
        ImGui::PopStyleColor();
    }
    pop_font();
    const ImVec2 q = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddLine(ImVec2(q.x, q.y - 1), ImVec2(q.x + ImGui::GetContentRegionAvail().x, q.y - 1), u32(look::edge));
    ImGui::Dummy(ImVec2(0, 4));
    return changed;
}

// A link-style button in the accent ("Opponent report >").
bool link_button(const char* label)
{
    ImGui::PushStyleColor(ImGuiCol_Text, look::accentSoft);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(look::accent.x, look::accent.y, look::accent.z, 0.18f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(look::accent.x, look::accent.y, look::accent.z, 0.30f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4, 1));
    const bool r = ImGui::Button(label);
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(4);
    return r;
}

namespace {
void pct_bar(float pct, bool style, float width = 130); // defined with the data hub's helpers
} // namespace

// the landing pages (style mock-up): a hub's numbers and to-dos, and the regrouped screens
struct HubKpi {
    std::string k, v, sub;
    ImVec4 c = look::text;
};
struct HubTodo {
    std::string text;
    bool decision = false;
};

// the screens under each section in the regrouped outline (the hub first). A pill covers the built screens listed
// (the first is where it opens); a pill with none isn't built yet. Every built screen sits under exactly one pill.
struct HubPill {
    const char* label;
    std::vector<const char*> screens;
};
const std::map<std::string, std::vector<HubPill>> kRegroup = {
    {"Home", {{"This week", {"Hub"}}, {"Game plan", {"Game plan", "Reports"}}, {"Practice", {"Practice", "Training", "Camp", "Offseason plans"}}, {"Preseason plan", {"Preseason plan"}}, {"Calendar", {"Calendar"}}, {"Recap", {"Recap"}}, {"Career", {"Career"}}}},
    {"Team", {{"Overview", {"Hub"}}, {"Roster", {"Roster", "Injuries"}}, {"Depth chart", {"Depth chart"}}, {"Game-day 48", {"Game-day 48"}}, {"Scheme and development", {"Development"}}, {"Locker room", {"Locker room"}}}},
    {"Staff", {{"Overview", {"Hub"}}, {"Staff chart", {"Staff chart"}}, {"People", {"Staff log"}}, {"Hiring", {"Hiring", "Duties"}}}},
    {"Scouting", {{"Overview", {"Hub"}}, {"Draft", {"Draft room", "Board", "Combine", "Draft results"}}, {"College", {"College"}}, {"Pro", {"Pro"}}, {"Shortlists", {"Shortlists"}}}},
    {"Transactions", {{"Overview", {"Hub"}}, {"Trades", {"Trades"}}, {"Free agents and waivers", {"Free agency", "Waivers", "Undrafted"}}, {"Practice squad", {"Practice squad"}}, {"Cap and contracts", {"Cap", "Expiring contracts", "Negotiation", "Contract"}}, {"Log", {"Transaction log"}}}},
    {"League", {{"Overview", {"Hub"}}, {"Standings", {"Standings"}}, {"Schedule and scores", {"Schedule and results"}}, {"Stats", {"Stats", "Advanced"}}, {"News", {"News"}}, {"History", {"History"}}}},
    {"Business", {{"Overview", {"Hub"}}, {"Owner", {"Owner"}}, {"Finances", {"Finances"}}, {"Fans and facilities", {"Fans"}}}},
};

// the regrouped section a built screen lives in ("" for screens outside the pills: the to-do list, the pill sheet)
std::string hub_owner(const std::string& scr)
{
    if (scr == "Hub") return "";
    for (const auto& [sec, pills] : kRegroup)
        for (const auto& pl : pills)
            for (const char* c : pl.screens)
                if (scr == c) return sec;
    return "";
}

// a player's silhouette (head and shoulders) inside a ring of radius r; a photo or face goes here later
static void v2_silhouette(ImDrawList* d, ImVec2 c, float r, ImU32 col)
{
    d->AddCircleFilled(ImVec2(c.x, c.y - 0.28f * r), 0.33f * r, col);
    d->PathArcTo(ImVec2(c.x, c.y + 0.77f * r), 0.6f * r, IM_PI, 2 * IM_PI, 24);
    d->PathFillConvex(col);
}

const char* const kHubSections[] = {"Home", "Team", "Staff", "Scouting", "Transactions", "League", "Business"};


struct Section {
    const char* name;
    std::vector<const char*> screens;
};
const std::vector<Section> kSections = {
    {"Home", {"Overview", "Calendar", "To-do", "Recap", "Practice", "Training", "Camp", "Offseason plans", "Preseason plan", "Career"}}, // Overview: the tiled home (style mock-up)
    {"Team", {"Roster", "Depth chart", "Game-day 48", "Game plan", "Injuries", "Reports", "Development", "Locker room"}},
    {"Business", {"Owner", "Finances", "Fans"}}, // Reports: the opponent and practice reports (#14 C5)
    {"Staff", {"Staff chart", "Staff log", "Hiring", "Duties"}},
    {"Scouting", {"Draft room", "Board", "Combine", "Draft results", "College", "Pro", "Shortlists"}},
    {"Transactions", {"Expiring contracts", "Negotiation", "Contract", "Cap", "Free agency", "Waivers", "Undrafted", "Practice squad", "Trades", "Transaction log"}},
    {"League", {"Standings", "Schedule and results", "Futures", "News", "Voices", "Season review", "History", "Following"}},
    {"Data hub", {"Stats", "Advanced"}}, // #14 Part C: Stats (traditional) and Advanced (the catalogue)
};

// ---------------------------------------------------------------- stats (the data hub's Stats area, #14 D2)

double passer_rating(const fsim::StatLine& l)
{
    if (l.pass_att <= 0) return 0;
    const double att = l.pass_att;
    auto c = [](double v) { return std::clamp(v, 0.0, 2.375); };
    const double a = c((l.completions / att - 0.3) * 5), b = c((l.pass_yards / att - 3) * 0.25), t = c(l.pass_td / att * 20), i = c(2.375 - l.ints_thrown / att * 25);
    return (a + b + t + i) / 6 * 100;
}

std::string per(int n, int d) { return d > 0 ? fmt("%.1f", static_cast<double>(n) / d) : "-"; }

// One column of a stat table: its heading and its value from a stat line.
struct StatCol {
    const char* head;
    std::string (*value)(const fsim::StatLine&);
};
// A box-score section: who's in it, how they're ordered, its columns.
struct StatCat {
    const char* name;
    bool (*has)(const fsim::StatLine&);
    int (*key)(const fsim::StatLine&);
    std::vector<StatCol> cols;
};

std::string n_(int v) { return std::to_string(v); }

const std::vector<StatCat>& stat_cats()
{
    static const std::vector<StatCat> cats = {
        {"Passing", [](const fsim::StatLine& l) { return l.pass_att > 0; }, [](const fsim::StatLine& l) { return l.pass_yards; },
         {{"C/ATT", [](const fsim::StatLine& l) { return fmt("%d/%d", l.completions, l.pass_att); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.pass_yards); }},
          {"Y/A", [](const fsim::StatLine& l) { return per(l.pass_yards, l.pass_att); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.pass_td); }},
          {"INT", [](const fsim::StatLine& l) { return n_(l.ints_thrown); }},
          {"SCK", [](const fsim::StatLine& l) { return fmt("%d-%d", l.sacked, l.sack_yards); }},
          {"RTG", [](const fsim::StatLine& l) { return fmt("%.1f", passer_rating(l)); }}}},
        {"Rushing", [](const fsim::StatLine& l) { return l.rush_att > 0; }, [](const fsim::StatLine& l) { return l.rush_yards; },
         {{"CAR", [](const fsim::StatLine& l) { return n_(l.rush_att); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.rush_yards); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.rush_yards, l.rush_att); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.rush_td); }},
          {"FUM", [](const fsim::StatLine& l) { return n_(l.fumbles_lost); }}}},
        {"Receiving", [](const fsim::StatLine& l) { return l.targets > 0 || l.receptions > 0; }, [](const fsim::StatLine& l) { return l.rec_yards; },
         {{"REC", [](const fsim::StatLine& l) { return n_(l.receptions); }},
          {"TGT", [](const fsim::StatLine& l) { return n_(l.targets); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.rec_yards); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.rec_yards, l.receptions); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.rec_td); }}}},
        {"Defence", [](const fsim::StatLine& l) { return l.tackles + l.assists + l.sacks + l.interceptions + l.pass_breakups + l.forced_fumbles + l.pressures > 0; },
         [](const fsim::StatLine& l) { return 2 * l.tackles + l.assists + 6 * l.sacks + 8 * l.interceptions; },
         {{"TKL", [](const fsim::StatLine& l) { return n_(l.tackles); }},
          {"AST", [](const fsim::StatLine& l) { return n_(l.assists); }},
          {"SCK", [](const fsim::StatLine& l) { return n_(l.sacks); }},
          {"PRS", [](const fsim::StatLine& l) { return n_(l.pressures); }},
          {"PD", [](const fsim::StatLine& l) { return n_(l.pass_breakups); }},
          {"INT", [](const fsim::StatLine& l) { return n_(l.interceptions); }},
          {"FF", [](const fsim::StatLine& l) { return n_(l.forced_fumbles); }},
          {"MISS", [](const fsim::StatLine& l) { return n_(l.missed_tackles); }}}},
        {"Kicking", [](const fsim::StatLine& l) { return l.fg_att + l.xp_att > 0; }, [](const fsim::StatLine& l) { return 3 * l.fg_made + l.xp_made; },
         {{"FG", [](const fsim::StatLine& l) { return fmt("%d/%d", l.fg_made, l.fg_att); }},
          {"50+", [](const fsim::StatLine& l) { return fmt("%d/%d", l.fg_made_by[4], l.fg_att_by[4]); }},
          {"LNG", [](const fsim::StatLine& l) { return n_(l.fg_long); }},
          {"XP", [](const fsim::StatLine& l) { return fmt("%d/%d", l.xp_made, l.xp_att); }},
          {"PTS", [](const fsim::StatLine& l) { return n_(3 * l.fg_made + l.xp_made); }}}},
        {"Punting", [](const fsim::StatLine& l) { return l.punts > 0; }, [](const fsim::StatLine& l) { return l.punt_yards; },
         {{"NO", [](const fsim::StatLine& l) { return n_(l.punts); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.punt_yards, l.punts); }},
          {"NET", [](const fsim::StatLine& l) { return per(l.punt_net, l.punts); }},
          {"LNG", [](const fsim::StatLine& l) { return n_(l.punt_long); }},
          {"IN20", [](const fsim::StatLine& l) { return n_(l.punts_in20); }},
          {"TB", [](const fsim::StatLine& l) { return n_(l.punt_touchbacks); }}}},
        {"Returns", [](const fsim::StatLine& l) { return l.kick_ret + l.punt_ret + l.fair_catches > 0; },
         [](const fsim::StatLine& l) { return l.kick_ret_yards + l.punt_ret_yards; },
         {{"KR", [](const fsim::StatLine& l) { return n_(l.kick_ret); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.kick_ret_yards); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.kick_ret_td); }},
          {"PR", [](const fsim::StatLine& l) { return n_(l.punt_ret); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.punt_ret_yards); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.punt_ret_td); }},
          {"FC", [](const fsim::StatLine& l) { return n_(l.fair_catches); }}}},
    };
    return cats;
}

// A league leaders category: its value (x10 for one decimal) and who qualifies (a share of the most of that count).
struct LeaderCat {
    const char* name;
    double (*value)(const fsim::StatLine&);
    int (*volume)(const fsim::StatLine&); // nullptr: everyone with any
    bool decimal = false;
};

const std::vector<LeaderCat>& leader_cats()
{
    static const std::vector<LeaderCat> cats = {
        {"Passing yards", [](const fsim::StatLine& l) { return double(l.pass_yards); }, nullptr},
        {"Passing touchdowns", [](const fsim::StatLine& l) { return double(l.pass_td); }, nullptr},
        {"Passer rating", [](const fsim::StatLine& l) { return passer_rating(l); }, [](const fsim::StatLine& l) { return l.pass_att; }, true},
        {"Rushing yards", [](const fsim::StatLine& l) { return double(l.rush_yards); }, nullptr},
        {"Rushing touchdowns", [](const fsim::StatLine& l) { return double(l.rush_td); }, nullptr},
        {"Yards a carry", [](const fsim::StatLine& l) { return l.rush_att ? double(l.rush_yards) / l.rush_att : 0.0; }, [](const fsim::StatLine& l) { return l.rush_att; }, true},
        {"Receiving yards", [](const fsim::StatLine& l) { return double(l.rec_yards); }, nullptr},
        {"Receptions", [](const fsim::StatLine& l) { return double(l.receptions); }, nullptr},
        {"Receiving touchdowns", [](const fsim::StatLine& l) { return double(l.rec_td); }, nullptr},
        {"Tackles (solo + assists)", [](const fsim::StatLine& l) { return double(l.tackles + l.assists); }, nullptr},
        {"Sacks", [](const fsim::StatLine& l) { return double(l.sacks); }, nullptr},
        {"Interceptions", [](const fsim::StatLine& l) { return double(l.interceptions); }, nullptr},
        {"Passes defended", [](const fsim::StatLine& l) { return double(l.pass_breakups + l.interceptions); }, nullptr},
        {"Field goals made", [](const fsim::StatLine& l) { return double(l.fg_made); }, nullptr},
        {"Net punting average", [](const fsim::StatLine& l) { return l.punts ? double(l.punt_net) / l.punts : 0.0; }, [](const fsim::StatLine& l) { return l.punts; }, true},
        {"Return yards", [](const fsim::StatLine& l) { return double(l.kick_ret_yards + l.punt_ret_yards); }, nullptr},
    };
    return cats;
}

// One row of a stat table: a label (or a player link) and his line.
struct StatRow {
    std::string label, playerId;
    fsim::StatLine line;
};

// ---------------------------------------------------------------- M7 team logos (logo.h draws them; raylib keeps the textures)

namespace {
const Texture2D* logo_texture(const std::string& key, int px)
{
    static std::map<std::string, Texture2D> cache;
    if (key.empty()) return nullptr;
    const std::string k = key + "@" + std::to_string(px);
    auto it = cache.find(k);
    if (it == cache.end()) {
        const LogoImage img = logo_image("", key, px);
        Texture2D t{};
        if (!img.rgba.empty()) {
            Image im{const_cast<std::uint8_t*>(img.rgba.data()), img.size, img.size, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
            t = LoadTextureFromImage(im);
            SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);
        }
        it = cache.emplace(k, t).first;
    }
    return it->second.id ? &it->second : nullptr;
}
// an inline logo (size px square; drawn at twice the size for a sharp edge)
void logo_icon(const std::string& key, float size)
{
    if (const Texture2D* t = logo_texture(key, static_cast<int>(size * 2))) rlImGuiImageSize(t, static_cast<int>(size), static_cast<int>(size));
    else ImGui::Dummy(ImVec2(size, size));
}
void logo_at(ImDrawList* d, const std::string& key, ImVec2 p, float size)
{
    if (const Texture2D* t = logo_texture(key, static_cast<int>(size * 2))) d->AddImage(ImTextureID(t->id), p, ImVec2(p.x + size, p.y + size));
}
} // namespace

// ---------------------------------------------------------------- the app

struct App {
    std::unique_ptr<GameSession> s;
    std::unique_ptr<GameSession> built; // the worker builds the league here; the window takes it when done
    // new league
    int cfg = 0;
    int seed = 2027;
    int teamPick = 0;
    bool building = false;
    fmgmt::ui::PageArgs setupArgs;   // M7 the new-league setup's choices (09-ui-flow 7b)
    AppSettings appSet;              // M7 the App settings (<documents>/Football/settings.json)
    std::string settingsFile;
    std::map<std::string, std::string> inputs; // M7 the pages' text boxes, by page and block
    std::string confirmDelete, renaming, renameText; // the save panel's are-you-sure and rename box
    std::vector<double> strengths; // the team picker's starters' quality (once)
    // navigation
    std::string section = "Home", screen = "Overview";
    std::map<std::string, std::string> lastScreen;
    std::string player;     // a player page is open (over the screen), "" = none
    std::string boxGame;    // a box score is open (over the screen)
    std::string recapView = "Our game";
    // #124 the season in review: the season (0 = the latest), the club the first tab reads ("" = yours), the page cached
    int reviewSeason = 0;
    std::string reviewTeam;
    OJson reviewPage;
    std::string reviewKey;
    std::string playerView = "Ratings";
    bool sidebarOpen = true, detailOpen = false, keepDetail = false; // keepDetail: the screenshot check (popups close when the window isn't focused)
    // the sim runs on a worker; the window shows only a progress line meanwhile (it never reads the World mid-day)
    std::thread worker;
    std::atomic<bool> busy{false}, done{false};
    double stopTime = -10;
    std::string busyLine;
    std::string message;
    // save and load
    bool loading = false;            // the worker is replaying a save into `built`
    std::atomic<int> loadDay{0};     // how far the replay has got
    std::string loadName, loadError, saveName;
    std::vector<std::pair<std::string, SaveInfo>> saves; // (file, what it says), newest first
    double savesListed = -100;
    bool saveOpen = false, keepSaves = false;
    // the game plan screen's edit (sent to the session when a control is let go)
    PlanChoice planEdit;
    bool planEditing = false;
    // the live draft (read once a frame while a draft day is the stop)
    DraftClock clock;
    std::string draftMsg;
    // negotiation
    std::string negPlayer, negResult;
    Offer negOffer;
    bool negLoaded = false;
    std::string faPlayer, faResult; // free-agent bidding: the player in the offer panel
    Offer faOffer;
    bool faLoaded = false;
    // stats (the data hub, player pages)
    int logSeason = 0;
    // the data hub (#14 Part C)
    std::string hubStats = "Leaders", hubAdv = "Player card";
    int hubSeason = 0;               // 0 = the default (C4: last season's while this one fills in)
    bool hubCareer = false;          // leaders: every season added up
    std::string hubTeam, hubPlayer;  // the subject of the team tabs / the player card ("" = yours / the first)
    int hubMetric = 0;               // the leaderboard's metric (catalogue index)
    std::string hubGroup;            // the leaderboard's position group ("" = all)
    bool hubSmall = false, hubMine = false, hubRecGame = false;
    std::string hubTidTeam, hubTidTag;
    char hubTidText[64] = "";
    int hubBoxWeek = -1;             // the box scores tab's week (0 = the playoffs, -1 = the latest)
    int hubPctSeason = -1, hubPctWeek = -2, hubPctDay = -1; // a season's ranking, cached
    long long hubPctPlays = -1;
    AnPercentiles hubPct;
    std::vector<nlohmann::json> hubViews; // saved views (saves/hub-views.cfg)
    bool hubViewsLoaded = false;
    char hubViewName[48] = "";
    bool leadersMine = false, leadersPlayoffs = false;
    // screens' state
    int depthPkg = 0;
    int planWeek = 1;          // the Preseason plan: the week a game is booked in
    bool planHome = true;      // ... at home or away
    std::string depthPick;     // the depth chart: "package/slot/rank" being filled
    bool includeReserve = false, myNewsOnly = false, voicesLeague = false;
    int faGroup = 0, schedWeek = 1, tradeTeam = 1;
    std::set<std::string> giveSel, getSel;
    std::string tradeResult, confirmRelease, voicesMsg;
    bool v2 = true;              // the second layout (F2 switches; --classic starts in the first)
    std::string rosterGroup;     // the roster's group filter ("" = all)
    char rosterSearch[64] = "";
    // #14 C5-C7: the reports, the recap's win probability, search by any stat or metric
    std::string reportView = "Opponent";
    HubFilter faFilter, tradeFilter;
    int tradeFindGroup = 0;
    bool tradeFindOpen = false;
    // #86 the Transaction log's filters: club (0 yours, 1 league-wide, 2+ a team), type, other club (0 any), season, picks
    int txTeam = 0, txType = 0, txOther = 0, txSeason = -1;
    bool txPicks = false;
    // #102 compare: whose staff the chart shows (0 yours, 1+ a team) and the two picked
    int staffTeam = 0;
    std::vector<std::string> cmpSel;
    // #118 search; #101 the team picker on Following
    char searchBuf[96] = "";
    std::string searchFor;
    int followTeamPick = 0;
    // standings cache (computed per day, not per frame)
    int standingsDay = -1;
    std::size_t standingsGames = 0;
    Standings standings;

    World& w() { return s->w(); }
    const std::string& me() { return s->team(); }

    // back / forward (the top bar's arrows): every screen or page shown, in order
    struct NavState {
        std::string section, screen, player, boxGame;
        bool operator==(const NavState&) const = default;
    };
    std::vector<NavState> navHist;
    int navPos = -1;
    void nav_track()
    {
        const NavState cur{section, screen, player, boxGame};
        if (navPos >= 0 && navHist[static_cast<std::size_t>(navPos)] == cur) return;
        navHist.resize(static_cast<std::size_t>(navPos + 1));
        navHist.push_back(cur);
        if (navHist.size() > 200) navHist.erase(navHist.begin());
        navPos = static_cast<int>(navHist.size()) - 1;
    }
    void nav_to(int pos)
    {
        navPos = pos;
        const NavState& n = navHist[static_cast<std::size_t>(pos)];
        section = n.section;
        screen = n.screen;
        player = n.player;
        boxGame = n.boxGame;
    }

    void go(const std::string& sec0, const std::string& scr0)
    {
        std::string sec = sec0, scr = scr0;
        if (v2) { // the second layout: one set of sections (the regrouped outline); a screen opens under its own
            if (scr == "Overview") sec = "Home", scr = "Hub"; // the old tiled home: This week replaces it
            else if (const std::string o = hub_owner(scr); !o.empty()) sec = o;
        }
        section = sec;
        screen = scr;
        lastScreen[sec] = scr;
        player.clear();
        boxGame.clear();
    }

    const Standings& table()
    {
        if (standingsDay != w().today || standingsGames != w().season.results.size()) {
            standings = s->standings_now();
            standingsDay = w().today;
            standingsGames = w().season.results.size();
        }
        return standings;
    }

    std::string abbr(const std::string& team) { return team; }
    std::string tname(const std::string& team) { return w().L.team(team).fullName; }
    std::string record(const std::string& team)
    {
        for (const auto& t : table().teams)
            if (t.teamId == team) return t.t ? fmt("%d-%d-%d", t.w, t.l, t.t) : fmt("%d-%d", t.w, t.l);
        return "0-0";
    }

    void player_link(const std::string& id)
    {
        const Player* p = w().player(id);
        if (!p) { ImGui::TextUnformatted(id.c_str()); return; }
        ImGui::PushID(id.c_str());
        if (ImGui::Selectable(p->name().c_str(), false, ImGuiSelectableFlags_None, ImVec2(0, 0))) {
            player = id;
            playerView = "Ratings";
            boxGame.clear();
        }
        ImGui::PopID();
    }

    void on_stop()
    {
        stopTime = GetTime();
        const Stop& st = s->stop();
        crash_note(date_label(w().today) + ": " + st.label); // M7: the crash log's trail
        if (v2 && (st.kind == StopKind::MondayRecap || st.kind == StopKind::Saturday || st.kind == StopKind::GameDay)) {
            go("Home", "Hub"); // the week: the game, the checklist, the recap line (Rob 2026-12-03)
            return;
        }
        switch (st.kind) {
        case StopKind::MondayRecap: go("Home", "Recap"); recapView = s->last_game() && s->last_game()->week == w().year.week_of(w().today - 1) ? "Our game" : "Scores"; break;
        case StopKind::Saturday: go("Home", "To-do"); break;
        case StopKind::GameDay: go("Team", "Depth chart"); break;
        case StopKind::FreeAgency: go("Transactions", "Free agency"); break;
        case StopKind::Cutdown: go("Team", "Roster"); break;
        case StopKind::TradeDeadline: go("Transactions", "Trades"); break;
        case StopKind::Playoffs:
        case StopKind::SeasonOver: go("League", "Standings"); break;
        case StopKind::Draft: go("Scouting", "Draft room"); break;
        case StopKind::Expiring: go("Transactions", "Expiring contracts"); break;
        case StopKind::PreseasonPlan: go("Home", "Preseason plan"); break;
        case StopKind::DepthChart: go("Team", "Depth chart"); break;
        case StopKind::CheckIn: go("Team", "Game-day 48"); break;
        case StopKind::Career: go("Home", "Career"); break;
        case StopKind::SeasonReview: go("League", "Season review"); reviewSeason = 0; reviewTeam.clear(); break;
        default: go("Home", v2 ? "Hub" : "Calendar"); break;
        }
    }

    // Continue in the second layout: a day at a time with Home on screen, so its week strip walks to the stop
    // (Rob 2026-12-03). Each day is a Continue stopped at the day's end (the window's Stop, which a save replays).
    bool stepping = false;
    double stepNext = 0, stepGap = 0.3;
    int stepFrom = 0;
    void step_day()
    {
        if (!stepping || busy || GetTime() < stepNext) return;
        const int before = w().today;
        w().dailyHooks.push_back({"proto-step", [this](World&) { s->stop_request = true; }});
        const Stop st = s->advance();
        auto& hooks = w().dailyHooks;
        hooks.erase(std::remove_if(hooks.begin(), hooks.end(), [](const auto& h) { return h.first == "proto-step"; }), hooks.end());
        if (st.kind == StopKind::None && w().today > before) {
            stepNext = GetTime() + stepGap;
            return;
        }
        end_steps();
    }
    void end_steps()
    {
        stepping = false;
        const std::string line = fmt("%d day%s: %s to %s", w().today - stepFrom, w().today - stepFrom == 1 ? "" : "s", date_label(stepFrom).c_str(), date_label(w().today).c_str());
        if (s->last_sim.empty()) s->last_sim.push_back(line);
        else s->last_sim.front() = line;
        on_stop();
    }

    void start_continue()
    {
        if (busy || stepping) return;
        if (GetTime() - stopTime < 0.5) return; // a double-click can't skip a stop
        if (v2) {
            stepping = true;
            stepFrom = w().today;
            const int n = std::max(1, s->next_stop().day - w().today);
            stepGap = std::min(0.3, 4.0 / n); // a long way (the offseason) still takes about four seconds
            stepNext = GetTime();
            message.clear();
            go("Home", "Hub");
            return;
        }
        busy = true;
        done = false;
        busyLine = s->next_stop_line();
        message.clear();
        if (worker.joinable()) worker.join();
        worker = std::thread([this] { s->advance(); done = true; });
    }

    // Any session command that sims (a draft pick): on the worker, the window waits like a Continue
    void start_job(const std::string& line, std::function<void()> fn)
    {
        if (busy) return;
        busy = true;
        done = false;
        busyLine = line;
        message.clear();
        draftMsg.clear();
        if (worker.joinable()) worker.join();
        worker = std::thread([this, fn] {
            fn();
            done = true;
        });
    }

    bool has_draft_today() { return s->stop().kind == StopKind::Draft && s->stop().day == w().today; }

    void poll_worker()
    {
        if (busy && done) {
            worker.join();
            busy = false;
            on_stop();
        }
    }

    // ------------------------------------------------------------ save and load
    static std::string saves_dir()
    {
        const std::string d = std::string(GetApplicationDirectory()) + "saves";
        std::error_code ec;
        std::filesystem::create_directories(d, ec);
        return d;
    }

    void list_saves()
    {
        if (GetTime() - savesListed < 2.0) return; // the folder is read at most every 2 s
        savesListed = GetTime();
        saves.clear();
        std::vector<std::pair<std::filesystem::file_time_type, std::string>> files;
        std::error_code ec;
        for (const auto& e : std::filesystem::directory_iterator(saves_dir(), ec))
            if (e.is_regular_file() && e.path().extension() == ".json") files.push_back({e.last_write_time(), e.path().string()});
        std::sort(files.begin(), files.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (const auto& [t, f] : files) saves.push_back({f, GameSession::peek(f)});
    }

    std::string default_save_name()
    {
        std::string n = w().L.team(me()).fullName + " " + date_label(w().today);
        for (char& c : n)
            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') c = ' ';
        return n;
    }

    void save_as(const std::string& name)
    {
        std::string clean;
        for (char c : name)
            if (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '-' || c == '_') clean += c;
        if (clean.empty()) clean = "save";
        const std::string path = saves_dir() + "/" + clean + ".json";
        const std::string err = s->save(path);
        message = err.empty() ? "Saved: " + clean + " (" + date_label(w().today) + ")" : "Save failed: " + err;
        savesListed = -100;
    }

    void start_load(const std::string& path, const SaveInfo& info)
    {
        if (busy) return;
        if (worker.joinable()) worker.join();
        busy = true;
        done = false;
        loading = true;
        loadError.clear();
        loadName = info.team + ", " + info.date;
        loadDay = 0;
        busyLine = "Loading " + loadName;
        worker = std::thread([this, path] {
            std::string err;
            built = GameSession::load(path, err, DataDir(), &loadDay);
            loadError = err;
            done = true;
        });
    }

    void finish_load()
    {
        worker.join();
        busy = false;
        loading = false;
        building = false;
        if (built) {
            s = std::move(built);
            standingsDay = -1;
            strengths.clear();
            giveSel.clear();
            getSel.clear();
            tradeResult.clear();
            confirmRelease.clear();
            planEditing = false;
            on_stop();
            message = "Loaded: " + loadName;
        } else {
            message = "Load failed: " + loadError;
        }
    }

    void save_load_panel(bool canSave); // the save / load list (new-league screen and the top bar's popup)

    // ------------------------------------------------------------ frame
    void frame();
    void new_league();
    void top_bar();
    void sidebar();
    void main_area();
    void context();
    // screens
    void calendar();
    void todo();
    void recap();
    void roster();
    void depth();
    void preseason_plan();
    // the screens built after this prototype's own (the UI port, 2026-12-10): management's pages (screen_pages.h),
    // drawn as they come so the prototype shows what Unreal shows
    std::map<std::string, fmgmt::ui::PageArgs> pageArgs; // each page's own settings ("Team/Game-day 48" -> sit=...)
    void page_screen(const std::string& sec, const std::string& scr, const fmgmt::ui::Page* pre = nullptr);
    void start_setup(); // M7: build the league the setup chose
    void page_action(const std::string& sec, const std::string& scr, const std::string& action);
    void game_plan();
    void draft_room();
    void expiring_screen();
    void stat_table(const char* id, const StatCat& c, std::vector<StatRow> rows, bool sortByKey, std::size_t maxRows);
    void box_players(const SimBoxScore& b);
    std::vector<int> stat_seasons() const;
    void season_combo(const char* label, int& season);
    void player_stats(const Player& p, bool gameLog);
    void leaders_screen();
    void team_stats_screen();
    int hub_season();
    const AnPercentiles& hub_pct(int season);
    void hub_season_bar(bool careerOption);
    void hub_views_bar();
    void hub_tabs(const std::vector<const char*>& tabs, std::string& cur);
    bool team_combo(const char* label, std::string& team);
    void dh_stats();
    void dh_advanced();
    void dh_splits();
    void dh_game_logs();
    void dh_records();
    void dh_box_scores();
    void dh_card_block(const char* title, const std::vector<std::pair<std::size_t, std::string>>& rows, const AnPercentiles& P, double warRange);
    void dh_player_card(const std::string& id, int season);
    void dh_player_cards();
    void dh_team_dashboard();
    void dh_leaderboards();
    void dh_tidbits();
    void overview();
    void player_header(const Player& p);
    void roster_table();
    // the second layout (style mock-up): top navigation, no side panes
    void top_bar2();
    void subnav2();
    void main_area2();
    void ticker2();
    void dispatch();
    void pill_sheet();
    void home2(bool rundown = false);
    // the landing pages (style mock-up, the regrouped outline): --screen "<Section>/Hub"
    void hub();
    void hub_top(const char* blurb, const std::vector<HubKpi>& kpis, const std::vector<HubTodo>& todos);
    std::vector<HubTodo> hub_todos(const std::string& sec);
    void hub_top(const fmgmt::ui::SectionTop& top);
    void hub_player(const Player& p, const std::string& right, ImVec4 rc = look::muted);
    void hub_line(const fmgmt::ui::PlayerLine& p);
    void hub_team();
    void hub_staff();
    void hub_scouting();
    void hub_transactions();
    void hub_league();
    void hub_business();
    void home_rundown(float wdt, float h);
    void home_week();
    void foot(const char* label, float h, std::function<void()> fn);
    void tile_close();
    bool row_link(const char* id, float h);
    std::function<void()> tileGo; // the tile being drawn opens this (foot sets it, tile_close runs it on a click)
    bool tileClicked = false;
    void roster2();
    void player_side(const Player& p);
    void player_strip(const Player& p, bool directorTile);
    void player_body(const Player& p);
    void director_callout(const Player& p);
    void reports_screen();
    void recap_wp();
    void director_note(bool brief = false);
    bool stat_filter(const char* id, HubFilter& f);
    void stat_cell(const HubFilter& f, int season, const AnPercentiles& P, const std::string& playerId);
    void player_tidbit_lines(const std::string& playerId, std::size_t most);
    void negotiation();
    void injuries();
    void staff_chart();
    void staff_log();
    void draft_results();
    void free_agency();
    void trades();
    void transaction_log();
    void standings_screen(bool compact = false);
    void schedule();
    void futures_screen();
    void news();
    void voices();
    void season_review_screen();
    void following_screen();
    void follow_bell(const std::string& id);
    void player_page();
    void box_score(const std::string& gameId);
    void stop_banner();
};

// ---------------------------------------------------------------- new league

void App::new_league()
{
    static const char* cfgs[] = {"default-32", "stage4-8"};
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::Begin("##new", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::SetCursorPos(ImVec2(60, 50));
    ImGui::BeginGroup();
    ImGui::TextColored(kGold, "FOOTBALL SIM - UI prototype");
    ImGui::TextColored(kDim, "A season through a window: the weekly flow, its stops, and every game played by the sim (fast mode).");
    ImGui::Dummy(ImVec2(0, 12));
    if (!s) {
        ImGui::SeparatorText("New league");
        (void)cfgs;
        if (building) ImGui::TextColored(kGold, "Building the league (players, staff, contracts, the draft class)...");
        else {
            // M7: the setup steps (09-ui-flow 7b), management's page; its choices lock when the save starts
            ImGui::BeginChild("##setup", ImVec2(1100, 520));
            if (!setupArgs.count("hints")) setupArgs["hints"] = appSet.hintsForNewSaves ? "on" : "off";
            const fmgmt::ui::Page sp = fmgmt::ui::setup_page(setupArgs, "", {"default-32", "stage4-8"});
            page_screen("Setup", setupArgs.count("step") ? setupArgs["step"] : "You", &sp);
            ImGui::EndChild();
        }
        ImGui::Dummy(ImVec2(0, 16));
        ImGui::SeparatorText("Or load a save");
        if (loading) ImGui::TextColored(kGold, "Loading %s: replaying the league, now at %s...", loadName.c_str(), date_label(loadDay.load()).c_str());
        else {
            if (!message.empty()) ImGui::TextColored(kRed, "%s", message.c_str());
            ImGui::BeginDisabled(building);
            save_load_panel(false);
            ImGui::EndDisabled();
        }
    } else {
        ImGui::SeparatorText("Pick your team");
        ImGui::TextColored(kDim, "Every other team stays AI. Anything the prototype doesn't hand you, your staff handle (and log).");
        if (ImGui::BeginTable("teams", 4, kTable, ImVec2(900, 520))) {
            ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 300);
            ImGui::TableSetupColumn("Division", ImGuiTableColumnFlags_WidthFixed, 220);
            ImGui::TableSetupColumn("Starters' quality", ImGuiTableColumnFlags_WidthFixed, 140);
            ImGui::TableSetupColumn("Cap room", ImGuiTableColumnFlags_WidthFixed, 120);
            ImGui::TableHeadersRow();
            int i = 0;
            for (const auto& t : w().L.teams) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                logo_icon(logo_key(t.logo, t.primary, t.secondary), 20);
                ImGui::SameLine();
                if (ImGui::Selectable(t.fullName.c_str(), teamPick == i, ImGuiSelectableFlags_SpanAllColumns)) teamPick = i;
                ImGui::TableNextColumn();
                std::string div = t.divisionId;
                for (const auto& d : w().L.divisions)
                    if (d.id == t.divisionId) div = d.name;
                ImGui::TextUnformatted(div.c_str());
                ImGui::TableNextColumn();
                if (strengths.size() < w().L.teams.size())
                    for (const auto& x : w().L.teams) strengths.push_back(chart_strength(w(), x.id));
                ImGui::Text("%.1f", strengths[static_cast<std::size_t>(i)]);
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(money(cap_room(w(), t.id, cap_season(w()))).c_str());
                ++i;
            }
            ImGui::EndTable();
        }
        if (ImGui::Button("Start with this team", ImVec2(260, 34))) {
            s->choose_team(w().L.teams[static_cast<std::size_t>(teamPick)].id);
            building = false;
            go("Home", "Calendar");
        }
    }
    ImGui::EndGroup();
    ImGui::End();
}

// M7: the setup's choices become the session's options (they lock when the save starts)
void App::start_setup()
{
    const fmgmt::ui::SetupChoice c = fmgmt::ui::setup_choice(setupArgs, appSet.hintsForNewSaves);
    if (c.start == "just_hired") { // the prototype always opens with a team; the game window has the out-of-work start
        message = "The just-hired start plays in the game window; the prototype starts with a team you pick.";
        setupArgs["start"] = "";
    }
    building = true;
    busy = true;
    done = false;
    worker = std::thread([this, c] {
        SessionOptions o;
        o.config = c.config;
        o.seed = c.seed;
        o.rules = c.rules;
        o.leaguePreset = c.leaguePreset;
        o.difficulty = c.difficulty;
        o.hints = c.hints;
        o.name = c.name;
        built = std::make_unique<GameSession>(o);
        done = true;
    });
}

// ---------------------------------------------------------------- the frame

void App::save_load_panel(bool canSave)
{
    list_saves();
    if (canSave) {
        ImGui::TextColored(kGold, "Save");
        ImGui::SetNextItemWidth(520);
        char buf[128];
        std::snprintf(buf, sizeof buf, "%s", saveName.c_str());
        if (ImGui::InputText("##savename", buf, sizeof buf)) saveName = buf;
        ImGui::SameLine();
        bool exists = false;
        for (const auto& [f, i] : saves) exists = exists || std::filesystem::path(f).stem().string() == saveName;
        if (ImGui::Button(exists ? "Overwrite" : "Save", ImVec2(120, 0))) {
            save_as(saveName);
            ImGui::CloseCurrentPopup();
        }
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 840);
        ImGui::TextUnformatted("A save keeps the league's seed and every command since; loading replays them (about as long as simming those days took).");
        ImGui::PopTextWrapPos();
        ImGui::PopStyleColor();
        ImGui::Dummy(ImVec2(0, 6));
        ImGui::TextColored(kGold, "Load");
    }
    if (saves.empty()) {
        ImGui::TextColored(kDim, "No saves yet (they go in %s).", saves_dir().c_str());
        return;
    }
    if (!confirmDelete.empty()) {
        ImGui::TextColored(kRed, "Are you sure? Deleting %s can't be undone.", std::filesystem::path(confirmDelete).stem().string().c_str());
        if (ImGui::Button("Delete it")) {
            const std::string why = fmgmt::ui::save_delete(confirmDelete);
            message = why.empty() ? "Deleted " + std::filesystem::path(confirmDelete).stem().string() : why;
            confirmDelete.clear();
            savesListed = -100;
        }
        ImGui::SameLine();
        if (ImGui::Button("Keep it")) confirmDelete.clear();
    }
    if (!renaming.empty()) {
        char buf[128];
        std::snprintf(buf, sizeof buf, "%s", renameText.c_str());
        ImGui::SetNextItemWidth(400);
        if (ImGui::InputText("New name##rename", buf, sizeof buf)) renameText = buf;
        ImGui::SameLine();
        if (ImGui::Button("Rename it")) {
            const std::string why = fmgmt::ui::save_rename(renaming, renameText);
            message = why.empty() ? "Renamed to " + renameText : why;
            if (why.empty()) renaming.clear();
            savesListed = -100;
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel##rename")) renaming.clear();
    }
    if (ImGui::BeginTable("saves", 5, kTable, ImVec2(860, std::min(40.f + 30.f * saves.size(), 360.f)))) {
        ImGui::TableSetupColumn("Save", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 210);
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("League", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 190);
        ImGui::TableHeadersRow();
        for (const auto& [f, i] : saves) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(std::filesystem::path(f).stem().string().c_str());
            ImGui::TableNextColumn();
            if (!i.ok) {
                ImGui::TextColored(kRed, "not a readable save");
                continue;
            }
            ImGui::TextUnformatted(i.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(i.date.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(i.config.c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(f.c_str());
            if (ImGui::SmallButton("Load")) {
                start_load(f, i);
                if (canSave) ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine(); // M7 (7c): rename, and delete after an are-you-sure
            if (ImGui::SmallButton("Rename")) {
                renaming = f;
                renameText = std::filesystem::path(f).stem().string();
                confirmDelete.clear();
            }
            ImGui::SameLine();
            if (ImGui::SmallButton("Delete")) {
                confirmDelete = f;
                renaming.clear();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void App::top_bar()
{
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 52));
    ImGui::Begin("##top", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (busy) {
        if (loading) {
            ImGui::TextColored(kGold, "Loading %s...", loadName.c_str());
            ImGui::SameLine();
            ImGui::TextColored(kDim, "replaying the league, now at %s", date_label(loadDay.load()).c_str());
            ImGui::End();
            return;
        }
        ImGui::TextColored(kGold, "Simulating...");
        ImGui::SameLine();
        ImGui::TextColored(kDim, "%s", busyLine.c_str());
        ImGui::SameLine(ImGui::GetIO().DisplaySize.x - 110);
        if (ImGui::Button("Stop", ImVec2(96, 32))) s->stop_request = true;
        ImGui::End();
        return;
    }
    ImGui::AlignTextToFramePadding();
    std::string part = w().part();
    if (!part.empty()) part[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(part[0])));
    ImGui::Text("%s  ·  %s  ·  %s", date_label(w().today).c_str(), part.c_str(), tname(me()).c_str());
    ImGui::SameLine();
    ImGui::TextColored(kDim, "(%s)", record(me()).c_str());
    // the next-stop box, then Continue in the corner
    const float boxW = 640;
    ImGui::SameLine(ImGui::GetIO().DisplaySize.x - boxW - 140 - 130);
    if (ImGui::Button("Save / Load", ImVec2(120, 32)) || saveOpen) {
        ImGui::OpenPopup("##saveload");
        if (!saveOpen || saveName.empty()) saveName = default_save_name();
        saveOpen = keepSaves; // the screenshot check keeps it open
        savesListed = -100;
    }
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - 900, 54));
    ImGui::SetNextWindowSize(ImVec2(880, 0));
    if (ImGui::BeginPopup("##saveload")) {
        save_load_panel(true);
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    const Stop nx = s->next_stop();
    if (nx.hard) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.20f, 0.18f, 1));
    if (ImGui::Button(s->next_stop_line().c_str(), ImVec2(boxW, 32)) || detailOpen || keepDetail) {
        ImGui::OpenPopup("##nextdetail");
        detailOpen = false;
    }
    if (nx.hard) ImGui::PopStyleColor();
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - boxW - 140, 54));
    ImGui::SetNextWindowSize(ImVec2(boxW, 0));
    if (ImGui::BeginPopup("##nextdetail")) {
        ImGui::TextColored(kGold, "What will be simmed");
        for (const auto& l : s->next_stop_detail()) {
            ImGui::Bullet();
            ImGui::TextWrapped("%s", l.c_str());
        }
        if (nx.hard) ImGui::TextColored(kRed, "A major event: Continue always stops there.");
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, look::accent);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, mix(look::accent, ImVec4(1, 1, 1, 1), 0.15f));
    push_font(look::semi, 0);
    if (clock.live) {
        if (ImGui::Button(clock.yours ? "Staff pick" : "Next pick", ImVec2(120, 32))) start_job("The next pick", [this] { s->draft_next(); });
    } else if (ImGui::Button("Continue  " ICON_FA_FORWARD, ImVec2(120, 32))) start_continue();
    pop_font();
    ImGui::PopStyleColor(2);
    ImGui::End();
}

void App::sidebar()
{
    const float top = 52, width = sidebarOpen ? 200.f : 56.f;
    ImGui::SetNextWindowPos(ImVec2(0, top));
    ImGui::SetNextWindowSize(ImVec2(width, ImGui::GetIO().DisplaySize.y - top));
    ImGui::Begin("##side", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (ImGui::SmallButton(sidebarOpen ? "<" : ">")) sidebarOpen = !sidebarOpen;
    ImGui::Separator();
    const int n = s->open_todos();
    if (n) ImGui::PushStyleColor(ImGuiCol_Text, kRed);
    if (ImGui::Selectable(sidebarOpen ? fmt("To-do (%d)", n).c_str() : fmt("!%d", n).c_str(), section == "Home" && screen == "To-do")) go("Home", "To-do");
    if (n) ImGui::PopStyleColor();
    ImGui::Separator();
    for (const auto& sec : kSections) {
        const bool cur = section == sec.name;
        std::string label = sidebarOpen ? std::string(sec.name) : std::string(sec.name).substr(0, 2);
        if (ImGui::Selectable(label.c_str(), cur)) {
            auto it = lastScreen.find(sec.name);
            go(sec.name, it != lastScreen.end() ? it->second : sec.screens.front());
        }
        if (cur && sidebarOpen)
            for (const char* scr : sec.screens) {
                ImGui::Indent(14);
                if (ImGui::Selectable(scr, screen == scr && player.empty() && boxGame.empty())) go(sec.name, scr);
                ImGui::Unindent(14);
            }
    }
    ImGui::Separator();
    ImGui::TextColored(kDim, sidebarOpen ? "Business: off" : "");
    ImGui::End();
}

void App::stop_banner()
{
    const Stop& st = s->stop();
    if (st.kind == StopKind::None && st.label.empty()) return;
    ImGui::PushStyleColor(ImGuiCol_ChildBg, v2 ? (st.hard ? mix(look::tile, look::bad, 0.18f) : look::tile) : (st.hard ? ImVec4(0.30f, 0.14f, 0.12f, 1) : ImVec4(0.14f, 0.20f, 0.28f, 1)));
    if (v2) ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18, 8));
    ImGui::BeginChild("##stop", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | (v2 ? ImGuiChildFlags_AlwaysUseWindowPadding : 0));
    if (v2) {
        const ImVec2 o = ImGui::GetWindowPos(), z = ImGui::GetWindowSize();
        ImGui::GetWindowDrawList()->AddRectFilled(o, ImVec2(o.x + 4, o.y + z.y), u32(st.hard ? look::bad : look::accent), 6, ImDrawFlags_RoundCornersLeft);
    }
    if (stepping) { // Continue, a day at a time: where it's going, not the day's "stopped"
        const Stop nx = s->next_stop();
        std::string to = nx.label;
        ImGui::TextColored(look::accentSoft, "Continuing to %s", to.c_str());
        ImGui::TextColored(look::muted, "%d day%s gone, %d to go  ·  Stop holds it here", w().today - stepFrom, w().today - stepFrom == 1 ? "" : "s", std::max(0, nx.day - w().today));
        ImGui::EndChild();
        if (v2) ImGui::PopStyleVar();
        ImGui::PopStyleColor();
        if (v2) ImGui::Dummy(ImVec2(0, 4));
        return;
    }
    ImGui::TextColored(v2 ? look::accentSoft : kGold, "%s", st.label.c_str());
    switch (st.kind) {
    case StopKind::GameDay: ImGui::TextWrapped("Game day. Check the depth chart; Continue plays the game (the sim, fast mode) and stops at Monday's recap."); break;
    case StopKind::MondayRecap: ImGui::TextWrapped("The week's recap: your game, the scores, the standings and the league's news."); break;
    case StopKind::Saturday: ImGui::TextWrapped("The day before the game: decisions are waiting on your to-do list."); break;
    case StopKind::FreeAgency:
        ImGui::TextWrapped("%s", st.hard ? "Free agency opens today. Make offers from Free agency: they go into opening day's hours against every other team's. "
                                           "Your staff bid for anyone you leave to them."
                                         : "Free agency goes on: players decide at the end of each day. Raise, hold or pull your offers.");
        break;
    case StopKind::Expiring: ImGui::TextWrapped("Expiring contracts: decide re-sign, tag, tender or let walk for each player whose contract ends. Continue and your staff take their own word for the rest."); break;
    case StopKind::Draft: ImGui::TextWrapped("The draft is on: Next pick makes one pick at a time, Draft picks a player when you're on the clock, and Finish today lets every team (yours by your staff) make the rest of today's picks."); break;
    case StopKind::Cutdown: ImGui::TextWrapped("Cut-down to 53 today. Release anyone yourself from the Roster first; your staff cut the rest."); break;
    case StopKind::TradeDeadline: ImGui::TextWrapped("Trade deadline day: the last day for trades this season (Transactions > Trades)."); break;
    case StopKind::Playoffs: ImGui::TextWrapped("The playoffs: Continue plays every round (management plays them in one day)."); break;
    case StopKind::SeasonOver: ImGui::TextWrapped("The season is over: the bracket and the final standings. Continue goes into the offseason."); break;
    case StopKind::PreseasonPlan: ImGui::TextWrapped("The Preseason plan: book your joint practices and preseason games with any club; Continue and the head coaches book the rest."); break;
    case StopKind::DepthChart: ImGui::TextWrapped("Continue is held: your depth chart has empty starting spots. Fill them, or hand the chart to the head coach."); break;
    case StopKind::CheckIn: ImGui::TextWrapped("Game-day check-in: the doctor's report is in. Set your 48 for today's game (Team > Game-day 48), or take the staff's."); break;
    case StopKind::Career: ImGui::TextWrapped("Your career: openings, interviews and offers wait for you (Home > Career)."); break;
    case StopKind::SeasonReview: ImGui::TextWrapped("The season in review: flip through the tabs, your team first (the picker reads any club's season). The almanac keeps it (League > Season review)."); break;
    case StopKind::Start: ImGui::TextWrapped("Your league is ready. Continue sims to the next stop; your staff handle what the prototype doesn't hand you."); break;
    default: break;
    }
    for (const auto& l : s->last_sim) ImGui::TextColored(v2 ? look::muted : kDim, "%s", l.c_str());
    ImGui::EndChild();
    if (v2) {
        ImGui::PopStyleVar();
        ImGui::Dummy(ImVec2(0, 2));
    }
    ImGui::PopStyleColor();
}

void App::main_area()
{
    const float top = 52, left = sidebarOpen ? 200.f : 56.f;
    const float width = (ImGui::GetIO().DisplaySize.x - left) * 0.72f;
    ImGui::SetNextWindowPos(ImVec2(left, top));
    ImGui::SetNextWindowSize(ImVec2(width, ImGui::GetIO().DisplaySize.y - top));
    ImGui::Begin("##main", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (busy && loading) {
        ImGui::TextColored(kGold, "Loading a save...");
        ImGui::TextColored(kDim, "The league is replayed from its seed with every command you gave; the window comes back when it's there.");
        ImGui::End();
        return;
    }
    if (busy) {
        ImGui::TextColored(kGold, "Simulating to the next stop...");
        ImGui::TextColored(kDim, "The window comes back at the stop (Stop returns control at the end of the day).");
        ImGui::End();
        return;
    }
    // the screen row (underlined tabs)
    for (const auto& sec : kSections) {
        if (section != sec.name) continue;
        std::string cur = screen;
        if (tabs(sec.screens, cur)) go(section, cur);
    }
    if (!message.empty()) {
        ImGui::TextColored(kGold, "%s", message.c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("x")) message.clear();
    }
    if (!player.empty()) {
        if (ImGui::SmallButton(("< " + screen).c_str())) player.clear();
        else player_page();
    } else if (!boxGame.empty()) {
        if (ImGui::SmallButton(("< " + screen).c_str())) boxGame.clear();
        else box_score(boxGame);
    } else dispatch();
    ImGui::End();
}

// ---------------------------------------------------------------- management's pages (screen_pages.h)

namespace {
ImVec4 tone_colour(fmgmt::ui::Tone t)
{
    using fmgmt::ui::Tone;
    switch (t) {
    case Tone::Muted: return look::muted;
    case Tone::Good: return look::good;
    case Tone::Warn: return look::warn;
    case Tone::Bad: return look::bad;
    case Tone::Accent: return look::accentSoft;
    default: return look::text;
    }
}
void page_span(const fmgmt::ui::Span& sp, bool wrap = true)
{
    if (sp.bold) push_font(look::semi, 0);
    ImGui::PushStyleColor(ImGuiCol_Text, tone_colour(sp.tone));
    if (wrap) ImGui::TextWrapped("%s", sp.text.c_str());
    else ImGui::TextUnformatted(sp.text.c_str());
    ImGui::PopStyleColor();
    if (sp.bold) pop_font();
}
void page_caps(std::string t)
{
    for (auto& c : t) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    push_font(look::semi, 12);
    ImGui::TextColored(look::muted, "%s", t.c_str());
    pop_font();
}
} // namespace

void App::page_action(const std::string& sec, const std::string& scr, const std::string& action)
{
    const std::string key = sec + "/" + scr;
    auto set_args = [](fmgmt::ui::PageArgs& a, const std::string& list) {
        std::string cur;
        auto flush = [&] {
            if (const auto eq = cur.find('='); eq != std::string::npos) a[cur.substr(0, eq)] = cur.substr(eq + 1);
            cur.clear();
        };
        for (char c : list) {
            if (c == ';') flush();
            else cur += c;
        }
        flush();
    };
    if (action.rfind("go:", 0) == 0) { // "go:Section/Screen[?k=v;k=v]"
        std::string rest = action.substr(3), q;
        if (const auto at = rest.find('?'); at != std::string::npos) q = rest.substr(at + 1), rest = rest.substr(0, at);
        const auto slash = rest.find('/');
        const std::string s2 = rest.substr(0, slash), c2 = slash == std::string::npos ? "" : rest.substr(slash + 1);
        if (!q.empty()) set_args(pageArgs[s2 + "/" + c2], q);
        go(s2 == "People" ? section : s2, c2);
        return;
    }
    if (sec == "Setup") { // M7 the new-league setup: its args are the choices
        if (action.rfind("arg:", 0) == 0) set_args(setupArgs, action.substr(4));
        else if (action == "setup\tstart") start_setup();
        return;
    }
    if (action.rfind("arg:", 0) == 0) {
        set_args(pageArgs[key], action.substr(4));
        return;
    }
    if (action.rfind("app\t", 0) == 0) { // M7 an App setting, kept in the settings file
        const std::string rest = action.substr(4);
        const auto t = rest.find('\t');
        std::string why = apply_app_setting(appSet, rest.substr(0, t), t == std::string::npos ? "" : rest.substr(t + 1));
        if (why.empty() && !settingsFile.empty()) why = save_app_settings(settingsFile, appSet);
        ImGui::GetIO().FontGlobalScale = appSet.uiScale / 100.0f;
        message = why.empty() ? "Settings saved" : why;
        return;
    }
    const std::string said = fmgmt::ui::page_act(*s, sec, scr, action);
    if (!said.empty()) message = said;
}

void App::page_screen(const std::string& sec, const std::string& scr, const fmgmt::ui::Page* pre)
{
    using namespace fmgmt::ui;
    Page p;
    if (pre) p = *pre;
    else if (sec == "Settings") { // M7: the App tab reads this window's settings
        p = settings_page(s.get(), appSet, scr, pageArgs[sec + "/" + scr]);
        p.popups = staff_popups(*s);
    } else p = page(*s, sec, scr, pageArgs[sec + "/" + scr]);
    std::string pending; // run after drawing (a command changes the session)
    auto button = [&](const Button& b, int k) {
        ImGui::PushID(k);
        ImGui::BeginDisabled(!b.enabled);
        if (b.primary) ImGui::PushStyleColor(ImGuiCol_Button, look::accent);
        else if (b.on) ImGui::PushStyleColor(ImGuiCol_Button, look::accentDeep);
        const bool hit = ImGui::Button(b.label.c_str());
        if (b.primary || b.on) ImGui::PopStyleColor();
        ImGui::EndDisabled();
        ImGui::PopID();
        if (hit) pending = b.action;
    };
    if (!p.banner.empty()) {
        page_span({p.banner, p.bannerTone, true});
        for (const auto& sp : p.bannerText) page_span(sp);
        ImGui::Separator();
    }
    if (!p.popups.empty()) { // the staff pop-up (Rob 2026-12-12): first on the page until answered
        const fmgmt::ui::Popup& u = p.popups.front();
        if (u.kind == "hint") page_span({"First-season guidance", Tone::Accent, true}); // M7: never a wall
        else page_span({u.wall ? "Your staff would act (Continue holds until it's settled)" : "Your staff would act", u.wall ? Tone::Bad : Tone::Accent, true});
        page_span({u.title, Tone::Plain, true});
        for (const auto& sp : u.lines) page_span(sp);
        for (std::size_t k = 0; k < u.buttons.size(); ++k) {
            if (k) ImGui::SameLine();
            button(u.buttons[k], 9000 + static_cast<int>(k));
        }
        if (u.more > 0) page_span({std::to_string(u.more) + " more waiting after this one", Tone::Muted});
        ImGui::Separator();
    }
    auto draw_block = [&](const Block& b, int bi) {
        ImGui::PushID(bi);
        if (!b.title.empty()) {
            ImGui::Spacing();
            page_caps(b.title);
        }
        switch (b.kind) {
        case Block::Kind::Text:
            for (const auto& sp : b.text) page_span(sp);
            break;
        case Block::Kind::Buttons:
            for (std::size_t i = 0; i < b.buttons.size(); ++i) {
                if (i) ImGui::SameLine();
                button(b.buttons[i], static_cast<int>(i));
            }
            break;
        case Block::Kind::Kpis:
            for (std::size_t i = 0; i < b.kpis.size(); ++i) {
                if (i) ImGui::SameLine(0, 28);
                ImGui::BeginGroup();
                page_caps(b.kpis[i].label);
                push_font(look::bold, 22);
                ImGui::TextColored(tone_colour(b.kpis[i].tone), "%s", b.kpis[i].value.c_str());
                pop_font();
                ImGui::TextColored(look::muted, "%s", b.kpis[i].note.c_str());
                ImGui::EndGroup();
            }
            break;
        case Block::Kind::Table: {
            if (b.rows.empty()) {
                if (!b.empty.empty()) ImGui::TextColored(look::muted, "%s", b.empty.c_str());
                break;
            }
            const int nc = static_cast<int>(std::max<std::size_t>(1, b.cols.size()));
            if (ImGui::BeginTable("##t", nc, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_SizingFixedFit)) {
                for (const auto& c : b.cols) ImGui::TableSetupColumn(c.title.c_str(), c.width > 0 ? ImGuiTableColumnFlags_WidthFixed : ImGuiTableColumnFlags_WidthStretch, c.width);
                if (b.header) ImGui::TableHeadersRow();
                for (std::size_t r = 0; r < b.rows.size(); ++r) {
                    ImGui::TableNextRow();
                    ImGui::PushID(static_cast<int>(r));
                    for (std::size_t c = 0; c < b.rows[r].size() && static_cast<int>(c) < nc; ++c) {
                        ImGui::TableSetColumnIndex(static_cast<int>(c));
                        ImGui::PushID(static_cast<int>(c));
                        const Cell& x = b.rows[r][c];
                        if (x.dim) ImGui::PushStyleVar(ImGuiStyleVar_Alpha, 0.5f);
                        if (!x.logo.empty()) { // M7 the team's logo
                            logo_icon(x.logo, b.rowHeight >= 36 ? 36.f : 18.f);
                            if (!x.lines.empty()) ImGui::SameLine();
                        }
                        if (x.rating > 0) {
                            rating_pill(x.rating);
                            if (!x.lines.empty() || !x.group.empty()) ImGui::SameLine();
                        }
                        if (!x.group.empty()) {
                            chip(x.group.c_str(), group_colour(x.group), ImVec4(1, 1, 1, 1), 36);
                            ImGui::SameLine();
                        }
                        const bool body = !x.lines.empty() || x.bar >= 0; // a button-only cell: no empty group (it would push the button a line down)
                        if (body) ImGui::BeginGroup();
                        for (std::size_t li = 0; li < x.lines.size(); ++li) {
                            if (li == 0 && !x.action.empty()) {
                                ImGui::PushStyleColor(ImGuiCol_Text, look::accentSoft);
                                if (ImGui::Selectable(x.lines[0].text.c_str(), false, 0, ImVec2(0, 0))) pending = x.action;
                                ImGui::PopStyleColor();
                            } else {
                                page_span(x.lines[li], false);
                            }
                        }
                        if (x.bar >= 0) ImGui::ProgressBar(static_cast<float>(x.bar), ImVec2(-1, 4), "");
                        if (body) ImGui::EndGroup();
                        for (std::size_t k = 0; k < x.buttons.size(); ++k) {
                            if (k || body || x.rating > 0) ImGui::SameLine();
                            button(x.buttons[k], static_cast<int>(k));
                        }
                        if (x.dim) ImGui::PopStyleVar();
                        ImGui::PopID();
                    }
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
            break;
        }
        case Block::Kind::Chart: break;
        case Block::Kind::Input: { // M7: a text box; a button whose action ends in '=' or a tab takes the text
            for (const auto& sp : b.text) page_span(sp);
            const std::string ik = sec + "/" + scr + "#" + std::to_string(bi) + b.title;
            if (!inputs.count(ik)) inputs[ik] = b.input;
            char buf[256];
            std::snprintf(buf, sizeof buf, "%s", inputs[ik].c_str());
            ImGui::SetNextItemWidth(420);
            if (ImGui::InputText("##in", buf, sizeof buf)) inputs[ik] = buf;
            for (std::size_t i = 0; i < b.buttons.size(); ++i) {
                ImGui::SameLine();
                const std::string before = pending;
                button(b.buttons[i], static_cast<int>(i));
                if (pending != before && !pending.empty() && (pending.back() == '=' || pending.back() == '\t')) {
                    pending += inputs[ik];
                    inputs.erase(ik);
                }
            }
            break;
        }
        }
        ImGui::PopID();
    };
    if (p.side > 0) {
        const float W = ImGui::GetContentRegionAvail().x;
        ImGui::BeginChild("##main", ImVec2(W * (1 - p.side) - 8, 0));
        for (std::size_t i = 0; i < p.blocks.size(); ++i)
            if (p.blocks[i].lane == 0) draw_block(p.blocks[i], static_cast<int>(i));
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("##side", ImVec2(0, 0));
        for (std::size_t i = 0; i < p.blocks.size(); ++i)
            if (p.blocks[i].lane == 1) draw_block(p.blocks[i], static_cast<int>(i));
        ImGui::EndChild();
    } else {
        for (std::size_t i = 0; i < p.blocks.size(); ++i) draw_block(p.blocks[i], static_cast<int>(i));
    }
    if (!pending.empty()) page_action(sec, scr, pending);
}

void App::dispatch()
{
    if (section == "Settings" || section == "Handbook" || section == "Why") page_screen(section, screen); // M7
    else if (screen == "Hub") hub();
    else if (screen == "Pill sheet") pill_sheet(); // the elite-colour comparison (--screen "Home/Pill sheet")
    else if (screen == "Overview") {
        if (v2) home2();
        else overview();
    }
    else if (screen == "Calendar") calendar();
    else if (screen == "To-do") page_screen("Home", "To-do"); // the shared page: the roster cover calls and the check-in link (todo() was this screen's own)
    else if (screen == "Recap") recap();
    else if (screen == "Roster") {
        if (v2) roster2();
        else {
            stop_banner();
            roster_table(); // the style mock-up's table
        }
    }
    else if (screen == "Depth chart") depth();
    else if (screen == "Preseason plan") preseason_plan();
    else if (screen == "Game-day 48") page_screen("Team", "Game-day 48");
    else if (screen == "Career") page_screen("Home", "Career");
    else if (screen == "Contract") page_screen("Transactions", "Contract");
    else if (screen == "Cap" || screen == "Waivers" || screen == "Undrafted" || screen == "Practice squad") page_screen("Transactions", screen); // M3
    else if (screen == "Practice" || screen == "Training" || screen == "Camp" || screen == "Offseason plans") page_screen("Home", screen); // M4
    else if (screen == "Development") page_screen("Team", screen); // M4
    else if (screen == "Locker room") page_screen("Team", screen); // M5
    else if (screen == "Owner" || screen == "Finances" || screen == "Fans") page_screen("Business", screen); // M5
    else if (screen == "Hiring" || screen == "Duties") page_screen("Staff", screen); // M4
    else if (screen == "Board" || screen == "Combine" || screen == "College" || screen == "Pro" || screen == "Shortlists") page_screen("Scouting", screen); // M3
    else if (screen == "Person") page_screen("People", "Person");
    else if (screen == "Game plan") game_plan();
    else if (screen == "Injuries") injuries();
    else if (screen == "Reports") reports_screen();
    else if (screen == "Staff chart") staff_chart();
    else if (screen == "Staff log") staff_log();
    else if (screen == "Draft room") draft_room();
    else if (screen == "Draft results") draft_results();
    else if (screen == "Expiring contracts") expiring_screen();
    else if (screen == "Negotiation") negotiation();
    else if (screen == "Free agency") free_agency();
    else if (screen == "Trades") trades();
    else if (screen == "Transaction log") transaction_log();
    else if (screen == "Standings") standings_screen();
    else if (screen == "Stats") dh_stats();
    else if (screen == "Advanced") dh_advanced();
    else if (screen == "Schedule and results") schedule();
    else if (screen == "Futures") futures_screen();
    else if (screen == "News") news();
    else if (screen == "Voices") voices();
    else if (screen == "Season review") season_review_screen();
    else if (screen == "History") page_screen("League", "History"); // M6: History, records and almanac
    else if (screen == "Following") following_screen();
}

void App::context()
{
    const float top = 52, left = sidebarOpen ? 200.f : 56.f;
    const float mainW = (ImGui::GetIO().DisplaySize.x - left) * 0.72f;
    ImGui::SetNextWindowPos(ImVec2(left + mainW, top));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x - left - mainW, ImGui::GetIO().DisplaySize.y - top));
    ImGui::Begin("##ctx", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (busy) { ImGui::End(); return; }
    // (1) status
    ImGui::SeparatorText("Status");
    ImGui::Text("%s  %s", tname(me()).c_str(), record(me()).c_str());
    const int cs = cap_season(w());
    ImGui::Text("Roster %d / %d   PS %d", roster_count(w(), me()), roster_limit(w()), w().count(me(), Status::PracticeSquad));
    ImGui::Text("Cap room %s of %s", money(cap_room(w(), me(), cs)).c_str(), money(league_cap(w(), cs)).c_str());
    const auto ng = s->next_game();
    if (ng.week && !ng.released) ImGui::Text("Next game: %s %s (dates at the schedule release)", ng.home ? "vs" : "at", tname(ng.opponent).c_str()); // #132 Q6
    else if (ng.week) ImGui::Text("Next game: week %d, %s %s (%s)", ng.week, ng.home ? "vs" : "at", tname(ng.opponent).c_str(), record(ng.opponent).c_str());
    if (const GameResult* g = s->last_game()) {
        const bool home = g->home == me();
        const int us = home ? g->homeScore : g->awayScore, them = home ? g->awayScore : g->homeScore;
        ImGui::Text("Last game: %s %d-%d %s %s", us > them ? "W" : us < them ? "L" : "T", us, them, home ? "vs" : "at", tname(home ? g->away : g->home).c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("box")) boxGame = g->gameId;
    }
    // (2) ticker: the staff's latest moves
    ImGui::SeparatorText("Ticker");
    const auto& log = s->staff_log();
    for (std::size_t i = log.size(), k = 0; i > 0 && k < 6; --i, ++k) {
        ImGui::TextColored(kDim, "%s", date_label(log[i - 1].day).substr(0, 6).c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s", log[i - 1].text.c_str());
    }
    // (3) the to-do tab for this area (hidden when empty)
    std::string kind = section == "Transactions" ? "trade_offer" : section == "Team" ? "injury" : "";
    bool any = false;
    for (const auto& t : s->todos()) any = any || (t.open && (kind.empty() || t.kind == kind));
    if (any) {
        ImGui::SeparatorText("To-do");
        for (const auto& t : s->todos()) {
            if (!t.open || (!kind.empty() && t.kind != kind)) continue;
            ImGui::PushID(t.id);
            ImGui::TextWrapped("%s%s", t.decision ? "[Decision] " : "", t.text.c_str());
            ImGui::TextColored(kDim, "Staff: %s", t.recommendation.c_str());
            if (ImGui::SmallButton(t.decision ? "Accept" : "OK")) message = s->todo_accept(t.id);
            ImGui::SameLine();
            if (ImGui::SmallButton("Delegate")) message = s->todo_delegate(t.id);
            ImGui::PopID();
        }
    }
    if (section == "Home") {
        ImGui::SeparatorText("Standings");
        standings_screen(true);
    }
    ImGui::End();
}

void App::frame()
{
    if (loading && busy && done) finish_load();
    if (building && busy && done) {
        worker.join();
        busy = false;
        s = std::move(built);
    }
    poll_worker();
    if (!s || building) {
        new_league();
        return;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_F2, false)) v2 = !v2;
    if (v2) {
        if (!busy) {
            step_day();
            clock = has_draft_today() ? s->draft_clock() : DraftClock{};
        }
        nav_track();
        top_bar2();
        main_area2();
        return;
    }
    top_bar();
    if (busy) { // the worker owns the session until the stop: nothing here reads it
        main_area();
        return;
    }
    clock = has_draft_today() ? s->draft_clock() : DraftClock{};
    sidebar();
    main_area();
    context();
}

// ---------------------------------------------------------------- Home

void App::calendar()
{
    stop_banner();
    static int monthOffset = 0;
    const CivilDate today = civil(w().today);
    int y = today.year, m = today.month + monthOffset;
    while (m > 12) { m -= 12; ++y; }
    while (m < 1) { m += 12; --y; }
    static const char* names[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    if (ImGui::ArrowButton("##prev", ImGuiDir_Left)) --monthOffset;
    ImGui::SameLine();
    ImGui::Text("%s %d", names[m - 1], y);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##next", ImGuiDir_Right)) ++monthOffset;
    ImGui::SameLine();
    if (ImGui::SmallButton("Today")) monthOffset = 0;
    const int first = day_number(y, m, 1);
    int last = first;
    while (civil(last + 1).month == m) ++last;
    if (ImGui::BeginTable("cal", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchSame)) {
        for (const char* d : {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"}) ImGui::TableSetupColumn(d);
        ImGui::TableHeadersRow();
        int col = weekday(first);
        ImGui::TableNextRow(ImGuiTableRowFlags_None, 86);
        for (int c = 0; c < col; ++c) ImGui::TableNextColumn();
        for (int d = first; d <= last; ++d) {
            if (col == 7) { ImGui::TableNextRow(ImGuiTableRowFlags_None, 86); col = 0; }
            ImGui::TableNextColumn();
            ++col;
            const bool isToday = d == w().today;
            ImGui::TextColored(isToday ? kGold : (d < w().today ? kDim : ImVec4(1, 1, 1, 1)), "%d%s", civil(d).day, isToday ? " today" : "");
            // our games -> deadlines and key dates -> the stops
            const int wk = w().year.week_of(d);
            if (wk > 0 && w().year.weekGames[static_cast<std::size_t>(wk - 1)] == d)
                for (const auto& g : w().season.schedule.games)
                    if (g.week == wk && (g.home == me() || g.away == me())) {
                        const bool home = g.home == me();
                        std::string res;
                        for (const auto& r : w().season.results)
                            if (r.gameId == g.id) {
                                const int us = home ? r.homeScore : r.awayScore, them = home ? r.awayScore : r.homeScore;
                                res = fmt(" %s %d-%d", us > them ? "W" : us < them ? "L" : "T", us, them);
                            }
                        ImGui::PushID(d);
                        if (ImGui::SmallButton(((home ? "vs " : "@ ") + abbr(home ? g.away : g.home) + res).c_str()) && !res.empty()) boxGame = g.id;
                        ImGui::PopID();
                    }
            int shown = 0, more = 0;
            for (const YearEvent* e : w().year.on(d)) {
                if (shown < 2) { ImGui::TextColored(kRed, "%s", e->name.substr(0, 22).c_str()); ++shown; }
                else ++more;
            }
            if (d == w().year.tradeDeadline) ImGui::TextColored(kRed, "Trade deadline");
            if (more) ImGui::TextColored(kDim, "+%d", more);
            if (d > w().today) {
                const Stop st = s->stop_on(d, true);
                if (st.kind == StopKind::MondayRecap) ImGui::TextColored(kGreen, "stop: recap");
                else if (st.kind == StopKind::Saturday) ImGui::TextColored(kGreen, "stop: decisions");
                else if (st.kind != StopKind::None && st.kind != StopKind::GameDay) ImGui::TextColored(st.hard ? kRed : kGreen, "STOP");
            }
        }
        ImGui::EndTable();
    }
}

void App::todo()
{
    stop_banner();
    int shown = 0;
    if (ImGui::BeginTable("todo", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Item", ImGuiTableColumnFlags_WidthStretch, 5);
        ImGui::TableSetupColumn("Staff recommend", ImGuiTableColumnFlags_WidthStretch, 2.4f);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 1.8f);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthStretch, 1.6f);
        ImGui::TableHeadersRow();
        const auto& items = s->todos();
        for (std::size_t i = items.size(); i > 0; --i) {
            const TodoItem& t = items[i - 1];
            if (!t.open && shown > 40) continue;
            ++shown;
            ImGui::TableNextRow();
            ImGui::PushID(t.id);
            ImGui::TableNextColumn();
            ImGui::PushStyleColor(ImGuiCol_Text, t.open ? (t.decision ? kRed : ImVec4(1, 1, 1, 1)) : kDim);
            ImGui::TextWrapped("%s %s", t.decision ? "[Decision]" : "[FYI]", t.text.c_str());
            ImGui::PopStyleColor();
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", t.recommendation.c_str());
            ImGui::TableNextColumn();
            if (t.open) {
                if (ImGui::SmallButton(t.decision ? "Accept" : "OK")) message = s->todo_accept(t.id);
                ImGui::SameLine();
                if (ImGui::SmallButton("Delegate")) message = s->todo_delegate(t.id);
                ImGui::SameLine();
                if (ImGui::SmallButton("Go to")) {
                    if (t.kind == "trade_offer") go("Transactions", "Trades");
                    else if (t.kind == "depth_holes") go("Team", "Depth chart");
                    else if (!t.playerId.empty()) player = t.playerId;
                }
            }
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", t.open ? (t.expires > 0 ? ("staff decide " + date_label(t.expires).substr(0, 6)).c_str() : "open") : t.outcome.c_str());
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (!shown) ImGui::TextColored(kDim, "Nothing on your list.");
}

void App::recap()
{
    stop_banner();
    for (const char* v : {"Our game", "Win probability", "Scores", "Standings", "Around the league"}) {
        const bool cur = recapView == v;
        if (cur) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(v)) recapView = v;
        if (cur) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
    int week = 0;
    for (const auto& r : w().season.results) week = std::max(week, r.week);
    if (recapView == "Our game") {
        const GameResult* g = s->last_game();
        if (!g) ImGui::TextColored(kDim, "No game yet.");
        else box_score(g->gameId);
    } else if (recapView == "Win probability") {
        recap_wp();
    } else if (recapView == "Scores") {
        ImGui::Text("Week %d", week);
        if (ImGui::BeginTable("scores", 4, kTable)) {
            ImGui::TableSetupColumn("Game", ImGuiTableColumnFlags_WidthFixed, 460);
            ImGui::TableSetupColumn("By quarter", ImGuiTableColumnFlags_WidthFixed, 230);
            ImGui::TableSetupColumn("Top performers", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 50);
            ImGui::TableHeadersRow();
            for (const auto& r : w().season.results) {
                if (r.week != week) continue;
                ImGui::TableNextRow();
                ImGui::PushID(r.gameId.c_str());
                ImGui::TableNextColumn();
                const bool ours = r.home == me() || r.away == me();
                ImGui::TextColored(ours ? kGold : ImVec4(1, 1, 1, 1), "%s %d  at  %s %d", tname(r.away).c_str(), r.awayScore, tname(r.home).c_str(), r.homeScore);
                const SimBoxScore* b = s->engine().box(r.gameId);
                ImGui::TableNextColumn();
                if (b) {
                    auto q = [&](int side) { return fmt("%d %d %d %d%s", b->quarters[side][0], b->quarters[side][1], b->quarters[side][2], b->quarters[side][3], b->quarters[side][4] ? fmt(" OT %d", b->quarters[side][4]).c_str() : ""); };
                    ImGui::TextColored(kDim, "%s / %s", q(1).c_str(), q(0).c_str());
                }
                ImGui::TableNextColumn();
                if (b)
                    for (int side : {1, 0})
                        for (const auto& pl : b->players[side])
                            if (pl.passAtt > 0) {
                                const Player* p = w().player(pl.playerId);
                                ImGui::TextColored(kDim, "%s %d/%d %d yds%s", p ? p->name().c_str() : "?", pl.completions, pl.passAtt, pl.passYards, pl.interceptions ? fmt(", %d INT", pl.interceptions).c_str() : "");
                            }
                ImGui::TableNextColumn();
                if (b && ImGui::SmallButton("box")) boxGame = r.gameId;
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
    } else if (recapView == "Standings") standings_screen();
    else {
        ImGui::SeparatorText("Headlines this week");
        int n = 0;
        for (const NewsRow& it : s->headlines(w().today - 8, 30)) { // #118: muted groups stay out (never your own team's)
            ImGui::BulletText("%s", it.headline.c_str());
            ++n;
        }
        if (!n) ImGui::TextColored(kDim, "No headlines.");
        ImGui::SeparatorText("Notable injuries (upcoming opponents first)");
        const std::string opp = s->next_game().opponent;
        // the fog (Rob 2026-12-06): notable by public profile (never ratings); your own doctors' range for your players,
        // the published injury report for everyone else's
        std::vector<std::pair<double, const Player*>> hurt;
        for (const auto& p : w().st.players)
            if (!p.teamId.empty() && p.status == Status::Roster && w().files.at(p.id).injuryGames >= 2) {
                const double prof = public_profile(w(), p);
                if (prof >= 6.0 || p.teamId == me()) hurt.push_back({prof, &p});
            }
        std::stable_sort(hurt.begin(), hurt.end(), [&](const auto& a, const auto& b) {
            const bool ao = a.second->teamId == opp, bo = b.second->teamId == opp;
            return ao != bo ? ao : a.first > b.first;
        });
        for (std::size_t i = 0; i < hurt.size() && i < 12; ++i) {
            const Player* hp = hurt[i].second;
            const PlayerFile& f = w().files.at(hp->id);
            if (hp->teamId == me()) {
                ImGui::BulletText("%s %s %s: out about %.0f-%.0f games", hp->teamId.c_str(), hp->position.c_str(), hp->name().c_str(), f.injuryLo, f.injuryHi);
                continue;
            }
            std::string word = "injured";
            const auto& reps = w().teams.at(hp->teamId).injuryReports;
            for (auto r = reps.rbegin(); r != reps.rend() && word == "injured"; ++r)
                for (const auto& l : r->lines)
                    if (l.playerId == hp->id) { word = !l.timeline.empty() ? l.timeline : !l.designation.empty() ? l.designation : word; break; }
            ImGui::BulletText("%s %s %s: %s", hp->teamId.c_str(), hp->position.c_str(), hp->name().c_str(), word.c_str());
        }
        ImGui::SeparatorText("Transactions this week");
        n = 0;
        for (std::size_t i = w().log.size(); i > 0 && n < 20; --i) {
            const Transaction& t = w().log[i - 1];
            if (t.day < w().today - 8) break;
            if (t.kind != "trade" && t.kind != "sign" && t.kind != "claim") continue;
            const Player* p = w().player(t.playerId);
            // the public line (the facts); a move without one shows its kind and player (never the AI's detail codes)
            if (!t.line.empty()) ImGui::BulletText("%s", t.line.c_str());
            else ImGui::BulletText("%s: %s %s", t.teamId.c_str(), t.kind.c_str(), p ? (p->position + " " + p->name()).c_str() : "");
            ++n;
        }
    }
}

// ---------------------------------------------------------------- Team

void App::roster()
{
    stop_banner();
    auto players = w().on_team(me(), Status::Roster);
    std::stable_sort(players.begin(), players.end(), [&](const Player* a, const Player* b) {
        const auto& o = w().pd.groupOrder;
        const auto ia = std::find(o.begin(), o.end(), a->group) - o.begin(), ib = std::find(o.begin(), o.end(), b->group) - o.begin();
        return ia != ib ? ia < ib : a->overall > b->overall;
    });
    ImGui::Text("%zu players on the roster", players.size());
    if (ImGui::BeginTable("roster", 9, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* c : {"Name", "Pos", "Age", "Ovr", "Pot", "Exp", "Contract", "Status", ""}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const Player* p : players) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overall);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overallPotential);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->yearsPro);
            ImGui::TableNextColumn();
            auto c = w().contracts.find(p->id);
            if (c != w().contracts.end()) ImGui::Text("%s x %d (to %d)", money(c->second.apy()).c_str(), static_cast<int>(c->second.years.size()), c->second.last_real_season());
            ImGui::TableNextColumn();
            const PlayerFile& f = w().files.at(p->id);
            if (f.injuryGames > 0) ImGui::TextColored(kRed, "Hurt (%s)", f.injuryPart.c_str());
            else if (f.playingThrough) ImGui::TextColored(kGold, "Playing hurt");
            else ImGui::TextColored(kDim, "Healthy");
            ImGui::TableNextColumn();
            ImGui::PushID(p->id.c_str());
            if (confirmRelease == p->id) {
                if (ImGui::SmallButton("Confirm release")) {
                    message = s->release(p->id);
                    if (message.empty()) message = "Released " + p->name();
                    confirmRelease.clear();
                }
                ImGui::SameLine();
                if (ImGui::SmallButton("Keep")) confirmRelease.clear();
            } else if (ImGui::SmallButton("Release")) confirmRelease = p->id;
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void App::depth()
{
    stop_banner();
    const TeamFile& tf = w().teams.at(me());
    const bool mine = tf.depth.owned;
    // who can play a role (depth.cpp's rule for your chart: a graded role, or a fallback group)
    auto fits = [&](const Player& pl, const std::string& role) {
        for (const auto& r : w().pd.graded_roles(pl.group))
            if (r == role) return true;
        if (auto fb = w().depthData.fallbackGroups.find(role); fb != w().depthData.fallbackGroups.end())
            for (const auto& g : fb->second)
                if (pl.group == g) return true;
        return false;
    };
    const auto& pk = tf.packages.empty() ? w().depthData.packages : tf.packages;
    auto pkg_label = [&](const std::string& id) {
        for (const auto& p : pk)
            if (p.id == id) return p.label;
        return id;
    };
    // who runs it: yours (holes stay until you fill them) or the head coach's (follows every move; shown read-only)
    if (mine) {
        ImGui::TextColored(kGold, "You run the depth chart.");
        ImGui::SameLine();
        ImGui::TextColored(kDim, "A player who leaves leaves an open spot; new players go on only where you put them.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Hand it to the head coach")) {
            message = s->delegate_depth(true);
            if (message.empty()) message = "The head coach runs the chart: he fills the open spots and follows every move.";
            depthPick.clear();
        }
    } else {
        ImGui::TextColored(kGold, "The head coach runs the depth chart.");
        ImGui::SameLine();
        ImGui::TextColored(kDim, "It follows every roster move. Take it over to change it (it's yours as it stands).");
        ImGui::SameLine();
        if (ImGui::SmallButton("Take it over")) {
            message = s->delegate_depth(false);
            if (message.empty()) message = "The chart is yours.";
        }
    }
    // the holes: empty starting spots (they hold Continue at the first preseason game)
    const auto holes = s->depth_holes();
    if (!holes.empty()) {
        std::string list;
        for (const auto& [p, sl] : holes) list += (list.empty() ? "" : ", ") + pkg_label(p) + " " + sl;
        ImGui::TextColored(kRed, "%d empty starting spot%s: %s", static_cast<int>(holes.size()), holes.size() == 1 ? "" : "s", list.c_str());
        ImGui::TextColored(kDim, "Fill them, or hand the chart to the head coach, before the first preseason game: Continue holds there until then.");
    }

    std::vector<std::string> labels;
    for (const auto& p : pk) {
        int h = 0;
        for (const auto& hp : holes) h += hp.first == p.id;
        labels.push_back(p.label + " (" + p.side + ")" + (h ? fmt("  - %d open", h) : ""));
    }
    depthPkg = std::clamp(depthPkg, 0, static_cast<int>(pk.size()) - 1);
    ImGui::SetNextItemWidth(320);
    if (ImGui::BeginCombo("Package", labels[static_cast<std::size_t>(depthPkg)].c_str())) {
        for (int i = 0; i < static_cast<int>(labels.size()); ++i)
            if (ImGui::Selectable(labels[static_cast<std::size_t>(i)].c_str(), i == depthPkg)) {
                depthPkg = i;
                depthPick.clear();
            }
        ImGui::EndCombo();
    }
    if (mine) {
        ImGui::SameLine();
        ImGui::TextColored(kDim, "Click a spot to put a player there (the one there moves down); x empties it.");
    }
    const DepthPackage& P = pk[static_cast<std::size_t>(depthPkg)];
    const auto& chart = tf.depth.chart;
    auto pc = chart.find(P.id);
    auto spot_of = [&](const DepthSlot& slot) -> const std::vector<std::string>* {
        if (pc == chart.end()) return nullptr;
        auto it = pc->second.find(slot.id);
        return it == pc->second.end() ? nullptr : &it->second;
    };

    // the pick: every player on your roster and practice squad, best at the slot's role first
    if (mine && !depthPick.empty()) {
        const auto a = depthPick.find('/'), b = depthPick.rfind('/');
        const std::string pid = depthPick.substr(0, a), sid = depthPick.substr(a + 1, b - a - 1);
        const int rank = std::atoi(depthPick.c_str() + b + 1);
        const DepthSlot* slot = nullptr;
        for (const auto& sl : P.slots)
            if (sl.id == sid) slot = &sl;
        if (pid != P.id || !slot) depthPick.clear();
        else {
            ImGui::SeparatorText(fmt("Put a player at %s %s, #%d", P.label.c_str(), sid.c_str(), rank + 1).c_str());
            if (ImGui::SmallButton("Cancel")) depthPick.clear();
            std::vector<std::pair<double, const Player*>> pool;
            for (const auto& p : w().st.players)
                if (p.teamId == me() && (p.status == Status::Roster || p.status == Status::PracticeSquad) && fits(p, slot->role))
                    pool.push_back({role_overall(w().pd, p, slot->role), &p});
            std::stable_sort(pool.begin(), pool.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
            ImGui::BeginChild("##pick", ImVec2(0, 190), ImGuiChildFlags_Borders);
            int col = 0;
            for (const auto& [ovr, p] : pool) {
                ImGui::PushID(p->id.c_str());
                std::string where;
                if (const auto* ids = spot_of(*slot))
                    for (std::size_t k = 0; k < ids->size(); ++k)
                        if ((*ids)[k] == p->id) where = fmt(" (#%d)", static_cast<int>(k) + 1);
                const std::string lab = fmt("%s %s %d%s%s", p->position.c_str(), p->name().c_str(), static_cast<int>(std::lround(ovr)), p->status == Status::PracticeSquad ? " PS" : "", where.c_str());
                if (col++ % 4) ImGui::SameLine();
                if (ImGui::Button(lab.c_str(), ImVec2(260, 0))) {
                    message = s->set_depth_at(P.id, sid, rank, p->id);
                    if (message.empty()) message = p->name() + fmt(" is #%d at ", rank + 1) + P.label + " " + sid;
                    depthPick.clear();
                }
                ImGui::PopID();
                if (depthPick.empty()) break;
            }
            ImGui::EndChild();
        }
    }

    if (ImGui::BeginTable("depth", 4, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Slot", "Role", "Starter", "Backups"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& slot : P.slots) {
            ImGui::TableNextRow();
            ImGui::PushID(slot.id.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(slot.id.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", slot.role.c_str());
            static const std::vector<std::string> none;
            const std::vector<std::string>& ids = spot_of(slot) ? *spot_of(slot) : none;
            // one spot: a player (click: replace him; x: empty it) or "- open -" (click: fill it)
            auto spot = [&](std::size_t k) {
                ImGui::PushID(static_cast<int>(k));
                const std::string id = k < ids.size() ? ids[k] : "";
                const std::string key = P.id + "/" + slot.id + "/" + std::to_string(k);
                const bool picking = depthPick == key;
                if (id.empty()) {
                    const bool hole = k == 0;
                    ImGui::PushStyleColor(ImGuiCol_Text, hole ? kRed : kDim);
                    if (mine ? ImGui::SmallButton(picking ? "[ picking ]" : "- open -") : (ImGui::TextUnformatted("- open -"), false)) depthPick = picking ? "" : key;
                    ImGui::PopStyleColor();
                } else {
                    const Player* p = w().player(id);
                    const std::string lab = fmt("%s %d%s", p ? p->name().c_str() : "?", p ? static_cast<int>(std::lround(role_overall(w().pd, *p, slot.role))) : 0, p && w().files.at(id).injuryGames > 0 ? " (hurt)" : "");
                    if (mine) {
                        if (ImGui::SmallButton(picking ? "[ picking ]" : lab.c_str())) depthPick = picking ? "" : key;
                        ImGui::SameLine(0, 2);
                        if (ImGui::SmallButton("x")) {
                            message = s->blank_depth(P.id, slot.id, static_cast<int>(k));
                            if (message.empty()) message = slot.id + fmt(" #%d is open", static_cast<int>(k) + 1);
                            depthPick.clear();
                        }
                    } else ImGui::TextUnformatted(lab.c_str());
                }
                ImGui::PopID();
            };
            ImGui::TableNextColumn();
            spot(0);
            ImGui::TableNextColumn();
            for (std::size_t k = 1; k < ids.size(); ++k) {
                spot(k);
                ImGui::SameLine();
            }
            if (mine && static_cast<int>(std::max<std::size_t>(ids.size(), 1)) < w().depthData.depth) {
                ImGui::PushID("add");
                const std::string key = P.id + "/" + slot.id + "/" + std::to_string(std::max<std::size_t>(ids.size(), 1));
                if (ImGui::SmallButton(depthPick == key ? "[ picking ]" : "+")) depthPick = depthPick == key ? "" : key;
                ImGui::PopID();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Home: the Preseason plan (Rob 2026-12-07; rulebook 59)
// Your joint practices and preseason games, booked with any club; the head coaches book the rest at the end of the
// offseason programme's first day. Room above for the camp focus (#127) and the offseason plans (#128) when built.

void App::preseason_plan()
{
    stop_banner();
    const TeamFile& tf = w().teams.at(me());
    const bool open = preseason_plan_open(w());
    const int planDay = preseason_plan_day(w());
    const int weeks = static_cast<int>(w().year.preseasonGames.size());
    const int camp = w().year.day_of("camp");
    const bool picked = tf.preseasonPlanSeason == w().year.season;

    if (open) ImGui::TextColored(kGold, "Open until the end of %s: book with any club; the other club doesn't refuse.", date_label(planDay).c_str());
    else ImGui::TextColored(kDim, "%s", w().today < planDay ? "Opens with the new league year." : "Closed: the head coaches have booked everything you left open.");
    if (open) {
        ImGui::SameLine();
        if (ImGui::SmallButton("Hand the plan to the head coach")) {
            message = s->preseason_delegate();
            if (message.empty()) message = "The head coach books the whole plan at the end of the day.";
        }
        ImGui::TextColored(kDim, "%s", picked ? "You've made picks: the head coach fills only what you leave open." : "No picks yet: the head coach books it all unless you do.");
    }

    // the camp focus: built later (#127 camp theme, #128 offseason plans), on this screen
    ImGui::SeparatorText("Camp focus");
    ImGui::TextColored(kDim, "Coming: the camp theme and the offseason plans join the Preseason plan here.");

    // --- joint practices
    ImGui::SeparatorText(fmt("Joint practices (camp opens %s; up to 2 partners, hosting at most 1)", date_label(camp).substr(0, 6).c_str()).c_str());
    if (tf.joint.empty()) ImGui::TextColored(kDim, "%s", tf.jointDelegated ? "None booked: the head coach books them at the end of the plan's day." : "None this year.");
    for (const auto& j : tf.joint) {
        ImGui::PushID(j.partner.c_str());
        std::string days;
        for (int d : j.days) days += (days.empty() ? "" : ", ") + date_label(camp + d).substr(0, 6);
        ImGui::BulletText("%s %s  ·  %s  ·  coaches: %s", j.host ? "Host" : "At", tname(j.partner).c_str(), days.empty() ? "days set when camp opens" : days.c_str(), head_coach_relation(w(), me(), j.partner).c_str());
        if (open) {
            ImGui::SameLine();
            if (ImGui::SmallButton("Cancel")) message = s->preseason_cancel_joint(j.partner);
        }
        ImGui::PopID();
    }
    if (open) {
        if (ImGui::SmallButton("No joint practices this year")) {
            message = s->preseason_no_joint();
            if (message.empty()) message = "No joint practices this year.";
        }
        ImGui::SameLine();
        ImGui::TextColored(kDim, "%s", tf.jointDelegated ? "The head coach books these unless you book or cancel one." : "Yours: the head coach adds none.");
    }

    // --- preseason games
    ImGui::SeparatorText("Preseason games");
    if (weeks == 0) ImGui::TextColored(kDim, "This league plays no preseason.");
    if (ImGui::BeginTable("pgames", 5, kTable & ~ImGuiTableFlags_ScrollY)) {
        for (const char* c : {"Week", "Date", "Game", "Booked by", ""}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (int k = 1; k <= weeks; ++k) {
            ImGui::TableNextRow();
            ImGui::PushID(k);
            ImGui::TableNextColumn();
            ImGui::Text("%d", k);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(date_label(w().year.preseasonGames[static_cast<std::size_t>(k - 1)]).c_str());
            const PreseasonGame* g = preseason_game_of(w(), me(), k);
            ImGui::TableNextColumn();
            if (!g) ImGui::TextColored(kDim, "open");
            else {
                const bool home = g->home == me();
                const std::string opp = home ? g->away : g->home;
                std::string line = (home ? "vs " : "at ") + tname(opp) + (g->joint ? "  (joint practices)" : "");
                if (g->played) line += fmt("  %s %d-%d", (home ? g->homeScore > g->awayScore : g->awayScore > g->homeScore) ? "W" : g->homeScore == g->awayScore ? "T" : "L", home ? g->homeScore : g->awayScore, home ? g->awayScore : g->homeScore);
                ImGui::TextUnformatted(line.c_str());
            }
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", !g ? "" : g->picked ? "you" : "head coaches");
            ImGui::TableNextColumn();
            if (open && g && g->picked && ImGui::SmallButton("Cancel")) message = s->preseason_cancel_game(k);
            if (open && !g) {
                if (ImGui::SmallButton(planWeek == k ? "booking this week" : "Book this week")) planWeek = k;
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    // --- the clubs: book a game in the chosen week, or joint practices
    if (!open) return;
    planWeek = std::clamp(planWeek, 1, std::max(1, weeks));
    ImGui::SeparatorText("Every club");
    ImGui::TextUnformatted("Book a game in week");
    for (int k = 1; k <= weeks; ++k) {
        ImGui::SameLine();
        ImGui::PushID(1000 + k);
        if (ImGui::RadioButton(std::to_string(k).c_str(), planWeek == k)) planWeek = k;
        ImGui::PopID();
    }
    ImGui::SameLine(0, 20);
    if (ImGui::RadioButton("home", planHome)) planHome = true;
    ImGui::SameLine();
    if (ImGui::RadioButton("away", !planHome)) planHome = false;
    if (ImGui::BeginTable("pclubs", 7, kTable | ImGuiTableFlags_ScrollY, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* c : {"Club", "Where", "Miles", "Coaches", "Their preseason", "Game", "Joint practices"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        std::vector<std::pair<double, std::string>> clubs;
        for (const auto& t : w().L.teams)
            if (t.id != me()) clubs.push_back({w().L.distance_km(me(), t.id), t.id});
        std::sort(clubs.begin(), clubs.end());
        for (const auto& [km, id] : clubs) {
            ImGui::TableNextRow();
            ImGui::PushID(id.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(tname(id).c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", w().L.same_division(me(), id) ? "division" : w().L.same_conference(me(), id) ? "conference" : "other conference");
            ImGui::TableNextColumn();
            ImGui::Text("%d", static_cast<int>(std::lround(km * 0.621371)));
            ImGui::TableNextColumn();
            const std::string rel = head_coach_relation(w(), me(), id);
            ImGui::TextColored(rel == "liked" ? kGreen : rel == "hostile" ? kRed : kDim, "%s", rel.c_str());
            ImGui::TableNextColumn();
            std::string theirs;
            for (int k = 1; k <= weeks; ++k)
                if (const PreseasonGame* g = preseason_game_of(w(), id, k)) theirs += fmt("%sW%d %s", theirs.empty() ? "" : ", ", k, (g->home == id ? g->away : g->home).c_str());
            ImGui::TextColored(kDim, "%s", theirs.empty() ? "-" : theirs.c_str());
            ImGui::TableNextColumn();
            if (weeks > 0 && ImGui::SmallButton(fmt("Week %d %s", planWeek, planHome ? "home" : "away").c_str())) {
                message = s->preseason_book_game(planWeek, id, planHome);
                if (message.empty()) message = fmt("Week %d: ", planWeek) + (planHome ? "vs " : "at ") + tname(id) + " booked.";
            }
            ImGui::TableNextColumn();
            bool booked = false;
            for (const auto& j : tf.joint) booked |= j.partner == id;
            if (booked) ImGui::TextColored(kGreen, "booked");
            else {
                if (ImGui::SmallButton("Host")) {
                    message = s->preseason_book_joint(id, true);
                    if (message.empty()) message = "Joint practices: " + tname(id) + " come to you.";
                }
                ImGui::SameLine();
                if (ImGui::SmallButton("Visit")) {
                    message = s->preseason_book_joint(id, false);
                    if (message.empty()) message = "Joint practices at " + tname(id) + ".";
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Team: game plan

void App::game_plan()
{
    if (!planEditing) {
        planEdit = s->plan_choice();
        planEditing = true;
    }
    const auto ng = s->next_game();
    if (ng.week && !ng.released) ImGui::Text("Next game: %s %s (dates at the schedule release)", ng.home ? "vs" : "at", tname(ng.opponent).c_str());
    else if (ng.week) ImGui::Text("Next game: week %d, %s %s", ng.week, ng.home ? "vs" : "at", tname(ng.opponent).c_str());
    else ImGui::TextColored(kDim, "No regular-season game left this season.");
    ImGui::TextColored(kDim, "Each part you set is used for every game until you hand it back; the rest stays your staff's call.");
    ImGui::TextColored(kDim, "Your staff draw up their plan on game day; the table below shows the last one beside what was used.");
    ImGui::Dummy(ImVec2(0, 4));

    const PlanRecord* last = s->plan_records().empty() ? nullptr : &s->plan_records().back();
    bool changed = false;
    auto rate_row = [&](const char* label, const char* what, std::optional<double>& v, double staff, float lo, float hi) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(label);
        ImGui::TableNextColumn();
        ImGui::PushID(label);
        bool mine = v.has_value();
        if (ImGui::Checkbox("##mine", &mine)) {
            v = mine ? std::optional<double>(staff) : std::nullopt;
            changed = true;
        }
        ImGui::SameLine();
        if (v) {
            float pct = static_cast<float>(*v * 100.0);
            ImGui::SetNextItemWidth(260);
            if (ImGui::SliderFloat("##v", &pct, lo, hi, "%.0f%%")) v = std::round(pct) / 100.0;
            if (ImGui::IsItemDeactivatedAfterEdit()) changed = true; // saved when you let go
        } else {
            ImGui::TextColored(kDim, "staff decide");
        }
        ImGui::PopID();
        ImGui::TableNextColumn();
        if (last) ImGui::Text("%.0f%%", staff * 100.0);
        else ImGui::TextColored(kDim, "-");
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", what);
        ImGui::PopStyleColor();
    };
    auto dial_row = [&](const char* label, const char* what, std::optional<int>& v, int staff) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(label);
        ImGui::TableNextColumn();
        ImGui::PushID(label);
        bool mine = v.has_value();
        if (ImGui::Checkbox("##mine", &mine)) {
            v = mine ? std::optional<int>(staff) : std::nullopt;
            changed = true;
        }
        ImGui::SameLine();
        if (v) {
            int d = *v;
            ImGui::SetNextItemWidth(260);
            if (ImGui::SliderInt("##v", &d, -3, 3, d < 0 ? "%+d safe" : d > 0 ? "%+d bold" : "0 even")) v = d;
            if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
        } else {
            ImGui::TextColored(kDim, "staff decide");
        }
        ImGui::PopID();
        ImGui::TableNextColumn();
        if (last) ImGui::Text("%+d", staff);
        else ImGui::TextColored(kDim, "-");
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", what);
        ImGui::PopStyleColor();
    };

    GamePlan staff;
    TeamFile::PlanDials staffDials;
    if (last) {
        staff = last->staff;
        staffDials = last->staffDials;
    }
    if (ImGui::BeginTable("plan", 4, kTable | ImGuiTableFlags_ScrollY, ImVec2(0, 0))) {
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 150);
        ImGui::TableSetupColumn("Yours (tick to set)", ImGuiTableColumnFlags_WidthFixed, 330);
        ImGui::TableSetupColumn(last ? "Staff, last game" : "Staff", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("What reads it", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Calls");
        rate_row("Pass rate", "management: your offence's identity and how opponents read you (the sim calls its own plays)", planEdit.passRate,
                 staff.passRate, 30, 80);
        rate_row("Play action", "management: how opponents read you", planEdit.playAction, staff.playAction, 0, 50);
        rate_row("Blitz rate", "the sim: your defence's aggression (Cover 0, fire zones, Cover 1 robber)", planEdit.blitzRate, staff.blitzRate, 5,
                 60);
        rate_row("Man coverage", "the sim: man calls (Cover 1, 2-Man, Cover 0) against zone", planEdit.manRate, staff.manRate, 0, 80);
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Unit dials");
        dial_row("Quarterback", "the sim, through his tendencies: deep shots, aggression, scrambling; fewer throwaways", planEdit.qb,
                 staffDials.qb);
        dial_row("Defence", "the sim, through tendencies: aggression, ball hawking, shooting gaps, going for the sack", planEdit.defence,
                 staffDials.defence);
        dial_row("Ball carriers", "the sim, through tendencies: reaching for the line, seeking contact", planEdit.carriers, staffDials.carriers);
        dial_row("Returners", "the sim, through tendencies: fewer fair catches", planEdit.returners, staffDials.returners);
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Rotation");
        static const char* rots[] = {"keep_fresh", "normal", "grind"};
        static const char* rotNames[] = {"Keep fresh", "Normal", "Grind"};
        for (const char* grp : {"RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S"}) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(grp);
            ImGui::TableNextColumn();
            ImGui::PushID(grp);
            auto it = planEdit.rotation.find(grp);
            bool mine = it != planEdit.rotation.end();
            const std::string staffRot = staff.rotation.count(grp) ? staff.rotation.at(grp) : "normal";
            if (ImGui::Checkbox("##mine", &mine)) {
                if (mine) planEdit.rotation[grp] = staffRot;
                else planEdit.rotation.erase(grp);
                changed = true;
            }
            ImGui::SameLine();
            if (mine) {
                int k = 1;
                for (int i = 0; i < 3; ++i)
                    if (planEdit.rotation[grp] == rots[i]) k = i;
                ImGui::SetNextItemWidth(260);
                if (ImGui::Combo("##r", &k, rotNames, 3)) {
                    planEdit.rotation[grp] = rots[k];
                    changed = true;
                }
            } else {
                ImGui::TextColored(kDim, "staff decide");
            }
            ImGui::PopID();
            ImGui::TableNextColumn();
            if (last) ImGui::TextUnformatted(staffRot == "keep_fresh" ? "Keep fresh" : staffRot == "grind" ? "Grind" : "Normal");
            else ImGui::TextColored(kDim, "-");
            ImGui::TableNextColumn();
            ImGui::PushStyleColor(ImGuiCol_Text, kDim);
            ImGui::TextWrapped("management: the starters' wear and the backups' share of snaps");
            ImGui::PopStyleColor();
        }
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Featured");
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted("Featured players");
        ImGui::TableNextColumn();
        bool mine = planEdit.featured.has_value();
        if (ImGui::Checkbox("##featmine", &mine)) {
            planEdit.featured = mine ? std::optional<std::vector<std::string>>(staff.featured) : std::nullopt;
            changed = true;
        }
        ImGui::SameLine();
        if (mine) {
            // up to two of your skill players
            std::vector<const Player*> skill;
            for (const Player* p : w().on_team(me(), Status::Roster))
                if (p->group == "WR" || p->group == "TE" || p->group == "RB") skill.push_back(p);
            std::sort(skill.begin(), skill.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
            auto& f = *planEdit.featured;
            while (f.size() < 2) f.push_back("");
            for (std::size_t k = 0; k < 2; ++k) {
                ImGui::PushID(static_cast<int>(k));
                const Player* cur = w().player(f[k]);
                ImGui::SetNextItemWidth(160);
                if (ImGui::BeginCombo("##f", cur ? cur->name().c_str() : "(none)")) {
                    if (ImGui::Selectable("(none)", !cur)) { f[k].clear(); changed = true; }
                    for (const Player* p : skill)
                        if (ImGui::Selectable(fmt("%s %s %d", p->group.c_str(), p->name().c_str(), p->overall).c_str(), cur == p)) {
                            f[k] = p->id;
                            changed = true;
                        }
                    ImGui::EndCombo();
                }
                ImGui::PopID();
                if (k == 0) ImGui::SameLine();
            }
            f.erase(std::remove(f.begin(), f.end(), std::string()), f.end());
        } else {
            ImGui::TextColored(kDim, "staff decide");
        }
        ImGui::TableNextColumn();
        if (last) {
            std::string names;
            for (const auto& id : staff.featured) names += (names.empty() ? "" : ", ") + (w().player(id) ? w().player(id)->last : id);
            ImGui::TextUnformatted(names.c_str());
        } else {
            ImGui::TextColored(kDim, "-");
        }
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("kept in the plan; nothing reads it yet (the sim has no featured-player field)");
        ImGui::PopStyleColor();
        ImGui::EndTable();
    }
    if (changed) {
        const std::string err = s->set_plan(planEdit);
        message = err.empty() ? (planEdit.empty() ? "Game plan: your staff decide everything" : "Game plan saved: used from your next game") : "Game plan: " + err;
        if (!err.empty()) planEdit = s->plan_choice();
    }
    ImGui::Dummy(ImVec2(0, 6));
    ImGui::BeginDisabled(planEdit.empty());
    if (ImGui::Button("Hand it all back to the staff")) {
        planEdit = PlanChoice{};
        s->set_plan(planEdit);
        message = "Game plan: your staff decide everything";
    }
    ImGui::EndDisabled();
    if (last && (last->used.blitzRate != last->staff.blitzRate || last->usedDials.qb != last->staffDials.qb || last->used.passRate != last->staff.passRate ||
                 last->used.manRate != last->staff.manRate)) {
        ImGui::SameLine();
        ImGui::TextColored(kDim, "Last game (week %d vs %s) used: pass %.0f%%, blitz %.0f%%, man %.0f%%, dials QB %+d / D %+d / carriers %+d / returners %+d",
                           last->week, last->opponent.c_str(), last->used.passRate * 100, last->used.blitzRate * 100, last->used.manRate * 100,
                           last->usedDials.qb, last->usedDials.defence, last->usedDials.carriers, last->usedDials.returners);
    }
}

void App::injuries()
{
    stop_banner();
    ImGui::Checkbox("Include reserve lists", &includeReserve);
    std::vector<const Player*> list;
    for (const Player* p : w().on_team(me(), Status::Roster))
        if (w().files.at(p->id).injuryGames > 0 || w().files.at(p->id).playingThrough) list.push_back(p);
    if (includeReserve)
        for (const Player* p : w().on_team(me(), Status::Reserve)) list.push_back(p);
    if (list.empty()) { ImGui::TextColored(kDim, "Nobody hurt."); return; }
    if (ImGui::BeginTable("inj", 8, kTable)) {
        for (const char* c : {"Name", "Pos", "Injury", "Type", "Tier", "Expected out", "List", "Note"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const Player* p : list) {
            const PlayerFile& f = w().files.at(p->id);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f.injuryPart.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f.injuryType.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f.injuryTier.c_str());
            ImGui::TableNextColumn();
            if (f.injuryGames > 0) ImGui::Text("%.0f-%.0f games", f.injuryLo, f.injuryHi);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->status == Status::Reserve ? to_string(f.reserve) : "Active");
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", f.playingThrough ? "playing through it" : f.reinjuryUntil > w().today ? "re-injury window" : "");
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Staff, Scouting

void App::staff_chart()
{
    ImGui::TextColored(kDim, "Staff are AI-run in the prototype (hiring, duties and practice are delegated). Tick two of a kind to compare (#102); the bell follows (#101).");
    // whose staff: yours, or any club's (to compare across clubs)
    std::vector<std::string> clubs = {me()};
    for (const auto& t : w().L.teams)
        if (t.id != me()) clubs.push_back(t.id);
    staffTeam = std::clamp(staffTeam, 0, static_cast<int>(clubs.size()) - 1);
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo("Club##staffclub", staffTeam == 0 ? "Yours" : tname(clubs[static_cast<std::size_t>(staffTeam)]).c_str())) {
        for (int i = 0; i < static_cast<int>(clubs.size()); ++i)
            if (ImGui::Selectable(i == 0 ? "Yours" : tname(clubs[static_cast<std::size_t>(i)]).c_str(), i == staffTeam)) staffTeam = i;
        ImGui::EndCombo();
    }
    const std::string club = clubs[static_cast<std::size_t>(staffTeam)];
    if (ImGui::BeginTable("staff", 6, kTable)) {
        for (const char* c : {"", "Name", "Role", "Age", "Fit for role", "Follow"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& st : w().st.staff) {
            if (st.teamId != club) continue;
            ImGui::PushID(st.id.c_str());
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            bool on = std::find(cmpSel.begin(), cmpSel.end(), st.id) != cmpSel.end();
            if (ImGui::Checkbox("##cmp", &on)) {
                if (on) {
                    cmpSel.push_back(st.id);
                    if (cmpSel.size() > 2) cmpSel.erase(cmpSel.begin()); // two at a time, as for players
                } else cmpSel.erase(std::remove(cmpSel.begin(), cmpSel.end(), st.id), cmpSel.end());
            }
            ImGui::TableNextColumn();
            ImGui::Text("%s %s", st.first.c_str(), st.last.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(st.role.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", st.age);
            ImGui::TableNextColumn();
            if (club == me()) {
                auto it = st.roleFit.find(st.role);
                ImGui::Text("%.1f", it == st.roleFit.end() ? 0.0 : it->second);
            } else ImGui::TextColored(kDim, "(their club)");
            ImGui::TableNextColumn();
            follow_bell(st.id);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (cmpSel.size() == 2) { // #102: the side by side, as your club sees them
        ImGui::SeparatorText("Compare");
        const OJson c = s->compare(cmpSel[0], cmpSel[1]);
        if (c.contains("error")) ImGui::TextColored(kRed, "%s", c.at("error").get<std::string>().c_str());
        else if (ImGui::BeginTable("cmp", 3, kTable)) {
            ImGui::TableSetupColumn("");
            ImGui::TableSetupColumn(c.at("a").at("name").get<std::string>().c_str());
            ImGui::TableSetupColumn(c.at("b").at("name").get<std::string>().c_str());
            ImGui::TableHeadersRow();
            std::string cmpSection;
            for (const auto& r : c.at("rows")) {
                auto str = [](const OJson& x) { return x.is_string() ? x.get<std::string>() : x.dump(); };
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (r.at("section").get<std::string>() != cmpSection) {
                    cmpSection = r.at("section").get<std::string>();
                    ImGui::TextColored(kGold, "%s", cmpSection.c_str());
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                }
                ImGui::TextUnformatted(r.at("label").get<std::string>().c_str());
                const std::string better = r.at("better").get<std::string>();
                ImGui::TableNextColumn();
                ImGui::TextColored(better == "a" ? kGreen : ImVec4(1, 1, 1, 1), "%s", str(r.at("a")).c_str());
                ImGui::TableNextColumn();
                ImGui::TextColored(better == "b" ? kGreen : ImVec4(1, 1, 1, 1), "%s", str(r.at("b")).c_str());
            }
            ImGui::EndTable();
        }
    }
    if (club != me()) return;
    ImGui::SeparatorText("Who handles what");
    for (const auto& [duty, holders] : w().teams.at(me()).duties) {
        std::string h;
        for (const auto& id : holders)
            for (const auto& st : w().st.staff)
                if (st.id == id) h += (h.empty() ? "" : ", ") + st.first + " " + st.last;
        ImGui::BulletText("%s: %s", duty.c_str(), h.c_str());
    }
}

void App::staff_log()
{
    ImGui::TextColored(kDim, "Everything your staff decided for you (newest first).");
    const auto& log = s->staff_log();
    if (ImGui::BeginTable("slog", 2, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("What", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(log.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const StaffNote& n = log[log.size() - 1 - static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", date_label(n.day).c_str());
                ImGui::TableNextColumn();
                ImGui::TextWrapped("%s", n.text.c_str());
            }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Transactions: expiring contracts

void App::expiring_screen()
{
    stop_banner();
    const auto list = s->expiring();
    const int stopDay = expiring_stop_day(w());
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Players whose contracts end this league year. Decide each (re-sign, tag, tender, let walk) by the Expiring contracts stop "
                       "(%s); then your staff take their own word for the rest. Re-sign: your staff negotiate at the negotiating window (his "
                       "ask is below). Tag / tender: one year at the set price. Let walk: he leaves in free agency.",
                       date_label(stopDay).c_str());
    ImGui::PopStyleColor();
    if (list.empty()) {
        ImGui::TextColored(kDim, "No expiring contracts.");
        return;
    }
    int open = 0;
    for (const auto& e : list) open += e.decided.empty();
    ImGui::BeginDisabled(open == 0);
    if (ImGui::Button(fmt("Take the staff's word on the %d open", open).c_str())) {
        const int n = s->expiring_use_staff();
        message = fmt("%d decided by your staff's recommendation", n);
    }
    ImGui::EndDisabled();
    if (ImGui::BeginTable("expiring", 9, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Player", "Pos", "Age", "Ovr", "Class", "His ask", "Staff say", "Decided"}) ImGui::TableSetupColumn(c);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        for (const auto& e : list) {
            const Player* p = w().player(e.playerId);
            if (!p) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overall);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(e.freeAgentClass == "ufa" ? "UFA" : e.freeAgentClass == "rfa" ? "RFA" : e.freeAgentClass == "erfa" ? "ERFA" : e.freeAgentClass.c_str());
            ImGui::TableNextColumn();
            if (e.askApy > 0) ImGui::Text("%s x %d", money(e.askApy).c_str(), e.askYears);
            else ImGui::TextColored(kDim, "-");
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(e.choice.c_str());
            if (ImGui::IsItemHovered() && !e.why.empty()) ImGui::SetTooltip("%s\nvalue of a re-sign %.1f, tag %.1f, tender %.1f", e.why.c_str(), e.priceResign,
                                                                           e.priceTag, e.priceTender);
            ImGui::TableNextColumn();
            if (e.decided.empty()) ImGui::TextColored(kRed, "open");
            else ImGui::TextColored(kGreen, "%s", e.decided.c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(p->id.c_str());
            if (ImGui::SmallButton("talk")) {
                negPlayer = p->id;
                negLoaded = false;
                negResult.clear();
                go("Transactions", "Negotiation");
            }
            ImGui::SameLine();
            for (const char* c : {"re-sign", "tag", "tender", "let walk"}) {
                if (ImGui::SmallButton(std::string(c) == "let walk" ? "walk" : c)) {
                    const std::string err = s->decide_expiring_contract(p->id, c);
                    message = err.empty() ? p->name() + ": " + c : p->name() + ": " + err;
                }
                ImGui::SameLine();
            }
            ImGui::NewLine();
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Transactions: negotiation

void App::negotiation()
{
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Extend or re-sign one of your players: his agent's ask (and why), then your offer. Check asks whether he'd sign "
                       "(nothing happens); Offer makes it - he signs if he accepts. A lowball costs you reputation (hard ball).");
    ImGui::PopStyleColor();
    // the player: expiring first, then by contract end
    std::vector<std::pair<int, const Player*>> mine;
    for (const Player* p : w().on_team(me(), Status::Roster)) {
        auto c = w().contracts.find(p->id);
        mine.push_back({c == w().contracts.end() ? 0 : c->second.last_real_season(), p});
    }
    std::stable_sort(mine.begin(), mine.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second->overall > b.second->overall; });
    const Player* cur = w().player(negPlayer);
    if (!cur || cur->teamId != me()) cur = nullptr;
    ImGui::SetNextItemWidth(420);
    if (ImGui::BeginCombo("Player", cur ? fmt("%s %s (%d)", cur->position.c_str(), cur->name().c_str(), cur->overall).c_str() : "(pick a player)")) {
        for (const auto& [last, p] : mine)
            if (ImGui::Selectable(fmt("%s %s (%d) - through %d", p->position.c_str(), p->name().c_str(), p->overall, last).c_str(), p == cur)) {
                negPlayer = p->id;
                negResult.clear();
                negLoaded = false;
            }
        ImGui::EndCombo();
    }
    if (!cur) return;
    auto c = w().contracts.find(cur->id);
    if (c != w().contracts.end())
        ImGui::Text("Now: %s a year through %d", money(c->second.apy()).c_str(), c->second.last_real_season());
    ImGui::TextColored(kDim, "Your cap room this season: %s (a deal has to fit it)", money(cap_room(w(), me(), cap_season(w()))).c_str());
    const Ask a = s->ask(cur->id, negOffer.promises);
    if (!negLoaded) { // start the offer at his ask
        negOffer = Offer{};
        negOffer.years = std::max(1, a.years);
        negOffer.apy = a.apy;
        negLoaded = true;
    }
    ImGui::SeparatorText("His ask");
    if (!a.willing) ImGui::TextColored(kRed, "He won't talk now: %s", a.why.c_str());
    else {
        ImGui::Text("%s a year for %d year%s", money(a.apy).c_str(), a.years, a.years == 1 ? "" : "s");
        if (a.guaranteed > 0) ImGui::Text("Guaranteed: %s (%s)", money(a.guaranteed).c_str(), a.band.c_str());
        if (!a.why.empty()) ImGui::TextColored(kDim, "%s", a.why.c_str());
        for (const auto& r : a.reasons)
            if (std::abs(r.share) >= 0.005) ImGui::BulletText("%s: %+.0f%%", r.key.c_str(), r.share * 100.0);
        if (!a.comparables.empty()) {
            std::string comp;
            for (const auto& x : a.comparables) {
                const Player* q = w().player(x); // a player id, or already words
                std::string t = x;
                if (q) {
                    auto qc = w().contracts.find(q->id);
                    t = q->position + " " + q->name() + (qc != w().contracts.end() ? " (" + money(qc->second.apy()) + " a year)" : "");
                }
                comp += (comp.empty() ? "" : "; ") + t;
            }
            ImGui::TextColored(kDim, "His agent points to: %s", comp.c_str());
        }
    }
    ImGui::SeparatorText("Your offer");
    float apyM = static_cast<float>(static_cast<double>(negOffer.apy) / 1e6);
    ImGui::SetNextItemWidth(200);
    if (ImGui::InputFloat("Per year ($M)", &apyM, 0.25f, 1.0f, "%.2f")) negOffer.apy = static_cast<Money>(std::max(0.0f, apyM) * 1e6);
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Years", &negOffer.years, 1, 6);
    static const char* shapes[] = {"cap_friendly", "even", "team_friendly", "max_guarantees"};
    static const char* shapeNames[] = {"Cap-friendly (back-loaded)", "Even", "Team-friendly", "Max guarantees"};
    int sh = 1;
    for (int i = 0; i < 4; ++i)
        if (negOffer.shape == shapes[i]) sh = i;
    ImGui::SetNextItemWidth(260);
    if (ImGui::Combo("Shape", &sh, shapeNames, 4)) negOffer.shape = shapes[sh];
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Void years", &negOffer.voidYears, 0, 4);
    for (const char* pr : {"start", "no_trade", "extension"}) {
        bool on = std::find(negOffer.promises.begin(), negOffer.promises.end(), pr) != negOffer.promises.end();
        if (ImGui::Checkbox(fmt("Promise: %s", std::string(pr) == "start" ? "he starts" : std::string(pr) == "no_trade" ? "no trade" : "a later extension").c_str(), &on)) {
            if (on) negOffer.promises.push_back(pr);
            else negOffer.promises.erase(std::remove(negOffer.promises.begin(), negOffer.promises.end(), std::string(pr)), negOffer.promises.end());
        }
        ImGui::SameLine();
    }
    ImGui::NewLine();
    if (ImGui::Button("Check", ImVec2(120, 0))) {
        const NegotiationResult r = s->check_offer(cur->id, negOffer);
        negResult = (r.accepted ? "He'd sign: " : "He wouldn't: ") + r.message;
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.45f, 0.25f, 1));
    if (ImGui::Button("Offer", ImVec2(120, 0))) {
        const NegotiationResult r = s->offer_extension(cur->id, negOffer);
        negResult = r.accepted ? "Signed: " + cur->name() + fmt(", %d year%s at %s a year", negOffer.years, negOffer.years == 1 ? "" : "s", money(negOffer.apy).c_str())
                               : "No deal: " + r.message;
        negLoaded = !r.accepted; // a signed deal: the next ask starts fresh
    }
    ImGui::PopStyleColor();
    if (!negResult.empty()) ImGui::TextColored(negResult.rfind("Signed", 0) == 0 || negResult.rfind("He'd", 0) == 0 ? kGreen : kRed, "%s", negResult.c_str());
}

void App::draft_room()
{
    stop_banner();
    const DraftClock c = s->draft_clock();
    const int year = w().upcoming_draft_year();
    if (!c.live) {
        bool any = false;
        for (const auto& d : w().draftHistory) any = any || d.year == year;
        if (has_draft_today()) ImGui::TextColored(kDim, "Today's picks are all made. Continue goes on to the next day.");
        else ImGui::TextColored(kDim, "The draft room opens on draft days (the Draft stops: round 1, then rounds 2-3, then the rest).");
        if (!any) return;
    } else {
        const std::string owner = tname(c.owner);
        ImGui::TextColored(c.yours ? kGold : ImVec4(1, 1, 1, 1), "Round %d, pick %d: %s %s", c.round, c.number, owner.c_str(),
                           c.yours ? "- you're on the clock" : "on the clock");
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%d picks left today (round%s %s), %d of them yours. Next pick makes one pick; Finish today lets every team, yours "
                           "included, make the rest.",
                           c.left, c.firstRound == c.lastRound ? "" : "s",
                           (c.firstRound == c.lastRound ? std::to_string(c.firstRound) : fmt("%d-%d", c.firstRound, c.lastRound)).c_str(), c.yoursLeft);
        ImGui::PopStyleColor();
        if (!c.yours && c.yoursLeft > 0) {
            if (ImGui::Button("To my pick")) start_job("Picks until yours is on the clock", [this] { s->draft_to_mine(); });
            ImGui::SameLine();
        }
        if (c.yours) {
            if (ImGui::Button("Let my staff pick")) start_job("Your staff pick", [this] { s->draft_next(); });
            ImGui::SameLine();
        }
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.20f, 0.18f, 1));
        if (ImGui::Button("Finish today (staff pick for you)")) start_continue();
        ImGui::PopStyleColor();
    }
    if (!draftMsg.empty()) ImGui::TextColored(kRed, "%s", draftMsg.c_str());
    ImGui::Dummy(ImVec2(0, 4));
    const float h = ImGui::GetContentRegionAvail().y;
    const float wHalf = ImGui::GetContentRegionAvail().x * 0.55f;
    // your board
    ImGui::BeginChild("board", ImVec2(wHalf, h));
    ImGui::TextColored(kGold, "Your board");
    ImGui::SameLine();
    ImGui::TextColored(kDim, "(your scouts' order; players still there; Tier = his round grade, vs = the consensus rank minus yours)");
    // #38: the public rank of each prospect (read once per pick, not every frame)
    static int consDay = -1;
    static std::size_t consPicks = 0;
    static std::map<std::string, int> cons;
    if (consDay != w().today || consPicks != w().draftHistory.size()) {
        consDay = w().today;
        consPicks = w().draftHistory.size();
        cons.clear();
        for (const auto& e : consensus_on(w(), 0, -1)) cons[e.playerId] = e.rank;
    }
    if (ImGui::BeginTable("board", c.yours ? 10 : 9, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* col : {"#", "Player", "Pos", "Age", "Ovr", "Pot", "Tier", "vs", "Grade"}) ImGui::TableSetupColumn(col);
        if (c.yours) ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 64);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        int shown = 0;
        for (const auto& b : s->draft_board()) {
            const Player* p = w().player(b.playerId);
            if (!p) continue;
            if (++shown > 80) break;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%d", b.rank);
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overall);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->potential(w().pd));
            ImGui::TableNextColumn();
            {
                const int tier = tier_of_value(w(), b.value);
                ImGui::TextUnformatted(tier <= 7 ? fmt("R%d", tier).c_str() : tier == 8 ? "PFA" : "-");
            }
            ImGui::TableNextColumn();
            {
                const int cr = cons.count(p->id) ? cons.at(p->id) : 0;
                if (cr > 0 && cr <= 200) ImGui::TextColored(cr - b.rank >= 15 ? kGold : kDim, "%+d", cr - b.rank);
                else ImGui::TextColored(kDim, "UR");
            }
            ImGui::TableNextColumn();
            if (c.yours) ImGui::TextUnformatted(s->pick_preview(p->id).letter.c_str()); // #76 Q6: your staff's grade before you confirm
            if (c.yours) {
                ImGui::TableNextColumn();
                ImGui::PushID(p->id.c_str());
                if (ImGui::SmallButton("Draft")) {
                    const std::string id = p->id;
                    start_job("Your pick", [this, id] {
                        const std::string err = s->draft_pick(id);
                        draftMsg = err.empty() ? "" : "Pick failed: " + err;
                    });
                }
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
    ImGui::SameLine();
    // the picks so far
    ImGui::BeginChild("picks", ImVec2(0, h));
    ImGui::TextColored(kGold, "The picks");
    if (ImGui::BeginTable("picks", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* col : {"Pick", "Rd", "Team", "Player", "Pos", "Tag", "Grades", "Why"}) ImGui::TableSetupColumn(col);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        const auto& hist = w().draftHistory;
        for (auto it = hist.rbegin(); it != hist.rend(); ++it) {
            const auto& d = *it;
            if (d.year != year) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(d.team == me() ? kGold : ImVec4(1, 1, 1, 1), "%d", d.number);
            ImGui::TableNextColumn();
            ImGui::Text("%d", d.round);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(d.team.c_str());
            ImGui::TableNextColumn();
            player_link(d.playerId);
            ImGui::TableNextColumn();
            if (const Player* p = w().player(d.playerId)) ImGui::TextUnformatted(p->position.c_str());
            // #38 6: reach or steal against the consensus and your board; #76: the instant grades; #109: the reason
            ImGui::TableNextColumn();
            const PickTags tags = s->pick_tags_of(d);
            ImGui::TextColored(kDim, "%s%s%s", tags.consensus.c_str(), tags.yours.empty() ? "" : " / ", tags.yours.c_str());
            ImGui::TableNextColumn();
            std::string grades;
            if (const PickGrade* g = s->pick_grades(d.playerId))
                for (const auto& n : g->night) grades += (grades.empty() ? "" : " ") + n.grader.substr(0, 1) + ":" + n.letter;
            ImGui::TextUnformatted(grades.c_str());
            if (ImGui::IsItemHovered())
                if (const PickGrade* g = s->pick_grades(d.playerId)) {
                    std::string tip;
                    for (const auto& n : g->night) tip += n.grader + " " + n.letter + ": " + n.reason + "\n";
                    ImGui::SetTooltip("%s", tip.c_str());
                }
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", d.reason.c_str());
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
}

void App::draft_results()
{
    stop_banner();
    int year = 0;
    for (const auto& d : w().draftHistory) year = std::max(year, d.year);
    if (!year) { ImGui::TextColored(kDim, "No draft yet."); return; }
    ImGui::Text("The %d draft: the first round and your picks", year);
    // #76 your class's grades; #109 the analysts' mocks against what happened
    for (const ClassGrade* cg : team_classes(w(), me()))
        if (cg->year == year) {
            std::string line;
            for (const auto& n : cg->night) line += (line.empty() ? "" : ", ") + n.grader + " " + n.letter;
            ImGui::TextColored(kGold, "Your class on draft night: %s%s", line.c_str(), cg->locked ? (", 3-year hindsight " + cg->grade3).c_str() : "");
        }
    for (const auto& r : mock_track_records(w()))
        if (r.mocks > 0) ImGui::TextColored(kDim, "%s: %.1f of 32 first-rounders right, %.1f exact (%d drafts)", r.name.c_str(), r.right, r.exact, r.mocks);
    if (ImGui::BeginTable("draft", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Pick", "Round", "Team", "Player", "Pos", "Note", "Grades", "Why"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& d : w().draftHistory) {
            if (d.year != year || (d.team != me() && d.round > 1)) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(d.team == me() ? kGold : ImVec4(1, 1, 1, 1), "%d", d.number);
            ImGui::TableNextColumn();
            ImGui::Text("%d", d.round);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(d.team.c_str());
            ImGui::TableNextColumn();
            player_link(d.playerId);
            ImGui::TableNextColumn();
            if (const Player* p = w().player(d.playerId)) ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", d.note.c_str());
            ImGui::TableNextColumn();
            std::string grades;
            if (const PickGrade* g = pick_grade_of(w(), d.playerId)) {
                for (const auto& n : g->night) grades += (grades.empty() ? "" : " ") + n.grader.substr(0, 1) + ":" + n.letter;
                if (!g->career.empty()) grades += "  hindsight " + (g->locked ? g->grade3 : g->career);
            }
            ImGui::TextUnformatted(grades.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", d.reason.c_str());
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Transactions

void App::free_agency()
{
    stop_banner();
    const int day = s->fa_bidding_day();
    const double within = w().faData.at("ask").value("acceptWithin", 0.03);
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    if (day >= 0)
        ImGui::TextWrapped("Free agency, day %d of %d. Make an offer: at the end of each day he signs with the best offer within reach of his ask "
                                 "(money and structure, then what he wants: role, coaching, contention, your reputation). Rivals raise when they see a "
                                 "contest. A player you bid on is yours: your staff bid for the rest.",
                           day, w().faData.value("activeDays", 40));
    else
        ImGui::TextWrapped("The main market is closed (it runs %d days from the league year's first day). Sign gives a player the contract the "
                                 "market sets for him now.",
                           w().faData.value("activeDays", 40));
    ImGui::PopStyleColor();
    const auto& outcomes = s->fa_outcomes();
    for (std::size_t i = outcomes.size() > 3 ? outcomes.size() - 3 : 0; i < outcomes.size(); ++i)
        ImGui::TextColored(outcomes[i].find("Signed") != std::string::npos ? kGreen : kGold, "%s", outcomes[i].c_str());
    std::vector<std::string> groups = {"All"};
    for (const auto& g : w().pd.groupOrder) groups.push_back(g);
    ImGui::SetNextItemWidth(140);
    if (ImGui::BeginCombo("Position", groups[static_cast<std::size_t>(faGroup)].c_str())) {
        for (int i = 0; i < static_cast<int>(groups.size()); ++i)
            if (ImGui::Selectable(groups[static_cast<std::size_t>(i)].c_str(), i == faGroup)) faGroup = i;
        ImGui::EndCombo();
    }
    // #14 C7: search by any stat or metric (the season the data hub opens on: last season's in the offseason)
    const int fSeason = hub_season();
    const AnPercentiles& fP = hub_pct(fSeason);
    std::vector<const Player*> fas;
    for (const auto& p : w().st.players)
        if (p.status == Status::FreeAgent && (faGroup == 0 || p.group == groups[static_cast<std::size_t>(faGroup)]) &&
            (!faFilter.on() || hub_passes(w(), fP, fSeason, p.id, faFilter)))
            fas.push_back(&p);
    std::stable_sort(fas.begin(), fas.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    Money out = 0;
    int nOut = 0;
    for (const auto& o : w().faOffers)
        if (o.team == me()) {
            out += o.apy;
            ++nOut;
        }
    ImGui::SameLine(0, 24);
    ImGui::Text("%zu free agents   Cap room %s; %d offer%s out (%s)", fas.size(), money(cap_room(w(), me(), cap_season(w()))).c_str(), nOut, nOut == 1 ? "" : "s",
                money(out).c_str());
    stat_filter("fafilter", faFilter);
    const float panel = day >= 0 ? 300.0f : 0.0f;
    if (faFilter.on()) {
        ImGui::SameLine();
        ImGui::TextColored(kDim, "on %d's numbers (a player with none - a rookie, no snaps - is left out)", fSeason);
    }
    if (ImGui::BeginTable("fa", 9, kTable, ImVec2(0, std::max(160.0f, ImGui::GetContentRegionAvail().y - panel)))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* c : {"Name", "Pos", "Age", "Ovr", "Last team"}) ImGui::TableSetupColumn(c);
        ImGui::TableSetupColumn(faFilter.on() ? fmt("Filter (%d)", fSeason).c_str() : "Filter");
        for (const char* c : {"His ask (from you)", "Your offer", ""}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(fas.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const Player* p = fas[static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                player_link(p->id);
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(p->position.c_str());
                ImGui::TableNextColumn();
                ImGui::Text("%d", p->age);
                ImGui::TableNextColumn();
                ImGui::Text("%d", p->overall);
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", w().files.at(p->id).lastTeam.c_str());
                ImGui::TableNextColumn();
                stat_cell(faFilter, fSeason, fP, p->id);
                ImGui::TableNextColumn();
                const Ask a = s->ask(p->id);
                if (a.apy > 0) ImGui::Text("%s x %d", money(a.apy).c_str(), std::max(1, a.years));
                else ImGui::TextColored(kDim, "-");
                ImGui::TableNextColumn();
                if (const FaOffer* o = s->fa_my_offer(p->id)) ImGui::TextColored(kGold, "%s x %d", money(o->apy).c_str(), o->years);
                else if (s->fa_held(p->id)) ImGui::TextColored(kDim, "withdrawn");
                ImGui::TableNextColumn();
                ImGui::PushID(p->id.c_str());
                if (day >= 0) {
                    if (ImGui::SmallButton(p->id == faPlayer ? "> open" : "Offer")) {
                        faPlayer = p->id;
                        faLoaded = false;
                        faResult.clear();
                    }
                } else if (ImGui::SmallButton("Sign")) {
                    const std::string name = p->name();
                    message = s->sign_free_agent(p->id);
                    if (message.empty()) message = "Signed " + name + ": " + money(w().contracts.at(p->id).apy()) + " a year";
                }
                ImGui::PopID();
            }
        ImGui::EndTable();
    }
    if (day < 0) return;
    // the offer panel
    const Player* cur = w().player(faPlayer);
    if (!cur || cur->status != Status::FreeAgent) {
        ImGui::TextColored(kDim, "Pick a player (Offer) to see his ask and who he's considering, and to make an offer.");
        if (!faResult.empty()) ImGui::TextColored(kGold, "%s", faResult.c_str());
        return;
    }
    const Ask a = s->ask(cur->id);
    const FaOffer* mine = s->fa_my_offer(cur->id);
    if (!faLoaded) {
        faOffer = Offer{};
        faOffer.years = mine ? mine->years : std::max(1, a.years);
        faOffer.apy = mine ? mine->apy : a.apy;
        faOffer.shape = mine ? mine->shape : "even";
        faOffer.voidYears = mine ? mine->voidYears : 0;
        faLoaded = true;
    }
    ImGui::SeparatorText(fmt("%s %s, %d, overall %d", cur->position.c_str(), cur->name().c_str(), cur->age, cur->overall).c_str());
    if (ImGui::BeginTable("faoffer", 2, ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableNextColumn();
        if (a.apy > 0) ImGui::Text("His ask from you: %s a year for %d year%s", money(a.apy).c_str(), std::max(1, a.years), a.years == 1 ? "" : "s");
        if (!a.why.empty()) ImGui::TextColored(kDim, "%s", a.why.c_str());
        ImGui::Text("Fit with you: %s   Interest: %s", overall_fit(w(), me(), cur->id).c_str(), interest_word(w(), me(), cur->id).c_str());
        player_tidbit_lines(cur->id, 2); // #14 C5: Scouting and Contract tidbits in the search
        const auto teams = teams_considering(w(), me(), cur->id);
        if (teams.empty()) ImGui::TextColored(kDim, "No offers in for him that you know of.");
        else {
            ImGui::Text("Teams he's considering (what your staff know):");
            for (const auto& c : teams) ImGui::BulletText("%s: %s", c.team == me() ? "You" : tname(c.team).c_str(), c.word.c_str());
        }
        if (mine) {
            const double pull = offer_pull(w(), *mine);
            ImGui::PushStyleColor(ImGuiCol_Text, pull >= 1.0 - within ? kGreen : kRed);
            if (pull >= 1.0 - within) ImGui::TextWrapped("Your offer is within his reach: he signs tonight unless a rival's pulls harder.");
            else ImGui::TextWrapped("Your offer is short of his reach (%.0f%%): his ask falls each day, but rivals may get there first.", pull * 100.0);
            ImGui::PopStyleColor();
        }
        ImGui::TableNextColumn();
        float apyM = static_cast<float>(static_cast<double>(faOffer.apy) / 1e6);
        ImGui::SetNextItemWidth(200);
        if (ImGui::InputFloat("Per year ($M)", &apyM, 0.25f, 1.0f, "%.2f")) faOffer.apy = static_cast<Money>(std::max(0.0f, apyM) * 1e6);
        ImGui::SetNextItemWidth(200);
        ImGui::SliderInt("Years", &faOffer.years, 1, 6);
        static const char* shapes[] = {"cap_friendly", "even", "team_friendly", "max_guarantees"};
        static const char* shapeNames[] = {"Cap-friendly (back-loaded)", "Even", "Team-friendly", "Max guarantees"};
        int sh = 1;
        for (int i = 0; i < 4; ++i)
            if (faOffer.shape == shapes[i]) sh = i;
        ImGui::SetNextItemWidth(260);
        if (ImGui::Combo("Shape", &sh, shapeNames, 4)) faOffer.shape = shapes[sh];
        ImGui::SetNextItemWidth(200);
        ImGui::SliderInt("Void years", &faOffer.voidYears, 0, 4);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.45f, 0.25f, 1));
        if (ImGui::Button(mine ? "Change offer" : "Make offer")) {
            const std::string err = s->fa_offer(cur->id, faOffer);
            faResult = err.empty() ? fmt("Offer out: %d year%s at %s a year", faOffer.years, faOffer.years == 1 ? "" : "s", money(faOffer.apy).c_str()) : err;
        }
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::BeginDisabled(!mine);
        if (ImGui::Button("Withdraw")) {
            const std::string err = s->fa_withdraw(cur->id);
            faResult = err.empty() ? "Offer withdrawn (your staff stay off him this league year; other teams still bid)" : err;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        const bool been = visited(w(), me(), cur->id);
        ImGui::BeginDisabled(been);
        if (ImGui::Button(been ? "Visited" : "Visit")) {
            const std::string err = s->fa_visit(cur->id);
            faResult = err.empty() ? "He accepted the visit: his interest in you rises" : "Visit: " + err;
        }
        ImGui::EndDisabled();
        if (!faResult.empty()) ImGui::TextWrapped("%s", faResult.c_str());
        ImGui::EndTable();
    }
}

void App::trades()
{
    stop_banner();
    if (w().afterTradeDeadline && w().part() == "regular") ImGui::TextColored(kRed, "The trade deadline has passed.");
    ImGui::SeparatorText("Offers to you");
    bool any = false;
    for (const auto& o : s->offers()) {
        if (!o.open && o.day < w().today - 30) continue;
        any = true;
        ImGui::PushID(o.id);
        std::string give, get;
        for (const auto& id : o.proposal.fromPlayers)
            if (const Player* p = w().player(id)) get += (get.empty() ? "" : ", ") + p->position + " " + p->name() + fmt(" (%d)", p->overall);
        for (const auto& id : o.proposal.toPlayers)
            if (const Player* p = w().player(id)) give += (give.empty() ? "" : ", ") + p->position + " " + p->name() + fmt(" (%d)", p->overall);
        for (const auto& pk : o.proposal.fromPicks) get += (get.empty() ? "" : ", ") + std::string("pick ") + pk;
        for (const auto& pk : o.proposal.toPicks) give += (give.empty() ? "" : ", ") + std::string("pick ") + pk;
        ImGui::TextColored(o.open ? kGold : kDim, "%s: you get %s; you give %s", tname(o.proposal.from).c_str(), get.c_str(), give.c_str());
        ImGui::TextColored(kDim, "  Staff: %s%s   %s", o.staffAccept ? "accept" : "reject", o.staffWhy.empty() ? "" : (" (" + o.staffWhy + ")").c_str(), o.status.c_str());
        if (o.open) {
            if (ImGui::SmallButton("Accept")) { message = s->accept_offer(o.id); if (message.empty()) message = "Trade done."; }
            ImGui::SameLine();
            if (ImGui::SmallButton("Reject")) message = s->reject_offer(o.id);
        }
        ImGui::PopID();
    }
    if (!any) ImGui::TextColored(kDim, "No offers.");
    std::vector<std::string> others;
    for (const auto& t : w().L.teams)
        if (t.id != me()) others.push_back(t.id);
    // #14 C7: the trade finder - every other club's players by any stat or metric
    ImGui::SetNextItemOpen(tradeFindOpen, ImGuiCond_Always);
    tradeFindOpen = ImGui::CollapsingHeader("Trade finder: search the league by any stat or metric");
    if (tradeFindOpen) {
        std::vector<std::string> groups = {"All"};
        for (const auto& g : w().pd.groupOrder) groups.push_back(g);
        tradeFindGroup = std::clamp(tradeFindGroup, 0, static_cast<int>(groups.size()) - 1);
        ImGui::SetNextItemWidth(120);
        if (ImGui::BeginCombo("##tfpos", groups[static_cast<std::size_t>(tradeFindGroup)].c_str())) {
            for (int i = 0; i < static_cast<int>(groups.size()); ++i)
                if (ImGui::Selectable(groups[static_cast<std::size_t>(i)].c_str(), i == tradeFindGroup)) tradeFindGroup = i;
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        stat_filter("tradefilter", tradeFilter);
        const int fSeason = hub_season();
        const AnPercentiles& fP = hub_pct(fSeason);
        struct Hit {
            const Player* p;
            double v;
            float pct;
        };
        std::vector<Hit> hits;
        if (tradeFilter.on()) {
            bool low = false;
            for (const auto& st : hub_stats(w()))
                if (st.key == tradeFilter.key) low = st.lowBetter;
            for (const auto& p : w().st.players) {
                if (p.status != Status::Roster || p.teamId.empty() || p.teamId == me()) continue;
                if (tradeFindGroup > 0 && p.group != groups[static_cast<std::size_t>(tradeFindGroup)]) continue;
                if (!hub_passes(w(), fP, fSeason, p.id, tradeFilter)) continue;
                Hit h{&p, 0, -1};
                hub_stat_value(w(), fP, fSeason, p.id, tradeFilter.key, h.v, h.pct);
                hits.push_back(h);
            }
            std::stable_sort(hits.begin(), hits.end(), [&](const Hit& a, const Hit& b) {
                if (a.pct != b.pct) return a.pct > b.pct;
                return low ? a.v < b.v : a.v > b.v;
            });
            ImGui::SameLine();
            ImGui::TextColored(kDim, "%zu player%s (%d's numbers)", hits.size(), hits.size() == 1 ? "" : "s", fSeason);
        } else ImGui::TextColored(kDim, "Pick a stat or metric to search every other club's roster.");
        const float rows = std::min(9.0f, static_cast<float>(hits.size()) + 1.0f);
        if (!hits.empty() && ImGui::BeginTable("tfind", 7, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, rows * ImGui::GetFrameHeight() + 6))) {
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthFixed, 190);
            ImGui::TableSetupColumn("Pos", ImGuiTableColumnFlags_WidthFixed, 70);
            ImGui::TableSetupColumn("Age", ImGuiTableColumnFlags_WidthFixed, 35);
            ImGui::TableSetupColumn("Ovr", ImGuiTableColumnFlags_WidthFixed, 35);
            ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 45);
            ImGui::TableSetupColumn("Filter", ImGuiTableColumnFlags_WidthFixed, 150);
            ImGui::TableSetupColumn("Your director", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableHeadersRow();
            const bool director = director_quality(w(), me()) >= 0;
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(hits.size()));
            while (clip.Step())
                for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                    const Player* p = hits[static_cast<std::size_t>(i)].p;
                    ImGui::TableNextRow();
                    ImGui::PushID(p->id.c_str());
                    ImGui::TableNextColumn();
                    player_link(p->id);
                    ImGui::TableNextColumn();
                    ImGui::TextUnformatted(p->position.c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", p->age);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", p->overall);
                    ImGui::TableNextColumn();
                    if (ImGui::SmallButton(p->teamId.c_str())) {
                        // open the proposal with his club, him on the get side
                        for (int k = 0; k < static_cast<int>(others.size()); ++k)
                            if (others[static_cast<std::size_t>(k)] == p->teamId) tradeTeam = k;
                        getSel = {p->id};
                        tradeResult.clear();
                    }
                    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Propose a trade for him with %s", tname(p->teamId).c_str());
                    ImGui::TableNextColumn();
                    stat_cell(tradeFilter, fSeason, fP, p->id);
                    ImGui::TableNextColumn();
                    if (!director) ImGui::TextColored(kDim, "no director");
                    else {
                        const auto tb = player_tidbits(w(), me(), p->id);
                        if (tb.empty()) ImGui::TextColored(kDim, "-");
                        else {
                            ImGui::TextColored(kGold, "%s:", tb.front().tag.c_str());
                            ImGui::SameLine();
                            ImGui::TextUnformatted(tb.front().text.c_str());
                            if (ImGui::IsItemHovered()) {
                                std::string all;
                                for (const auto& t : tb) all += t.tag + ": " + t.text + "\n";
                                ImGui::SetTooltip("%s", all.c_str());
                            }
                        }
                    }
                    ImGui::PopID();
                }
            ImGui::EndTable();
        }
    }
    ImGui::SeparatorText("Propose a trade");
    tradeTeam = std::clamp(tradeTeam, 0, static_cast<int>(others.size()) - 1);
    const std::string them = others[static_cast<std::size_t>(tradeTeam)];
    ImGui::SetNextItemWidth(300);
    if (ImGui::BeginCombo("With", tname(them).c_str())) {
        for (int i = 0; i < static_cast<int>(others.size()); ++i)
            if (ImGui::Selectable(tname(others[static_cast<std::size_t>(i)]).c_str(), i == tradeTeam)) { tradeTeam = i; getSel.clear(); tradeResult.clear(); }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button("Propose")) {
        TradeProposal t;
        t.to = them;
        t.fromPlayers.assign(giveSel.begin(), giveSel.end());
        t.toPlayers.assign(getSel.begin(), getSel.end());
        std::string res;
        const TradeValuation v = s->propose_trade(t, res);
        tradeResult = res.empty() ? "Accepted: trade done." : res;
        if (res.empty()) { giveSel.clear(); getSel.clear(); }
        else tradeResult += fmt("  (they value it: give %.1f, get %.1f)", v.give, v.get);
    }
    if (!tradeResult.empty()) ImGui::TextColored(kGold, "%s", tradeResult.c_str());
    const float half = ImGui::GetContentRegionAvail().x * 0.5f - 6;
    auto side = [&](const char* id, const std::string& team, std::set<std::string>& sel) {
        ImGui::BeginChild(id, ImVec2(half, ImGui::GetContentRegionAvail().y), ImGuiChildFlags_Borders);
        ImGui::TextColored(kGold, "%s", team == me() ? "You give" : ("You get from " + team).c_str());
        auto ps = w().on_team(team, Status::Roster);
        std::stable_sort(ps.begin(), ps.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
        for (const Player* p : ps) {
            bool on = sel.count(p->id) > 0;
            if (ImGui::Checkbox(fmt("%s %s %d (%d)##%s", p->position.c_str(), p->name().c_str(), p->overall, p->age, p->id.c_str()).c_str(), &on)) {
                if (on) sel.insert(p->id);
                else sel.erase(p->id);
            }
        }
        ImGui::EndChild();
    };
    side("##give", me(), giveSel);
    ImGui::SameLine();
    side("##get", them, getSel);
}

void App::transaction_log()
{
    // #86: the one log, filtered - by club (a team page's Transactions tab is this opened on the club), type, the other
    // club, season and picks only; kinds in no type are your own club's business ("Other", your club only)
    std::vector<std::string> clubs;
    for (const auto& t : w().L.teams) clubs.push_back(t.id);
    auto club_label = [&](int i) { return i == 0 ? std::string("Your club") : i == 1 ? std::string("League-wide") : tname(clubs[static_cast<std::size_t>(i - 2)]); };
    auto other_label = [&](int i) { return i == 0 ? std::string("Any") : tname(clubs[static_cast<std::size_t>(i - 1)]); };
    const auto types = tx_types(w());
    ImGui::SetNextItemWidth(200);
    if (ImGui::BeginCombo("Club##tx", club_label(txTeam).c_str())) {
        for (int i = 0; i < static_cast<int>(clubs.size()) + 2; ++i)
            if (ImGui::Selectable(club_label(i).c_str(), i == txTeam)) txTeam = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(200);
    const std::string typeLabel = txType == 0 ? "Every type" : txType <= static_cast<int>(types.size()) ? types[static_cast<std::size_t>(txType - 1)].label : "Other";
    if (ImGui::BeginCombo("Type##tx", typeLabel.c_str())) {
        if (ImGui::Selectable("Every type", txType == 0)) txType = 0;
        for (int i = 0; i < static_cast<int>(types.size()); ++i)
            if (ImGui::Selectable(types[static_cast<std::size_t>(i)].label.c_str(), txType == i + 1)) txType = i + 1;
        if (ImGui::Selectable("Other (your club only)", txType == static_cast<int>(types.size()) + 1)) txType = static_cast<int>(types.size()) + 1;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(200);
    if (ImGui::BeginCombo("With##tx", other_label(txOther).c_str())) {
        for (int i = 0; i <= static_cast<int>(clubs.size()); ++i)
            if (ImGui::Selectable(other_label(i).c_str(), i == txOther)) txOther = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(90);
    ImGui::InputInt("Season (-1 all)", &txSeason, 0);
    ImGui::SameLine();
    ImGui::Checkbox("Picks only", &txPicks);
    TxFilter f;
    f.team = txTeam == 0 ? me() : txTeam == 1 ? std::string() : clubs[static_cast<std::size_t>(txTeam - 2)];
    f.type = txType == 0 ? "" : txType <= static_cast<int>(types.size()) ? types[static_cast<std::size_t>(txType - 1)].id : "other";
    f.other = txOther == 0 ? "" : clubs[static_cast<std::size_t>(txOther - 1)];
    f.season = txSeason;
    f.picksOnly = txPicks;
    f.max = 2000;
    if (!f.team.empty() && !f.other.empty() && (f.type.empty() || f.type == "trades")) {
        ImGui::TextColored(kGold, "%s", s->trades_summary(f.team, f.other).line.c_str());
        if (f.team == me()) {
            const std::string line = s->trade_history_line(f.other);
            if (!line.empty()) ImGui::TextColored(kDim, "On the trade screen: %s", line.c_str());
        }
    }
    const std::vector<TxRow> list = s->transactions(f);
    if (ImGui::BeginTable("tx", 5, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Date", "Club", "Kind", "Player", "Detail"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(list.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const TxRow& t = list[static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", date_label(t.day).c_str());
                ImGui::TableNextColumn();
                ImGui::Text("%s%s%s", t.team.c_str(), t.other.empty() ? "" : " / ", t.other.c_str());
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(t.kind.c_str());
                ImGui::TableNextColumn();
                ImGui::PushID(i);
                if (!t.playerId.empty()) player_link(t.playerId);
                ImGui::PopID();
                ImGui::TableNextColumn();
                if (!t.trade) {
                    ImGui::TextUnformatted(t.line.c_str());
                    continue;
                }
                // a deal: what each side gave, its GM, the signing grades and the hindsight grade, the winner picked out
                for (const TradeSide& sd : t.sides) {
                    std::string gave;
                    for (const auto& id : sd.players)
                        if (const Player* p = w().player(id)) gave += (gave.empty() ? "" : ", ") + p->position + " " + p->name();
                    for (const auto& id : sd.picks) gave += (gave.empty() ? "" : ", ") + std::string("pick ") + id;
                    std::string signing;
                    for (const auto& g : sd.signing) signing += (signing.empty() ? "" : " ") + g;
                    const bool won = t.winner == sd.team;
                    ImGui::TextColored(won ? kGreen : ImVec4(1, 1, 1, 1), "%s (%s) gave %s · at signing %s · hindsight %s%s", sd.team.c_str(), holder_name(w(), sd.gm).c_str(),
                                       gave.empty() ? "nothing" : gave.c_str(), signing.empty() ? "-" : signing.c_str(), sd.hindsight.empty() ? "-" : sd.hindsight.c_str(),
                                       sd.hindsight.empty() || sd.settled ? "" : " (running)");
                }
                if (t.winner == "even") ImGui::TextColored(kDim, "even");
            }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- League

void App::standings_screen(bool compact)
{
    const Standings& st = table();
    for (const auto& conf : w().L.conferences) {
        if (!compact) ImGui::SeparatorText(conf.name.c_str());
        for (const auto& div : w().L.divisions) {
            if (div.conferenceId != conf.id) continue;
            if (compact) {
                bool ours = false;
                for (const auto& t : div.teams) ours = ours || t == me();
                if (!ours) continue;
            }
            if (ImGui::BeginTable(div.id.c_str(), compact ? 3 : 8, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit)) {
                ImGui::TableSetupColumn(div.name.c_str(), ImGuiTableColumnFlags_WidthFixed, compact ? 200.f : 260.f);
                for (const char* c : {"W-L-T", "Pct", "PF", "PA", "Div", "Conf", "Seed"}) {
                    if (compact && std::strcmp(c, "PF") == 0) break;
                    ImGui::TableSetupColumn(c);
                }
                ImGui::TableHeadersRow();
                std::vector<const TeamRecord*> rows;
                for (const auto& r : st.teams)
                    if (std::find(div.teams.begin(), div.teams.end(), r.teamId) != div.teams.end()) rows.push_back(&r);
                std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->divRank && b->divRank ? a->divRank < b->divRank : a->pct() > b->pct(); });
                for (const TeamRecord* r : rows) {
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    logo_icon(logo_key(w(), r->teamId), 18);
                    ImGui::SameLine();
                    ImGui::TextColored(r->teamId == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(r->teamId).c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%d-%d-%d", r->w, r->l, r->t);
                    ImGui::TableNextColumn();
                    ImGui::Text("%.3f", r->pct());
                    if (compact) continue;
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", r->pf);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", r->pa);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d-%d", r->divW, r->divL);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d-%d", r->confW, r->confL);
                    ImGui::TableNextColumn();
                    if (r->seed) ImGui::Text("%d", r->seed);
                }
                ImGui::EndTable();
            }
        }
    }
    if (!compact && !w().history.empty() && w().history.back().season == w().year.season && w().history.back().complete) {
        const auto& b = w().history.back().bracket;
        ImGui::SeparatorText("Playoffs");
        for (const auto& r : b.rounds) {
            ImGui::TextColored(kGold, "%s", r.name.c_str());
            for (const auto& g : r.games) ImGui::BulletText("%s %d at %s %d", tname(g.away).c_str(), g.awayScore, tname(g.home).c_str(), g.homeScore);
        }
        if (!b.champion.empty()) ImGui::TextColored(kGold, "Champion: %s", tname(b.champion).c_str());
    }
}

void App::schedule()
{
    const int weeks = static_cast<int>(w().year.weekGames.size());
    if (weeks == 0) { ImGui::TextColored(kDim, "No schedule yet."); return; }
    if (!schedule_released(w())) {
        // #132 Q6: before the release day the opponents are known (the formula) but not the dates
        int release = 0;
        for (const auto& e : w().year.events)
            if (e.id == "schedule_release") release = e.day;
        ImGui::TextColored(kDim, "The schedule is released on %s. Your opponents are set by the formula; the dates come then.", date_label(release).c_str());
        if (ImGui::BeginTable("opponents", 2, kTable)) {
            ImGui::TableSetupColumn("Home", ImGuiTableColumnFlags_WidthFixed, 300);
            ImGui::TableSetupColumn("Away", ImGuiTableColumnFlags_WidthFixed, 300);
            ImGui::TableHeadersRow();
            std::vector<std::string> home, away;
            for (const auto& g : w().season.schedule.games) {
                if (g.home == me()) home.push_back(tname(g.away));
                if (g.away == me()) away.push_back(tname(g.home));
            }
            std::sort(home.begin(), home.end());
            std::sort(away.begin(), away.end());
            for (std::size_t i = 0; i < std::max(home.size(), away.size()); ++i) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(i < home.size() ? home[i].c_str() : "");
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(i < away.size() ? away[i].c_str() : "");
            }
            ImGui::EndTable();
        }
        return;
    }
    schedWeek = std::clamp(schedWeek, 1, weeks);
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Week", &schedWeek, 1, weeks);
    ImGui::SameLine();
    if (ImGui::SmallButton("This week")) schedWeek = std::max(1, w().current_week());
    ImGui::SameLine();
    ImGui::TextColored(kDim, "%s", date_label(w().year.weekGames[static_cast<std::size_t>(schedWeek - 1)]).c_str());
    const bool lines = s->lines_on(); // #126: the book's line under the teams
    if (ImGui::BeginTable("sched", lines ? 5 : 4, kTable)) {
        ImGui::TableSetupColumn("Away", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Home", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Slot", ImGuiTableColumnFlags_WidthFixed, 120); // #132 Q2
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 80);
        if (lines) ImGui::TableSetupColumn("Line", ImGuiTableColumnFlags_WidthFixed, 360);
        ImGui::TableHeadersRow();
        for (const auto& g : w().season.schedule.games) {
            if (g.week != schedWeek) continue;
            const GameResult* r = nullptr;
            for (const auto& x : w().season.results)
                if (x.gameId == g.id) r = &x;
            ImGui::TableNextRow();
            const ImVec4 c = g.home == me() || g.away == me() ? kGold : ImVec4(1, 1, 1, 1);
            ImGui::TableNextColumn();
            logo_icon(logo_key(w(), g.away), 18);
            ImGui::SameLine();
            ImGui::TextColored(c, "%s%s", tname(g.away).c_str(), r ? fmt("  %d", r->awayScore).c_str() : "");
            ImGui::TableNextColumn();
            logo_icon(logo_key(w(), g.home), 18);
            ImGui::SameLine();
            ImGui::TextColored(c, "%s%s", tname(g.home).c_str(), r ? fmt("  %d", r->homeScore).c_str() : "");
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s%s", g.slot.c_str(), g.flexed ? " (flexed)" : "");
            ImGui::TableNextColumn();
            ImGui::PushID(g.id.c_str());
            if (r && s->engine().box(g.id) && ImGui::SmallButton("box score")) boxGame = g.id;
            ImGui::PopID();
            if (lines) {
                ImGui::TableNextColumn();
                if (const GameLine* l = s->line(g.id)) {
                    const std::string res = line_result_text(w(), *l), open = line_open_text(w(), *l);
                    ImGui::TextColored(r ? kDim : ImVec4(1, 1, 1, 1), "%s", (res.empty() ? line_text(w(), *l) : res).c_str());
                    if (!open.empty() && res.empty()) {
                        ImGui::SameLine();
                        ImGui::TextColored(kDim, "(%s)", open.c_str());
                    }
                    if (ImGui::IsItemHovered() || ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem)) {
                        std::string tip;
                        for (const auto& m : l->moves) tip += date_label(m.day).substr(0, 6) + "  " + m.why + "\n";
                        if (!l->weather.empty()) tip += "Forecast: " + l->weather + "\n";
                        char pub[64];
                        std::snprintf(pub, sizeof pub, "Bets on %s: %.0f %%", w().L.team(l->home).name.c_str(), 100.0 * l->publicHome);
                        tip += pub;
                        ImGui::SetTooltip("%s", tip.c_str());
                    }
                } else ImGui::TextColored(kDim, "-");
            }
        }
        ImGui::EndTable();
    }
}

// #126 the futures page: the book's preseason win totals, title and division odds (opened and now), graded at the
// season's end, beside the experts' preseason picks (#55, not built yet), and each team's record against the spread
void App::futures_screen()
{
    if (!s->lines_on()) { ImGui::TextColored(kDim, "Betting lines are off in this league (league setting)."); return; }
    const FuturesBoard* F = s->futures();
    if (!F) { ImGui::TextColored(kDim, "The book opens its futures the Monday before week 1."); return; }
    ImGui::TextColored(kGold, "%s futures, %d", book_name(w()).c_str(), F->season);
    ImGui::TextColored(kDim, "Opened %s, last moved %s. The experts' preseason picks (#55) aren't built yet.", date_label(F->openDay).c_str(), date_label(F->updatedDay).c_str());
    if (F->graded)
        ImGui::Text("Graded: champion %s; win totals %d over, %d under, %d push; off by %.1f wins a team", F->champion.empty() ? "-" : tname(F->champion).c_str(), F->overs, F->unders,
                    F->pushes, F->winTotalMiss);
    auto ml = [](int v) { return v > 0 ? "+" + std::to_string(v) : std::to_string(v); };
    if (ImGui::BeginTable("futures", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 240);
        ImGui::TableSetupColumn("Win total", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Projected", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Title (opened)", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("Division (opened)", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("ATS", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("O/U", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Result", ImGuiTableColumnFlags_WidthFixed, 140);
        ImGui::TableHeadersRow();
        std::vector<const FutureRow*> rows;
        for (const auto& r : F->rows) rows.push_back(&r);
        std::stable_sort(rows.begin(), rows.end(), [](const FutureRow* a, const FutureRow* b) { return a->titleChance > b->titleChance; });
        for (const FutureRow* r : rows) {
            const AtsRecord a = s->ats(r->team);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(r->team == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(r->team).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", r->winTotal);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", r->projWins);
            ImGui::TableNextColumn();
            ImGui::Text("%s (%s)", ml(r->titleOdds).c_str(), ml(r->titleOddsOpen).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%s (%s)", ml(r->divOdds).c_str(), ml(r->divOddsOpen).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d-%d-%d", a.covers, a.fails, a.pushes);
            ImGui::TableNextColumn();
            ImGui::Text("%d-%d-%d", a.overs, a.unders, a.ouPushes);
            ImGui::TableNextColumn();
            if (F->graded) ImGui::Text("%d wins, %s%s", r->wins, r->winTotalResult.c_str(), r->wonTitle ? ", champion" : r->wonDivision ? ", division" : "");
        }
        ImGui::EndTable();
    }
}

void App::news()
{
    // #118 search: news, the Transaction log and History, results grouped
    ImGui::SetNextItemWidth(320);
    if (ImGui::InputTextWithHint("##search", "Search a name, a team or a season", searchBuf, sizeof searchBuf, ImGuiInputTextFlags_EnterReturnsTrue)) searchFor = searchBuf;
    ImGui::SameLine();
    if (ImGui::Button("Search")) searchFor = searchBuf;
    if (!searchFor.empty()) {
        ImGui::SameLine();
        if (ImGui::SmallButton("Clear search")) { searchFor.clear(); searchBuf[0] = 0; }
        const auto hits = s->search(searchFor);
        if (hits.empty()) ImGui::TextColored(kDim, "Nothing found for \"%s\".", searchFor.c_str());
        std::string group;
        for (std::size_t i = 0; i < hits.size(); ++i) {
            const SearchHit& h = hits[i];
            if (h.group != group) ImGui::TextColored(kGold, "%s", (group = h.group).c_str());
            ImGui::PushID(static_cast<int>(i));
            if (w().player(h.id)) {
                ImGui::Bullet();
                player_link(h.id);
                ImGui::SameLine();
                ImGui::TextColored(kDim, "%s", h.text.c_str());
            } else ImGui::BulletText("%s%s", h.day >= 0 ? (date_label(h.day) + "  ").c_str() : "", h.text.c_str());
            ImGui::PopID();
        }
        ImGui::Separator();
    }
    // #118 the filters (remembered: each change goes to the session), Reset, the headline muting
    NewsPrefs np = s->news_prefs();
    bool changed = false;
    const auto groups = news_groups(w());
    ImGui::TextColored(kDim, "Groups (none ticked = all):");
    for (std::size_t i = 0; i < groups.size(); ++i) {
        bool on = np.groups.count(groups[i].id) > 0;
        if (i % 5 != 0) ImGui::SameLine();
        if (ImGui::Checkbox(groups[i].label.c_str(), &on)) {
            if (on) np.groups.insert(groups[i].id);
            else np.groups.erase(groups[i].id);
            changed = true;
        }
    }
    bool mine = np.team == me();
    if (ImGui::Checkbox("My team only", &mine)) { np.team = mine ? me() : ""; changed = true; }
    ImGui::SameLine();
    changed |= ImGui::Checkbox("My division", &np.myDivision);
    ImGui::SameLine();
    changed |= ImGui::Checkbox("My shortlists", &np.shortlists);
    ImGui::SameLine();
    changed |= ImGui::Checkbox("Following", &np.following);
    ImGui::SameLine();
    if (ImGui::SmallButton("Reset")) s->reset_news();
    if (changed) message = s->set_news_filters(np);
    if (ImGui::TreeNode("Keep out of my headlines (Home card, recap, tickers; your own team's news always shows)")) {
        std::vector<std::string> muted(np.muted.begin(), np.muted.end());
        bool mchanged = false;
        for (const auto& g : groups) {
            bool m = np.muted.count(g.id) > 0;
            if (ImGui::Checkbox(("##mute" + g.id).c_str(), &m)) {
                if (m) muted.push_back(g.id);
                else muted.erase(std::remove(muted.begin(), muted.end(), g.id), muted.end());
                mchanged = true;
            }
            ImGui::SameLine();
            ImGui::TextUnformatted(g.label.c_str());
        }
        if (mchanged) message = s->mute_headlines(muted);
        ImGui::TreePop();
    }
    std::map<std::string, std::string> label;
    for (const auto& g : groups) label[g.id] = g.label;
    if (ImGui::BeginTable("news", 4, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Group", ImGuiTableColumnFlags_WidthFixed, 150);
        ImGui::TableSetupColumn("Headline", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int i = 0;
        for (const NewsRow& it : s->news(400)) {
            ++i;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(it.day).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(it.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s%s", label[it.group].c_str(), it.rumour ? " (rumour)" : "");
            ImGui::TableNextColumn();
            ImGui::TextColored(it.tier == "headline" ? kGold : ImVec4(1, 1, 1, 1), "%s", it.headline.c_str());
            if (it.kind == "season_review") { // #124: the headline links to the review
                ImGui::SameLine();
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::SmallButton("Read it")) { go("League", "Season review"); reviewSeason = 0; reviewTeam.clear(); }
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }
}

// #124 the season in review: the tabs (the first a club's season, with the team picker), the almanac's seasons
void App::season_review_screen()
{
    const std::vector<int> seasons = s->season_reviews();
    if (seasons.empty()) { ImGui::TextColored(kDim, "The season in review opens the day after the awards."); return; }
    const std::string key = std::to_string(reviewSeason) + "|" + reviewTeam + "|" + std::to_string(w().today);
    if (key != reviewKey) { reviewPage = s->season_review(reviewSeason, reviewTeam); reviewKey = key; }
    if (!reviewPage.is_object()) return;
    const OJson& r = reviewPage;
    ImGui::SetNextItemWidth(120);
    if (ImGui::BeginCombo("Season", std::to_string(r.value("season", 0)).c_str())) {
        for (auto it = seasons.rbegin(); it != seasons.rend(); ++it)
            if (ImGui::Selectable(std::to_string(*it).c_str(), *it == r.value("season", 0))) reviewSeason = *it;
        ImGui::EndCombo();
    }
    ImGui::SameLine(0, 20);
    ImGui::SetNextItemWidth(260);
    const std::string team = r.value("team", "");
    if (ImGui::BeginCombo("Team", team.empty() ? "-" : tname(team).c_str())) {
        for (const auto& t : r.at("picker"))
            if (ImGui::Selectable(t.value("name", "").c_str(), t.value("id", "") == team)) reviewTeam = t.value("id", "");
        ImGui::EndCombo();
    }
    ImGui::TextColored(kGold, "%s", r.value("title", "").c_str());
    if (ImGui::BeginTabBar("##review")) {
        for (const auto& t : r.at("tabs")) {
            if (!ImGui::BeginTabItem((t.value("title", "") + "##" + t.value("id", "")).c_str())) continue;
            ImGui::BeginChild("##reviewTab", ImVec2(0, ImGui::GetContentRegionAvail().y));
            int k = 0;
            for (const auto& sec : t.at("sections")) {
                ImGui::SeparatorText(sec.value("title", "").c_str());
                if (sec.contains("note")) ImGui::TextColored(kDim, "%s", sec.value("note", "").c_str());
                for (const auto& c : sec.at("cards")) {
                    ImGui::PushID(k++);
                    ImGui::TextColored(kGold, "%s", c.value("title", "").c_str());
                    ImGui::TextWrapped("%s", c.value("blurb", "").c_str());
                    for (const auto& l : c.value("links", OJson::array()))
                        if (l.value("kind", "") == "player") { ImGui::SameLine(); player_link(l.value("id", "")); }
                    ImGui::PopID();
                }
            }
            if (ImGui::CollapsingHeader("Not built yet")) {
                for (const auto& n : r.at("notBuilt")) ImGui::BulletText("%s", n.get<std::string>().c_str());
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}

// News -> Voices (#56 posts, #121 the fans' lines and Monday talk radio, #122 community work), and your Q6 social media
// line and #122 community programme.
void App::voices()
{
    const std::string team = voicesLeague ? "" : me();
    ImGui::Checkbox("League (off: my team)", &voicesLeague);
    ImGui::SameLine(0, 30);
    ImGui::Text("Social media line: %s", social_line_label(w(), social_line(w(), me())).c_str());
    for (const char* l : {"open", "careful", "locked"}) {
        ImGui::SameLine();
        if (ImGui::SmallButton(fmt("%s##line", social_line_label(w(), l).c_str()).c_str())) {
            const std::string why = s->set_social_line(l);
            voicesMsg = why;
        }
    }
    ImGui::SameLine(0, 30);
    ImGui::Text("Community programme: %s", community_programme_choice(w(), me()).c_str());
    for (const char* c : {"run", "skip", "staff"}) {
        ImGui::SameLine();
        if (ImGui::SmallButton(fmt("%s##prog", c).c_str())) s->set_community_programme(c);
    }
    if (!voicesMsg.empty()) ImGui::TextColored(kRed, "%s", voicesMsg.c_str());
    const float h = ImGui::GetContentRegionAvail().y;
    ImGui::SeparatorText("Posts");
    if (ImGui::BeginTable("posts", 4, kTable, ImVec2(0, h * 0.45f))) {
        for (const char* c : {"Date", "Player", "Post", "After"}) ImGui::TableSetupColumn(c, std::string(c) == "Post" ? ImGuiTableColumnFlags_WidthStretch : 0);
        ImGui::TableHeadersRow();
        for (const Post* p : posts_feed(w(), team, 300)) {
            const Player* pl = w().player(p->playerId);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(p->day).c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<const void*>(p));
            if (pl) player_link(p->playerId);
            else ImGui::TextUnformatted(p->playerId.c_str());
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextColored(p->tone == "positive" ? ImVec4(1, 1, 1, 1) : p->tone == "neutral" ? kDim : kRed, "%s", p->text.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", p->cause.c_str());
        }
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Fans");
    if (ImGui::BeginTable("fanlines", 4, kTable, ImVec2(0, h * 0.25f))) {
        for (const char* c : {"Date", "Team", "Fans", "Line"}) ImGui::TableSetupColumn(c, std::string(c) == "Line" ? ImGuiTableColumnFlags_WidthStretch : 0);
        ImGui::TableHeadersRow();
        for (const FanLine* f : fan_lines(w(), team, 200)) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(f->day).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f->team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f->type.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(f->moved >= 0 ? kGreen : kRed, "%s", f->text.c_str());
        }
        ImGui::EndTable();
    }
    if (const RadioShow* r = latest_radio(w(), me())) {
        ImGui::SeparatorText(fmt("Talk radio, %s", date_label(r->day).c_str()).c_str());
        for (const auto& c : r->calls) ImGui::TextWrapped("%s", c.second.c_str());
    }
    ImGui::SeparatorText("Community work this season");
    for (const CommunityEvent* e : community_events(w(), team, w().year.season)) ImGui::Text("%s  %s", date_label(e->day).c_str(), e->text.c_str());
}

// ---------------------------------------------------------------- pages

// #101 the bell: follow or unfollow anyone (a player, any staff member) or a team; "remind me in 14 days"
void App::follow_bell(const std::string& id)
{
    ImGui::PushID(("bell" + id).c_str());
    if (s->following(id)) {
        if (ImGui::SmallButton("Following (unfollow)")) message = s->unfollow(id);
    } else {
        if (ImGui::SmallButton("Follow")) message = s->follow(id);
        ImGui::SameLine();
        if (ImGui::SmallButton("Remind me in 14 days")) message = s->follow_remind(id, 14);
    }
    ImGui::PopID();
}

// League -> Following (#101): who you follow, a team to follow, the shortlist setting, the latest alerts.
void App::following_screen()
{
    ImGui::TextColored(kDim, "Alerts come only from public news and arrive as FYIs on your to-do list.");
    bool lists = w().follow.shortlists;
    if (ImGui::Checkbox("Tell me about everyone on my shortlists", &lists)) message = s->follow_shortlists(lists);
    std::vector<std::string> clubs;
    for (const auto& t : w().L.teams) clubs.push_back(t.id);
    followTeamPick = std::clamp(followTeamPick, 0, static_cast<int>(clubs.size()) - 1);
    ImGui::SetNextItemWidth(240);
    if (ImGui::BeginCombo("##followteam", tname(clubs[static_cast<std::size_t>(followTeamPick)]).c_str())) {
        for (int i = 0; i < static_cast<int>(clubs.size()); ++i)
            if (ImGui::Selectable(tname(clubs[static_cast<std::size_t>(i)]).c_str(), i == followTeamPick)) followTeamPick = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    follow_bell(clubs[static_cast<std::size_t>(followTeamPick)]);
    ImGui::SeparatorText("Following");
    if (s->follows().empty()) ImGui::TextColored(kDim, "Nobody yet: the bell is on every player page, the staff chart and here for teams.");
    for (const FollowEntry& e : s->follows()) {
        ImGui::PushID(e.id.c_str());
        if (e.kind == "team") ImGui::Text("%s", tname(e.id).c_str());
        else if (e.kind == "player") player_link(e.id);
        else if (const Staff* st = find_staff(w(), e.id)) ImGui::Text("%s %s (%s)", st->role.c_str(), st->name().c_str(), st->teamId.empty() ? "out of work" : st->teamId.c_str());
        else ImGui::TextColored(kDim, "%s (gone)", e.id.c_str());
        ImGui::SameLine();
        ImGui::TextColored(kDim, "since %s%s", date_label(e.since).c_str(), e.remindDay >= 0 ? (", reminder " + date_label(e.remindDay)).c_str() : "");
        ImGui::SameLine();
        if (ImGui::SmallButton("Unfollow")) message = s->unfollow(e.id);
        ImGui::PopID();
    }
    ImGui::SeparatorText("Latest alerts");
    const auto& alerts = s->follow_alerts();
    int n = 0;
    for (auto it = alerts.rbegin(); it != alerts.rend() && n < 40; ++it, ++n)
        ImGui::TextWrapped("%s  %s%s", date_label(it->day).c_str(), it->text.c_str(), it->shortlist ? " (shortlist)" : "");
    if (alerts.empty()) ImGui::TextColored(kDim, "No alerts yet.");
}

void App::player_page()
{
    const Player* p = w().player(player);
    if (!p) { ImGui::TextColored(kRed, "Unknown player %s", player.c_str()); return; }
    if (!v2) {
        player_header(*p); // the style mock-up: header band and status strip (#14 C5's director line is its last tile)
        player_body(*p);
        return;
    }
    player_side(*p);
    ImGui::SameLine(0, 14);
    ImGui::BeginChild("##pright", ImVec2(0, 0));
    player_strip(*p, false);
    director_callout(*p);
    player_body(*p);
    ImGui::EndChild();
}

void App::player_body(const Player& pp)
{
    const Player* p = &pp;
    tabs({"Ratings", "Contract", "Stats", "Game log", "Card", "Injuries", "Posts"}, playerView);
    follow_bell(p->id); // #101
    if (playerView == "Ratings") {
        ImGui::TextColored(kDim, "True ratings (the prototype shows the truth; the fogged view is the real game's).");
        std::map<std::string, std::vector<int>> groups;
        std::vector<std::string> order;
        for (std::size_t i = 0; i < w().pd.ratings.size(); ++i) {
            const auto& d = w().pd.ratings[i];
            if (!groups.count(d.groupLabel)) order.push_back(d.groupLabel);
            groups[d.groupLabel].push_back(static_cast<int>(i));
        }
        if (ImGui::BeginTable("ratings", 4, ImGuiTableFlags_SizingStretchSame)) {
            for (const auto& g : order) {
                ImGui::TableNextColumn();
                ImGui::TextColored(kGold, "%s", g.c_str());
                for (int i : groups[g]) {
                    const int v = p->rating_i(i);
                    ImGui::TextColored(v >= 80 ? kGreen : v < 50 ? kDim : ImVec4(1, 1, 1, 1), "%3d  %s", v, w().pd.ratings[static_cast<std::size_t>(i)].label.c_str());
                }
            }
            ImGui::EndTable();
        }
        ImGui::SeparatorText("Tendencies");
        for (std::size_t i = 0; i < w().pd.tendencies.size() && i < p->tendencies.size(); ++i) {
            ImGui::Text("%3d  %s", p->tendencies[i], w().pd.tendencies[i].label.c_str());
            if (i % 4 != 3) ImGui::SameLine(static_cast<float>((i % 4 + 1) * 230));
        }
    } else if (playerView == "Contract") {
        auto c = w().contracts.find(p->id);
        if (c == w().contracts.end()) ImGui::TextColored(kDim, "No contract.");
        else {
            ImGui::Text("%s contract: %s a year, %zu years, total %s", c->second.kind.c_str(), money(c->second.apy()).c_str(), c->second.years.size(), money(c->second.total_value()).c_str());
            if (ImGui::BeginTable("con", 3, kTable)) {
                for (const char* h : {"Season", "Base", "Cap hit"}) ImGui::TableSetupColumn(h);
                ImGui::TableHeadersRow();
                for (const auto& y : c->second.years) {
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", y.season);
                    ImGui::TableNextColumn();
                    ImGui::TextUnformatted(money(y.base).c_str());
                    ImGui::TableNextColumn();
                    ImGui::TextUnformatted(money(cap_hit(w(), c->second, y.season)).c_str());
                }
                ImGui::EndTable();
            }
        }
    } else if (playerView == "Stats" || playerView == "Game log") {
        player_stats(*p, playerView == "Game log");
    } else if (playerView == "Card") {
        if (!w().analytics.on) ImGui::TextColored(kDim, "No sim games yet: his card starts with the first game.");
        else {
            hub_season_bar(false);
            dh_player_card(p->id, hub_season());
        }
    } else if (playerView == "Posts") { // #56: his recent posts
        const auto posts = player_posts(w(), p->id, 20);
        if (posts.empty()) ImGui::TextColored(kDim, "No posts.");
        for (const Post* x : posts) ImGui::TextWrapped("%s  \"%s\"  (after %s)", date_label(x->day).c_str(), x->text.c_str(), x->cause.c_str());
    } else {
        const PlayerFile& f = w().files.at(p->id);
        if (f.injuryGames > 0) ImGui::TextColored(kRed, "Hurt: %s (%s, %s): expected out %.0f-%.0f games", f.injuryPart.c_str(), f.injuryType.c_str(), f.injuryTier.c_str(), f.injuryLo, f.injuryHi);
        else ImGui::TextColored(kGreen, "Healthy%s", f.playingThrough ? " (playing through a minor injury)" : "");
        ImGui::Text("Season wear %.0f%% · fatigue %.0f%% · rust %.0f%%", 100 * f.wear, 100 * f.fatigue, 100 * f.rust);
        ImGui::Text("Concussions in the last three seasons: %zu", f.concussions.size());
        if (f.reinjuryUntil > w().today) ImGui::TextColored(kGold, "Re-injury window (%s) until %s", f.reinjuryPart.c_str(), date_label(f.reinjuryUntil).c_str());
    }
}

void App::box_score(const std::string& gameId)
{
    const SimBoxScore* b = s->engine().box(gameId);
    if (!b) { ImGui::TextColored(kDim, "No box score for this game (played before the sim took over, or by the placeholder)."); return; }
    ImGui::TextColored(kGold, "%s at %s%s", tname(b->away).c_str(), tname(b->home).c_str(), b->playoff ? "  (playoffs)" : fmt("  (week %d)", b->week).c_str());
    if (ImGui::BeginTable("q", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit)) {
        for (const char* h : {"", "1", "2", "3", "4", "OT", "Final"}) ImGui::TableSetupColumn(h, ImGuiTableColumnFlags_WidthFixed, h[0] ? 50.f : 280.f);
        ImGui::TableHeadersRow();
        for (int side : {1, 0}) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(tname(side ? b->away : b->home).c_str());
            for (int q = 0; q < 5; ++q) {
                ImGui::TableNextColumn();
                ImGui::Text("%d", b->quarters[static_cast<std::size_t>(side)][static_cast<std::size_t>(q)]);
            }
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%d", b->score[static_cast<std::size_t>(side)]);
        }
        ImGui::EndTable();
    }
    if (b->tieBroken) ImGui::TextColored(kDim, "Tied after overtime with ties off: settled by the bridge (a regular-season overtime can end tied in the sim).");
    const auto& A = b->stats[1];
    const auto& H = b->stats[0];
    auto row = [](const char* what, const std::string& a, const std::string& h) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(a.c_str());
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", what);
        ImGui::PopStyleColor();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(h.c_str());
    };
    auto n = [](int v) { return std::to_string(v); };
    auto top = [](fsim::Scalar s) { const int t = static_cast<int>(s); return fmt("%d:%02d", t / 60, t % 60); };
    ImGui::BeginChild("##teamstats", ImVec2(ImGui::GetContentRegionAvail().x * 0.42f, 0), ImGuiChildFlags_AutoResizeY);
    if (ImGui::BeginTable("ts", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchSame)) {
        row("Total yards", n(A.pass_yards + A.rush_yards), n(H.pass_yards + H.rush_yards));
        row("Passing", fmt("%d/%d %d", A.completions, A.pass_att, A.pass_yards), fmt("%d/%d %d", H.completions, H.pass_att, H.pass_yards));
        row("Rushing", fmt("%d-%d", A.rush_att, A.rush_yards), fmt("%d-%d", H.rush_att, H.rush_yards));
        row("First downs", n(A.first_downs), n(H.first_downs));
        row("Third downs", fmt("%d/%d", A.third_conv, A.third_att), fmt("%d/%d", H.third_conv, H.third_att));
        row("Fourth downs", fmt("%d/%d", A.fourth_conv, A.fourth_att), fmt("%d/%d", H.fourth_conv, H.fourth_att));
        row("Turnovers", n(A.interceptions + A.fumbles_lost), n(H.interceptions + H.fumbles_lost));
        row("Sacks allowed", fmt("%d-%d", A.sacks, A.sack_yards), fmt("%d-%d", H.sacks, H.sack_yards));
        row("Penalties", fmt("%d-%d", A.penalties, A.penalty_yards), fmt("%d-%d", H.penalties, H.penalty_yards));
        row("Field goals", fmt("%d/%d", A.fg_made, A.fg_att), fmt("%d/%d", H.fg_made, H.fg_att));
        row("Punts", n(A.punts), n(H.punts));
        row("Time of possession", top(A.possession_time), top(H.possession_time));
        ImGui::EndTable();
    }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginChild("##plays", ImVec2(0, 330), ImGuiChildFlags_Borders);
    ImGui::TextColored(kGold, "Key plays");
    for (const auto& k : b->keyPlays) ImGui::TextWrapped("%s", k.c_str());
    ImGui::EndChild();
    box_players(*b);
}

// ---------------------------------------------------------------- stats tables (box scores, player pages, the data hub)

// One section's table: rows (a player link, or a label) with the section's columns; sorted by its key when asked.
void App::stat_table(const char* id, const StatCat& c, std::vector<StatRow> rows, bool sortByKey, std::size_t maxRows)
{
    rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const StatRow& r) { return !c.has(r.line); }), rows.end());
    if (rows.empty()) return;
    if (sortByKey) std::stable_sort(rows.begin(), rows.end(), [&](const StatRow& a, const StatRow& b) { return c.key(a.line) > c.key(b.line); });
    if (maxRows && rows.size() > maxRows) rows.resize(maxRows);
    const int ncol = static_cast<int>(c.cols.size()) + 1;
    if (!ImGui::BeginTable(id, ncol, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_SizingFixedFit)) return;
    ImGui::TableSetupColumn(c.name, ImGuiTableColumnFlags_WidthStretch);
    for (const auto& col : c.cols) ImGui::TableSetupColumn(col.head);
    ImGui::TableHeadersRow();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const StatRow& r = rows[i];
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::PushID(static_cast<int>(i));
        if (!r.playerId.empty()) player_link(r.playerId);
        else ImGui::TextUnformatted(r.label.c_str());
        if (!r.playerId.empty() && !r.label.empty()) {
            ImGui::SameLine();
            ImGui::TextColored(kDim, "%s", r.label.c_str());
        }
        ImGui::PopID();
        for (const auto& col : c.cols) {
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(col.value(r.line).c_str());
        }
    }
    ImGui::EndTable();
}

// The box score's player stats: each section for both teams, away then home.
void App::box_players(const SimBoxScore& b)
{
    for (int side : {1, 0}) {
        ImGui::BeginChild(side ? "##pa" : "##ph", ImVec2(ImGui::GetContentRegionAvail().x * (side ? 0.5f : 1.0f) - 4, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
        ImGui::TextColored(kGold, "%s", tname(side ? b.away : b.home).c_str());
        std::vector<StatRow> rows;
        for (const auto& pl : b.players[static_cast<std::size_t>(side)]) rows.push_back({pl.playerId.empty() ? "Stand-ins (no backup on the roster)" : "", pl.playerId, pl.line});
        for (const auto& c : stat_cats()) stat_table(fmt("%s%d", c.name, side).c_str(), c, rows, true, 0);
        ImGui::EndChild();
        if (side) ImGui::SameLine();
    }
}

// The seasons the sim has stats for, newest first.
std::vector<int> App::stat_seasons() const
{
    std::set<int> ys;
    for (const auto& [id, b] : s->engine().boxes) ys.insert(b.season);
    return {ys.rbegin(), ys.rend()};
}

void App::season_combo(const char* label, int& season)
{
    const auto seasons = stat_seasons();
    if (seasons.empty()) return;
    if (std::find(seasons.begin(), seasons.end(), season) == seasons.end()) season = seasons.front();
    ImGui::SetNextItemWidth(120);
    if (ImGui::BeginCombo(label, std::to_string(season).c_str())) {
        for (int y : seasons)
            if (ImGui::Selectable(std::to_string(y).c_str(), y == season)) season = y;
        ImGui::EndCombo();
    }
}

// A player's stats: a season's line in each section he has numbers in (one row a season), or one season's games.
void App::player_stats(const Player& p, bool gameLog)
{
    if (!gameLog) {
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("From the sim's games, one row a season (regular season and playoffs).");
    ImGui::PopStyleColor();
        const auto it = s->engine().seasonStats.find(p.id);
        if (it == s->engine().seasonStats.end()) {
            ImGui::TextColored(kDim, "No games in the sim yet.");
            return;
        }
        std::vector<StatRow> rows;
        StatRow career{"Career", "", {}};
        for (const auto& [season, ss] : it->second) {
            rows.push_back({fmt("%d %s (%d g)", season, ss.team.c_str(), ss.games), "", ss.line});
            add_stat_line(career.line, ss.line);
        }
        if (rows.size() > 1) rows.push_back(career);
        for (const auto& c : stat_cats()) stat_table(fmt("ps%s", c.name).c_str(), c, rows, false, 0);
        return;
    }
    season_combo("Season", logSeason);
    std::vector<const SimBoxScore*> games;
    for (const auto& [id, b] : s->engine().boxes)
        if (b.season == logSeason)
            for (const auto& side : b.players)
                for (const auto& pl : side)
                    if (pl.playerId == p.id) games.push_back(&b);
    std::stable_sort(games.begin(), games.end(), [](const SimBoxScore* a, const SimBoxScore* b) {
        return a->playoff != b->playoff ? b->playoff : a->week < b->week;
    });
    if (games.empty()) {
        ImGui::TextColored(kDim, "No sim games for him in %d.", logSeason);
        return;
    }
    std::vector<StatRow> rows;
    for (const SimBoxScore* b : games) {
        const std::size_t side = [&] {
            for (const auto& pl : b->players[0])
                if (pl.playerId == p.id) return std::size_t(0);
            return std::size_t(1);
        }();
        const std::string opp = side == 0 ? b->away : b->home;
        const int us = b->score[side], them = b->score[1 - side];
        StatRow r{fmt("%s %s %s %s %d-%d", b->playoff ? "PO" : fmt("Wk %d", b->week).c_str(), side == 0 ? "vs" : "at", opp.c_str(), us > them ? "W" : us < them ? "L" : "T", us, them), "", {}};
        for (const auto& pl : b->players[side])
            if (pl.playerId == p.id) add_stat_line(r.line, pl.line);
        rows.push_back(r);
    }
    for (const auto& c : stat_cats()) stat_table(fmt("gl%s", c.name).c_str(), c, rows, false, 0);
}

// ---------------------------------------------------------------- Data hub: leaders

void App::leaders_screen()
{
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("League leaders from the sim's games (the data hub's Stats area, #14 D2). Rates need half the leader's volume to qualify.");
    ImGui::PopStyleColor();
    hub_season_bar(true);
    const int leaderSeason = hub_season();
    ImGui::SameLine();
    ImGui::Checkbox("Your team only", &leadersMine);
    ImGui::SameLine();
    ImGui::Checkbox("Playoffs too", &leadersPlayoffs);
    if (stat_seasons().empty()) {
        ImGui::TextColored(kDim, "No sim games yet.");
        return;
    }
    // this season's totals (regular season, or with the playoffs), and the team he played for
    std::map<std::string, std::pair<std::string, fsim::StatLine>> tot;
    for (const auto& [id, b] : s->engine().boxes) {
        if ((!hubCareer && b.season != leaderSeason) || (b.playoff && !leadersPlayoffs)) continue;
        for (std::size_t side = 0; side < 2; ++side)
            for (const auto& pl : b.players[side]) {
                if (pl.playerId.empty()) continue; // stand-ins
                auto& t = tot[pl.playerId];
                t.first = side == 0 ? b.home : b.away;
                add_stat_line(t.second, pl.line);
            }
    }
    ImGui::BeginChild("##leaders", ImVec2(0, 0));
    const float colW = (ImGui::GetContentRegionAvail().x - 16) / 3.0f;
    int k = 0;
    for (const auto& c : leader_cats()) {
        int most = 0;
        if (c.volume)
            for (const auto& [id, t] : tot) most = std::max(most, c.volume(t.second));
        std::vector<std::tuple<double, std::string, std::string>> list;
        for (const auto& [id, t] : tot) {
            if (leadersMine && t.first != me()) continue;
            if (c.volume && (c.volume(t.second) == 0 || c.volume(t.second) * 2 < most)) continue;
            const double v = c.value(t.second);
            if (v > 0) list.push_back({v, id, t.first});
        }
        std::stable_sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return std::get<0>(a) > std::get<0>(b); });
        if (k % 3) ImGui::SameLine();
        ImGui::BeginChild(fmt("##lc%d", k).c_str(), ImVec2(colW, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
        ImGui::TextColored(kGold, "%s", c.name);
        if (ImGui::BeginTable(fmt("lt%d", k).c_str(), 4, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
            ImGui::TableSetupColumn("#");
            ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Team");
            ImGui::TableSetupColumn("");
            for (std::size_t i = 0; i < list.size() && i < 10; ++i) {
                const auto& [v, id, team] = list[i];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%zu", i + 1);
                ImGui::TableNextColumn();
                ImGui::PushID(static_cast<int>(i));
                player_link(id);
                ImGui::PopID();
                ImGui::TableNextColumn();
                ImGui::TextColored(team == me() ? kGold : kDim, "%s", team.c_str());
                ImGui::TableNextColumn();
                if (c.decimal) ImGui::Text("%.1f", v);
                else ImGui::Text("%.0f", v);
            }
            if (list.empty()) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "-");
            }
            ImGui::EndTable();
        }
        ImGui::EndChild();
        ++k;
    }
    ImGui::EndChild();
}

// ---------------------------------------------------------------- Data hub: team stats and ranks

void App::team_stats_screen()
{
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Team stats from the sim's games, a game each (click a heading to sort; ranks are 1 = best).");
    ImGui::PopStyleColor();
    hub_season_bar(false);
    const int teamSeason = hub_season();
    ImGui::SameLine();
    ImGui::Checkbox("Playoffs too", &leadersPlayoffs);
    struct T {
        int g = 0, w = 0, l = 0, t = 0, pf = 0, pa = 0, yds = 0, pass = 0, rush = 0, allowed = 0, to = 0, take = 0, third = 0, thirdAtt = 0, pen = 0;
        double top = 0;
    };
    std::map<std::string, T> by;
    for (const auto& [id, b] : s->engine().boxes) {
        if (b.season != teamSeason || (b.playoff && !leadersPlayoffs)) continue;
        for (std::size_t side = 0; side < 2; ++side) {
            const auto& me_ = b.stats[side];
            const auto& op = b.stats[1 - side];
            T& t = by[side == 0 ? b.home : b.away];
            t.g++;
            const int us = b.score[side], them = b.score[1 - side];
            (us > them ? t.w : us < them ? t.l : t.t)++;
            t.pf += us;
            t.pa += them;
            t.pass += me_.pass_yards;
            t.rush += me_.rush_yards;
            t.yds += me_.pass_yards + me_.rush_yards;
            t.allowed += op.pass_yards + op.rush_yards;
            t.to += me_.interceptions + me_.fumbles_lost;
            t.take += op.interceptions + op.fumbles_lost;
            t.third += me_.third_conv;
            t.thirdAtt += me_.third_att;
            t.pen += me_.penalty_yards;
            t.top += static_cast<double>(me_.possession_time);
        }
    }
    if (by.empty()) {
        ImGui::TextColored(kDim, "No sim games yet.");
        return;
    }
    // columns: value a game (or a rate); higher is better unless `low`
    struct Col {
        const char* head;
        bool low;
        double (*v)(const T&);
        const char* f;
    };
    static const Col cols[] = {
        {"Pts/G", false, [](const T& t) { return double(t.pf) / t.g; }, "%.1f"},
        {"Allowed", true, [](const T& t) { return double(t.pa) / t.g; }, "%.1f"},
        {"Yds/G", false, [](const T& t) { return double(t.yds) / t.g; }, "%.1f"},
        {"Pass", false, [](const T& t) { return double(t.pass) / t.g; }, "%.1f"},
        {"Rush", false, [](const T& t) { return double(t.rush) / t.g; }, "%.1f"},
        {"Yds allowed", true, [](const T& t) { return double(t.allowed) / t.g; }, "%.1f"},
        {"Giveaways", true, [](const T& t) { return double(t.to); }, "%.0f"},
        {"Takeaways", false, [](const T& t) { return double(t.take); }, "%.0f"},
        {"3rd down", false, [](const T& t) { return t.thirdAtt ? 100.0 * t.third / t.thirdAtt : 0.0; }, "%.0f%%"},
        {"Pen yds/G", true, [](const T& t) { return double(t.pen) / t.g; }, "%.1f"},
        {"TOP/G", false, [](const T& t) { return t.top / t.g / 60.0; }, "%.1f min"},
    };
    constexpr int nc = static_cast<int>(sizeof cols / sizeof cols[0]);
    std::vector<std::pair<std::string, T>> rows(by.begin(), by.end());
    // ranks per column
    std::map<std::string, std::array<int, nc>> rank;
    for (int c = 0; c < nc; ++c) {
        std::vector<std::pair<double, std::string>> v;
        for (const auto& [team, t] : rows) v.push_back({cols[c].low ? -cols[c].v(t) : cols[c].v(t), team});
        std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (std::size_t i = 0; i < v.size(); ++i) rank[v[i].second][static_cast<std::size_t>(c)] = static_cast<int>(i) + 1;
    }
    if (ImGui::BeginTable("teamstats", nc + 2, kTable | ImGuiTableFlags_Sortable | ImGuiTableFlags_ScrollX | ImGuiTableFlags_SizingFixedFit, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(1, 1);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_NoSort);
        ImGui::TableSetupColumn("Record", ImGuiTableColumnFlags_NoSort);
        for (int c = 0; c < nc; ++c) ImGui::TableSetupColumn(cols[c].head, c == 0 ? ImGuiTableColumnFlags_DefaultSort | ImGuiTableColumnFlags_PreferSortDescending : ImGuiTableColumnFlags_PreferSortDescending);
        ImGui::TableHeadersRow();
        if (ImGuiTableSortSpecs* sp = ImGui::TableGetSortSpecs(); sp && sp->SpecsCount > 0) {
            const int c = sp->Specs[0].ColumnIndex - 2;
            const bool desc = sp->Specs[0].SortDirection == ImGuiSortDirection_Descending;
            if (c >= 0 && c < nc)
                std::stable_sort(rows.begin(), rows.end(), [&](const auto& a, const auto& b) {
                    return desc ? cols[c].v(a.second) > cols[c].v(b.second) : cols[c].v(a.second) < cols[c].v(b.second);
                });
        }
        for (const auto& [team, t] : rows) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(team == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(team).c_str());
            ImGui::TableNextColumn();
            ImGui::Text(t.t ? "%d-%d-%d" : "%d-%d", t.w, t.l, t.t);
            for (int c = 0; c < nc; ++c) {
                ImGui::TableNextColumn();
                ImGui::Text(cols[c].f, cols[c].v(t));
                ImGui::SameLine();
                ImGui::TextColored(kDim, "(%d)", rank[team][static_cast<std::size_t>(c)]);
            }
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Data hub (#14 Part C: C1-C4)

namespace {

// Percentile colours (D2b): red low, grey the middle, blue high (percentiles are already flipped where lower is
// better); style metrics a neutral colour.
ImVec4 pct_colour(float pct, bool style)
{
    if (style) return ImVec4(0.62f, 0.56f, 0.82f, 1);
    const ImVec4 red{0.86f, 0.30f, 0.27f, 1}, grey{0.55f, 0.55f, 0.58f, 1}, blue{0.28f, 0.52f, 0.92f, 1};
    const float t = std::clamp(pct / 100.f, 0.f, 1.f);
    const ImVec4& a = t < 0.5f ? red : grey;
    const ImVec4& b = t < 0.5f ? grey : blue;
    const float u = t < 0.5f ? t * 2 : (t - 0.5f) * 2;
    return ImVec4(a.x + (b.x - a.x) * u, a.y + (b.y - a.y) * u, a.z + (b.z - a.z) * u, 1);
}

// A percentile bar: the track, the filled share, the number on it. Below the threshold: an empty track.
void pct_bar(float pct, bool style, float width)
{
    ImDrawList* d = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = ImGui::GetTextLineHeight();
    d->AddRectFilled(p, ImVec2(p.x + width, p.y + h), IM_COL32(52, 54, 60, 255), 3);
    if (pct >= 0) {
        const ImVec4 c = pct_colour(pct, style);
        d->AddRectFilled(p, ImVec2(p.x + width * std::clamp(pct, 2.f, 100.f) / 100.f, p.y + h), ImGui::ColorConvertFloat4ToU32(c), 3);
        char b[8];
        std::snprintf(b, sizeof b, "%.0f", pct);
        d->AddText(ImVec2(p.x + 4, p.y), IM_COL32(255, 255, 255, 235), b);
    }
    ImGui::Dummy(ImVec2(width, h));
}

ImVec4 band_colour(const std::string& band)
{
    if (band == "Skill") return ImVec4(0.45f, 0.70f, 0.95f, 1);
    if (band == "Luck") return ImVec4(0.85f, 0.55f, 0.70f, 1);
    return ImVec4(0.90f, 0.75f, 0.40f, 1); // Production
}

std::string ordinal_s(int n)
{
    const int t = n % 100;
    const char* suf = (t >= 11 && t <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return std::to_string(n) + suf;
}

std::string split_label(const std::string& k)
{
    static const std::map<std::string, std::string> L = {
        {"home", "Home"}, {"away", "Away"}, {"q1", "1st quarter"}, {"q2", "2nd quarter"}, {"q3", "3rd quarter"}, {"q4", "4th quarter"},
        {"ot", "Overtime"}, {"d1", "1st down"}, {"d2", "2nd down"}, {"d3", "3rd down"}, {"d4", "4th down"}, {"redzone", "Red zone"},
        {"3rd:short", "3rd and short (1-3)"}, {"3rd:mid", "3rd and medium (4-6)"}, {"3rd:long", "3rd and long (7+)"},
        {"win", "In wins"}, {"loss", "In losses"}};
    if (const auto it = L.find(k); it != L.end()) return it->second;
    if (k.rfind("vs:", 0) == 0) return "vs " + k.substr(3);
    return k;
}

int split_order(const std::string& k)
{
    static const std::vector<std::string> o = {"home", "away", "q1", "q2", "q3", "q4", "ot", "d1", "d2", "d3", "d4", "3rd:short", "3rd:mid", "3rd:long", "redzone", "win", "loss"};
    const auto it = std::find(o.begin(), o.end(), k);
    return it == o.end() ? 100 : static_cast<int>(it - o.begin());
}

std::string hub_views_path(const std::string& dir) { return dir + "/hub-views.cfg"; }

} // namespace

int App::hub_season()
{
    const int def = hub_default_season(w());
    if (hubSeason == 0) return def;
    const auto seasons = hub_seasons(w());
    if (std::find(seasons.begin(), seasons.end(), hubSeason) == seasons.end()) hubSeason = 0;
    return hubSeason ? hubSeason : def;
}

const AnPercentiles& App::hub_pct(int season)
{
    const AnalyticsStore& A = w().analytics;
    if (hubPctSeason != season || hubPctPlays != A.plays || hubPctWeek != A.now.week || hubPctDay != w().today) {
        hubPct = hub_percentiles(w(), season);
        hubPctSeason = season;
        hubPctPlays = A.plays;
        hubPctWeek = A.now.week;
        hubPctDay = w().today;
    }
    return hubPct;
}

// The season row every hub tab shares (C4): the season shown, and while this season fills in, why it's last season's.
void App::hub_season_bar(bool careerOption)
{
    const auto seasons = hub_seasons(w());
    if (seasons.empty()) return;
    const int shown = hub_season();
    const int def = hub_default_season(w());
    ImGui::SetNextItemWidth(130);
    const std::string label = hubCareer && careerOption ? "Career" : std::to_string(shown);
    if (ImGui::BeginCombo("Season", label.c_str())) {
        for (int y : seasons)
            if (ImGui::Selectable(std::to_string(y).c_str(), y == shown && !(hubCareer && careerOption))) {
                hubSeason = y == def ? 0 : y;
                hubCareer = false;
            }
        if (careerOption && ImGui::Selectable("Career (every season)", hubCareer)) hubCareer = true;
        ImGui::EndCombo();
    }
    const int now = seasons.front();
    if (shown != now && !(hubCareer && careerOption)) {
        ImGui::SameLine();
        if (hubSeason == 0)
            ImGui::TextColored(kGold, "Last season's numbers: %d has %d game%s in (this season shows from its week %d).", now, hub_games_in(w(), now),
                               hub_games_in(w(), now) == 1 ? "" : "s", kHubOpenGames);
        else ImGui::TextColored(kDim, "A past season.");
        ImGui::SameLine();
        if (ImGui::SmallButton(fmt("Show %d", now).c_str())) {
            hubSeason = now;
            hubCareer = false;
        }
    } else if (hubSeason != 0 && hubSeason != def) {
        ImGui::SameLine();
        if (ImGui::SmallButton("Back to the default")) hubSeason = 0;
    }
}

// Saved views: the hub's tab, season and filters under a name (kept beside the saves).
void App::hub_views_bar()
{
    if (!hubViewsLoaded) {
        hubViewsLoaded = true;
        if (std::FILE* f = std::fopen(hub_views_path(saves_dir()).c_str(), "rb")) {
            std::string txt;
            char buf[4096];
            for (std::size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) txt.append(buf, n);
            std::fclose(f);
            const nlohmann::json j = nlohmann::json::parse(txt, nullptr, false);
            if (j.is_array()) hubViews = j;
        }
    }
    ImGui::SetNextItemWidth(170);
    if (ImGui::BeginCombo("##views", "Saved views")) {
        if (hubViews.empty()) ImGui::TextColored(kDim, "None yet: set a tab and filters, then Save view.");
        for (std::size_t i = 0; i < hubViews.size(); ++i) {
            const nlohmann::json& v = hubViews[i];
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Selectable(v.value("name", "view").c_str())) {
                go("Data hub", v.value("screen", "Stats"));
                hubStats = v.value("stats", hubStats);
                hubAdv = v.value("adv", hubAdv);
                hubSeason = v.value("season", 0);
                hubCareer = v.value("career", false);
                hubTeam = v.value("team", "");
                hubPlayer = v.value("player", "");
                const int mi = an_metric_index(w(), v.value("metric", ""));
                hubMetric = mi < 0 ? hubMetric : mi;
                hubGroup = v.value("group", "");
                hubSmall = v.value("small", false);
                hubMine = v.value("mine", false);
                hubTidTeam = v.value("tidTeam", "");
                hubTidTag = v.value("tidTag", "");
                hubRecGame = v.value("recGame", false);
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(150);
    ImGui::InputTextWithHint("##viewname", "view name", hubViewName, sizeof hubViewName);
    ImGui::SameLine();
    if (ImGui::SmallButton("Save view") && hubViewName[0]) {
        const auto& defs = an_metrics(w());
        nlohmann::json v = {{"name", hubViewName}, {"screen", screen}, {"stats", hubStats}, {"adv", hubAdv}, {"season", hubSeason}, {"career", hubCareer},
                            {"team", hubTeam}, {"player", hubPlayer}, {"metric", hubMetric < static_cast<int>(defs.size()) ? defs[static_cast<std::size_t>(hubMetric)].id : ""},
                            {"group", hubGroup}, {"small", hubSmall}, {"mine", hubMine}, {"tidTeam", hubTidTeam}, {"tidTag", hubTidTag}, {"recGame", hubRecGame}};
        bool replaced = false;
        for (auto& x : hubViews)
            if (x.value("name", "") == hubViewName) { x = v; replaced = true; }
        if (!replaced) hubViews.push_back(v);
        std::error_code ec;
        std::filesystem::create_directories(saves_dir(), ec);
        if (std::FILE* f = std::fopen(hub_views_path(saves_dir()).c_str(), "wb")) {
            const std::string out = nlohmann::json(hubViews).dump(2);
            std::fwrite(out.data(), 1, out.size(), f);
            std::fclose(f);
            message = std::string("View saved: ") + hubViewName;
        }
        hubViewName[0] = 0;
    }
}

void App::hub_tabs(const std::vector<const char*>& tabs, std::string& cur)
{
    for (const char* t : tabs) {
        const bool on = cur == t;
        if (on) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(t)) cur = t;
        if (on) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
}

// C1/C2: the Stats tab - the traditional numbers.
void App::dh_stats()
{
    hub_tabs({"Leaders", "Team stats", "Splits", "Game logs", "Records", "Box scores"}, hubStats);
    hub_views_bar();
    ImGui::Separator();
    if (hubStats == "Leaders") leaders_screen();
    else if (hubStats == "Team stats") team_stats_screen();
    else if (hubStats == "Splits") dh_splits();
    else if (hubStats == "Game logs") dh_game_logs();
    else if (hubStats == "Records") dh_records();
    else dh_box_scores();
}

// C1/C3: the Advanced tab - the catalogue's metrics with percentile bars.
void App::dh_advanced()
{
    hub_tabs({"Player card", "Team dashboard", "Leaderboards", "Tidbits"}, hubAdv);
    hub_views_bar();
    ImGui::Separator();
    if (!w().analytics.on) {
        ImGui::TextColored(kDim, "No sim games yet: the advanced numbers start with the first game.");
        return;
    }
    if (hubAdv == "Player card") dh_player_cards();
    else if (hubAdv == "Team dashboard") dh_team_dashboard();
    else if (hubAdv == "Leaderboards") dh_leaderboards();
    else dh_tidbits();
}

bool App::team_combo(const char* label, std::string& team)
{
    if (team.empty()) team = me();
    bool changed = false;
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo(label, tname(team).c_str())) {
        for (const auto& t : w().L.teams)
            if (ImGui::Selectable(t.fullName.c_str(), t.id == team)) {
                team = t.id;
                changed = true;
            }
        ImGui::EndCombo();
    }
    return changed;
}

// C2 splits: a team's offence by situation (B1's splits; the regular season), with the league rank of each EPA a play.
void App::dh_splits()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    const auto ts = w().analytics.teams.find(season);
    if (ts == w().analytics.teams.end() || !ts->second.count(hubTeam)) {
        ImGui::TextColored(kDim, "No sim games for this team in %d.", season);
        return;
    }
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("The offence by situation, regular season. EPA = expected points added a play (the models' exact numbers); success = a play "
                       "that keeps the drive on schedule. Rank: EPA a play against the league's same split (1 = best).");
    ImGui::PopStyleColor();
    const auto& mine = ts->second.at(hubTeam).splits;
    std::vector<std::string> keys;
    for (const auto& [k, sp] : mine) keys.push_back(k);
    std::stable_sort(keys.begin(), keys.end(), [](const std::string& a, const std::string& b) {
        const int x = split_order(a), y = split_order(b);
        return x != y ? x < y : a < b;
    });
    if (ImGui::BeginTable("splits", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(1, 1);
        for (const char* h : {"Split", "Plays", "Yds/play", "EPA/play", "Rank", "Success", "1st downs", "TD"}) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (const auto& k : keys) {
            const AnSplit& sp = mine.at(k);
            if (sp.plays <= 0) continue;
            const double epa = sp.epa / sp.plays;
            int rank = 1, of = 0;
            for (const auto& [tid, t] : ts->second)
                if (const auto it = t.splits.find(k); it != t.splits.end() && it->second.plays > 0) {
                    ++of;
                    rank += it->second.epa / it->second.plays > epa;
                }
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(split_label(k).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", sp.plays);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", sp.yards / sp.plays);
            ImGui::TableNextColumn();
            ImGui::TextColored(epa >= 0 ? kGreen : kRed, "%+.2f", epa);
            ImGui::TableNextColumn();
            if (k.rfind("vs:", 0) == 0) ImGui::TextColored(kDim, "-");
            else ImGui::TextColored(kDim, "%d of %d", rank, of);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f%%", 100.0 * sp.success / sp.plays);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", sp.firsts);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", sp.tds);
        }
        ImGui::EndTable();
    }
}

// C2 game logs: a team's games (a row opens the box score); a player's are on his page.
void App::dh_game_logs()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    ImGui::TextColored(kDim, "A player's game log is on his page (Game log). Click a game for its box score.");
    const auto ts = w().analytics.teams.find(season);
    if (ts == w().analytics.teams.end() || !ts->second.count(hubTeam) || ts->second.at(hubTeam).log.empty()) {
        ImGui::TextColored(kDim, "No game log for this team in %d (logs are kept for this season and last).", season);
        return;
    }
    const auto& log = ts->second.at(hubTeam).log;
    if (ImGui::BeginTable("teamlog", 11, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* h : {"Week", "Opponent", "Result", "Plays", "Pass %", "Off EPA/play", "Success", "Def EPA/play", "3rd conv", "Giveaways", "Takeaways"})
            ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < log.size(); ++i) {
            const AnTeamGame& g = log[i];
            const TCounts& c = g.c;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            // the box score: the sim game of that week between the two
            std::string boxId;
            for (const auto& [id, b] : s->engine().boxes)
                if (b.season == season && (g.week == 0 ? b.playoff : (!b.playoff && b.week == g.week)) &&
                    ((b.home == hubTeam && b.away == g.opp) || (b.away == hubTeam && b.home == g.opp)))
                    boxId = id;
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Selectable(g.week ? fmt("Wk %d", g.week).c_str() : "PO", false, ImGuiSelectableFlags_SpanAllColumns) && !boxId.empty()) boxGame = boxId;
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::Text("%s %s", g.home ? "vs" : "at", g.opp.c_str());
            ImGui::TableNextColumn();
            const char* r = g.pointsFor > g.pointsAgainst ? "W" : g.pointsFor < g.pointsAgainst ? "L" : "T";
            ImGui::TextColored(*r == 'W' ? kGreen : *r == 'L' ? kRed : kDim, "%s %d-%d", r, g.pointsFor, g.pointsAgainst);
            const double op = at(c, TC::off_plays), dp = at(c, TC::def_plays), pr = at(c, TC::off_pass) + at(c, TC::off_run);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", op);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f%%", pr > 0 ? 100.0 * at(c, TC::off_pass) / pr : 0.0);
            ImGui::TableNextColumn();
            ImGui::TextColored(at(c, TC::off_epa) >= 0 ? kGreen : kRed, "%+.2f", op > 0 ? at(c, TC::off_epa) / op : 0.0);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f%%", op > 0 ? 100.0 * at(c, TC::off_success) / op : 0.0);
            ImGui::TableNextColumn();
            ImGui::TextColored(at(c, TC::def_epa) <= 0 ? kGreen : kRed, "%+.2f", dp > 0 ? at(c, TC::def_epa) / dp : 0.0);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f of %.0f", at(c, TC::third_conv), at(c, TC::d3_n));
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", at(c, TC::turnovers));
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", at(c, TC::takeaways));
        }
        ImGui::EndTable();
    }
}

// C2 records: season bests over every stored season; single-game bests over the games whose logs are kept.
void App::dh_records()
{
    if (ImGui::RadioButton("Season", !hubRecGame)) hubRecGame = false;
    ImGui::SameLine();
    if (ImGui::RadioButton("Single game", hubRecGame)) hubRecGame = true;
    ImGui::SameLine();
    ImGui::Checkbox("Your team only", &hubMine);
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped(hubRecGame ? "Single-game bests from the games the league keeps logs for (this season and last)."
                                  : "Season bests over every season played in the sim (playoffs included).");
    ImGui::PopStyleColor();
    const auto rec = hub_records(w(), hubRecGame, hubMine ? me() : "");
    if (rec.empty()) {
        ImGui::TextColored(kDim, "No sim games yet.");
        return;
    }
    if (ImGui::BeginTable("records", hubRecGame ? 5 : 4, kTable)) {
        ImGui::TableSetupColumn("Record");
        ImGui::TableSetupColumn("Value");
        ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthFixed, 200);
        ImGui::TableSetupColumn("Season");
        if (hubRecGame) ImGui::TableSetupColumn("Game");
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < rec.size(); ++i) {
            const HubRecord& r = rec[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%s", r.stat.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", r.value);
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<int>(i));
            player_link(r.playerId);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::Text("%d %s", r.season, r.team.c_str());
            if (hubRecGame) {
                ImGui::TableNextColumn();
                ImGui::Text("%s vs %s", r.week ? fmt("Wk %d", r.week).c_str() : "Playoffs", r.opp.c_str());
            }
        }
        ImGui::EndTable();
    }
}

// C2 box scores: a week's games; a row opens the box score.
void App::dh_box_scores()
{
    hub_season_bar(false);
    const int season = hub_season();
    std::set<int> weeks;
    bool playoffs = false;
    for (const auto& [id, b] : s->engine().boxes)
        if (b.season == season) {
            if (b.playoff) playoffs = true;
            else weeks.insert(b.week);
        }
    if (weeks.empty() && !playoffs) {
        ImGui::TextColored(kDim, "No sim games in %d.", season);
        return;
    }
    if (hubBoxWeek != 0 && !weeks.count(hubBoxWeek)) hubBoxWeek = weeks.empty() ? 0 : *weeks.rbegin();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(120);
    if (ImGui::BeginCombo("Week", hubBoxWeek ? fmt("Week %d", hubBoxWeek).c_str() : "Playoffs")) {
        for (int wk : weeks)
            if (ImGui::Selectable(fmt("Week %d", wk).c_str(), wk == hubBoxWeek)) hubBoxWeek = wk;
        if (playoffs && ImGui::Selectable("Playoffs", hubBoxWeek == 0)) hubBoxWeek = 0;
        ImGui::EndCombo();
    }
    if (ImGui::BeginTable("boxes", 4, kTable)) {
        for (const char* h : {"Away", "", "Home", ""}) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (const auto& [id, b] : s->engine().boxes) {
            if (b.season != season || (hubBoxWeek == 0 ? !b.playoff : (b.playoff || b.week != hubBoxWeek))) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::PushID(id.c_str());
            const bool ours = b.home == me() || b.away == me();
            if (ImGui::Selectable(tname(b.away).c_str(), ours, ImGuiSelectableFlags_SpanAllColumns)) boxGame = id;
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::Text("%d", b.score[1]);
            ImGui::TableNextColumn();
            ImGui::Text("at %s", tname(b.home).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", b.score[0]);
        }
        ImGui::EndTable();
    }
}

// One block of a card: each metric's number, percentile bar, rank and band tag.
void App::dh_card_block(const char* title, const std::vector<std::pair<std::size_t, std::string>>& rows, const AnPercentiles& P, double warRange)
{
    const auto& defs = an_metrics(w());
    ImGui::SeparatorText(title);
    if (rows.empty()) {
        ImGui::TextColored(kDim, "-");
        return;
    }
    if (ImGui::BeginTable(title, 5, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Metric", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthFixed, 75);
        ImGui::TableSetupColumn("Percentile", ImGuiTableColumnFlags_WidthFixed, 115);
        ImGui::TableSetupColumn("Rank", ImGuiTableColumnFlags_WidthFixed, 118);
        ImGui::TableSetupColumn("Band", ImGuiTableColumnFlags_WidthFixed, 100);
        for (const auto& [mi, id] : rows) {
            const MetricDef& m = defs[mi];
            const float v = P.val.at(id)[mi], pct = P.pct.at(id)[mi];
            const bool small = pct < 0;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(small ? kDim : ImVec4(1, 1, 1, 1), "%s", m.name.c_str());
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("%s\n%s - %s\n%s is better%s\nSample: %s, ranked from %.0f", m.name.c_str(), m.group.c_str(), m.band.c_str(),
                                  m.better == "style" ? "Neither" : m.better == "low" ? "Lower" : "Higher", m.better == "style" ? " (a style: ranked highest first)" : "",
                                  m.sample.c_str(), m.threshold);
            ImGui::TableNextColumn();
            ImGui::TextColored(small ? kDim : ImVec4(1, 1, 1, 1), "%s", an_format(m, v).c_str());
            if (m.id == "war" && warRange > 0 && ImGui::IsItemHovered()) ImGui::SetTooltip("WAR's range is fixed: -%.2f to +%.2f wins.", warRange, warRange);
            ImGui::TableNextColumn();
            pct_bar(pct, m.better == "style", 110);
            ImGui::TableNextColumn();
            if (small) ImGui::TextColored(kDim, "small sample");
            else ImGui::TextColored(kDim, "%s of %d", ordinal_s(P.rank.at(id)[mi]).c_str(), P.of.at(id)[mi]);
            ImGui::TableNextColumn();
            ImGui::TextColored(band_colour(m.band), "%s", m.band.c_str()); // a style metric: its bar's neutral colour
        }
        ImGui::EndTable();
    }
}

// C3 the player card (D2b): Style, Efficiency, Value, Small sample; his tidbits under it.
void App::dh_player_card(const std::string& id, int season)
{
    const Player* p = w().player(id);
    const AnPercentiles& P = hub_pct(season);
    const auto& defs = an_metrics(w());
    if (!p) return;
    const auto pv = P.val.find(id);
    const std::string group = an_group_of(w(), id);
    ImGui::TextColored(kGold, "%s", p->name().c_str());
    ImGui::SameLine();
    ImGui::TextColored(kDim, " %s · ranked with %s · %d", p->position.c_str(), group.empty() ? "no group (not ranked)" : group.c_str(), season);
    if (pv == P.val.end()) {
        ImGui::TextColored(kDim, "No numbers for him in %d.", season);
        return;
    }
    std::map<std::string, std::vector<std::pair<std::size_t, std::string>>> blocks;
    for (std::size_t mi = 0; mi < defs.size() && mi < pv->second.size(); ++mi) {
        if (defs[mi].team || std::isnan(pv->second[mi])) continue;
        blocks[hub_block(defs[mi], P.pct.at(id)[mi] >= 0)].push_back({mi, id});
    }
    for (const auto& b : hub_player_blocks()) dh_card_block(b.c_str(), blocks[b], P, an_war_range(w()));
    // his tidbits: your director's reports on him, and his Scouting / Contract read this week
    ImGui::SeparatorText("Tidbits");
    if (director_quality(w(), me()) < 0) {
        ImGui::TextColored(kDim, "No director of analytics: no tidbits (every number above is still here).");
        return;
    }
    auto tb = hub_tidbits(w(), me(), "", id);
    std::vector<Tidbit> fresh;
    if (season == w().analytics.now.season) fresh = player_tidbits(w(), me(), id);
    int n = 0;
    for (const Tidbit& t : fresh) {
        ImGui::TextColored(kGold, "[%s]", t.tag.c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s", t.text.c_str());
        ++n;
    }
    for (const Tidbit* t : tb) {
        if (n >= 5) break;
        if (t->season != season) continue;
        ImGui::TextColored(kGold, "[%s]", t->tag.c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s (%d week %d)", t->text.c_str(), t->season, t->week);
        ++n;
    }
    if (n == 0) ImGui::TextColored(kDim, "Your director has nothing on him yet.");
}

void App::dh_player_cards()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    // the team's players with numbers that season: by position group (QB first), most snaps first within it
    static const std::vector<std::string> order = {"QB", "RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S", "K", "P", ""};
    auto gi = [&](const std::string& id) {
        const auto it = std::find(order.begin(), order.end(), an_group_of(w(), id));
        return static_cast<int>(it - order.begin());
    };
    std::vector<std::pair<float, std::string>> list;
    if (const auto ps = w().analytics.players.find(season); ps != w().analytics.players.end())
        for (const auto& [id, pl] : ps->second)
            if (pl.team == hubTeam) list.push_back({at(pl.c, PC::snaps), id});
    std::sort(list.begin(), list.end(), [&](const auto& a, const auto& b) {
        const int x = gi(a.second), y = gi(b.second);
        return x != y ? x < y : a.first != b.first ? a.first > b.first : a.second < b.second;
    });
    if (list.empty()) {
        ImGui::TextColored(kDim, "No numbers for this team in %d.", season);
        return;
    }
    if (hubPlayer.empty() || std::none_of(list.begin(), list.end(), [&](const auto& x) { return x.second == hubPlayer; })) hubPlayer = list.front().second;
    ImGui::BeginChild("##cardlist", ImVec2(260, 0), ImGuiChildFlags_Borders);
    for (const auto& [snaps, id] : list) {
        const Player* p = w().player(id);
        if (!p) continue;
        ImGui::PushID(id.c_str());
        const std::string g = an_group_of(w(), id);
        if (ImGui::Selectable(fmt("%-4s %s", g.empty() ? p->position.c_str() : g.c_str(), p->name().c_str()).c_str(), id == hubPlayer)) hubPlayer = id;
        ImGui::PopID();
    }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginChild("##card", ImVec2(0, 0));
    dh_player_card(hubPlayer, season);
    if (ImGui::SmallButton("Open his page")) {
        player = hubPlayer;
        playerView = "Ratings";
    }
    ImGui::EndChild();
}

// C3 the team dashboard: Efficiency, Tendencies, Luck, Coaching (ranked against every team).
void App::dh_team_dashboard()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    const AnPercentiles& P = hub_pct(season);
    const std::string id = "team:" + hubTeam;
    const auto pv = P.val.find(id);
    if (pv == P.val.end()) {
        ImGui::TextColored(kDim, "No numbers for this team in %d.", season);
        return;
    }
    const auto& defs = an_metrics(w());
    ImGui::TextColored(kGold, "%s", tname(hubTeam).c_str());
    ImGui::SameLine();
    ImGui::TextColored(kDim, " %d · ranked against all %zu teams", season, w().L.teams.size());
    std::map<std::string, std::vector<std::pair<std::size_t, std::string>>> blocks;
    for (std::size_t mi = 0; mi < defs.size() && mi < pv->second.size(); ++mi)
        if (defs[mi].team && !std::isnan(pv->second[mi])) blocks[hub_block(defs[mi], true)].push_back({mi, id});
    ImGui::BeginChild("##dash", ImVec2(0, 0));
    for (const auto& b : hub_team_blocks()) dh_card_block(b.c_str(), blocks[b], P, 0);
    ImGui::EndChild();
}

// C3 leaderboards: any metric, by rank, qualified first (the minimum sample), small samples on request.
void App::dh_leaderboards()
{
    const auto& defs = an_metrics(w());
    if (defs.empty()) return;
    hubMetric = std::clamp(hubMetric, 0, static_cast<int>(defs.size()) - 1);
    hub_season_bar(false);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(300);
    const MetricDef* m = &defs[static_cast<std::size_t>(hubMetric)];
    if (ImGui::BeginCombo("Metric", m->name.c_str(), ImGuiComboFlags_HeightLarge)) {
        std::vector<std::string> groups;
        for (const auto& d : defs)
            if (std::find(groups.begin(), groups.end(), d.group) == groups.end()) groups.push_back(d.group);
        for (const auto& g : groups) {
            ImGui::SeparatorText(g.c_str());
            for (std::size_t i = 0; i < defs.size(); ++i)
                if (defs[i].group == g && ImGui::Selectable(defs[i].name.c_str(), static_cast<int>(i) == hubMetric)) {
                    hubMetric = static_cast<int>(i);
                    hubGroup.clear();
                }
        }
        ImGui::EndCombo();
    }
    m = &defs[static_cast<std::size_t>(hubMetric)];
    if (!m->team) {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(90);
        if (ImGui::BeginCombo("Group", hubGroup.empty() ? "All" : hubGroup.c_str())) {
            if (ImGui::Selectable("All", hubGroup.empty())) hubGroup.clear();
            for (const auto& g : m->who)
                if (ImGui::Selectable(g.c_str(), g == hubGroup)) hubGroup = g;
            ImGui::EndCombo();
        }
    }
    ImGui::Checkbox("Small samples", &hubSmall);
    ImGui::SameLine();
    ImGui::Checkbox("Your team only", &hubMine);
    const int season = hub_season();
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("%s · %s · %s is better · ranked from %.0f %s%s", m->group.c_str(), m->band.c_str(),
                       m->better == "style" ? "neither (a style)" : m->better == "low" ? "lower" : "higher", m->threshold, m->sample.c_str(),
                       m->team ? "" : " · players rank within their position group");
    ImGui::PopStyleColor();
    auto rows = hub_leaderboard(w(), hub_pct(season), *m, season, hubGroup, hubSmall);
    if (hubMine) rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const HubRow& r) { return r.team != me(); }), rows.end());
    if (rows.empty()) {
        ImGui::TextColored(kDim, "Nobody has the sample yet (tick Small samples to see who's close).");
        return;
    }
    if (ImGui::BeginTable("board", 7, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* h : {"#", m->team ? "Team" : "Player", "Team", "Group", "Value", "Percentile (in his group)", "Sample"}) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        int place = 0;
        for (std::size_t i = 0; i < rows.size() && i < 200; ++i) {
            const HubRow& r = rows[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            if (r.qualified) ImGui::TextColored(kDim, "%d", ++place);
            else ImGui::TextColored(kDim, "-");
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<int>(i));
            if (m->team) ImGui::TextColored(r.team == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(r.team).c_str());
            else player_link(r.id);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextColored(r.team == me() ? kGold : kDim, "%s", r.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", r.group.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(r.qualified ? ImVec4(1, 1, 1, 1) : kDim, "%s", an_format(*m, r.value).c_str());
            ImGui::TableNextColumn();
            pct_bar(r.pct, m->better == "style");
            ImGui::TableNextColumn();
            ImGui::TextColored(r.qualified ? kDim : kRed, "%.0f / %.0f", r.sample, m->threshold);
        }
        ImGui::EndTable();
    }
}

// C3 the Tidbits list: your director's (opponent and practice reports) and the writer's public ones.
void App::dh_tidbits()
{
    const bool director = director_quality(w(), me()) >= 0;
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo("On team", hubTidTeam.empty() ? "Any team" : tname(hubTidTeam).c_str())) {
        if (ImGui::Selectable("Any team", hubTidTeam.empty())) hubTidTeam.clear();
        for (const auto& t : w().L.teams)
            if (ImGui::Selectable(t.fullName.c_str(), t.id == hubTidTeam)) hubTidTeam = t.id;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(130);
    if (ImGui::BeginCombo("Tag", hubTidTag.empty() ? "Any tag" : hubTidTag.c_str())) {
        if (ImGui::Selectable("Any tag", hubTidTag.empty())) hubTidTag.clear();
        for (const char* t : {"Game plan", "Self-scout", "Scouting", "Contract", "Regression"})
            if (ImGui::Selectable(t, hubTidTag == t)) hubTidTag = t;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(160);
    ImGui::InputTextWithHint("##tidname", "player name", hubTidText, sizeof hubTidText);
    if (!director) ImGui::TextColored(kGold, "No director of analytics: only the writer's public numbers below (hire a director for report tidbits).");
    else ImGui::TextColored(kDim, "Your director's report tidbits (his quality %.0f %%) and the analytics writer's public ones.", 100 * director_quality(w(), me()));
    std::string needle = hubTidText;
    std::transform(needle.begin(), needle.end(), needle.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    const auto list = hub_tidbits(w(), me(), hubTidTeam, "", hubTidTag);
    if (ImGui::BeginTable("tidbits", 5, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("When", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Tag", ImGuiTableColumnFlags_WidthFixed, 85);
        ImGui::TableSetupColumn("From", ImGuiTableColumnFlags_WidthFixed, 120);
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed, 170);
        ImGui::TableSetupColumn("Tidbit", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int shown = 0;
        for (const Tidbit* t : list) {
            const bool team = t->subject.rfind("team:", 0) == 0;
            const Player* p = team ? nullptr : w().player(t->subject);
            if (!needle.empty()) {
                if (!p) continue;
                std::string nm = p->name();
                std::transform(nm.begin(), nm.end(), nm.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (nm.find(needle) == std::string::npos) continue;
            }
            if (++shown > 300) break;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%d wk %d", t->season, t->week);
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%s", t->tag.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", t->where == "writer" ? "The writer" : t->where == "opponent" ? "Opponent rpt" : t->where == "practice" ? "Practice rpt" : "Your director");
            ImGui::TableNextColumn();
            ImGui::PushID(shown);
            if (team) ImGui::TextUnformatted(tname(t->subject.substr(5)).c_str());
            else player_link(t->subject);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", t->text.c_str());
        }
        if (shown == 0) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "None.");
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- #14 C5-C7: reports, game day, search

// C6: who writes your reports and gives game-day advice (or that nobody does).
void App::director_note(bool brief)
{
    const double q = director_quality(w(), me());
    if (q < 0) {
        ImGui::PushStyleColor(ImGuiCol_Text, kGold);
        ImGui::TextWrapped("No director of analytics: no tidbits and no game-day advice. Every number is still public (hire one on the staff chart).");
        ImGui::PopStyleColor();
        return;
    }
    const Staff* d = analytics_director(w(), me());
    if (brief) {
        ImGui::TextColored(kDim, "Director of analytics: %s, quality %.0f %%.", d ? d->name().c_str() : "?", 100 * q);
        return;
    }
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Director of analytics: %s, quality %.0f %% (his fit x the film and analytics facility). Quality sets how many tidbits "
                       "he writes (about 2-5 a report), how well he picks them, how often he reads luck as skill, and how much context he adds.",
                       d ? d->name().c_str() : "?", 100 * q);
    ImGui::PopStyleColor();
}

void App::player_tidbit_lines(const std::string& playerId, std::size_t most)
{
    if (!w().analytics.on) return;
    auto dim = [](const char* t) {
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", t);
        ImGui::PopStyleColor();
    };
    if (director_quality(w(), me()) < 0) {
        dim("No director of analytics: no scouting or contract tidbits on him.");
        return;
    }
    const auto tb = player_tidbits(w(), me(), playerId);
    if (tb.empty()) {
        dim("Your director has nothing on him (no number of his stands out).");
        return;
    }
    for (std::size_t i = 0; i < tb.size() && i < most; ++i) {
        ImGui::TextColored(kGold, "Director (%s):", tb[i].tag.c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s", tb[i].text.c_str());
    }
}

// C5: the opponent report's Tidbits and the practice report's Tendencies.
void App::reports_screen()
{
    stop_banner();
    for (const char* v : {"Opponent", "Practice"}) {
        const bool cur = reportView == v;
        if (cur) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(v)) reportView = v;
        if (cur) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
    director_note();
    const bool director = director_quality(w(), me()) >= 0;
    auto tidbit_table = [&](const char* id, const std::vector<const Tidbit*>& list) {
        if (!ImGui::BeginTable(id, 3, (kTable & ~ImGuiTableFlags_ScrollY) | ImGuiTableFlags_SizingStretchProp)) return;
        ImGui::TableSetupColumn("Tag", ImGuiTableColumnFlags_WidthFixed, 90);
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed, 190);
        ImGui::TableSetupColumn("Tidbit", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int n = 0;
        for (const Tidbit* t : list) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(t->tag == "Regression" ? ImVec4(0.85f, 0.55f, 0.70f, 1) : kGold, "%s", t->tag.c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(n++);
            if (t->subject.rfind("team:", 0) == 0) ImGui::TextUnformatted(tname(t->subject.substr(5)).c_str());
            else player_link(t->subject);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", t->text.c_str());
        }
        ImGui::EndTable();
    };
    if (reportView == "Opponent") {
        const auto ng = s->next_game();
        if (ng.opponent.empty()) {
            ImGui::TextColored(kDim, "No game ahead: the opponent report comes with the next game on the schedule.");
            return;
        }
        ImGui::SeparatorText(fmt("Opponent report: %s %s, week %d", ng.home ? "vs" : "at", tname(ng.opponent).c_str(), ng.week).c_str());
        // the public numbers: the opponent's most striking team metrics
        if (w().analytics.on) {
            const int season = hub_season();
            const AnPercentiles& P = hub_pct(season);
            const std::string key = "team:" + ng.opponent;
            const auto v = P.val.find(key);
            if (v != P.val.end()) {
                const auto& defs = an_metrics(w());
                const auto& pc = P.pct.at(key);
                std::vector<std::size_t> idx;
                for (std::size_t i = 0; i < defs.size() && i < v->second.size(); ++i)
                    if (defs[i].team && !std::isnan(v->second[i]) && pc[i] >= 0) idx.push_back(i);
                std::stable_sort(idx.begin(), idx.end(), [&](std::size_t a, std::size_t b) { return std::abs(pc[a] - 50) > std::abs(pc[b] - 50); });
                if (idx.size() > 8) idx.resize(8);
                ImGui::TextColored(kDim, "Their most striking numbers, %d (public: every club sees these):", season);
                if (ImGui::BeginTable("oppnums", 4, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
                    ImGui::TableSetupColumn("Metric", ImGuiTableColumnFlags_WidthFixed, 400);
                    ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthFixed, 80);
                    ImGui::TableSetupColumn("Percentile", ImGuiTableColumnFlags_WidthFixed, 115);
                    ImGui::TableSetupColumn("Band", ImGuiTableColumnFlags_WidthFixed, 100);
                    for (std::size_t i : idx) {
                        const MetricDef& m = defs[i];
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::TextUnformatted(m.name.c_str());
                        ImGui::TableNextColumn();
                        ImGui::TextUnformatted(an_format(m, v->second[i]).c_str());
                        ImGui::TableNextColumn();
                        pct_bar(pc[i], m.better == "style", 110);
                        ImGui::TableNextColumn();
                        ImGui::TextColored(band_colour(m.band), "%s", m.band.c_str());
                    }
                    ImGui::EndTable();
                }
            }
        }
        ImGui::SeparatorText("Tidbits");
        if (!director) {
            ImGui::TextColored(kDim, "No director: no tidbits.");
            return;
        }
        int week = 0;
        const auto list = hub_report(w(), me(), "opponent", ng.opponent, &week);
        if (list.empty()) ImGui::TextColored(kDim, "None yet: your director writes it after each week's games, on the next opponent.");
        else {
            ImGui::TextColored(kDim, "Written after week %d. Regression: a luck number he flags as likely to fall back.", week);
            tidbit_table("opptid", list);
        }
    } else {
        ImGui::SeparatorText("Practice report: Tendencies (your own team, as your director reads the numbers)");
        int week = 0;
        if (!director) ImGui::TextColored(kDim, "No director: no tendencies.");
        else {
            const auto list = hub_report(w(), me(), "practice", "", &week);
            if (list.empty()) ImGui::TextColored(kDim, "None yet: your director writes it after each week's games.");
            else {
                ImGui::TextColored(kDim, "Written after week %d.", week);
                tidbit_table("practid", list);
            }
        }
        // the practice notes (#25): the latest week's reads on your players, the notable first
        int latest = -1;
        for (const auto& n : w().teams.at(me()).practiceNotes)
            if (n.season == w().year.season) latest = std::max(latest, n.week);
        std::vector<const PracticeNote*> notes;
        for (const auto& n : w().teams.at(me()).practiceNotes) {
            const Player* p = w().player(n.playerId);
            if (n.season == w().year.season && n.week == latest && p && p->teamId == me()) notes.push_back(&n);
        }
        std::stable_sort(notes.begin(), notes.end(), [](const PracticeNote* a, const PracticeNote* b) { return a->notable > b->notable; });
        ImGui::SeparatorText(latest < 0 ? "Practice notes" : latest == 0 ? "Practice notes (camp)" : fmt("Practice notes, week %d", latest).c_str());
        if (notes.empty()) ImGui::TextColored(kDim, "No practice notes yet this season.");
        else if (ImGui::BeginTable("pnotes", 3, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthFixed, 200);
            ImGui::TableSetupColumn("Practice", ImGuiTableColumnFlags_WidthFixed, 230);
            ImGui::TableSetupColumn("Note", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableHeadersRow();
            int n = 0;
            for (const PracticeNote* x : notes) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::PushID(n++);
                player_link(x->playerId);
                ImGui::PopID();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", x->participation.c_str());
                ImGui::TableNextColumn();
                ImGui::TextColored(x->notable ? kGold : ImVec4(1, 1, 1, 1), "%s", x->note.c_str());
            }
            ImGui::EndTable();
        }
    }
}

// C6: the last game's win probability, the plays that swung it and the 4th-down calls against the model.
void App::recap_wp()
{
    const GameResult* gr = s->last_game();
    const SimBoxScore* b = gr ? s->engine().box(gr->gameId) : nullptr;
    if (!b) {
        ImGui::TextColored(kDim, "No game yet.");
        return;
    }
    const GameWp g = hub_game_wp(w(), *b, 8);
    if (g.home.empty()) {
        ImGui::TextColored(kDim, "No play records for this game (seasons before last keep only the box score).");
        return;
    }
    const bool homeMe = b->home == me();
    auto mine = [&](double home) { return homeMe ? home : 1.0 - home; };
    ImGui::Text("%s %d, %s %d", tname(b->away).c_str(), b->score[1], tname(b->home).c_str(), b->score[0]);
    ImGui::SameLine();
    ImGui::TextColored(kDim, "  your win probability before every play (the public model%s)", g.fitted ? "" : "; not fitted yet: placeholders");
    // the graph: 50 % across the middle, the quarters marked, the key plays numbered
    {
        const float W = ImGui::GetContentRegionAvail().x - 10, H = 160;
        const ImVec2 o = ImGui::GetCursorScreenPos();
        ImDrawList* d = ImGui::GetWindowDrawList();
        d->AddRectFilled(o, ImVec2(o.x + W, o.y + H), IM_COL32(30, 32, 38, 255), 4);
        const float x0 = o.x + 34, x1 = o.x + W - 8;
        const std::size_t n = g.home.size();
        auto X = [&](std::size_t i) { return x0 + (x1 - x0) * (n > 1 ? static_cast<float>(i) / static_cast<float>(n - 1) : 0.f); };
        auto Y = [&](double p) { return o.y + 8 + (H - 16) * static_cast<float>(1.0 - p); };
        for (double t : {0.25, 0.5, 0.75}) d->AddLine(ImVec2(x0, Y(t)), ImVec2(x1, Y(t)), t == 0.5 ? IM_COL32(120, 120, 130, 255) : IM_COL32(60, 62, 70, 255));
        d->AddText(ImVec2(o.x + 4, Y(1) - 2), IM_COL32(150, 150, 160, 255), "100");
        d->AddText(ImVec2(o.x + 8, Y(0.5) - 7), IM_COL32(150, 150, 160, 255), "50");
        d->AddText(ImVec2(o.x + 14, Y(0) - 12), IM_COL32(150, 150, 160, 255), "0");
        for (std::size_t i = 1; i < n; ++i)
            if (g.quarter[i] != g.quarter[i - 1]) {
                d->AddLine(ImVec2(X(i), o.y + 4), ImVec2(X(i), o.y + H - 4), IM_COL32(70, 72, 82, 255));
                const std::string q = g.quarter[i] >= 5 ? "OT" : fmt("Q%d", g.quarter[i]);
                d->AddText(ImVec2(X(i) + 3, o.y + 4), IM_COL32(150, 150, 160, 255), q.c_str());
            }
        for (std::size_t i = 1; i < n; ++i) {
            const double a = mine(g.home[i - 1]), c = mine(g.home[i]);
            const ImU32 col = c >= 0.5 ? IM_COL32(90, 150, 240, 255) : IM_COL32(225, 95, 85, 255);
            d->AddLine(ImVec2(X(i - 1), Y(a)), ImVec2(X(i), Y(c)), col, 2.0f);
        }
        for (std::size_t k = 0; k < g.swings.size(); ++k) {
            const auto i = static_cast<std::size_t>(g.swings[k].play) + 1;
            const ImVec2 c(X(i), Y(mine(g.home[i])));
            d->AddCircleFilled(c, 7, IM_COL32(230, 190, 80, 255));
            const std::string lbl = std::to_string(k + 1);
            d->AddText(ImVec2(c.x - 3.5f, c.y - 7), IM_COL32(20, 20, 20, 255), lbl.c_str());
        }
        ImGui::Dummy(ImVec2(W, H));
    }
    auto clk = [](int q, int c) { return fmt("%s %d:%02d", q >= 5 ? "OT" : fmt("Q%d", q).c_str(), c / 600, (c / 10) % 60); };
    ImGui::SeparatorText("Key plays (by how far they swung your win probability)");
    if (ImGui::BeginTable("swings", 5, (kTable & ~ImGuiTableFlags_ScrollY) | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 22);
        ImGui::TableSetupColumn("When", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 45);
        ImGui::TableSetupColumn("Play", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Your WP", ImGuiTableColumnFlags_WidthFixed, 160);
        ImGui::TableHeadersRow();
        for (std::size_t k = 0; k < g.swings.size(); ++k) {
            const WpSwing& x = g.swings[k];
            const double a = mine(x.before), c = mine(x.after);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%zu", k + 1);
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", clk(x.quarter, x.clock).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(x.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", x.text.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(c > a ? kGreen : kRed, "%.0f %% -> %.0f %% (%+.0f)", 100 * a, 100 * c, 100 * (c - a));
        }
        ImGui::EndTable();
    }
    // the advice setting and the 4th-down review
    ImGui::SeparatorText("4th downs: the call against the model");
    director_note(true);
    const bool director = director_quality(w(), me()) >= 0;
    ImGui::BeginDisabled(!director);
    bool on = director && s->advice_on();
    if (ImGui::Checkbox("Game-day advice from your director, in games you run", &on)) s->set_advice_on(on);
    ImGui::EndDisabled();
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
        ImGui::SetTooltip("The 3D game shows his line at each of your 4th downs, 2-point tries and timeouts. Your head coach ran this game\n"
                          "(his own judgement decided), so the gold lines are what your director would have said.");
    ImGui::SameLine();
    ImGui::TextColored(kDim, "(gold: what he'd have said on your calls; * the model's pick)");
    if (g.decisions.empty()) {
        ImGui::TextColored(kDim, "No 4th-down calls in this game.");
        return;
    }
    if (ImGui::BeginTable("fourths", 6, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, std::max(120.0f, ImGui::GetContentRegionAvail().y)))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("When", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 45);
        ImGui::TableSetupColumn("Situation", ImGuiTableColumnFlags_WidthFixed, 160);
        ImGui::TableSetupColumn("Call", ImGuiTableColumnFlags_WidthFixed, 75);
        ImGui::TableSetupColumn("The model: each option's win probability for the side with the ball", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("WP lost", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableHeadersRow();
        for (const WpDecision& x : g.decisions) {
            const bool ours = x.team == me();
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", clk(x.quarter, x.clock).c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(ours ? kGold : ImVec4(1, 1, 1, 1), "%s", x.team.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("4th & %d, %s %d", x.distance, x.yardline < 50 ? "own" : "their", x.yardline < 50 ? x.yardline : 100 - x.yardline);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(x.chose.c_str());
            ImGui::TableNextColumn();
            std::string opts;
            for (const auto& o : x.model.options) {
                const std::string ch = o.chance >= 0 ? fmt(" (%.0f %% to %s)", 100 * o.chance, o.option == "go" ? "convert" : "make") : "";
                opts += fmt("%s%s%s %.0f %%%s", opts.empty() ? "" : "    ", o.option == x.model.pick ? "* " : "", o.option.c_str(), 100 * o.wp, ch.c_str());
            }
            ImGui::TextUnformatted(opts.c_str());
            if (ours && director && s->advice_on()) ImGui::TextColored(kGold, "%s", x.line.c_str());
            ImGui::TableNextColumn();
            if (x.wpLost > 0.0005) ImGui::TextColored(x.wpLost >= 0.02 ? kRed : kGold, "%.1f %%", 100 * x.wpLost);
            else ImGui::TextColored(kGreen, "-");
        }
        ImGui::EndTable();
    }
}

// C7: a stat or metric filter (free agency, the trade finder): pick the number, the test, the bar.
bool App::stat_filter(const char* id, HubFilter& f)
{
    ImGui::PushID(id);
    bool changed = false;
    const auto& stats = hub_stats(w());
    const HubStat* cur = nullptr;
    for (const auto& st : stats)
        if (st.key == f.key) cur = &st;
    ImGui::SetNextItemWidth(260);
    if (ImGui::BeginCombo("##stat", cur ? cur->name.c_str() : "Filter by any stat or metric", ImGuiComboFlags_HeightLarge)) {
        if (ImGui::Selectable("No filter", !cur)) {
            f = HubFilter{};
            changed = true;
        }
        std::string group;
        for (const auto& st : stats) {
            if (st.group != group) {
                group = st.group;
                ImGui::SeparatorText(group.c_str());
            }
            ImGui::PushID(st.key.c_str());
            if (ImGui::Selectable(st.name.c_str(), cur == &st)) {
                f.key = st.key;
                f.atMost = false;
                f.min = 0;
                f.minPct = st.metric ? 75.0f : -1.0f;
                changed = true;
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    if (cur) {
        ImGui::SameLine();
        int mode = f.minPct >= 0 ? 2 : f.atMost ? 1 : 0;
        const char* modes[] = {"at least", "at most", "percentile at least"};
        ImGui::SetNextItemWidth(205);
        if (ImGui::Combo("##mode", &mode, modes, cur->metric ? 3 : 2)) {
            f.atMost = mode == 1;
            f.minPct = mode == 2 ? std::max(f.minPct, 75.0f) : -1.0f;
            changed = true;
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        if (f.minPct >= 0) changed |= ImGui::SliderFloat("##pct", &f.minPct, 0, 99, "%.0f");
        else changed |= ImGui::InputDouble("##min", &f.min, 0, 0, "%.2f");
    }
    ImGui::PopID();
    return changed;
}

void App::stat_cell(const HubFilter& f, int season, const AnPercentiles& P, const std::string& playerId)
{
    double v = 0;
    float pct = -1;
    if (!f.on() || !hub_stat_value(w(), P, season, playerId, f.key, v, pct)) {
        ImGui::TextColored(kDim, "-");
        return;
    }
    if (f.key.rfind("m:", 0) == 0) {
        const MetricDef& m = an_metrics(w())[static_cast<std::size_t>(an_metric_index(w(), f.key.substr(2)))];
        ImGui::TextUnformatted(an_format(m, v).c_str());
        ImGui::SameLine(0, 6);
        pct_bar(pct, m.better == "style", 60);
    } else ImGui::Text("%.0f", v);
}

// ---------------------------------------------------------------- the style mock-ups (2026-12-02): home, card, table

// Home: the tiled overview (one screen, a tile a job).
void App::overview()
{
    stop_banner();
    const float gap = 10, W = ImGui::GetContentRegionAvail().x;
    const float col = (W - 2 * gap) / 3, H = ImGui::GetContentRegionAvail().y;
    const float r1 = 196, r2 = 178, r3 = std::max(170.0f, H - r1 - r2 - 2 * gap - 4);

    // --- next game
    const auto ng = s->next_game();
    tile_begin("##next", "Next game", ImVec2(col, r1), ICON_FA_FOOTBALL);
    if (ng.opponent.empty()) ImGui::TextColored(look::muted, "No game on the schedule.");
    else {
        const Standings& st = table();
        push_font(look::bold, 24);
        ImGui::TextUnformatted(tname(ng.opponent).c_str());
        pop_font();
        ImGui::TextColored(look::muted, "Week %d  ·  %s  ·  %s", ng.week, date_label(ng.day).c_str(), ng.home ? "home" : "away");
        ImGui::Dummy(ImVec2(0, 4));
        auto rec = [&](const std::string& t) {
            const TeamRecord& r = st.of(t);
            return fmt("%d-%d%s", r.w, r.l, r.t ? fmt("-%d", r.t).c_str() : "");
        };
        chip(fmt("%s  %s", abbr(me()).c_str(), rec(me()).c_str()).c_str(), look::accentDeep, look::text, 0, false);
        ImGui::SameLine(0, 8);
        ImGui::TextColored(look::muted, "vs");
        ImGui::SameLine(0, 8);
        chip(fmt("%s  %s", abbr(ng.opponent).c_str(), rec(ng.opponent).c_str()).c_str(), hex_colour(w().L.team(ng.opponent).primary), look::text, 0, false);
        const TeamRecord& o = st.of(ng.opponent);
        if (o.w + o.l + o.t > 0) ImGui::TextColored(look::muted, "They score %.1f and allow %.1f a game", static_cast<double>(o.pf) / (o.w + o.l + o.t), static_cast<double>(o.pa) / (o.w + o.l + o.t));
        ImGui::SetCursorPosY(r1 - 34);
        if (link_button("Opponent report  >")) {
            go("Team", "Reports");
            reportView = "Opponent";
        }
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- last game: the score and its win-probability line
    tile_begin("##last", "Last game", ImVec2(col, r1), ICON_FA_CHART_LINE);
    const GameResult* g = s->last_game();
    const SimBoxScore* b = g ? s->engine().box(g->gameId) : nullptr;
    if (!b) ImGui::TextColored(look::muted, "No game yet.");
    else {
        const bool home = b->home == me();
        const int us = b->score[home ? 0 : 1], them = b->score[home ? 1 : 0];
        push_font(look::bold, 24);
        ImGui::TextColored(us > them ? look::good : us < them ? look::bad : look::text, "%s %d-%d", us > them ? "W" : us < them ? "L" : "T", us, them);
        pop_font();
        ImGui::SameLine(0, 10);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
        ImGui::TextColored(look::muted, "%s %s", home ? "vs" : "at", tname(home ? b->away : b->home).c_str());
        const GameWp wp = hub_game_wp(w(), *b, 1);
        if (wp.home.size() > 1) {
            const ImVec2 o = ImGui::GetCursorScreenPos();
            const float gw = col - 30, gh = 70;
            ImDrawList* d = ImGui::GetWindowDrawList();
            d->AddLine(ImVec2(o.x, o.y + gh * 0.5f), ImVec2(o.x + gw, o.y + gh * 0.5f), u32(look::edge));
            const std::size_t n = wp.home.size();
            for (std::size_t i = 1; i < n; ++i) {
                const double a = home ? wp.home[i - 1] : 1 - wp.home[i - 1], c = home ? wp.home[i] : 1 - wp.home[i];
                d->AddLine(ImVec2(o.x + gw * (i - 1) / (n - 1), o.y + gh * static_cast<float>(1 - a)), ImVec2(o.x + gw * i / (n - 1), o.y + gh * static_cast<float>(1 - c)),
                           u32(c >= 0.5 ? look::accent : look::bad), 2.0f);
            }
            ImGui::Dummy(ImVec2(gw, gh));
            ImGui::TextColored(look::muted, "Your win probability, kickoff to the final whistle");
        }
        ImGui::SetCursorPosY(r1 - 34);
        if (link_button("Win probability  >")) {
            go("Home", "Recap");
            recapView = "Win probability";
        }
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- standings: your division
    tile_begin("##stand", "Your division", ImVec2(col, r1), ICON_FA_TROPHY);
    {
        const Standings& st = table();
        const std::string div = w().L.team(me()).divisionId;
        std::vector<const TeamRecord*> rows;
        for (const auto& r : st.teams)
            if (w().L.team(r.teamId).divisionId == div) rows.push_back(&r);
        std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* c) { return a->divRank < c->divRank; });
        if (ImGui::BeginTable("##div", 4, ImGuiTableFlags_SizingStretchProp)) {
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 44);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 44);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 44);
            ImGui::TableNextRow();
            for (const char* h : {"Team", "W-L", "PF", "PA"}) {
                ImGui::TableNextColumn();
                ImGui::TextColored(look::muted, "%s", h);
            }
            for (const TeamRecord* r : rows) {
                const bool mine = r->teamId == me();
                ImGui::TableNextRow(ImGuiTableRowFlags_None, 26);
                if (mine) ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, u32(look::accent, 0.16f));
                ImGui::TableNextColumn();
                const ImVec2 p = ImGui::GetCursorScreenPos();
                ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x, p.y + 2), ImVec2(p.x + 4, p.y + ImGui::GetTextLineHeight() - 2), u32(hex_colour(w().L.team(r->teamId).primary)));
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);
                ImGui::TextColored(mine ? look::text : look::text, "%s", w().L.team(r->teamId).fullName.c_str());
                ImGui::TableNextColumn();
                ImGui::Text("%d-%d", r->w, r->l);
                ImGui::TableNextColumn();
                ImGui::TextColored(look::muted, "%d", r->pf);
                ImGui::TableNextColumn();
                ImGui::TextColored(look::muted, "%d", r->pa);
            }
            ImGui::EndTable();
        }
    }
    tile_end();

    // --- this week: seven days from today
    tile_begin("##week", "This week", ImVec2(col * 2 + gap, r2), ICON_FA_CALENDAR);
    {
        const float cw = (col * 2 + gap - 28 - 6 * 6) / 7;
        static const char* wd[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
        for (int i = 0; i < 7; ++i) {
            const int d = w().today + i;
            if (i) ImGui::SameLine(0, 6);
            ImGui::PushID(i);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, i == 0 ? mix(look::raised, look::accentDeep, 0.55f) : look::raised);
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 5);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8, 6));
            ImGui::BeginChild("##day", ImVec2(cw, r2 - 50), ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_NoScrollbar);
            push_font(look::semi, 12);
            ImGui::TextColored(i == 0 ? look::accentSoft : look::muted, "%s", wd[weekday(d)]);
            pop_font();
            push_font(look::bold, 22);
            ImGui::Text("%d", civil(d).day);
            pop_font();
            const int wk = w().year.week_of(d);
            if (wk > 0 && w().year.weekGames[static_cast<std::size_t>(wk - 1)] == d)
                for (const auto& gm : w().season.schedule.games)
                    if (gm.week == wk && (gm.home == me() || gm.away == me()))
                        chip(((gm.home == me() ? "vs " : "@ ") + abbr(gm.home == me() ? gm.away : gm.home)).c_str(), look::accent, ImVec4(1, 1, 1, 1), 0, false);
            for (const YearEvent* e : w().year.on(d)) {
                push_font(look::body, 13);
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + cw - 16);
                ImGui::TextColored(look::warn, "%s", e->name.c_str());
                ImGui::PopTextWrapPos();
                pop_font();
            }
            if (i > 0) {
                const Stop stp = s->stop_on(d, true);
                if (stp.kind != StopKind::None && stp.kind != StopKind::GameDay) {
                    push_font(look::body, 13);
                    ImGui::TextColored(look::muted, "%s", stp.kind == StopKind::MondayRecap ? "recap" : stp.kind == StopKind::Saturday ? "decisions" : "stop");
                    pop_font();
                }
            }
            ImGui::EndChild();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor();
            ImGui::PopID();
        }
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- to-do
    tile_begin("##todo", "To-do", ImVec2(col, r2), ICON_FA_LIST_CHECK);
    {
        int open = 0, decisions = 0;
        std::vector<const TodoItem*> top;
        const auto& items = s->todos();
        for (std::size_t i = items.size(); i > 0; --i)
            if (items[i - 1].open) {
                ++open;
                decisions += items[i - 1].decision;
                if (top.size() < 3) top.push_back(&items[i - 1]);
            }
        push_font(look::bold, 24);
        ImGui::Text("%d", open);
        pop_font();
        ImGui::SameLine(0, 8);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
        ImGui::TextColored(look::muted, "open  ·  %d decision%s", decisions, decisions == 1 ? "" : "s");
        if (top.empty()) ImGui::TextColored(look::muted, "Nothing waiting on you.");
        for (const TodoItem* t : top) {
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + col - 30);
            ImGui::TextColored(t->decision ? look::warn : look::text, "%s", t->text.c_str());
            ImGui::PopTextWrapPos();
        }
        ImGui::SetCursorPosY(r2 - 34);
        if (link_button("Open your list  >")) go("Home", "To-do");
    }
    tile_end();

    // --- headlines
    tile_begin("##news", "Headlines", ImVec2(col, r3), ICON_FA_NEWSPAPER);
    {
        int n = 0;
        for (std::size_t i = w().news.size(); i > 0 && n < 7; --i) {
            const NewsItem& it = w().news[i - 1];
            if (it.tier != "headline" && it.team != me()) continue;
            ++n;
            ImGui::TextColored(look::muted, "%s", date_label(it.day).substr(0, 6).c_str());
            ImGui::SameLine(64);
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + col - 92);
            ImGui::TextUnformatted(it.headline.c_str());
            ImGui::PopTextWrapPos();
        }
        if (!n) ImGui::TextColored(look::muted, "Quiet week.");
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- the club: cap, roster, health, morale
    tile_begin("##club", "Your club", ImVec2(col, r3), ICON_FA_SACK_DOLLAR);
    {
        const auto ros = w().on_team(me(), Status::Roster);
        int hurt = 0, unhappy = 0;
        for (const Player* p : ros) {
            hurt += w().files.at(p->id).injuryGames > 0;
            unhappy += mood_score(w(), p->id) < -8;
        }
        const Money room = cap_room(w(), me(), cap_season(w()));
        auto fact = [&](const char* k, const std::string& v, ImVec4 c) {
            ImGui::TextColored(look::muted, "%s", k);
            ImGui::SameLine(col * 0.48f);
            push_font(look::semi, 0);
            ImGui::TextColored(c, "%s", v.c_str());
            pop_font();
        };
        fact("Cap room", money(room), room < 0 ? look::bad : look::text);
        fact("Roster", fmt("%zu / 53", ros.size()), look::text);
        fact("Injured", fmt("%d", hurt), hurt ? look::warn : look::good);
        fact("Unsettled or worse", fmt("%d", unhappy), unhappy ? look::warn : look::good);
        const double q = director_quality(w(), me());
        fact("Director of analytics", q < 0 ? std::string("none") : fmt("%.0f %%", 100 * q), q < 0 ? look::muted : look::text);
        ImGui::SetCursorPosY(r3 - 34);
        if (link_button("Roster  >")) go("Team", "Roster");
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- your director: this week's top line
    tile_begin("##dir", "Your director", ImVec2(col, r3), ICON_FA_BRAIN);
    {
        if (director_quality(w(), me()) < 0) ImGui::TextColored(look::muted, "No director of analytics: no reports.");
        else {
            int wk = 0;
            auto list = hub_report(w(), me(), "practice", "", &wk);
            const auto opp = ng.opponent.empty() ? std::vector<const Tidbit*>{} : hub_report(w(), me(), "opponent", ng.opponent, &wk);
            list.insert(list.end(), opp.begin(), opp.end());
            int n = 0;
            for (const Tidbit* t : list) {
                if (++n > 2 || ImGui::GetCursorPosY() > r3 - 110) break;
                chip(t->tag.c_str(), t->tag == "Regression" ? ImVec4(0.45f, 0.24f, 0.36f, 1) : look::accentDeep, look::text, 0, false);
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + col - 30);
                ImGui::TextUnformatted(t->text.c_str());
                ImGui::PopTextWrapPos();
            }
            if (!n) ImGui::TextColored(look::muted, "Nothing yet this week.");
        }
        ImGui::SetCursorPosY(r3 - 34);
        if (link_button("Reports  >")) go("Team", "Reports");
    }
    tile_end();
}

// The player page's header band and status strip (the card's top).
void App::player_header(const Player& p)
{
    const float W = ImGui::GetContentRegionAvail().x;
    const ImVec4 team = p.teamId.empty() ? look::raised : hex_colour(w().L.team(p.teamId).primary);
    tile_begin("##phead", nullptr, ImVec2(W, 112));
    {
        ImDrawList* d = ImGui::GetWindowDrawList();
        const ImVec2 wp = ImGui::GetWindowPos();
        // the team's colour as a soft wash on the left
        d->AddRectFilledMultiColor(ImVec2(wp.x + 1, wp.y + 1), ImVec2(wp.x + W * 0.45f, wp.y + 111), u32(team, 0.45f), u32(team, 0.0f), u32(team, 0.0f), u32(team, 0.45f));
        // the badge: a silhouette in a ring (head and shoulders; a photo or face goes here later)
        const ImVec2 c(wp.x + 58, wp.y + 56);
        d->AddCircleFilled(c, 40, u32(mix(team, look::ground, 0.35f)));
        v2_silhouette(d, c, 40, u32(look::text, 0.55f));
        d->AddCircle(c, 40, u32(look::accentSoft, 0.55f), 0, 2);
        ImGui::SetCursorPos(ImVec2(116, 12));
        ImGui::BeginGroup();
        push_font(look::bold, 28);
        ImGui::TextUnformatted(p.name().c_str());
        pop_font();
        ImGui::TextColored(look::muted, "%s  ·  age %d  ·  %s  ·  %s", p.position.c_str(), p.age, p.teamId.empty() ? "no team" : tname(p.teamId).c_str(), p.archetype.c_str());
        ImGui::Dummy(ImVec2(0, 2));
        chip("OVR", look::raised, look::muted, 0, false);
        ImGui::SameLine(0, 4);
        rating_pill(p.overall);
        ImGui::SameLine(0, 14);
        chip("POT", look::raised, look::muted, 0, false);
        ImGui::SameLine(0, 4);
        rating_pill(p.overallPotential);
        ImGui::SameLine(0, 14);
        chip(to_string(p.status), look::raised, look::text, 0, false);
        ImGui::EndGroup();
        // the facts, right
        const float fx = W * 0.58f;
        auto fact = [&](float x, float y, const char* k, const std::string& v) {
            ImGui::SetCursorPos(ImVec2(x, y));
            ImGui::TextColored(look::muted, "%s", k);
            ImGui::SetCursorPos(ImVec2(x, y + 19));
            push_font(look::semi, 0);
            ImGui::TextUnformatted(v.c_str());
            pop_font();
        };
        fact(fx, 14, "Height / weight", fmt("%d'%d\"  ·  %d lb", p.body.heightIn / 12, p.body.heightIn % 12, p.body.weightLb));
        fact(fx, 60, "College", p.college);
        const auto ct = w().contracts.find(p.id);
        fact(fx + W * 0.2f, 14, "Contract", ct == w().contracts.end() ? std::string("none") : fmt("%s x %d", money(ct->second.apy()).c_str(), static_cast<int>(ct->second.years.size())));
        fact(fx + W * 0.2f, 60, "Experience", fmt("%d year%s pro", p.yearsPro, p.yearsPro == 1 ? "" : "s"));
    }
    tile_end();
    player_strip(p, true);
}

// the status strip: a tile a question (the director's tile only when asked)
void App::player_strip(const Player& p, bool directorTile)
{
    const float W = ImGui::GetContentRegionAvail().x;
    const float gap = 8, tw = directorTile ? (W - 4 * gap) / 5 : (W - 3 * gap) / 4, th = 104;
    const PlayerFile& f = w().files.at(p.id);
    tile_begin("##health", "Health", ImVec2(tw, th), ICON_FA_HEART_PULSE);
    if (f.injuryGames > 0) status_dot(look::bad, fmt("Out %.0f-%.0f games", f.injuryLo, f.injuryHi).c_str());
    else if (f.playingThrough) status_dot(look::warn, "Playing hurt");
    else status_dot(look::good, "Healthy");
    ImGui::TextColored(look::muted, "Season wear %.0f %%", 100 * f.wear);
    thin_bar(static_cast<float>(f.wear), f.wear > 0.6 ? look::warn : look::accent, tw - 30);
    tile_end();
    ImGui::SameLine(0, gap);
    tile_begin("##morale", "Morale", ImVec2(tw, th), ICON_FA_FACE_SMILE);
    {
        const double m = mood_score(w(), p.id);
        const std::string lab = morale_level(w(), p.id).value("label", std::string("?"));
        status_dot(m >= 5 ? look::good : m >= -3 ? look::accentSoft : m >= -8 ? look::warn : look::bad, lab.c_str());
        ImGui::TextColored(look::muted, "%s", f.tradeRequested ? "Has asked for a trade" : f.unhappyWeeks ? fmt("%d unhappy weeks", f.unhappyWeeks).c_str() : "No complaints");
    }
    tile_end();
    ImGui::SameLine(0, gap);
    tile_begin("##season", "This season", ImVec2(tw, th), ICON_FA_CHART_LINE);
    {
        double v = 0;
        float pct = -1;
        const int season = hub_season();
        const AnPercentiles& P = hub_pct(season);
        double games = 0, snaps = 0;
        hub_stat_value(w(), P, season, p.id, "c:games", games, pct);
        hub_stat_value(w(), P, season, p.id, "c:snaps", snaps, pct);
        ImGui::TextColored(look::muted, "%.0f games  ·  %.0f snaps", games, snaps);
        if (hub_stat_value(w(), P, season, p.id, "m:war", v, pct)) {
            ImGui::TextColored(look::muted, "WAR %.1f", v);
            if (pct >= 0) pct_bar(pct, false, tw - 30);
            else ImGui::TextColored(look::muted, "too few snaps to rank");
        } else ImGui::TextColored(look::muted, "No value yet");
    }
    tile_end();
    ImGui::SameLine(0, gap);
    tile_begin("##practice", "Practice", ImVec2(tw, th), ICON_FA_CLIPBOARD);
    {
        const PracticeNote* last = nullptr;
        if (!p.teamId.empty())
            for (const auto& n : w().teams.at(p.teamId).practiceNotes)
                if (n.playerId == p.id && (!last || n.season > last->season || (n.season == last->season && n.week >= last->week))) last = &n;
        if (!last || p.teamId != me()) ImGui::TextColored(look::muted, p.teamId == me() ? "No notes yet." : "Not your player.");
        else {
            ImGui::TextColored(look::muted, "Week %d  ·  %s", last->week, last->participation.substr(0, 12).c_str());
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + tw - 30);
            ImGui::TextColored(last->notable ? look::accentSoft : look::text, "%s", last->note.c_str());
            ImGui::PopTextWrapPos();
        }
    }
    tile_end();
    if (!directorTile) {
        ImGui::Dummy(ImVec2(0, 4));
        return;
    }
    ImGui::SameLine(0, gap);
    tile_begin("##director", "Your director", ImVec2(tw, th), ICON_FA_BRAIN);
    {
        if (director_quality(w(), me()) < 0) ImGui::TextColored(look::muted, "No director.");
        else {
            const auto tb = player_tidbits(w(), me(), p.id);
            if (tb.empty()) ImGui::TextColored(look::muted, "Nothing stands out.");
            else {
                push_font(look::body, 14);
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + tw - 30);
                ImGui::TextUnformatted(tb.front().text.c_str());
                ImGui::PopTextWrapPos();
                pop_font();
                if (ImGui::IsItemHovered() && tb.size() > 1) {
                    std::string all;
                    for (const auto& t : tb) all += t.tag + ": " + t.text + "\n";
                    ImGui::SetTooltip("%s", all.c_str());
                }
            }
        }
    }
    tile_end();
    ImGui::Dummy(ImVec2(0, 4));
}

// The roster as the table reference: tall rows, chips and pills you read by colour.
void App::roster_table()
{
    auto players = w().on_team(me(), Status::Roster);
    std::stable_sort(players.begin(), players.end(), [&](const Player* a, const Player* b) {
        const auto& o = w().pd.groupOrder;
        const auto ia = std::find(o.begin(), o.end(), a->group) - o.begin(), ib = std::find(o.begin(), o.end(), b->group) - o.begin();
        return ia != ib ? ia < ib : a->overall > b->overall;
    });
    push_font(look::semi, 0);
    ImGui::Text("%zu players", players.size());
    pop_font();
    ImGui::SameLine(0, 10);
    ImGui::TextColored(look::muted, "Cap room %s", money(cap_room(w(), me(), cap_season(w()))).c_str());
    ImGui::PushStyleColor(ImGuiCol_TableRowBg, look::tile);
    ImGui::PushStyleColor(ImGuiCol_TableRowBgAlt, mix(look::tile, look::raised, 0.35f));
    ImGui::PushStyleColor(ImGuiCol_TableHeaderBg, look::ground);
    ImGui::PushStyleColor(ImGuiCol_TableBorderLight, look::ground);
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(8, 6));
    const int season = hub_season();
    const AnPercentiles& P = hub_pct(season);
    if (ImGui::BeginTable("rosterx", 10, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingFixedFit,
                          ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("POS", ImGuiTableColumnFlags_WidthFixed, 52);
        ImGui::TableSetupColumn("PLAYER", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("AGE", ImGuiTableColumnFlags_WidthFixed, 34);
        ImGui::TableSetupColumn("OVR", ImGuiTableColumnFlags_WidthFixed, 44);
        ImGui::TableSetupColumn("POT", ImGuiTableColumnFlags_WidthFixed, 44);
        ImGui::TableSetupColumn("HEALTH", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("MORALE", ImGuiTableColumnFlags_WidthFixed, 96);
        ImGui::TableSetupColumn("CONTRACT", ImGuiTableColumnFlags_WidthFixed, 84);
        ImGui::TableSetupColumn("ENDS", ImGuiTableColumnFlags_WidthFixed, 54);
        ImGui::TableSetupColumn(fmt("WAR %d", season).c_str(), ImGuiTableColumnFlags_WidthFixed, 104);
        // a quiet header: small caps, muted
        ImGui::TableNextRow(ImGuiTableRowFlags_Headers, 28);
        for (int c = 0; c < 10; ++c) {
            ImGui::TableSetColumnIndex(c);
            push_font(look::semi, 12);
            ImGui::TextColored(look::muted, "%s", ImGui::TableGetColumnName(c));
            pop_font();
        }
        for (const Player* p : players) {
            ImGui::TableNextRow(ImGuiTableRowFlags_None, 44);
            ImGui::PushID(p->id.c_str());
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            chip(p->group.c_str(), group_colour(p->group), look::text, 40, false);
            ImGui::TableNextColumn();
            push_font(look::semi, 0);
            player_link(p->id);
            pop_font();
            push_font(look::body, 13);
            ImGui::TextColored(look::muted, "%s  ·  %s", p->position.c_str(), p->archetype.c_str());
            pop_font();
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 9);
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            rating_pill(p->overall);
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            const ImVec4 pc = rating_colour(p->overallPotential);
            chip(fmt("%d", p->overallPotential).c_str(), ImVec4(pc.x, pc.y, pc.z, 0.28f), pc, 40);
            ImGui::TableNextColumn();
            const PlayerFile& f = w().files.at(p->id);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 3);
            if (f.injuryGames > 0) status_dot(look::bad, fmt("Out %.0f-%.0f", f.injuryLo, f.injuryHi).c_str());
            else if (f.playingThrough) status_dot(look::warn, "Playing hurt");
            else status_dot(look::good, "Healthy");
            thin_bar(static_cast<float>(f.wear), f.wear > 0.6 ? look::warn : look::accent, 96, 4);
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 9);
            const double m = mood_score(w(), p->id);
            status_dot(m >= 5 ? look::good : m >= -3 ? look::accentSoft : m >= -8 ? look::warn : look::bad, morale_level(w(), p->id).value("label", std::string("?")).c_str());
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 9);
            const auto c = w().contracts.find(p->id);
            if (c != w().contracts.end()) ImGui::TextUnformatted(money(c->second.apy()).c_str());
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            if (c != w().contracts.end()) {
                const int end = c->second.last_real_season();
                const bool soon = end <= w().year.season;
                chip(fmt("%d", end).c_str(), soon ? ImVec4(0.45f, 0.30f, 0.10f, 1) : look::raised, soon ? look::warn : look::muted, 50, false);
            }
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 9);
            double v = 0;
            float pct = -1;
            if (hub_stat_value(w(), P, season, p->id, "m:war", v, pct) && pct >= 0) pct_bar(pct, false, 96);
            else ImGui::TextColored(look::muted, "small sample");
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(4);
}

// ---------------------------------------------------------------- the second layout (style mock-up, 2026-12-02)
// "Free from the sidebar": the sections across the top, the screens as pills under them, the club on the left of the
// bar, the date, the next stop and Continue on the right, the staff's ticker along the bottom. The screen gets the
// whole width. F2 switches between this and the first layout (--classic starts in the first).

static const char* kWdName[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
constexpr float kTop2 = 64, kTicker2 = 30;

static const char* v2_section_icon(const std::string& s)
{
    if (s == "Home") return ICON_FA_HOUSE;
    if (s == "Team") return ICON_FA_USERS;
    if (s == "Staff") return ICON_FA_USER_TIE;
    if (s == "Scouting") return ICON_FA_BINOCULARS;
    if (s == "Transactions") return ICON_FA_RIGHT_LEFT;
    if (s == "League") return ICON_FA_TROPHY;
    if (s == "Business") return ICON_FA_BRIEFCASE;
    return ICON_FA_DATABASE;
}

static std::string v2_ordinal(int n)
{
    const char* suf = (n % 100 >= 11 && n % 100 <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return fmt("%d%s", n, suf);
}

// "Nov 7 2027" -> "Nov 7"
static std::string v2_short_date(int day)
{
    const std::string s = date_label(day);
    const auto k = s.rfind(' ');
    return k == std::string::npos ? s : s.substr(0, k);
}

static void v2_centre_text(ImDrawList* d, float cx, float y, ImVec4 c, const char* t)
{
    const ImVec2 ts = ImGui::CalcTextSize(t);
    d->AddText(ImVec2(cx - ts.x * 0.5f, y), u32(c), t);
}

// small capitals
static void v2_caps(const char* t, ImVec4 c = look::muted, float size = 12)
{
    std::string u = t;
    for (auto& ch : u) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    push_font(look::semi, size);
    ImGui::TextColored(c, "%s", u.c_str());
    pop_font();
}

// an open ring (the gap at the bottom) filled to t, the number in it and a label in the gap
static void v2_ring(ImVec2 c, float r, float t, ImVec4 col, const char* big, const char* label)
{
    ImDrawList* d = ImGui::GetWindowDrawList();
    const float pi = 3.14159265f, a0 = 0.75f * pi, a1 = 2.25f * pi;
    d->PathArcTo(c, r, a0, a1, 48);
    d->PathStroke(u32(look::raised), ImDrawFlags_None, 6);
    d->PathArcTo(c, r, a0, a0 + (a1 - a0) * std::clamp(t, 0.f, 1.f), 48);
    d->PathStroke(u32(col), ImDrawFlags_None, 6);
    push_font(look::bold, 28);
    const ImVec2 ts = ImGui::CalcTextSize(big);
    d->AddText(ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f - 3), u32(look::text), big);
    pop_font();
    push_font(look::semi, 11);
    v2_centre_text(d, c.x, c.y + r - 8, look::muted, label);
    pop_font();
}

// a rounded pill (the screens under a section, filters)
static bool v2_pill(const char* label, bool on, bool outline = false)
{
    push_font(look::semi, 16);
    const ImVec2 ts = ImGui::CalcTextSize(label);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const ImVec2 sz(ts.x + 32, ts.y + 14);
    const bool clicked = ImGui::InvisibleButton(label, sz);
    const bool hov = ImGui::IsItemHovered();
    ImDrawList* d = ImGui::GetWindowDrawList();
    const ImVec2 q(p.x + sz.x, p.y + sz.y);
    if (on) {
        d->AddRectFilled(p, q, u32(look::accentDeep), sz.y * 0.5f);
        d->AddRect(p, q, u32(look::accent, 0.75f), sz.y * 0.5f);
    } else if (hov) d->AddRectFilled(p, q, u32(look::raised), sz.y * 0.5f);
    else if (outline) d->AddRect(p, q, u32(look::edge), sz.y * 0.5f);
    d->AddText(ImVec2(p.x + 16, p.y + 7), u32(on || hov ? look::text : look::muted), label);
    pop_font();
    return clicked;
}

static bool v2_icon_button(const char* label, ImVec2 size)
{
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, look::raised);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, look::accentDeep);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8);
    push_font(look::body, 18);
    const bool r = ImGui::Button(label, size);
    pop_font();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(3);
    return r;
}

void App::top_bar2()
{
    const float W = ImGui::GetIO().DisplaySize.x;
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(W, kTop2));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, look::tile);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("##top2", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
    ImDrawList* d = ImGui::GetWindowDrawList();
    d->AddLine(ImVec2(0, kTop2 - 2), ImVec2(W, kTop2 - 2), u32(look::edge));
    d->AddLine(ImVec2(0, kTop2 - 1), ImVec2(W, kTop2 - 1), IM_COL32(0, 0, 0, 170));
    if (busy) {
        ImGui::SetCursorPos(ImVec2(24, 22));
        if (loading) {
            ImGui::TextColored(look::accentSoft, "Loading %s...", loadName.c_str());
            ImGui::SameLine();
            ImGui::TextColored(look::muted, "replaying the league, now at %s", date_label(loadDay.load()).c_str());
        } else {
            ImGui::TextColored(look::accentSoft, "Simulating...");
            ImGui::SameLine();
            ImGui::TextColored(look::muted, "%s", busyLine.c_str());
            ImGui::SetCursorPos(ImVec2(W - 126, 12));
            if (ImGui::Button("Stop", ImVec2(110, 40))) s->stop_request = true;
        }
        ImGui::End();
        return;
    }

    // back and forward
    const bool canBack = navPos > 0, canFwd = navPos >= 0 && navPos + 1 < static_cast<int>(navHist.size());
    ImGui::SetCursorPos(ImVec2(12, 14));
    ImGui::BeginDisabled(!canBack);
    if (v2_icon_button(ICON_FA_ARROW_LEFT "##back", ImVec2(34, 36))) nav_to(navPos - 1);
    ImGui::EndDisabled();
    if (canBack && ImGui::IsItemHovered()) ImGui::SetTooltip("Back");
    ImGui::SetCursorPos(ImVec2(48, 14));
    ImGui::BeginDisabled(!canFwd);
    if (v2_icon_button(ICON_FA_ARROW_RIGHT "##fwd", ImVec2(34, 36))) nav_to(navPos + 1);
    ImGui::EndDisabled();
    if (canFwd && ImGui::IsItemHovered()) ImGui::SetTooltip("Forward");

    // the club: badge, name, record and place
    const float cx = 94; // right of the arrows
    if (logo_texture(logo_key(w(), me()), 80)) logo_at(d, logo_key(w(), me()), ImVec2(cx, 12), 40); // M7: the club's logo
    else {
        const ImVec4 tc = hex_colour(w().L.team(me()).primary);
        d->AddRectFilled(ImVec2(cx, 12), ImVec2(cx + 40, 52), u32(tc), 8);
        d->AddLine(ImVec2(cx + 4, 13), ImVec2(cx + 36, 13), IM_COL32(255, 255, 255, 70));
        push_font(look::bold, 15);
        v2_centre_text(d, cx + 20, 22, ImVec4(1, 1, 1, 1), abbr(me()).c_str());
        pop_font();
    }
    ImGui::SetCursorPos(ImVec2(cx + 52, 11));
    push_font(look::semi, 17);
    ImGui::TextUnformatted(tname(me()).c_str());
    pop_font();
    ImGui::SetCursorPos(ImVec2(cx + 52, 34));
    push_font(look::body, 13);
    const TeamRecord& rec = table().of(me());
    ImGui::TextColored(look::muted, "%s  ·  %s in the %s", record(me()).c_str(), v2_ordinal(rec.divRank).c_str(), w().L.division(w().L.team(me()).divisionId).name.c_str());
    pop_font();

    // the sections
    float x = 366;
    std::vector<Section> secs; // the regrouped sections; each opens on its overview
    for (const char* n : kHubSections) secs.push_back({n, {"Hub"}});
    for (const auto& sec : secs) {
        const bool cur = section == sec.name;
        ImGui::PushID(sec.name);
        push_font(look::semi, 15);
        const std::string label = std::string(v2_section_icon(sec.name)) + "  " + sec.name;
        const ImVec2 ts = ImGui::CalcTextSize(label.c_str());
        ImGui::SetCursorPos(ImVec2(x - 10, 0));
        if (ImGui::InvisibleButton("##sec", ImVec2(ts.x + 20, kTop2 - 2))) go(sec.name, "Hub");
        const bool hov = ImGui::IsItemHovered();
        if (hov && !cur) d->AddRectFilled(ImVec2(x - 10, 10), ImVec2(x + ts.x + 10, kTop2 - 10), u32(look::raised), 6);
        d->AddText(ImVec2(x, (kTop2 - ts.y) * 0.5f - 1), u32(cur || hov ? look::text : look::muted), label.c_str());
        if (cur) d->AddRectFilled(ImVec2(x - 2, kTop2 - 5), ImVec2(x + ts.x + 2, kTop2 - 2), u32(look::accent), 1.5f);
        pop_font();
        ImGui::PopID();
        x += ts.x + 26;
    }

    // right: Continue, the to-do bell, save / load, the date and the next stop
    float rx = W - 16 - 156;
    ImGui::SetCursorPos(ImVec2(rx, 12));
    ImGui::PushStyleColor(ImGuiCol_Button, mix(look::tile, look::accentDeep, 0.75f)); // the week strip's today box
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, mix(look::tile, look::accentDeep, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, mix(look::accentDeep, look::accent, 0.35f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(look::accent.x, look::accent.y, look::accent.z, 0.55f));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1);
    push_font(look::semi, 17);
    ImGui::PushStyleColor(ImGuiCol_Text, look::accentSoft);
    if (clock.live) {
        if (ImGui::Button(clock.yours ? "Staff pick" : "Next pick", ImVec2(156, 40))) start_job("The next pick", [this] { s->draft_next(); });
    } else if (stepping) {
        if (ImGui::Button("Stop  " ICON_FA_STOP, ImVec2(156, 40))) end_steps();
    } else if (ImGui::Button("Continue  " ICON_FA_FORWARD, ImVec2(156, 40))) start_continue();
    pop_font();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(5);

    rx -= 52;
    ImGui::SetCursorPos(ImVec2(rx, 14));
    if (v2_icon_button(ICON_FA_BELL "##todo2", ImVec2(40, 36))) go("Home", "To-do");
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Your to-do list");
    if (const int n = s->open_todos()) {
        d->AddCircleFilled(ImVec2(rx + 32, 18), 9, u32(look::bad));
        push_font(look::semi, 11);
        v2_centre_text(d, rx + 32, 11, ImVec4(1, 1, 1, 1), fmt("%d", n).c_str());
        pop_font();
    }
    rx -= 46;
    ImGui::SetCursorPos(ImVec2(rx, 14));
    if (v2_icon_button(ICON_FA_FLOPPY_DISK "##save2", ImVec2(40, 36)) || saveOpen) {
        ImGui::OpenPopup("##saveload");
        if (!saveOpen || saveName.empty()) saveName = default_save_name();
        saveOpen = keepSaves;
        savesListed = -100;
    }
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Save / Load");
    rx -= 46; // M7: the Handbook and Settings
    ImGui::SetCursorPos(ImVec2(rx, 14));
    if (v2_icon_button(ICON_FA_BOOK_OPEN "##handbook", ImVec2(40, 36))) go("Handbook", "Key dates");
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Front Office Handbook");
    rx -= 46;
    ImGui::SetCursorPos(ImVec2(rx, 14));
    if (v2_icon_button(ICON_FA_GEAR "##settings", ImVec2(40, 36))) go("Settings", "League");
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Settings");
    ImGui::SetNextWindowPos(ImVec2(W - 900, kTop2 + 2));
    ImGui::SetNextWindowSize(ImVec2(880, 0));
    if (ImGui::BeginPopup("##saveload")) {
        save_load_panel(true);
        ImGui::EndPopup();
    }

    const float bw = 300, x0 = rx - 12 - bw;
    const Stop nx = s->next_stop();
    std::string line = s->next_stop_line();
    if (line.rfind("Next stop: ", 0) == 0) line = line.substr(11);
    ImGui::SetCursorPos(ImVec2(x0, 0));
    if (ImGui::InvisibleButton("##stopbox", ImVec2(bw, kTop2 - 2)) || keepDetail) ImGui::OpenPopup("##nextdetail");
    if (ImGui::IsItemHovered()) d->AddRectFilled(ImVec2(x0, 9), ImVec2(x0 + bw, kTop2 - 9), u32(look::raised), 6);
    std::string part = w().part();
    if (!part.empty()) part[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(part[0])));
    ImGui::PushClipRect(ImVec2(x0, 0), ImVec2(x0 + bw, kTop2), true);
    push_font(look::semi, 15);
    const std::string top = fmt("%s %s  ·  %s", kWdName[weekday(w().today)], date_label(w().today).c_str(), part.c_str());
    d->AddText(ImVec2(x0 + bw - 10 - ImGui::CalcTextSize(top.c_str()).x, 12), u32(look::text), top.c_str());
    pop_font();
    push_font(look::body, 13);
    const std::string nxt = "Next: " + line;
    d->AddText(ImVec2(x0 + bw - 10 - ImGui::CalcTextSize(nxt.c_str()).x, 34), u32(nx.hard ? look::warn : look::muted), nxt.c_str());
    pop_font();
    ImGui::PopClipRect();
    ImGui::SetNextWindowPos(ImVec2(W - 660, kTop2 + 2));
    ImGui::SetNextWindowSize(ImVec2(640, 0));
    if (ImGui::BeginPopup("##nextdetail")) {
        v2_caps("What will be simmed", look::accentSoft, 13);
        for (const auto& l : s->next_stop_detail()) {
            ImGui::Bullet();
            ImGui::TextWrapped("%s", l.c_str());
        }
        if (nx.hard) ImGui::TextColored(look::bad, "A major event: Continue always stops there.");
        ImGui::EndPopup();
    }
    ImGui::End();
}

void App::subnav2()
{
    const auto it = kRegroup.find(section);
    if (it == kRegroup.end()) return;
    const bool page = !player.empty() || !boxGame.empty();
    const HubPill* cur = nullptr;
    for (std::size_t i = 0; i < it->second.size(); ++i) {
        const HubPill& pl = it->second[i];
        bool on = false;
        for (const char* c : pl.screens) on = on || screen == c;
        if (on) cur = &pl;
        if (i) ImGui::SameLine(0, 6);
        if (v2_pill(pl.label, on && !page)) {
            if (pl.screens.empty()) message = std::string(pl.label) + ": not built yet in the prototype.";
            else go(section, pl.screens.front());
        }
    }
    if (cur && cur->screens.size() > 1) { // the screens under this pill
        ImGui::SameLine(0, 16);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 6);
        ImGui::TextColored(look::edge, "|");
        ImGui::PushID("##sub");
        for (const char* c : cur->screens) {
            ImGui::SameLine(0, 10);
            if (v2_pill(c, screen == c && !page, true)) go(section, c);
        }
        ImGui::PopID();
    }
    if (!player.empty() || !boxGame.empty()) { // the trail: a page open over the screen
        const Player* p = player.empty() ? nullptr : w().player(player);
        ImGui::SameLine(0, 18);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 6);
        ImGui::TextColored(look::muted, ICON_FA_CHEVRON_RIGHT);
        ImGui::SameLine(0, 10);
        push_font(look::semi, 15);
        ImGui::TextUnformatted(p ? p->name().c_str() : "Box score");
        pop_font();
    }
    ImGui::Dummy(ImVec2(0, 4));
}

void App::ticker2()
{
    if (busy) return;
    const ImVec2 D = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(0, D.y - kTicker2));
    ImGui::SetNextWindowSize(ImVec2(D.x, kTicker2));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, look::tile);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16, 5));
    ImGui::Begin("##ticker2", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
    ImGui::GetWindowDrawList()->AddLine(ImVec2(0, D.y - kTicker2), ImVec2(D.x, D.y - kTicker2), u32(look::edge));
    push_font(look::semi, 11);
    chip("STAFF", look::accentDeep, look::accentSoft, 0, false);
    pop_font();
    ImGui::SameLine(0, 12);
    const auto& log = s->staff_log();
    std::string t;
    for (std::size_t i = log.size(), k = 0; i > 0 && k < 6; --i, ++k) {
        if (k) t += "      •      ";
        t += v2_short_date(log[i - 1].day) + "   " + log[i - 1].text;
    }
    push_font(look::body, 14);
    ImGui::TextColored(look::muted, "%s", t.c_str());
    pop_font();
    ImGui::End();
}

void App::main_area2()
{
    const ImVec2 D = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(0, kTop2));
    ImGui::SetNextWindowSize(ImVec2(D.x, D.y - kTop2 - (busy ? 0 : kTicker2)));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(24, 14));
    ImGui::Begin("##main2", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PopStyleVar();
    if (busy) {
        ImGui::TextColored(look::accentSoft, loading ? "Loading a save..." : "Simulating to the next stop...");
        ImGui::TextColored(look::muted, loading ? "The league is replayed from its seed with every command you gave; the window comes back when it's there."
                                                : "The window comes back at the stop (Stop returns control at the end of the day).");
        ImGui::End();
        return;
    }
    subnav2();
    if (!message.empty()) {
        ImGui::TextColored(look::accentSoft, "%s", message.c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("x")) message.clear();
    }
    if (!player.empty()) player_page();
    else if (!boxGame.empty()) box_score(boxGame);
    else dispatch();
    ImGui::End();
    ticker2();
}


// ---- the pill sheet (style mock-up): the stoplight tiers and the elite candidates side by side
void App::pill_sheet()
{
    struct E {
        const char* name;
        const char* note;
        ImVec4 fill, sheen, border, text;
        bool gem;
    };
    const ImVec4 dark{0.08f, 0.09f, 0.12f, 1}, none{0, 0, 0, 0}, white{1, 1, 1, 1};
    const E es[] = {
        {"Platinum", "flat silver-white", {0.86f, 0.88f, 0.92f, 1}, none, none, dark, false},
        {"Platinum sheen", "two-tone, like polished metal", {0.70f, 0.73f, 0.80f, 1}, {0.96f, 0.97f, 1.0f, 1}, {1, 1, 1, 0.9f}, dark, false},
        {"Diamond", "icy white, cyan edge, a gem", {0.62f, 0.86f, 0.98f, 1}, {0.95f, 0.99f, 1.0f, 1}, {0.45f, 0.88f, 1.0f, 1}, dark, true},
        {"Pearl", "warm white", {0.94f, 0.91f, 0.85f, 1}, none, none, dark, false},
        {"White ring", "dark pill, white ring and number", {0.10f, 0.11f, 0.15f, 1}, none, {0.95f, 0.96f, 1.0f, 1}, white, false},
        {"Violet", "games' usual top tier", {0.62f, 0.42f, 0.98f, 1}, none, none, white, false},
        {"Cobalt", "deep blue", {0.25f, 0.45f, 0.95f, 1}, none, none, white, false},
        {"Cyan", "bright, broadcast", {0.16f, 0.78f, 0.90f, 1}, none, none, dark, false},
        {"Holo", "violet over blue, two-tone", {0.30f, 0.50f, 0.98f, 1}, {0.68f, 0.48f, 1.0f, 1}, none, white, false},
    };
    ImDrawList* d = ImGui::GetWindowDrawList();
    auto pill = [&](ImVec2 p, float w, float h, const std::string& txt, ImVec4 fill, ImVec4 sheen, ImVec4 border, ImVec4 tc, bool gem, float fs) {
        const float r = h * 0.5f;
        const ImVec2 q(p.x + w, p.y + h);
        if (sheen.w > 0) { // a smooth top-to-bottom gradient, sheen to fill
            const int v0 = d->VtxBuffer.Size;
            d->AddRectFilled(p, q, IM_COL32_WHITE, r);
            ImGui::ShadeVertsLinearColorGradientKeepAlpha(d, v0, d->VtxBuffer.Size, p, ImVec2(p.x, q.y), u32(sheen), u32(fill));
        } else if (fill.w > 0) d->AddRectFilled(p, q, u32(fill), r);
        if (border.w > 0) d->AddRect(p, q, u32(border), r, 0, h > 30 ? 2.0f : 1.5f);
        push_font(gem ? look::semi : look::bold, fs); // the bold face carries no icons
        const std::string t = gem ? std::string(ICON_FA_GEM " ") + txt : txt;
        const ImVec2 ts = ImGui::CalcTextSize(t.c_str());
        d->AddText(ImVec2(p.x + (w - ts.x) * 0.5f, p.y + (h - ts.y) * 0.5f), u32(tc), t.c_str());
        pop_font();
    };
    auto tier = [&](ImVec2 p, int v) {
        const ImVec4 c = rating_colour(v);
        pill(p, 50, 24, fmt("%d", v), c, ImVec4(0, 0, 0, 0), ImVec4(0, 0, 0, 0), v >= 60 && v < 70 ? ImVec4(0.12f, 0.10f, 0.02f, 1) : white, false, 15);
    };

    push_font(look::bold, 24);
    ImGui::TextUnformatted("Rating pills: the stoplight and an elite colour");
    pop_font();
    ImGui::TextColored(look::muted, "Red below 60, yellow 60-69, green 70-84; the elite colour at 85 and up. Each row: the four tiers as they sit in a table, the potential chip (the faint version), a large one, and a roster row.");
    ImGui::Dummy(ImVec2(0, 6));
    const ImVec2 o = ImGui::GetCursorScreenPos();
    const float colX[] = {300, 370, 440, 520, 610, 700, 840};
    push_font(look::semi, 11);
    const char* heads[] = {"BELOW 60", "60-69", "70-84", "ELITE", "POTENTIAL", "LARGE", "IN A ROW"};
    for (int k = 0; k < 7; ++k) d->AddText(ImVec2(o.x + colX[k], o.y), u32(look::muted), heads[k]);
    pop_font();
    const float rowH = 66;
    for (int i = 0; i < static_cast<int>(sizeof es / sizeof es[0]); ++i) {
        const E& e = es[i];
        const float y = o.y + 24 + i * rowH;
        d->AddRectFilled(ImVec2(o.x, y), ImVec2(o.x + 1240, y + rowH - 8), u32(look::tile), 6);
        d->AddLine(ImVec2(o.x + 6, y + 1), ImVec2(o.x + 1234, y + 1), IM_COL32(255, 255, 255, 22));
        push_font(look::semi, 16);
        d->AddText(ImVec2(o.x + 16, y + 10), u32(look::text), fmt("%d.  %s", i + 1, e.name).c_str());
        pop_font();
        push_font(look::body, 13);
        d->AddText(ImVec2(o.x + 38, y + 32), u32(look::muted), e.note);
        pop_font();
        const float py = y + (rowH - 8 - 24) * 0.5f;
        tier(ImVec2(o.x + colX[0], py), 52);
        tier(ImVec2(o.x + colX[1], py), 64);
        tier(ImVec2(o.x + colX[2], py), 77);
        pill(ImVec2(o.x + colX[3], py), e.gem ? 62 : 50, 24, "88", e.fill, e.sheen, e.border, e.text, e.gem, 15);
        // the potential chip: the colour faint behind, the number in the colour
        const ImVec4 hue = e.sheen.w > 0 ? mix(e.fill, e.sheen, 0.5f) : (e.border.w > 0 && e.fill.x < 0.2f ? e.border : e.fill);
        pill(ImVec2(o.x + colX[4], py), 50, 24, "93", ImVec4(hue.x, hue.y, hue.z, 0.22f), ImVec4(0, 0, 0, 0), e.border.w > 0 ? ImVec4(e.border.x, e.border.y, e.border.z, 0.45f) : ImVec4(0, 0, 0, 0), hue, false, 15);
        pill(ImVec2(o.x + colX[5], y + (rowH - 8 - 40) * 0.5f), e.gem ? 104 : 84, 40, "94", e.fill, e.sheen, e.border, e.text, e.gem, 24);
        // a roster row
        const float rx = o.x + colX[6];
        push_font(look::semi, 15);
        d->AddText(ImVec2(rx, py + 2), u32(look::text), "Casey Birchwick");
        pop_font();
        tier(ImVec2(rx + 150, py), 71);
        pill(ImVec2(rx + 210, py), e.gem ? 62 : 50, 24, "87", e.fill, e.sheen, e.border, e.text, e.gem, 15);
        tier(ImVec2(rx + (e.gem ? 282 : 270), py), 63);
    }
    ImGui::Dummy(ImVec2(1240, 24 + rowH * (sizeof es / sizeof es[0])));
}

// ---- Home: the next game across the top, what needs you and the club beside it, the week, then four reads
void App::home2(bool rundown)
{
    stop_banner();
    const float gap = 12, W = ImGui::GetContentRegionAvail().x;
    const float rA = 230, rB = 118;
    const float rC = std::max(250.0f, ImGui::GetContentRegionAvail().y - rA - rB - 2 * gap - 2);
    const float wM = std::floor(W * 0.5f - gap * 0.5f), wQ = std::floor((W - wM - 2 * gap) / 2);
    const auto ng = s->next_game();
    const Standings& st = table();

    // --- the matchup
    tile_begin("##match", nullptr, ImVec2(wM, rA));
    if (ng.opponent.empty()) ImGui::TextColored(look::muted, "No game on the schedule.");
    else {
        ImDrawList* d = ImGui::GetWindowDrawList();
        const ImVec2 o = ImGui::GetWindowPos();
        const ImVec4 us = hex_colour(w().L.team(me()).primary), them = hex_colour(w().L.team(ng.opponent).primary);
        const float mid = o.x + wM * 0.5f;
        d->AddRectFilledMultiColor(ImVec2(o.x + 2, o.y + 2), ImVec2(mid, o.y + rA - 2), u32(us, 0.55f), u32(us, 0.0f), u32(us, 0.0f), u32(us, 0.55f));
        d->AddRectFilledMultiColor(ImVec2(mid, o.y + 2), ImVec2(o.x + wM - 2, o.y + rA - 2), u32(them, 0.0f), u32(them, 0.55f), u32(them, 0.55f), u32(them, 0.0f));
        push_font(look::semi, 12);
        v2_centre_text(d, mid, o.y + 14, look::muted, fmt("WEEK %d  ·  %s %s  ·  %s", ng.week, kWdName[weekday(ng.day)], v2_short_date(ng.day).c_str(), ng.home ? "HOME" : "AWAY").c_str());
        pop_font();
        auto side = [&](const std::string& t, bool left) {
            const TeamRecord& r = st.of(t);
            const float x = left ? o.x + 28 : o.x + wM - 28;
            push_font(look::bold, 54);
            const std::string ab = abbr(t);
            const float aw = ImGui::CalcTextSize(ab.c_str()).x;
            d->AddText(ImVec2(left ? x : x - aw, o.y + 28), u32(look::text), ab.c_str());
            pop_font();
            logo_at(d, logo_key(w(), t), ImVec2(left ? x + aw + 14 : x - aw - 14 - 60, o.y + 32), 60); // M7
            push_font(look::semi, 15);
            const std::string nm = w().L.team(t).fullName;
            d->AddText(ImVec2(left ? x : x - ImGui::CalcTextSize(nm.c_str()).x, o.y + 98), u32(look::text), nm.c_str());
            pop_font();
            push_font(look::body, 13);
            const std::string rs = fmt("%d-%d%s  ·  %s in division", r.w, r.l, r.t ? fmt("-%d", r.t).c_str() : "", v2_ordinal(r.divRank).c_str());
            d->AddText(ImVec2(left ? x : x - ImGui::CalcTextSize(rs.c_str()).x, o.y + 120), u32(look::muted), rs.c_str());
            pop_font();
        };
        side(me(), true);
        side(ng.opponent, false);
        const int days = ng.day - w().today;
        push_font(look::bold, 34);
        v2_centre_text(d, mid, o.y + 42, look::text, days <= 0 ? "TODAY" : fmt("%d", days).c_str());
        pop_font();
        push_font(look::semi, 11);
        v2_centre_text(d, mid, o.y + 86, look::muted, days <= 0 ? "GAME DAY" : days == 1 ? "DAY TO KICKOFF" : "DAYS TO KICKOFF");
        pop_font();
        // points for and against a game, mirrored from the middle (the better side in violet)
        auto per = [&](const std::string& t, bool pf) {
            const TeamRecord& r = st.of(t);
            const int g = r.w + r.l + r.t;
            return g ? (pf ? r.pf : r.pa) / static_cast<double>(g) : 0.0;
        };
        const char* labs[] = {"POINTS SCORED", "POINTS ALLOWED"};
        for (int k = 0; k < 2; ++k) {
            const double a = per(me(), k == 0), b = per(ng.opponent, k == 0);
            const float y = o.y + 150 + k * 24, half = wM * 0.25f, inner = 64;
            const double mx = std::max(1.0, std::max(a, b));
            const float la = half * static_cast<float>(a / mx), lb = half * static_cast<float>(b / mx);
            const bool aBetter = k == 0 ? a > b : a < b;
            push_font(look::semi, 11);
            v2_centre_text(d, mid, y, look::muted, labs[k]);
            pop_font();
            d->AddRectFilled(ImVec2(mid - inner - half, y + 4), ImVec2(mid - inner, y + 10), u32(look::raised), 3);
            d->AddRectFilled(ImVec2(mid - inner - la, y + 4), ImVec2(mid - inner, y + 10), u32(aBetter ? look::accent : look::muted), 3);
            d->AddRectFilled(ImVec2(mid + inner, y + 4), ImVec2(mid + inner + half, y + 10), u32(look::raised), 3);
            d->AddRectFilled(ImVec2(mid + inner, y + 4), ImVec2(mid + inner + lb, y + 10), u32(aBetter ? look::muted : look::accent), 3);
            push_font(look::semi, 14);
            const std::string sa = fmt("%.1f", a), sb = fmt("%.1f", b);
            d->AddText(ImVec2(mid - inner - half - 10 - ImGui::CalcTextSize(sa.c_str()).x, y - 2), u32(look::text), sa.c_str());
            d->AddText(ImVec2(mid + inner + half + 10, y - 2), u32(look::text), sb.c_str());
            pop_font();
        }
        ImGui::SetCursorPos(ImVec2(12, rA - 34));
        if (link_button("Game plan  >")) go("Team", "Game plan");
        const float lw = ImGui::CalcTextSize("Opponent report  >").x + 10;
        ImGui::SetCursorPos(ImVec2(wM - 12 - lw, rA - 34));
        if (link_button("Opponent report  >")) {
            go("Team", "Reports");
            reportView = "Opponent";
        }
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- what needs you (the landing pages: every area's to-dos, and the club's numbers move to Team)
    if (rundown) home_rundown(W - wM - gap, rA);
    else {
    tile_begin("##needs", "Needs you", ImVec2(wQ, rA), ICON_FA_BELL);
    {
        int open = 0, decisions = 0;
        std::vector<const TodoItem*> top;
        const auto& items = s->todos();
        for (std::size_t i = items.size(); i > 0; --i)
            if (items[i - 1].open) {
                ++open;
                decisions += items[i - 1].decision;
                if (top.size() < 3) top.push_back(&items[i - 1]);
            }
        if (!open) {
            ImGui::Dummy(ImVec2(0, 12));
            push_font(look::body, 38);
            ImGui::TextColored(look::good, ICON_FA_CIRCLE_CHECK);
            pop_font();
            ImGui::SameLine(0, 14);
            ImGui::BeginGroup();
            push_font(look::semi, 19);
            ImGui::TextUnformatted("All clear");
            pop_font();
            ImGui::TextColored(look::muted, "Nothing is waiting on you.");
            ImGui::EndGroup();
        } else {
            push_font(look::bold, 30);
            ImGui::Text("%d", open);
            pop_font();
            ImGui::SameLine(0, 8);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 11);
            ImGui::TextColored(look::muted, "open  ·  %d decision%s", decisions, decisions == 1 ? "" : "s");
            for (const TodoItem* t : top) {
                if (ImGui::GetCursorPosY() > rA - 70) break;
                if (t->decision) {
                    push_font(look::semi, 12);
                    chip("DECISION", ImVec4(0.45f, 0.30f, 0.10f, 1), look::warn, 0, false);
                    pop_font();
                }
                ImGui::PushTextWrapPos(0);
                ImGui::TextUnformatted(t->text.c_str());
                ImGui::PopTextWrapPos();
            }
        }
        ImGui::SetCursorPos(ImVec2(12, rA - 34));
        if (link_button("To-do list  >")) go("Home", "To-do");
    }
    tile_end();
    ImGui::SameLine(0, gap);

    // --- the club in four numbers
    tile_begin("##club2", "Your club", ImVec2(wQ, rA), ICON_FA_SACK_DOLLAR);
    {
        const auto ros = w().on_team(me(), Status::Roster);
        int hurt = 0, unsettled = 0;
        for (const Player* p : ros) {
            hurt += w().files.at(p->id).injuryGames > 0;
            unsettled += mood_score(w(), p->id) < -3;
        }
        const int cs = cap_season(w());
        const Money room = cap_room(w(), me(), cs);
        const float cw = (wQ - 28) / 2;
        auto kpi = [&](float x, float y, const char* k, const std::string& v, const std::string& sub, ImVec4 c) {
            ImGui::SetCursorPos(ImVec2(x, y));
            v2_caps(k);
            ImGui::SetCursorPos(ImVec2(x, y + 16));
            push_font(look::bold, 26);
            ImGui::TextColored(c, "%s", v.c_str());
            pop_font();
            ImGui::SetCursorPos(ImVec2(x, y + 50));
            push_font(look::body, 13);
            ImGui::TextColored(look::muted, "%s", sub.c_str());
            pop_font();
        };
        kpi(14, 38, "Cap room", money(room), "of " + money(league_cap(w(), cs)), room < 0 ? look::bad : look::text);
        kpi(14 + cw, 38, "Roster", fmt("%zu / %d", ros.size(), roster_limit(w())), fmt("practice squad %d", w().count(me(), Status::PracticeSquad)), look::text);
        kpi(14, 114, "Injured", fmt("%d", hurt), "on the roster", hurt ? look::warn : look::good);
        kpi(14 + cw, 114, "Unsettled", fmt("%d", unsettled), "unsettled or worse", unsettled ? look::warn : look::good);
        ImGui::SetCursorPos(ImVec2(12, rA - 34));
        if (link_button("Roster  >")) go("Team", "Roster");
    }
    tile_end();
    }

    // --- the week: today and the six days after it
    tile_begin("##week2", nullptr, ImVec2(W, rB));
    {
        ImDrawList* d = ImGui::GetWindowDrawList();
        const ImVec2 o = ImGui::GetWindowPos();
        ImGui::SetCursorPos(ImVec2(14, 12));
        ImGui::TextColored(look::accent, ICON_FA_CALENDAR);
        ImGui::SameLine(0, 7);
        v2_caps("This week", look::accentSoft, 13);
        ImGui::SetCursorPos(ImVec2(12, rB - 34));
        if (link_button("Calendar  >")) go("Home", "Calendar");
        const float x0 = 150, cw = (W - x0 - 10) / 7;
        for (int i = 0; i < 7; ++i) {
            const int dd = w().today + i;
            const float x = o.x + x0 + i * cw;
            if (i == 0) d->AddRectFilled(ImVec2(x + 2, o.y + 8), ImVec2(x + cw - 4, o.y + rB - 8), u32(look::accentDeep, 0.6f), 6);
            else d->AddLine(ImVec2(x, o.y + 14), ImVec2(x, o.y + rB - 14), u32(look::edge));
            ImGui::PushClipRect(ImVec2(x, o.y), ImVec2(x + cw - 6, o.y + rB - 8), true);
            ImGui::SetCursorScreenPos(ImVec2(x + 12, o.y + 10));
            push_font(look::bold, 22);
            ImGui::Text("%d", civil(dd).day);
            pop_font();
            ImGui::SameLine(0, 7);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            v2_caps(i == 0 ? "today" : kWdName[weekday(dd)], i == 0 ? look::accentSoft : look::muted);
            ImGui::SetCursorScreenPos(ImVec2(x + 12, o.y + 46));
            ImGui::BeginGroup();
            ImGui::PushTextWrapPos(x + cw - 14 - o.x);
            const int wk = w().year.week_of(dd);
            if (wk > 0 && w().year.weekGames[static_cast<std::size_t>(wk - 1)] == dd)
                for (const auto& gm : w().season.schedule.games)
                    if (gm.week == wk && (gm.home == me() || gm.away == me())) {
                        push_font(look::semi, 14);
                        chip(((gm.home == me() ? "vs " : "@ ") + abbr(gm.home == me() ? gm.away : gm.home)).c_str(), look::accent, look::onAccent, 0, false);
                        pop_font();
                    }
            push_font(look::body, 13);
            if (dd == w().year.tradeDeadline) ImGui::TextColored(look::warn, "Trade deadline");
            for (const YearEvent* e : w().year.on(dd)) ImGui::TextColored(look::warn, "%s", e->name.c_str());
            if (i > 0) {
                const Stop stp = s->stop_on(dd, true);
                if (stp.kind == StopKind::MondayRecap) ImGui::TextColored(look::muted, "Recap");
                else if (stp.kind == StopKind::Saturday) ImGui::TextColored(look::muted, "Decisions due");
                else if (stp.kind != StopKind::None && stp.kind != StopKind::GameDay) ImGui::TextColored(stp.hard ? look::bad : look::muted, "Stop");
            }
            pop_font();
            ImGui::PopTextWrapPos();
            ImGui::EndGroup();
            ImGui::PopClipRect();
        }
    }
    tile_end();

    // --- four reads: the last game, the division, your director, the league
    const float wC = std::floor((W - 3 * gap) / 4);
    tile_begin("##last2", "Last game", ImVec2(wC, rC), ICON_FA_CHART_LINE);
    {
        const GameResult* g = s->last_game();
        const SimBoxScore* b = g ? s->engine().box(g->gameId) : nullptr;
        if (!b) ImGui::TextColored(look::muted, "No game yet.");
        else {
            const bool home = b->home == me();
            const int us = b->score[home ? 0 : 1], them = b->score[home ? 1 : 0];
            push_font(look::bold, 30);
            ImGui::TextColored(us > them ? look::good : us < them ? look::bad : look::text, "%s %d-%d", us > them ? "W" : us < them ? "L" : "T", us, them);
            pop_font();
            ImGui::SameLine(0, 10);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 11);
            ImGui::TextColored(look::muted, "%s %s", home ? "vs" : "at", tname(home ? b->away : b->home).c_str());
            const GameWp wp = hub_game_wp(w(), *b, 1);
            if (wp.home.size() > 1) {
                ImGui::Dummy(ImVec2(0, 6));
                const ImVec2 o = ImGui::GetCursorScreenPos();
                const float gw = wC - 30, gh = std::max(60.0f, rC - 190);
                ImDrawList* d = ImGui::GetWindowDrawList();
                d->AddRectFilled(o, ImVec2(o.x + gw, o.y + gh), u32(look::ground, 0.6f), 4);
                d->AddLine(ImVec2(o.x, o.y + gh * 0.5f), ImVec2(o.x + gw, o.y + gh * 0.5f), u32(look::edge));
                for (int q = 1; q < 4; ++q) d->AddLine(ImVec2(o.x + gw * q / 4, o.y), ImVec2(o.x + gw * q / 4, o.y + gh), u32(look::edge, 0.5f));
                const std::size_t n = wp.home.size();
                for (std::size_t i = 1; i < n; ++i) {
                    const double a = home ? wp.home[i - 1] : 1 - wp.home[i - 1], c = home ? wp.home[i] : 1 - wp.home[i];
                    d->AddLine(ImVec2(o.x + gw * (i - 1) / (n - 1), o.y + 4 + (gh - 8) * static_cast<float>(1 - a)), ImVec2(o.x + gw * i / (n - 1), o.y + 4 + (gh - 8) * static_cast<float>(1 - c)),
                               u32(c >= 0.5 ? look::accent : look::bad), 2.0f);
                }
                ImGui::Dummy(ImVec2(gw, gh));
                push_font(look::body, 13);
                ImGui::TextColored(look::muted, "Your win probability, play by play (quarters marked)");
                pop_font();
            }
            ImGui::SetCursorPos(ImVec2(12, rC - 34));
            if (link_button("Win probability  >")) {
                go("Home", "Recap");
                recapView = "Win probability";
            }
            ImGui::SameLine(0, 10);
            if (link_button("Box score  >")) boxGame = g->gameId;
        }
    }
    tile_end();
    ImGui::SameLine(0, gap);

    tile_begin("##div2", "Your division", ImVec2(wC, rC), ICON_FA_TROPHY);
    {
        const std::string div = w().L.team(me()).divisionId;
        push_font(look::body, 13);
        ImGui::TextColored(look::muted, "%s", w().L.division(div).name.c_str());
        pop_font();
        std::vector<const TeamRecord*> rows;
        for (const auto& r : st.teams)
            if (w().L.team(r.teamId).divisionId == div) rows.push_back(&r);
        std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* c) { return a->divRank < c->divRank; });
        if (ImGui::BeginTable("##div2t", 5, ImGuiTableFlags_SizingStretchProp)) {
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 18);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 40);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 34);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 34);
            ImGui::TableNextRow();
            for (const char* h : {"", "Team", "W-L", "PF", "PA"}) {
                ImGui::TableNextColumn();
                v2_caps(h, look::muted, 11);
            }
            for (const TeamRecord* r : rows) {
                const bool mine = r->teamId == me();
                ImGui::TableNextRow(ImGuiTableRowFlags_None, 34);
                if (mine) ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, u32(look::accent, 0.16f));
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
                ImGui::TextColored(look::muted, "%d", r->divRank);
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
                const ImVec2 p = ImGui::GetCursorScreenPos();
                ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x, p.y + 2), ImVec2(p.x + 4, p.y + ImGui::GetTextLineHeight() - 2), u32(hex_colour(w().L.team(r->teamId).primary)));
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);
                push_font(mine ? look::semi : look::body, 0);
                ImGui::TextUnformatted(w().L.team(r->teamId).fullName.c_str());
                pop_font();
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
                ImGui::Text("%d-%d", r->w, r->l);
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
                ImGui::TextColored(look::muted, "%d", r->pf);
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 7);
                ImGui::TextColored(look::muted, "%d", r->pa);
            }
            ImGui::EndTable();
        }
        ImGui::SetCursorPos(ImVec2(12, rC - 34));
        if (link_button("Standings  >")) go("League", "Standings");
    }
    tile_end();
    ImGui::SameLine(0, gap);

    tile_begin("##dir2", "Your director", ImVec2(wC, rC), ICON_FA_BRAIN);
    {
        if (director_quality(w(), me()) < 0) ImGui::TextColored(look::muted, "No director of analytics: no reports.");
        else {
            int wk = 0;
            auto list = hub_report(w(), me(), "practice", "", &wk);
            const auto opp = ng.opponent.empty() ? std::vector<const Tidbit*>{} : hub_report(w(), me(), "opponent", ng.opponent, &wk);
            list.insert(list.end(), opp.begin(), opp.end());
            int n = 0;
            for (const Tidbit* t : list) {
                if (++n > 3 || ImGui::GetCursorPosY() > rC - 120) break;
                push_font(look::semi, 12);
                chip(t->tag.c_str(), t->tag == "Regression" ? ImVec4(0.45f, 0.24f, 0.36f, 1) : look::accentDeep, look::text, 0, false);
                pop_font();
                ImGui::PushTextWrapPos(0);
                ImGui::TextUnformatted(t->text.c_str());
                ImGui::PopTextWrapPos();
                ImGui::Dummy(ImVec2(0, 4));
            }
            if (!n) ImGui::TextColored(look::muted, "Nothing yet this week.");
        }
        ImGui::SetCursorPos(ImVec2(12, rC - 34));
        if (link_button("Reports  >")) go("Team", "Reports");
    }
    tile_end();
    ImGui::SameLine(0, gap);

    tile_begin("##news2", "Around the league", ImVec2(wC, rC), ICON_FA_NEWSPAPER);
    {
        int n = 0;
        for (std::size_t i = w().news.size(); i > 0 && n < 9; --i) {
            const NewsItem& it = w().news[i - 1];
            if (it.tier != "headline" && it.team != me()) continue;
            if (ImGui::GetCursorPosY() > rC - 70) break;
            ++n;
            push_font(look::semi, 12);
            ImGui::TextColored(look::muted, "%s", v2_short_date(it.day).c_str());
            pop_font();
            ImGui::SameLine(62);
            ImGui::PushTextWrapPos(0);
            ImGui::TextUnformatted(it.headline.c_str());
            ImGui::PopTextWrapPos();
        }
        if (!n) ImGui::TextColored(look::muted, "Quiet week.");
        ImGui::SetCursorPos(ImVec2(12, rC - 34));
        if (link_button("News  >")) go("League", "News");
    }
    tile_end();
}

// ---- the landing pages (style mock-up, the regrouped outline, 2026-12-03): every section opens on a hub - its
// numbers and its own to-dos across the top, then a tile for each screen under it. Tiles marked "sample" in the
// review notes use made-up content where the prototype has no screen behind them yet.

namespace {
std::string nice_role(std::string r)
{
    for (auto& c : r)
        if (c == '_') c = ' ';
    if (!r.empty()) r[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(r[0])));
    return r;
}

// a row: a left part, then text pinned to the right edge
void hub_right_text(const std::string& t, ImVec4 c = look::muted)
{
    const float x = ImGui::GetWindowContentRegionMax().x - ImGui::CalcTextSize(t.c_str()).x;
    ImGui::SameLine(std::max(ImGui::GetCursorPosX() + 8, x));
    ImGui::TextColored(c, "%s", t.c_str());
}

// a bar a row: label, the bar, the value
void hub_bar_row(const char* label, float t, ImVec4 c, const std::string& value, float labelW = 120)
{
    const float W = ImGui::GetContentRegionAvail().x, lh = ImGui::GetTextLineHeight();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* d = ImGui::GetWindowDrawList();
    const float x0 = p.x + labelW, x1 = p.x + W - 74, y = p.y + lh * 0.5f - 3.5f;
    d->AddRectFilled(ImVec2(x0, y), ImVec2(x1, y + 7), u32(look::raised), 3.5f);
    d->AddRectFilled(ImVec2(x0, y), ImVec2(x0 + (x1 - x0) * std::clamp(t, 0.f, 1.f), y + 7), u32(c), 3.5f);
    ImGui::TextUnformatted(label);
    d->AddText(ImVec2(p.x + W - ImGui::CalcTextSize(value.c_str()).x, p.y), u32(look::text), value.c_str());
}

// a view's tone in the prototype's colours (ui-spec.md, the look)
ImVec4 tone_c(fmgmt::ui::Tone t)
{
    using fmgmt::ui::Tone;
    switch (t) {
    case Tone::Plain: return look::text;
    case Tone::Muted: return look::muted;
    case Tone::Good: return look::good;
    case Tone::Warn: return look::warn;
    case Tone::Bad: return look::bad;
    case Tone::Accent: return look::accent;
    }
    return look::text;
}

} // namespace

std::vector<HubTodo> App::hub_todos(const std::string& sec)
{
    std::vector<HubTodo> out;
    for (const auto& td : fmgmt::ui::section_todos(*s, sec)) out.push_back({td.text, td.decision});
    return out;
}

// a view's section top, drawn by hub_top below
void App::hub_top(const fmgmt::ui::SectionTop& top)
{
    std::vector<HubKpi> kpis;
    for (const auto& k : top.kpis) kpis.push_back({k.label, k.value, k.note, tone_c(k.tone)});
    std::vector<HubTodo> todos;
    for (const auto& td : top.todos) todos.push_back({td.text, td.decision});
    hub_top(top.blurb.c_str(), kpis, todos);
}

// the section's name and line, its numbers, its to-dos
void App::hub_top(const char* blurb, const std::vector<HubKpi>& kpis, const std::vector<HubTodo>& todos)
{
    // no stop banner on the landing pages: the page itself says where you are (Rob 2026-12-03)
    const float W = ImGui::GetContentRegionAvail().x, gap = 12, h = 128;
    const float wk = std::floor(W * 0.58f);
    tile_begin("##hubk", nullptr, ImVec2(wk, h));
    {
        push_font(look::bold, 24);
        ImGui::TextUnformatted(section.c_str());
        pop_font();
        ImGui::SameLine(0, 12);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 9);
        push_font(look::body, 13);
        ImGui::TextColored(look::muted, "%s", blurb);
        pop_font();
        const float cw = (wk - 28) / static_cast<float>(std::max<std::size_t>(1, kpis.size()));
        ImDrawList* d = ImGui::GetWindowDrawList();
        const ImVec2 o = ImGui::GetWindowPos();
        for (std::size_t i = 0; i < kpis.size(); ++i) {
            const float x = 14 + cw * static_cast<float>(i);
            if (i) d->AddLine(ImVec2(o.x + x - 10, o.y + 52), ImVec2(o.x + x - 10, o.y + h - 14), u32(look::edge));
            ImGui::SetCursorPos(ImVec2(x, 48));
            v2_caps(kpis[i].k.c_str(), look::muted, 11);
            ImGui::SetCursorPos(ImVec2(x, 64));
            push_font(look::bold, 26);
            ImGui::TextColored(kpis[i].c, "%s", kpis[i].v.c_str());
            pop_font();
            ImGui::SetCursorPos(ImVec2(x, 98));
            push_font(look::body, 13);
            ImGui::TextColored(look::muted, "%s", kpis[i].sub.c_str());
            pop_font();
        }
    }
    tile_close();
    ImGui::SameLine(0, gap);
    tile_begin("##hubt", nullptr, ImVec2(W - wk - gap, h));
    {
        ImGui::TextColored(look::accent, ICON_FA_BELL);
        ImGui::SameLine(0, 7);
        v2_caps("To do here", look::accentSoft, 13);
        ImGui::SameLine(0, 8);
        push_font(look::semi, 12);
        chip(fmt("%zu", todos.size()).c_str(), todos.empty() ? look::raised : look::accentDeep, look::text, 22);
        pop_font();
        if (todos.empty()) ImGui::TextColored(look::muted, "Nothing waiting here.");
        int n = 0;
        for (const HubTodo& t : todos) {
            if (++n > 3) break;
            push_font(look::semi, 11);
            if (t.decision) chip("DECISION", ImVec4(0.45f, 0.30f, 0.10f, 1), look::warn, 70, false);
            else chip("FYI", look::raised, look::muted, 70, false);
            pop_font();
            ImGui::SameLine(0, 10);
            ImGui::PushClipRect(ImGui::GetCursorScreenPos(), ImVec2(ImGui::GetWindowPos().x + ImGui::GetWindowSize().x - 14, ImGui::GetCursorScreenPos().y + 30), true);
            ImGui::TextUnformatted(t.text.c_str());
            ImGui::PopClipRect();
        }
        if (todos.size() > 3) {
            ImGui::SetCursorPos(ImVec2(ImGui::GetWindowSize().x - 120, 8));
            link_button(fmt("All %zu  >", todos.size()).c_str());
        }
    }
    tile_close();
    ImGui::Dummy(ImVec2(0, 2));
}

// a player line: his rating, name, position, then text on the right
void App::hub_player(const Player& p, const std::string& right, ImVec4 rc)
{
    push_font(look::bold, 13);
    rating_pill(p.overall, 34);
    pop_font();
    ImGui::SameLine(0, 10);
    ImGui::PushID(p.id.c_str());
    if (ImGui::Selectable(p.name().c_str(), false, ImGuiSelectableFlags_None, ImVec2(ImGui::CalcTextSize(p.name().c_str()).x, 0))) player = p.id;
    ImGui::PopID();
    ImGui::SameLine(0, 8);
    ImGui::TextColored(look::muted, "%s", p.position.c_str());
    if (!right.empty()) hub_right_text(right, rc);
}

// a view's player line: the same as hub_player
void App::hub_line(const fmgmt::ui::PlayerLine& p)
{
    push_font(look::bold, 13);
    rating_pill(p.overall, 34);
    pop_font();
    ImGui::SameLine(0, 10);
    ImGui::PushID(p.id.c_str());
    if (ImGui::Selectable(p.name.c_str(), false, ImGuiSelectableFlags_None, ImVec2(ImGui::CalcTextSize(p.name.c_str()).x, 0))) player = p.id;
    ImGui::PopID();
    ImGui::SameLine(0, 8);
    ImGui::TextColored(look::muted, "%s", p.position.c_str());
    if (!p.right.empty()) hub_right_text(p.right, tone_c(p.tone));
}

void App::hub()
{
    if (section == "Home") home_week();
    else if (section == "Team") hub_team();
    else if (section == "Staff") hub_staff();
    else if (section == "Scouting") hub_scouting();
    else if (section == "Transactions") hub_transactions();
    else if (section == "League") hub_league();
    else if (section == "Business") hub_business();
}

// ---- Team: who plays, the room, who's growing (screen_views: team_overview)
void App::hub_team()
{
    const auto v = ui::team_overview(*s);
    hub_top(v.top);

    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float h1 = std::floor((H - gap) * 0.54f), h2 = H - h1 - gap - 2;
    const float w1 = std::floor(W * 0.38f), w2 = std::floor((W - w1 - 2 * gap) / 2);

    // the starters: the best at each group
    tile_begin("##starters", "Depth chart: your starters", ImVec2(w1, h1), ICON_FA_LIST_OL);
    {
        if (ImGui::BeginTable("##st", 2, ImGuiTableFlags_SizingStretchSame)) {
            for (std::size_t i = 0; i < v.starters.size(); ++i) {
                if (i % 2 == 0) ImGui::TableNextRow(ImGuiTableRowFlags_None, 30);
                ImGui::TableNextColumn();
                push_font(look::semi, 11);
                chip(v.starters[i].group.c_str(), group_colour(v.starters[i].group), look::text, 38, false);
                pop_font();
                ImGui::SameLine(0, 8);
                hub_line(v.starters[i]);
            }
            ImGui::EndTable();
        }
        foot("Depth chart  >", h1, [this] { go("Team", "Depth chart"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // the roster by position: how many, and how good
    tile_begin("##hgroups", "Roster by position", ImVec2(w2, h1), ICON_FA_USERS);
    {
        if (ImGui::BeginTable("##grp", 2, ImGuiTableFlags_SizingStretchSame)) {
            for (std::size_t k = 0; k < v.groups.size(); ++k) {
                const auto& g = v.groups[k];
                if (k % 2 == 0) ImGui::TableNextRow(ImGuiTableRowFlags_None, 28);
                ImGui::TableNextColumn();
                push_font(look::semi, 11);
                chip(g.group.c_str(), group_colour(g.group), look::text, 42, false);
                pop_font();
                ImGui::SameLine(0, 10);
                push_font(look::bold, 13);
                rating_pill(g.average, 34);
                pop_font();
                ImGui::SameLine(0, 10);
                ImGui::TextColored(look::muted, "%d player%s", g.count, g.count == 1 ? "" : "s");
            }
            ImGui::EndTable();
        }
        foot("Roster  >", h1, [this] { go("Team", "Roster"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // the injury report
    tile_begin("##hinj", "Injury report", ImVec2(w2, h1), ICON_FA_BRIEFCASE_MEDICAL);
    {
        for (const auto& p : v.injuries) {
            if (ImGui::GetCursorPosY() > h1 - 70) break;
            hub_line(p);
        }
        if (v.injuries.empty()) ImGui::TextColored(look::good, ICON_FA_CIRCLE_CHECK "  Nobody hurt.");
        foot("Roster: injured  >", h1, [this] { go("Team", "Injuries"); });
    }
    tile_close();

    // the locker room
    const float w3 = std::floor((W - 2 * gap) / 3);
    tile_begin("##hroom", "Locker room", ImVec2(w3, h2), ICON_FA_PEOPLE_GROUP);
    {
        const float n = static_cast<float>(std::max(1, v.happy + v.settled + v.unsettled));
        const ImVec2 p = ImGui::GetCursorScreenPos();
        const float bw = ImGui::GetContentRegionAvail().x;
        ImDrawList* d = ImGui::GetWindowDrawList();
        const float a = bw * v.happy / n, b = bw * v.settled / n;
        d->AddRectFilled(p, ImVec2(p.x + a, p.y + 12), u32(look::good), 3, ImDrawFlags_RoundCornersLeft);
        d->AddRectFilled(ImVec2(p.x + a, p.y), ImVec2(p.x + a + b, p.y + 12), u32(look::raised));
        d->AddRectFilled(ImVec2(p.x + a + b, p.y), ImVec2(p.x + bw, p.y + 12), u32(look::warn), 3, ImDrawFlags_RoundCornersRight);
        ImGui::Dummy(ImVec2(bw, 16));
        ImGui::TextColored(look::muted, "%d happy  ·  %d settled  ·  %d unsettled", v.happy, v.settled, v.unsettled);
        ImGui::Dummy(ImVec2(0, 4));
        v2_caps("Most unsettled", look::muted, 11);
        for (const auto& q : v.mostUnsettled) {
            if (ImGui::GetCursorPosY() > h2 - 66) break;
            hub_line(q);
        }
        foot("Locker room  >", h2, nullptr);
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // development: the young players with the most room
    tile_begin("##hdev", "Development", ImVec2(w3, h2), ICON_FA_ARROW_TREND_UP);
    {
        ImGui::TextColored(look::muted, "Young players with the most room to grow");
        for (std::size_t i = 0; i < v.development.size() && i < 4; ++i) {
            if (ImGui::GetCursorPosY() > h2 - 66) break;
            const auto& p = v.development[i];
            hub_line(p);
            ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - 96);
            ImGui::TextColored(look::muted, ICON_FA_ARROW_RIGHT);
            ImGui::SameLine(0, 8);
            push_font(look::bold, 13);
            rating_pill(p.potential, 34);
            pop_font();
            ImGui::SameLine(0, 6);
            ImGui::TextColored(look::muted, "%d", p.age);
        }
        foot("Scheme and development  >", h2, nullptr);
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // the scheme (sample)
    tile_begin("##hscheme", "Scheme", ImVec2(W - 2 * w3 - 2 * gap, h2), ICON_FA_CHESS);
    {
        for (const auto& l : v.scheme) {
            ImGui::TextColored(look::muted, "%s", l.side.c_str());
            ImGui::SameLine(110);
            push_font(look::semi, 0);
            ImGui::TextUnformatted(l.scheme.c_str());
            pop_font();
            ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - 40);
            push_font(look::bold, 13);
            rating_pill(l.fit, 38);
            pop_font();
        }
        ImGui::Dummy(ImVec2(0, 4));
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored(look::muted, "%s", v.selfScout.c_str());
        ImGui::PopTextWrapPos();
        foot("Playbook and self-scout  >", h2, nullptr);
    }
    tile_close();
}

// ---- Staff: who's who, who handles what, what they did, hiring (screen_views: staff_overview)
void App::hub_staff()
{
    const auto v = ui::staff_overview(*s);
    hub_top(v.top);

    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float wA = std::floor(W * 0.36f), wB = std::floor((W - wA - 2 * gap) * 0.5f);
    const float hTop = std::floor((H - gap) * 0.58f), hBot = H - hTop - gap - 2;

    tile_begin("##hkey", "Staff chart: key people", ImVec2(wA, H - 2), ICON_FA_SITEMAP);
    {
        ImGui::TextColored(look::muted, "Fit for the job, out of 99");
        for (const auto& st : v.keyPeople) {
            if (ImGui::GetCursorPosY() > H - 70) break;
            push_font(look::bold, 13);
            rating_pill(st.fit, 34);
            pop_font();
            ImGui::SameLine(0, 10);
            push_font(look::semi, 0);
            ImGui::TextUnformatted(st.name.c_str());
            pop_font();
            hub_right_text(st.role);
        }
        foot("Staff chart  >", H - 2, [this] { go("Staff", "Staff chart"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    ImGui::BeginGroup();
    tile_begin("##hduty", "Who handles what", ImVec2(wB, hTop), ICON_FA_HANDSHAKE);
    {
        for (const auto& du : v.duties) {
            if (ImGui::GetCursorPosY() > hTop - 66) break;
            ImGui::TextUnformatted(du.duty.c_str());
            hub_right_text(du.holders, du.you ? look::accentSoft : look::muted);
        }
        foot("Delegation  >", hTop, [this] { go("Staff", "Staff chart"); });
    }
    tile_close();
    tile_begin("##hhire", "Hiring", ImVec2(wB, hBot), ICON_FA_USER_PLUS);
    {
        for (std::size_t i = 0; i < v.hiring.size(); ++i) {
            if (i == 0) {
                ImGui::TextColored(look::good, ICON_FA_CIRCLE_CHECK);
                ImGui::SameLine(0, 8);
                ImGui::TextUnformatted(v.hiring[i].c_str());
            } else ImGui::TextColored(look::muted, "%s", v.hiring[i].c_str());
        }
        foot("Hiring  >", hBot, nullptr);
    }
    tile_close();
    ImGui::EndGroup();
    ImGui::SameLine(0, gap);

    tile_begin("##hslog", "What your staff decided", ImVec2(W - wA - wB - 2 * gap, H - 2), ICON_FA_CLIPBOARD_LIST);
    {
        for (const auto& l : v.log) {
            if (ImGui::GetCursorPosY() > H - 80) break;
            push_font(look::semi, 12);
            ImGui::TextColored(look::muted, "%s", l.date.c_str());
            pop_font();
            ImGui::SameLine(64);
            ImGui::PushTextWrapPos(0);
            ImGui::TextUnformatted(l.text.c_str());
            ImGui::PopTextWrapPos();
        }
        if (v.log.empty()) ImGui::TextColored(look::muted, "Nothing yet.");
        foot("People: the staff log  >", H - 2, [this] { go("Staff", "Staff log"); });
    }
    tile_close();
}

// ---- Scouting: the draft, the pros, your lists (screen_views: scouting_overview)
void App::hub_scouting()
{
    const auto v = ui::scouting_overview(*s);
    hub_top(v.top);

    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float wA = std::floor(W * 0.40f), wB = std::floor((W - wA - 2 * gap) * 0.5f);
    const float hTop = std::floor((H - gap) * 0.55f), hBot = H - hTop - gap - 2;

    tile_begin("##hboard", "Draft: your board", ImVec2(wA, H - 2), ICON_FA_RANKING_STAR);
    {
        ImGui::TextColored(look::muted, "Your scouts' order, by what they think he becomes");
        int n = 0;
        for (const auto& p : v.board) {
            if (ImGui::GetCursorPosY() > H - 70) break;
            ++n;
            ImGui::TextColored(look::muted, "%2d", n);
            ImGui::SameLine(0, 10);
            push_font(look::semi, 11);
            chip(p.group.c_str(), group_colour(p.group), look::text, 38, false);
            pop_font();
            ImGui::SameLine(0, 8);
            ImGui::PushID(p.id.c_str());
            if (ImGui::Selectable(p.name.c_str(), false, ImGuiSelectableFlags_None, ImVec2(ImGui::CalcTextSize(p.name.c_str()).x, 0))) player = p.id;
            ImGui::PopID();
            ImGui::SameLine(0, 8);
            ImGui::TextColored(look::muted, "%s", p.right.c_str());
            ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - 34);
            push_font(look::bold, 13);
            rating_pill(p.potential, 34);
            pop_font();
        }
        if (!n) ImGui::TextColored(look::muted, "The class isn't out yet.");
        foot("Draft  >", H - 2, [this] { go("Scouting", "Draft room"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    ImGui::BeginGroup();
    tile_begin("##hpicks", "Your picks", ImVec2(wB, hTop), ICON_FA_TICKET);
    {
        for (const auto& p : v.picks) {
            if (ImGui::GetCursorPosY() > hTop - 66) break;
            push_font(look::semi, 0);
            ImGui::TextUnformatted(p.round.c_str());
            pop_font();
            ImGui::SameLine(90);
            ImGui::TextColored(look::muted, "%s", p.pick.c_str());
            if (!p.note.empty()) hub_right_text(p.note, p.fromTrade ? look::accentSoft : look::muted);
        }
        if (v.picks.empty()) ImGui::TextColored(look::muted, "No picks this year.");
        foot("Draft: picks and trades  >", hTop, [this] { go("Scouting", "Draft room"); });
    }
    tile_close();
    tile_begin("##hassign", "Assignments", ImVec2(wB, hBot), ICON_FA_MAP_LOCATION_DOT);
    {
        for (const auto& a : v.assignments) hub_bar_row(a.label.c_str(), static_cast<float>(a.share), tone_c(a.tone), a.value, 110);
        foot("Draft: assignments  >", hBot, nullptr);
    }
    tile_close();
    ImGui::EndGroup();
    ImGui::SameLine(0, gap);

    tile_begin("##hpro", "Pro: upcoming free agents", ImVec2(W - wA - wB - 2 * gap, H - 2), ICON_FA_BINOCULARS);
    {
        ImGui::TextColored(look::muted, "Deals ending this season, best first");
        for (const auto& p : v.upcomingFreeAgents) {
            if (ImGui::GetCursorPosY() > H - 70) break;
            hub_line(p);
        }
        foot("Pro  >", H - 2, nullptr);
    }
    tile_close();
}

// a tile's link at its foot; the whole tile opens the same place (tile_close). No target: not built yet.
void App::foot(const char* label, float h, std::function<void()> fn)
{
    std::string name = label;
    const auto k = name.find("  >");
    if (k != std::string::npos) name = name.substr(0, k);
    tileGo = fn ? fn : [this, name] { message = name + ": not built yet in the prototype."; };
    ImGui::SetCursorPos(ImVec2(12, h - 34));
    if (link_button(label)) tileClicked = true;
}

// end a tile: hovered (not over a button or a name inside it), it lights its edge; a click opens its screen
void App::tile_close()
{
    if (tileGo) {
        const ImVec2 p = ImGui::GetWindowPos(), z = ImGui::GetWindowSize();
        const bool hov = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) && !ImGui::IsAnyItemHovered();
        if (hov) {
            ImGui::GetWindowDrawList()->AddRect(ImVec2(p.x + 1, p.y + 1), ImVec2(p.x + z.x - 1, p.y + z.y - 1), u32(look::accent, 0.7f), 6, 0, 1.5f);
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) tileClicked = true;
        }
    }
    tile_end();
    auto fn = std::move(tileGo);
    tileGo = nullptr;
    if (tileClicked && fn) fn();
    tileClicked = false;
}

// a row that opens something: the whole row lights on hover
bool App::row_link(const char* id, float h)
{
    const ImVec2 p = ImGui::GetCursorPos();
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(look::accent.x, look::accent.y, look::accent.z, 0.14f));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(look::accent.x, look::accent.y, look::accent.z, 0.24f));
    const bool r = ImGui::Selectable(id, false, ImGuiSelectableFlags_AllowOverlap, ImVec2(0, h));
    ImGui::PopStyleColor(2);
    ImGui::SetCursorPos(ImVec2(p.x + 4, p.y + (h - ImGui::GetTextLineHeight()) * 0.5f));
    return r;
}

// ---- Home (the landing pages): this week - the game, the plan for it, practice, the depth chart - and one click to
// game day (screen_views: home_week)
void App::home_week()
{
    // no stop banner: the matchup and the checklist say where the week is (Rob 2026-12-03)
    const auto v = ui::home_week(*s);
    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float avail = H - 2 * gap - 2; // the banner's space shared out: the game, the week's practice, then the rest
    const float rA = std::max(236.0f, std::floor(avail * 0.36f)), rB = std::max(128.0f, std::floor(avail * 0.21f)), rC = std::max(220.0f, avail - rA - rB);
    const float wM = std::floor(W * 0.5f - gap * 0.5f), wQ = std::floor((W - wM - 2 * gap) / 2);
    const ui::Matchup& g = v.game;

    // --- the game, and the way to it
    tile_begin("##hero", nullptr, ImVec2(wM, rA));
    if (!g.hasGame) ImGui::TextColored(look::muted, "No game on the schedule.");
    else {
        ImDrawList* d = ImGui::GetWindowDrawList();
        const ImVec2 o = ImGui::GetWindowPos();
        const ImVec4 us = hex_colour(g.us.primary), them = hex_colour(g.them.primary);
        const float mid = o.x + wM * 0.5f;
        d->AddRectFilledMultiColor(ImVec2(o.x + 2, o.y + 2), ImVec2(mid, o.y + rA - 2), u32(us, 0.55f), u32(us, 0.0f), u32(us, 0.0f), u32(us, 0.55f));
        d->AddRectFilledMultiColor(ImVec2(mid, o.y + 2), ImVec2(o.x + wM - 2, o.y + rA - 2), u32(them, 0.0f), u32(them, 0.55f), u32(them, 0.55f), u32(them, 0.0f));
        push_font(look::semi, 12);
        v2_centre_text(d, mid, o.y + 14, look::muted, g.heading.c_str());
        pop_font();
        auto side = [&](const ui::MatchSide& t, bool left) {
            const float x = left ? o.x + 28 : o.x + wM - 28;
            push_font(look::bold, 54);
            const float aw = ImGui::CalcTextSize(t.id.c_str()).x;
            d->AddText(ImVec2(left ? x : x - aw, o.y + 28), u32(look::text), t.id.c_str());
            pop_font();
            logo_at(d, t.logo, ImVec2(left ? x + aw + 14 : x - aw - 14 - 60, o.y + 32), 60); // M7
            push_font(look::semi, 15);
            d->AddText(ImVec2(left ? x : x - ImGui::CalcTextSize(t.name.c_str()).x, o.y + 98), u32(look::text), t.name.c_str());
            pop_font();
            push_font(look::body, 13);
            const std::string rs = fmt("%s  ·  %s in division", t.record.c_str(), t.divPlace.c_str());
            d->AddText(ImVec2(left ? x : x - ImGui::CalcTextSize(rs.c_str()).x, o.y + 120), u32(look::muted), rs.c_str());
            pop_font();
        };
        side(g.us, true);
        side(g.them, false);
        push_font(look::bold, 34);
        v2_centre_text(d, mid, o.y + 36, look::text, g.daysToGo <= 0 ? "TODAY" : fmt("%d", g.daysToGo).c_str());
        pop_font();
        push_font(look::semi, 11);
        v2_centre_text(d, mid, o.y + 80, look::muted, g.daysToGo <= 0 ? "GAME DAY" : g.daysToGo == 1 ? "DAY TO KICKOFF" : "DAYS TO KICKOFF");
        pop_font();
        if (!g.lastWeek.empty()) {
            push_font(look::body, 13);
            v2_centre_text(d, mid, o.y + 104, look::muted, g.lastWeek.c_str());
            pop_font();
        }
        // the way to the game: straight there, or straight past it
        const float bw = 220, bh = 44, by = rA - bh - 34;
        ImGui::SetCursorPos(ImVec2(wM * 0.5f - bw - 6, by));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8);
        ImGui::PushStyleColor(ImGuiCol_Button, look::accent);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, mix(look::accent, look::accentSoft, 0.3f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, look::accentDeep);
        ImGui::PushStyleColor(ImGuiCol_Text, look::onAccent);
        push_font(look::semi, 17);
        const bool gameDay = g.gameDay; // on the day: one button, the game itself
        if (gameDay) ImGui::SetCursorPos(ImVec2(wM * 0.5f - bw * 0.5f, by));
        if (gameDay) {
            if (ImGui::Button("Play the game  " ICON_FA_PLAY, ImVec2(bw, bh))) start_job("Simming the game", [this, day = g.day] { s->fast_forward(day + 1, false); });
        } else if (ImGui::Button("Go to game day  " ICON_FA_PLAY, ImVec2(bw, bh))) start_job("To game day", [this, day = g.day] { s->fast_forward(day, false); });
        pop_font();
        ImGui::PopStyleColor(4);
        if (gameDay) ImGui::PopStyleVar();
        if (!gameDay) {
            ImGui::SetCursorPos(ImVec2(wM * 0.5f + 6, by));
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0.25f));
            ImGui::PushStyleColor(ImGuiCol_Border, look::edge);
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1);
            push_font(look::semi, 17);
            if (ImGui::Button("Sim the game  " ICON_FA_FORWARD, ImVec2(bw, bh))) start_job("Simming the game", [this, day = g.day] { s->fast_forward(day + 1, false); });
            pop_font();
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(2);
        }
        push_font(look::body, 13);
        v2_centre_text(d, mid, o.y + rA - 26, look::muted, gameDay ? "The prototype sims it; the full game opens the match here"
                                                                   : "Practice runs as planned; your staff handle anything that comes up on the way");
        pop_font();
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // --- this week: what the week needs (game weeks: what the game reads), each one click away
    tile_begin("##ready", "This week", ImVec2(wQ, rA), ICON_FA_CLIPBOARD_CHECK);
    {
        for (const auto& c : v.checklist) {
            ImGui::PushID(c.item.c_str());
            if (row_link("##r", 30)) go(c.link.section, c.link.screen);
            ImGui::TextColored(c.ok ? look::good : look::warn, c.ok ? ICON_FA_CIRCLE_CHECK : ICON_FA_CIRCLE_EXCLAMATION);
            ImGui::SameLine(0, 10);
            push_font(look::semi, 0);
            ImGui::TextUnformatted(c.item.c_str());
            pop_font();
            hub_right_text(c.state);
            ImGui::Dummy(ImVec2(0, 2));
            ImGui::PopID();
        }
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // --- the rest of the club: a line an area
    tile_begin("##needs3", "Needs you", ImVec2(wQ, rA), ICON_FA_BELL);
    {
        for (const auto& n : v.needs) {
            const bool clear = n.items == 0;
            ImGui::PushID(n.section.c_str());
            if (row_link("##a", 26)) go(n.section, "Hub");
            ImGui::TextColored(clear ? look::muted : look::accent, "%s", v2_section_icon(n.section.c_str()));
            ImGui::SameLine(44);
            ImGui::TextColored(clear ? look::muted : look::text, "%s", n.section.c_str());
            push_font(look::semi, 11);
            ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - 96);
            if (n.decisions) chip(n.chip.c_str(), ImVec4(0.45f, 0.30f, 0.10f, 1), look::warn, 92, false);
            else chip(n.chip.c_str(), look::raised, tone_c(n.tone), 92, false);
            pop_font();
            ImGui::PopID();
        }
    }
    tile_close();

    // --- the week: what each day holds, practice first
    tile_begin("##weekp", nullptr, ImVec2(W, rB));
    {
        ImDrawList* d = ImGui::GetWindowDrawList();
        const ImVec2 o = ImGui::GetWindowPos();
        ImGui::SetCursorPos(ImVec2(14, 12));
        ImGui::TextColored(look::accent, ICON_FA_CALENDAR);
        ImGui::SameLine(0, 7);
        v2_caps("Practice", look::accentSoft, 13);
        ImGui::SetCursorPos(ImVec2(14, 34));
        push_font(look::body, 13);
        ImGui::TextColored(look::muted, "Set by");
        ImGui::SetCursorPos(ImVec2(14, 50));
        ImGui::TextColored(look::muted, "your coordinators");
        pop_font();
        const float x0 = 150, cw = (W - x0 - 10) / 7;
        for (std::size_t i = 0; i < v.practice.size(); ++i) {
            const ui::PracticeDay& pd = v.practice[i];
            const float x = o.x + x0 + i * cw;
            if (pd.today) d->AddRectFilled(ImVec2(x + 2, o.y + 8), ImVec2(x + cw - 4, o.y + rB - 8), u32(look::accentDeep, 0.6f), 6);
            else d->AddLine(ImVec2(x, o.y + 14), ImVec2(x, o.y + rB - 14), u32(look::edge));
            ImGui::PushClipRect(ImVec2(x, o.y), ImVec2(x + cw - 6, o.y + rB - 8), true);
            ImGui::SetCursorScreenPos(ImVec2(x + 12, o.y + 10));
            push_font(look::bold, 22);
            ImGui::Text("%d", pd.dayOfMonth);
            pop_font();
            ImGui::SameLine(0, 7);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            v2_caps(pd.weekday.c_str(), pd.today ? look::accentSoft : look::muted);
            ImGui::SetCursorScreenPos(ImVec2(x + 12, o.y + 46));
            ImGui::BeginGroup();
            push_font(look::semi, 13);
            const bool off = pd.kind == "Off";
            if (pd.game) chip(pd.kind.c_str(), look::accent, look::onAccent, 0, false);
            else chip(pd.kind.c_str(), off ? look::raised : look::accentDeep, off ? look::muted : look::text, 0, false);
            pop_font();
            push_font(look::body, 13);
            ImGui::TextColored(look::muted, "%s", pd.focus.c_str());
            if (pd.tradeDeadline) ImGui::TextColored(look::warn, "Trade deadline");
            pop_font();
            ImGui::EndGroup();
            ImGui::PopClipRect();
        }
        foot("Practice plan  >", rB, [this] { go("Home", "Calendar"); });
    }
    tile_close();

    // --- the depth chart: who starts Sunday, and who's in for the hurt
    const float wD = std::floor(W * 0.42f), wG = std::floor((W - wD - 2 * gap) * 0.5f);
    tile_begin("##hdepth", "Depth chart: Sunday's starters", ImVec2(wD, rC), ICON_FA_LIST_OL);
    {
        static const std::set<std::string> off = {"QB", "RB", "FB", "WR", "TE", "OL", "OT", "OG", "C"};
        const float cw = (wD - 40) * 0.5f, y0 = ImGui::GetCursorPosY();
        int col[2] = {0, 0};
        for (const auto& sl : v.starters) {
            const int c = off.count(sl.group) ? 0 : 1;
            const float y = y0 + col[c]++ * 27;
            if (y > rC - 60) continue;
            ImGui::SetCursorPos(ImVec2(14 + c * (cw + 12), y));
            push_font(look::semi, 11);
            chip(sl.group.c_str(), group_colour(sl.group), look::text, 38, false);
            pop_font();
            ImGui::SameLine(0, 8);
            const ui::PlayerLine& p = sl.plays;
            push_font(look::bold, 13);
            rating_pill(p.overall, 34);
            pop_font();
            ImGui::SameLine(0, 8);
            ImGui::PushID(p.id.c_str());
            if (ImGui::Selectable(p.name.c_str(), false, ImGuiSelectableFlags_None, ImVec2(ImGui::CalcTextSize(p.name.c_str()).x, 0))) player = p.id;
            ImGui::PopID();
            if (!sl.forHurt.empty()) {
                ImGui::SameLine(0, 8);
                push_font(look::semi, 11);
                chip(("for " + sl.forHurt).c_str(), mix(look::tile, look::bad, 0.35f), look::text, 0, false);
                pop_font();
            }
        }
        foot("Depth chart  >", rC, [this] { go("Team", "Depth chart"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // --- who's hurt
    tile_begin("##hinj2", "Injury report", ImVec2(wG, rC), ICON_FA_BRIEFCASE_MEDICAL);
    {
        for (const auto& p : v.injuries) {
            if (ImGui::GetCursorPosY() > rC - 66) break;
            hub_line(p);
        }
        if (v.injuries.empty()) ImGui::TextColored(look::good, ICON_FA_CIRCLE_CHECK "  Nobody hurt.");
        foot("Injury report  >", rC, [this] { go("Team", "Injuries"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // --- add players or staff: the ways in, each a click to its screen
    tile_begin("##hadd", "Add players or staff", ImVec2(W - wD - wG - 2 * gap, rC), ICON_FA_USER_PLUS);
    {
        auto icon = [](const std::string& k) {
            return k == "trades" ? ICON_FA_RIGHT_LEFT : k == "free_agents" ? ICON_FA_USER_PLUS : k == "waivers" ? ICON_FA_CLIPBOARD_LIST : k == "hiring" ? ICON_FA_USER_TIE : ICON_FA_BINOCULARS;
        };
        for (const auto& a : v.add) {
            ImGui::PushID(a.icon.c_str());
            if (row_link("##a", 30)) go(a.link.section, a.link.screen);
            ImGui::TextColored(look::accent, "%s", icon(a.icon));
            ImGui::SameLine(44);
            push_font(look::semi, 0);
            ImGui::TextUnformatted(a.label.c_str());
            pop_font();
            hub_right_text(a.state);
            ImGui::Dummy(ImVec2(0, 2));
            ImGui::PopID();
        }
        foot("Transactions  >", rC, [this] { go("Transactions", "Hub"); });
    }
    tile_close();
}

// ---- Transactions (the landing pages): trades and free agents first; the cap is a strip under them
// (screen_views: transactions_overview)
void App::hub_transactions()
{
    const auto v = ui::transactions_overview(*s);
    hub_top(v.top);

    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float hS = 96, hM = H - hS - gap - 2, wT = std::floor((W - gap) * 0.5f);

    // --- trades: offers, your block, and the finder's ideas
    tile_begin("##htr2", "Trades", ImVec2(wT, hM), ICON_FA_RIGHT_LEFT);
    {
        v2_caps("Offers waiting", look::muted, 11);
        for (const auto& o : v.offers) {
            ImGui::Text("%s", o.team.c_str());
            hub_right_text(o.text);
        }
        if (v.offers.empty()) ImGui::TextColored(look::muted, "None right now.");
        ImGui::Dummy(ImVec2(0, 6));
        v2_caps("On your block", look::muted, 11);
        for (const auto& p : v.block) hub_line(p);
        if (v.block.empty()) ImGui::TextColored(look::muted, "Nobody on it.");
        ImGui::Dummy(ImVec2(0, 6));
        v2_caps("The finder's ideas: where you have depth to deal from", look::muted, 11);
        for (const auto& p : v.ideas) {
            if (ImGui::GetCursorPosY() > hM - 66) break;
            hub_line(p);
        }
        foot("Trades  >", hM, [this] { go("Transactions", "Trades"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    // --- free agents: your weakest spots first, then the best left
    tile_begin("##hfa2", "Free agents and waivers", ImVec2(W - wT - gap, hM), ICON_FA_USER_PLUS);
    {
        v2_caps("For your weakest spots", look::muted, 11);
        for (const auto& p : v.weakSpots) hub_line(p);
        ImGui::Dummy(ImVec2(0, 6));
        v2_caps("Best still unsigned", look::muted, 11);
        for (const auto& p : v.bestUnsigned) {
            if (ImGui::GetCursorPosY() > hM - 66) break;
            hub_line(p);
        }
        foot("Free agents and waivers  >", hM, [this] { go("Transactions", "Free agency"); });
    }
    tile_close();

    // --- the cap and the deals ending: one strip
    tile_begin("##hcap2", nullptr, ImVec2(W, hS));
    {
        ImGui::TextColored(look::accent, ICON_FA_SACK_DOLLAR);
        ImGui::SameLine(0, 7);
        v2_caps("Cap and contracts", look::accentSoft, 13);
        ImGui::SetCursorPos(ImVec2(14, 40));
        ImGui::TextUnformatted(v.cap.usedText.c_str());
        ImGui::SetCursorPos(ImVec2(110, 46));
        thin_bar(static_cast<float>(v.cap.used), tone_c(v.cap.barTone), W * 0.30f, 8);
        ImGui::SetCursorPos(ImVec2(130 + W * 0.30f, 40));
        ImGui::TextColored(look::muted, "%s", v.cap.room.c_str());
        ImGui::SetCursorPos(ImVec2(W * 0.50f, 40));
        ImGui::TextColored(tone_c(v.cap.endingTone), "%s", v.cap.ending.c_str());
        ImGui::SameLine(0, 18);
        ImGui::TextColored(look::muted, "·   %s", v.cap.nextRoom.c_str());
        foot("Cap and contracts  >", hS, [this] { go("Transactions", "Expiring contracts"); });
    }
    tile_close();
}

// ---- League: the race, the stats, the news, history (screen_views: league_overview)
void App::hub_league()
{
    const auto v = ui::league_overview(*s);
    hub_top(v.top);

    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float wA = std::floor(W * 0.30f), wB = std::floor(W * 0.26f), wC = W - wA - wB - 2 * gap;
    const float hTop = std::floor((H - gap) * 0.55f), hBot = H - hTop - gap - 2;

    tile_begin("##hpo", "Playoff picture", ImVec2(wA, H - 2), ICON_FA_TROPHY);
    {
        ImGui::TextColored(look::muted, "%s, if the season ended today", v.conference.c_str());
        bool hunt = false;
        for (const auto& r : v.playoff) {
            if (ImGui::GetCursorPosY() > H - 70) break;
            if (r.inHunt && !hunt) {
                hunt = true;
                ImGui::Dummy(ImVec2(0, 2));
                const ImVec2 p = ImGui::GetCursorScreenPos();
                ImGui::GetWindowDrawList()->AddLine(p, ImVec2(p.x + ImGui::GetContentRegionAvail().x, p.y), u32(look::edge));
                v2_caps("In the hunt", look::muted, 11);
            }
            ImGui::TextColored(r.note.empty() ? look::muted : look::accentSoft, "%s", r.note.empty() ? " " : r.note.c_str());
            ImGui::SameLine(30);
            push_font(r.mine ? look::semi : look::body, 0);
            ImGui::TextUnformatted(r.name.c_str());
            pop_font();
            hub_right_text(r.record, r.mine ? look::text : look::muted);
        }
        foot("Standings  >", H - 2, [this] { go("League", "Standings"); });
    }
    tile_close();
    ImGui::SameLine(0, gap);

    ImGui::BeginGroup();
    tile_begin("##hpower", "Power rankings", ImVec2(wB, hTop), ICON_FA_RANKING_STAR);
    {
        for (const auto& r : v.power) {
            if (ImGui::GetCursorPosY() > hTop - 66) break;
            ImGui::TextColored(look::muted, "%2d", r.rank);
            ImGui::SameLine(32);
            push_font(r.mine ? look::semi : look::body, 0);
            ImGui::TextUnformatted(r.name.c_str());
            pop_font();
            hub_right_text(r.record + "  " + r.note);
        }
        foot("Standings: power  >", hTop, [this] { go("League", "Standings"); });
    }
    tile_close();
    tile_begin("##hoff", "Stats: best offences", ImVec2(wB, hBot), ICON_FA_CHART_COLUMN);
    {
        for (const auto& b : v.offences) {
            if (ImGui::GetCursorPosY() > hBot - 66) break;
            hub_bar_row(b.label.c_str(), static_cast<float>(b.share), b.mine ? look::accent : look::muted, b.value, 50);
        }
        foot("Stats  >", hBot, [this] { go("Data hub", "Stats"); });
    }
    tile_close();
    ImGui::EndGroup();
    ImGui::SameLine(0, gap);

    ImGui::BeginGroup();
    tile_begin("##hnews", "News", ImVec2(wC, hTop), ICON_FA_NEWSPAPER);
    {
        for (const auto& it : v.news) {
            if (ImGui::GetCursorPosY() > hTop - 70) break;
            push_font(look::semi, 12);
            ImGui::TextColored(look::muted, "%s", it.date.c_str());
            pop_font();
            ImGui::SameLine(64);
            ImGui::PushTextWrapPos(0);
            ImGui::TextUnformatted(it.text.c_str());
            ImGui::PopTextWrapPos();
        }
        if (v.news.empty()) ImGui::TextColored(look::muted, "Quiet week.");
        foot("News  >", hTop, [this] { go("League", "News"); });
    }
    tile_close();
    tile_begin("##hrum", "Rumours", ImVec2(wC, hBot), ICON_FA_COMMENTS);
    {
        for (const auto& r : v.rumours) {
            if (ImGui::GetCursorPosY() > hBot - 66) break;
            push_font(look::semi, 11);
            chip(r.date.c_str(), look::raised, look::muted, 76, false);
            pop_font();
            ImGui::SameLine(0, 8);
            ImGui::PushTextWrapPos(0);
            ImGui::TextUnformatted(r.text.c_str());
            ImGui::PopTextWrapPos();
        }
        if (v.rumours.empty()) ImGui::TextColored(look::muted, "Nothing heard.");
        foot("News: rumours  >", hBot, [this] { go("League", "News"); });
    }
    tile_close();
    ImGui::EndGroup();
}

// ---- Business (sample throughout: the prototype has no business screens yet; screen_views: business_overview)
void App::hub_business()
{
    const auto v = ui::business_overview(*s);
    hub_top(v.top);

    const float gap = 12, W = ImGui::GetContentRegionAvail().x, H = ImGui::GetContentRegionAvail().y;
    const float w3 = std::floor((W - 2 * gap) / 3);
    const float hTop = std::floor((H - gap) * 0.55f), hBot = H - hTop - gap - 2;

    tile_begin("##bown", "Owner: this season's goals", ImVec2(w3, H - 2), ICON_FA_USER_TIE);
    {
        ImGui::TextColored(look::muted, "%s", v.ownerLine.c_str());
        ImGui::Dummy(ImVec2(0, 4));
        for (const auto& gl : v.goals) {
            const ImVec4 c = tone_c(gl.tone);
            push_font(look::semi, 0);
            ImGui::TextUnformatted(gl.goal.c_str());
            pop_font();
            hub_right_text(gl.state, c);
            thin_bar(static_cast<float>(gl.progress), c, ImGui::GetContentRegionAvail().x, 6);
            ImGui::Dummy(ImVec2(0, 6));
        }
        ImGui::Dummy(ImVec2(0, 4));
        v2_caps("The vision", look::muted, 11);
        ImGui::PushTextWrapPos(0);
        ImGui::TextUnformatted(v.vision.c_str());
        ImGui::PopTextWrapPos();
        foot("Owner  >", H - 2, nullptr);
    }
    tile_close();
    ImGui::SameLine(0, gap);

    ImGui::BeginGroup();
    tile_begin("##bfin", "Finances", ImVec2(w3, hTop), ICON_FA_SACK_DOLLAR);
    {
        for (const auto& r : v.finances) hub_bar_row(r.label.c_str(), static_cast<float>(r.share), tone_c(r.tone), r.value, 110);
        ImGui::Dummy(ImVec2(0, 4));
        ImGui::TextColored(look::muted, "%s", v.budget.c_str());
        foot("Finances  >", hTop, nullptr);
    }
    tile_close();
    tile_begin("##bspon", "Sponsor", ImVec2(w3, hBot), ICON_FA_HANDSHAKE);
    {
        for (std::size_t i = 0; i < v.sponsor.size(); ++i) {
            if (i == 0) {
                push_font(look::semi, 0);
                ImGui::TextUnformatted(v.sponsor[i].c_str());
                pop_font();
            } else ImGui::TextColored(look::muted, "%s", v.sponsor[i].c_str());
        }
        foot("Finances: sponsor  >", hBot, nullptr);
    }
    tile_close();
    ImGui::EndGroup();
    ImGui::SameLine(0, gap);

    ImGui::BeginGroup();
    tile_begin("##bfans", "Fans", ImVec2(W - 2 * w3 - 2 * gap, hTop), ICON_FA_PEOPLE_GROUP);
    {
        const ImVec2 o = ImGui::GetCursorScreenPos();
        v2_ring(ImVec2(o.x + 64, o.y + 64), 52, v.fanConfidence / 100.0f, look::warn, fmt("%d", v.fanConfidence).c_str(), "CONFIDENCE");
        ImGui::SetCursorScreenPos(ImVec2(o.x + 142, o.y + 8));
        ImGui::BeginGroup();
        for (const auto& f : v.fans) ImGui::TextUnformatted(f.c_str());
        ImGui::PushTextWrapPos(0);
        ImGui::TextColored(look::muted, "%s", v.fansQuote.c_str());
        ImGui::PopTextWrapPos();
        ImGui::EndGroup();
        foot("Fans and facilities  >", hTop, nullptr);
    }
    tile_close();
    tile_begin("##bfac", "Facilities", ImVec2(W - 2 * w3 - 2 * gap, hBot), ICON_FA_BUILDING);
    {
        for (const auto& r : v.facilities) hub_bar_row(r.label.c_str(), static_cast<float>(r.share), tone_c(r.tone), r.value, 110);
        ImGui::TextColored(look::muted, "%s", v.building.c_str());
        foot("Fans and facilities: facilities  >", hBot, nullptr);
    }
    tile_close();
    ImGui::EndGroup();
}

// ---- Home's rundown: every area's to-dos in one tile (the landing pages' Home)
void App::home_rundown(float wdt, float h)
{
    tile_begin("##rundown", "Needs you", ImVec2(wdt, h), ICON_FA_BELL);
    int total = 0, decisions = 0;
    std::vector<std::pair<const char*, std::vector<HubTodo>>> areas;
    for (const char* sec : kHubSections) {
        if (std::string(sec) == "Home") continue;
        areas.push_back({sec, hub_todos(sec)});
        for (const auto& t : areas.back().second) {
            ++total;
            decisions += t.decision;
        }
    }
    const float y0 = ImGui::GetCursorPosY();
    const std::string head = fmt("%d open  ·  %d decisions", total, decisions);
    ImGui::SetCursorPos(ImVec2(wdt - 14 - ImGui::CalcTextSize(head.c_str()).x, 10));
    ImGui::TextColored(look::muted, "%s", head.c_str());
    ImGui::SetCursorPosY(y0);
    for (const auto& [sec, items] : areas) {
        ImGui::PushID(sec);
        const float y = ImGui::GetCursorPosY();
        ImGui::TextColored(items.empty() ? look::muted : look::accent, "%s", v2_section_icon(sec));
        ImGui::SameLine(34);
        push_font(look::semi, 0);
        ImGui::TextColored(items.empty() ? look::muted : look::text, "%s", sec);
        pop_font();
        ImGui::SameLine(150);
        push_font(look::semi, 11);
        int dec = 0;
        for (const auto& t : items) dec += t.decision;
        if (dec) chip(fmt("%d DECISION%s", dec, dec == 1 ? "" : "S").c_str(), ImVec4(0.45f, 0.30f, 0.10f, 1), look::warn, 92, false);
        else chip(items.empty() ? "CLEAR" : fmt("%zu FYI", items.size()).c_str(), look::raised, items.empty() ? look::good : look::muted, 92, false);
        pop_font();
        ImGui::SameLine(0, 12);
        const ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::PushClipRect(p, ImVec2(ImGui::GetWindowPos().x + wdt - 40, p.y + 30), true);
        if (!items.empty()) {
            const HubTodo* first = &items.front();
            for (const auto& t : items)
                if (t.decision) {
                    first = &t;
                    break;
                }
            ImGui::TextUnformatted(first->text.c_str());
        } else ImGui::TextColored(look::muted, "Nothing waiting");
        ImGui::PopClipRect();
        ImGui::SetCursorPos(ImVec2(wdt - 36, y - 2));
        if (link_button(">")) go(sec, "Hub");
        ImGui::SetCursorPosY(y + 25);
        ImGui::Dummy(ImVec2(0, 0));
        ImGui::PopID();
    }
    tile_close();
}
// ---- the player page: who he is down the left, how he is and the tabs on the right
void App::player_side(const Player& p)
{
    const float sw = 330, H = ImGui::GetContentRegionAvail().y;
    const ImVec4 team = p.teamId.empty() ? look::raised : hex_colour(w().L.team(p.teamId).primary);
    tile_begin("##pside", nullptr, ImVec2(sw, H));
    ImDrawList* d = ImGui::GetWindowDrawList();
    const ImVec2 o = ImGui::GetWindowPos();
    const float cx = o.x + sw * 0.5f;
    d->AddRectFilledMultiColor(ImVec2(o.x + 2, o.y + 2), ImVec2(o.x + sw - 2, o.y + 124), u32(team, 0.7f), u32(team, 0.7f), u32(team, 0.0f), u32(team, 0.0f));
    const ImVec2 c(cx, o.y + 72);
    d->AddCircleFilled(c, 46, u32(mix(team, look::ground, 0.45f)));
    v2_silhouette(d, c, 46, u32(look::text, 0.55f)); // a silhouette, not initials (Rob 2026-12-03)
    d->AddCircle(c, 46, u32(look::text, 0.85f), 0, 2.5f);
    push_font(look::bold, 24);
    v2_centre_text(d, cx, o.y + 128, look::text, p.name().c_str());
    pop_font();
    push_font(look::body, 14);
    v2_centre_text(d, cx, o.y + 160, look::muted, fmt("%s  ·  %s", p.position.c_str(), p.archetype.c_str()).c_str());
    pop_font();
    {
        const std::string tl = p.teamId.empty() ? std::string("Free agent") : tname(p.teamId);
        push_font(look::semi, 14);
        const ImVec2 ts = ImGui::CalcTextSize(tl.c_str());
        d->AddCircleFilled(ImVec2(cx - ts.x * 0.5f - 6, o.y + 186 + ts.y * 0.5f), 5, u32(team));
        d->AddText(ImVec2(cx - ts.x * 0.5f + 6, o.y + 186), u32(look::text), tl.c_str());
        pop_font();
    }
    char a[8], b[8];
    std::snprintf(a, sizeof a, "%d", p.overall);
    std::snprintf(b, sizeof b, "%d", p.overallPotential);
    v2_ring(ImVec2(cx - 66, o.y + 268), 42, (p.overall - 40) / 59.f, rating_colour(p.overall), a, "OVERALL");
    v2_ring(ImVec2(cx + 66, o.y + 268), 42, (p.overallPotential - 40) / 59.f, rating_colour(p.overallPotential), b, "POTENTIAL");

    ImGui::SetCursorPos(ImVec2(18, 334));
    auto fact = [&](const char* k, const std::string& v, ImVec4 col) {
        ImGui::SetCursorPosX(18);
        ImGui::TextColored(look::muted, "%s", k);
        push_font(look::semi, 0);
        const float vw = ImGui::CalcTextSize(v.c_str()).x;
        ImGui::SameLine(sw - 18 - vw);
        ImGui::TextColored(col, "%s", v.c_str());
        pop_font();
        const float y = ImGui::GetCursorScreenPos().y + 1;
        d->AddLine(ImVec2(o.x + 18, y), ImVec2(o.x + sw - 18, y), u32(look::edge, 0.55f));
        ImGui::Dummy(ImVec2(0, 4));
    };
    fact("Age", fmt("%d", p.age), look::text);
    fact("Height", fmt("%d'%d\"", p.body.heightIn / 12, p.body.heightIn % 12), look::text);
    fact("Weight", fmt("%d lb", p.body.weightLb), look::text);
    fact("College", p.college, look::text);
    fact("Experience", fmt("%d year%s pro", p.yearsPro, p.yearsPro == 1 ? "" : "s"), look::text);
    const auto ct = w().contracts.find(p.id);
    if (ct == w().contracts.end()) fact("Contract", "none", look::muted);
    else {
        fact("Contract", fmt("%s a year", money(ct->second.apy()).c_str()), look::text);
        const int end = ct->second.last_real_season();
        fact("Runs through", fmt("%d", end), end <= w().year.season ? look::warn : look::text);
    }
    std::string stat = to_string(p.status);
    if (!stat.empty()) stat[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(stat[0])));
    fact("Status", stat, look::text);

    if (p.teamId == me()) {
        ImGui::SetCursorPos(ImVec2(18, H - 50));
        if (confirmRelease == p.id) {
            ImGui::PushStyleColor(ImGuiCol_Button, mix(look::tile, look::bad, 0.6f));
            if (ImGui::Button("Confirm release", ImVec2((sw - 44) * 0.5f, 34))) {
                message = s->release(p.id);
                if (message.empty()) message = "Released " + p.name();
                confirmRelease.clear();
            }
            ImGui::PopStyleColor();
            ImGui::SameLine(0, 8);
            if (ImGui::Button("Keep", ImVec2((sw - 44) * 0.5f, 34))) confirmRelease.clear();
        } else if (ImGui::Button("Release", ImVec2(sw - 36, 34))) confirmRelease = p.id;
    }
    tile_end();
}

// your director's lines on him, as a callout across the page
void App::director_callout(const Player& p)
{
    if (director_quality(w(), me()) < 0) return;
    const auto tb = player_tidbits(w(), me(), p.id);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, mix(look::tile, look::accentDeep, 0.22f));
    ImGui::PushStyleColor(ImGuiCol_Border, mix(look::edge, look::accent, 0.3f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18, 10));
    ImGui::BeginChild("##dcall", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    const ImVec2 o = ImGui::GetWindowPos(), z = ImGui::GetWindowSize();
    ImGui::GetWindowDrawList()->AddRectFilled(o, ImVec2(o.x + 4, o.y + z.y), u32(look::accent), 6, ImDrawFlags_RoundCornersLeft);
    ImGui::TextColored(look::accent, ICON_FA_BRAIN);
    ImGui::SameLine(0, 7);
    v2_caps("Your director on him", look::accentSoft, 13);
    if (tb.empty()) ImGui::TextColored(look::muted, "Nothing stands out on him.");
    for (std::size_t k = 0; k < tb.size() && k < 2; ++k) {
        push_font(look::semi, 12);
        chip(tb[k].tag.c_str(), tb[k].tag == "Regression" ? ImVec4(0.45f, 0.24f, 0.36f, 1) : look::accentDeep, look::text, 0, false);
        pop_font();
        ImGui::SameLine(0, 10);
        ImGui::PushTextWrapPos(0);
        ImGui::TextUnformatted(tb[k].text.c_str());
        ImGui::PopTextWrapPos();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(2);
    ImGui::Dummy(ImVec2(0, 4));
}

// ---- the roster: filter by group or name, a strip of numbers, the players grouped by position
void App::roster2()
{
    stop_banner();
    const float W = ImGui::GetContentRegionAvail().x, x0 = ImGui::GetCursorPosX(), gap = 10;
    const auto all = w().on_team(me(), Status::Roster);
    const int cs = cap_season(w());
    push_font(look::bold, 26);
    ImGui::TextUnformatted("Roster");
    pop_font();
    ImGui::SameLine(0, 14);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);
    ImGui::TextColored(look::muted, "%zu of %d  ·  practice squad %d  ·  cap room %s", all.size(), roster_limit(w()), w().count(me(), Status::PracticeSquad), money(cap_room(w(), me(), cs)).c_str());
    ImGui::SameLine(x0 + W - 280);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 4);
    ImGui::SetNextItemWidth(280);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 16);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(14, 7));
    ImGui::InputTextWithHint("##rsearch", ICON_FA_MAGNIFYING_GLASS "   Search the roster", rosterSearch, sizeof rosterSearch);
    ImGui::PopStyleVar(2);

    // the group pills, with counts
    std::map<std::string, int> count;
    for (const Player* p : all) ++count[p->group];
    if (v2_pill(fmt("All  %zu", all.size()).c_str(), rosterGroup.empty(), true)) rosterGroup.clear();
    for (const auto& g : w().pd.groupOrder) {
        if (!count.count(g)) continue;
        ImGui::SameLine(0, 6);
        if (v2_pill(fmt("%s  %d", g.c_str(), count[g]).c_str(), rosterGroup == g, true)) rosterGroup = rosterGroup == g ? "" : g;
    }
    ImGui::Dummy(ImVec2(0, 2));

    // the numbers strip
    int hurt = 0, expiring = 0;
    double age = 0, ovr = 0;
    for (const Player* p : all) {
        hurt += w().files.at(p->id).injuryGames > 0;
        age += p->age;
        ovr += p->overall;
        const auto c = w().contracts.find(p->id);
        expiring += c != w().contracts.end() && c->second.last_real_season() <= w().year.season;
    }
    const double n = static_cast<double>(std::max<std::size_t>(1, all.size()));
    const float kw = std::floor((W - 4 * gap) / 5);
    auto kpi = [&](const char* id, const char* k, const std::string& v, const std::string& sub, ImVec4 c, bool last) {
        tile_begin(id, nullptr, ImVec2(kw, 74));
        v2_caps(k);
        push_font(look::bold, 24);
        ImGui::TextColored(c, "%s", v.c_str());
        pop_font();
        ImGui::SameLine(0, 8);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
        push_font(look::body, 13);
        ImGui::TextColored(look::muted, "%s", sub.c_str());
        pop_font();
        tile_end();
        if (!last) ImGui::SameLine(0, gap);
    };
    kpi("##k1", "Players", fmt("%zu", all.size()), fmt("of %d", roster_limit(w())), look::text, false);
    kpi("##k2", "Average age", fmt("%.1f", age / n), "years", look::text, false);
    kpi("##k3", "Average overall", fmt("%.0f", ovr / n), "the 53", rating_colour(static_cast<int>(ovr / n + 0.5)), false);
    kpi("##k4", "Injured", fmt("%d", hurt), "out now", hurt ? look::warn : look::good, false);
    kpi("##k5", "Contracts ending", fmt("%d", expiring), fmt("after %d", w().year.season), expiring ? look::warn : look::text, true);
    ImGui::Dummy(ImVec2(0, 2));

    // the players: filtered, grouped, best first in each group
    std::string q = rosterSearch;
    for (auto& ch : q) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    std::vector<const Player*> players;
    for (const Player* p : all) {
        if (!rosterGroup.empty() && p->group != rosterGroup) continue;
        if (!q.empty()) {
            std::string nm = p->name();
            for (auto& ch : nm) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            if (nm.find(q) == std::string::npos) continue;
        }
        players.push_back(p);
    }
    std::stable_sort(players.begin(), players.end(), [&](const Player* a, const Player* b) {
        const auto& o = w().pd.groupOrder;
        const auto ia = std::find(o.begin(), o.end(), a->group) - o.begin(), ib = std::find(o.begin(), o.end(), b->group) - o.begin();
        return ia != ib ? ia < ib : a->overall > b->overall;
    });
    const int season = hub_season();
    const AnPercentiles& P = hub_pct(season);
    ImGui::PushStyleColor(ImGuiCol_TableBorderLight, look::ground);
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(10, 5));
    if (ImGui::BeginTable("roster2", 9, ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingFixedFit, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Age", ImGuiTableColumnFlags_WidthFixed, 40);
        ImGui::TableSetupColumn("Overall", ImGuiTableColumnFlags_WidthFixed, 58);
        ImGui::TableSetupColumn("Potential", ImGuiTableColumnFlags_WidthFixed, 64);
        ImGui::TableSetupColumn("Health", ImGuiTableColumnFlags_WidthFixed, 150);
        ImGui::TableSetupColumn("Morale", ImGuiTableColumnFlags_WidthFixed, 120);
        ImGui::TableSetupColumn("Contract", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn(fmt("WAR %d", season).c_str(), ImGuiTableColumnFlags_WidthFixed, 160);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 150);
        ImGui::TableNextRow(ImGuiTableRowFlags_Headers, 26);
        for (int c = 0; c < 9; ++c) {
            ImGui::TableSetColumnIndex(c);
            ImGui::TableSetBgColor(ImGuiTableBgTarget_CellBg, u32(look::ground));
            v2_caps(ImGui::TableGetColumnName(c), look::muted, 11);
        }
        std::string group;
        for (const Player* p : players) {
            if (p->group != group) { // the group's header row
                group = p->group;
                ImGui::TableNextRow(ImGuiTableRowFlags_None, 36);
                ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, u32(look::ground));
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 12);
                v2_caps(fmt("%s   %d", group.c_str(), count[group]).c_str(), look::accentSoft, 12);
            }
            ImGui::TableNextRow(ImGuiTableRowFlags_None, 50);
            ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, u32(look::tile));
            ImGui::PushID(p->id.c_str());
            ImGui::TableNextColumn();
            {
                const ImVec2 c0 = ImGui::GetCursorScreenPos();
                ImDrawList* d = ImGui::GetWindowDrawList();
                d->AddCircleFilled(ImVec2(c0.x + 18, c0.y + 20), 18, u32(group_colour(p->group)));
                push_font(look::semi, 12);
                v2_centre_text(d, c0.x + 18, c0.y + 12, look::text, (p->position.size() <= 3 ? p->position : p->group).c_str());
                pop_font();
                ImGui::Dummy(ImVec2(36, 40));
                ImGui::SameLine(0, 12);
                ImGui::BeginGroup();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 1);
                push_font(look::semi, 0);
                player_link(p->id);
                pop_font();
                push_font(look::body, 13);
                ImGui::TextColored(look::muted, "%s", p->archetype.c_str());
                pop_font();
                ImGui::EndGroup();
            }
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 11);
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);
            rating_pill(p->overall, 44);
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);
            const ImVec4 pc = rating_colour(p->overallPotential);
            chip(fmt("%d", p->overallPotential).c_str(), ImVec4(pc.x, pc.y, pc.z, 0.25f), pc, 44);
            ImGui::TableNextColumn();
            const PlayerFile& f = w().files.at(p->id);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4);
            if (f.injuryGames > 0) status_dot(look::bad, fmt("Out %.0f-%.0f games", f.injuryLo, f.injuryHi).c_str());
            else if (f.playingThrough) status_dot(look::warn, "Playing hurt");
            else status_dot(look::good, "Healthy");
            thin_bar(static_cast<float>(f.wear), f.wear > 0.6 ? look::warn : look::accent, 130, 4);
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 11);
            const double m = mood_score(w(), p->id);
            status_dot(m >= 5 ? look::good : m >= -3 ? look::accentSoft : m >= -8 ? look::warn : look::bad, morale_level(w(), p->id).value("label", std::string("?")).c_str());
            ImGui::TableNextColumn();
            const auto c = w().contracts.find(p->id);
            if (c != w().contracts.end()) {
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 2);
                push_font(look::semi, 0);
                ImGui::TextUnformatted(money(c->second.apy()).c_str());
                pop_font();
                const int end = c->second.last_real_season();
                push_font(look::body, 13);
                ImGui::TextColored(end <= w().year.season ? look::warn : look::muted, end <= w().year.season ? "ends after %d" : "through %d", end);
                pop_font();
            }
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 11);
            double v = 0;
            float pct = -1;
            if (hub_stat_value(w(), P, season, p->id, "m:war", v, pct) && pct >= 0) pct_bar(pct, false, 140);
            else ImGui::TextColored(look::muted, "small sample");
            ImGui::TableNextColumn();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            if (confirmRelease == p->id) {
                ImGui::PushStyleColor(ImGuiCol_Button, mix(look::tile, look::bad, 0.6f));
                if (ImGui::SmallButton("Release")) {
                    message = s->release(p->id);
                    if (message.empty()) message = "Released " + p->name();
                    confirmRelease.clear();
                }
                ImGui::PopStyleColor();
                ImGui::SameLine(0, 6);
                if (ImGui::SmallButton("Keep")) confirmRelease.clear();
            } else {
                if (v2_icon_button(ICON_FA_ELLIPSIS "##m", ImVec2(36, 30))) ImGui::OpenPopup("##rowmenu");
                if (ImGui::BeginPopup("##rowmenu")) {
                    if (ImGui::MenuItem("Open his page")) {
                        player = p->id;
                        playerView = "Ratings";
                    }
                    if (ImGui::MenuItem("Release...")) confirmRelease = p->id;
                    ImGui::EndPopup();
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

// ---------------------------------------------------------------- main

struct Args {
    std::string config = "stage4-8", team, screen, view, shot, save, load;
    std::uint64_t seed = 2027;
    int stops = 0, width = 1600, height = 900, picks = 0, toWeek = 0;
    bool toMine = false, planShot = false, toExpiring = false, toFa = false;
    int stepDays = -1;
    bool shotMode = false, open = false; // open: the shot set-up, then the window stays open to click through
    bool classic = false;    // start in the first layout
    std::string accent;      // the mock-ups' accent (see the list in main; "" = cobalt)
    std::string elite;       // the elite rating colour: violet (default), cyan, blue
    bool noDirector = false; // the shot check: your director of analytics gone (the "no director" states, #14 C6)
    bool crashTest = false;  // M7: crash on purpose (the crash-report check)
    std::string setupStep;   // M7: the setup check's step
};

void style()
{
    ImGuiStyle& st = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO();
    // fonts: Segoe UI (Windows) with the icons merged in; the old pixel font, scaled, where it's missing
    const char* dir = "C:/Windows/Fonts/";
    if (std::filesystem::exists(std::string(dir) + "segoeui.ttf")) {
        look::body = io.Fonts->AddFontFromFileTTF((std::string(dir) + "segoeui.ttf").c_str(), 17);
        ImFontConfig icons;
        icons.MergeMode = true;
        icons.PixelSnapH = true;
        icons.GlyphMinAdvanceX = 17;
        io.Fonts->AddFontFromMemoryCompressedTTF(fa_solid_900_compressed_data, static_cast<int>(fa_solid_900_compressed_size), 15, &icons);
        look::semi = io.Fonts->AddFontFromFileTTF((std::string(dir) + "seguisb.ttf").c_str(), 17);
        io.Fonts->AddFontFromMemoryCompressedTTF(fa_solid_900_compressed_data, static_cast<int>(fa_solid_900_compressed_size), 15, &icons);
        look::bold = io.Fonts->AddFontFromFileTTF((std::string(dir) + "segoeuib.ttf").c_str(), 17);
        io.FontDefault = look::body;
        st.FontSizeBase = 17;
        st.FontScaleMain = 1.0f;
    } else st.FontScaleMain = 1.25f;
    st.WindowRounding = 0;
    st.ChildRounding = 6;
    st.FrameRounding = 4;
    st.PopupRounding = 6;
    st.GrabRounding = 4;
    st.TabRounding = 4;
    st.WindowBorderSize = 0;
    st.ChildBorderSize = 1;
    st.PopupBorderSize = 1;
    st.FramePadding = ImVec2(9, 5);
    st.CellPadding = ImVec2(8, 4);
    st.ItemSpacing = ImVec2(8, 6);
    st.WindowPadding = ImVec2(12, 10);
    st.ScrollbarSize = 10;
    st.ScrollbarRounding = 5;
    ImVec4* c = st.Colors;
    c[ImGuiCol_Text] = look::text;
    c[ImGuiCol_TextDisabled] = look::muted;
    c[ImGuiCol_WindowBg] = look::ground;
    c[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_PopupBg] = look::tile;
    c[ImGuiCol_Border] = look::edge;
    c[ImGuiCol_FrameBg] = look::raised;
    c[ImGuiCol_FrameBgHovered] = mix(look::raised, look::accent, 0.25f);
    c[ImGuiCol_FrameBgActive] = mix(look::raised, look::accent, 0.40f);
    c[ImGuiCol_Button] = look::raised;
    c[ImGuiCol_ButtonHovered] = mix(look::raised, look::accent, 0.45f);
    c[ImGuiCol_ButtonActive] = look::accent;
    c[ImGuiCol_Header] = mix(look::raised, look::accent, 0.30f);
    c[ImGuiCol_HeaderHovered] = mix(look::raised, look::accent, 0.45f);
    c[ImGuiCol_HeaderActive] = look::accent;
    c[ImGuiCol_CheckMark] = look::accentSoft;
    c[ImGuiCol_SliderGrab] = look::accent;
    c[ImGuiCol_SliderGrabActive] = look::accentSoft;
    c[ImGuiCol_Separator] = look::edge;
    c[ImGuiCol_TableHeaderBg] = look::tile;
    c[ImGuiCol_TableBorderStrong] = look::edge;
    c[ImGuiCol_TableBorderLight] = mix(look::edge, look::ground, 0.4f);
    c[ImGuiCol_TableRowBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1, 1, 1, 0.025f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = look::raised;
    c[ImGuiCol_ScrollbarGrabHovered] = mix(look::raised, look::accent, 0.4f);
    c[ImGuiCol_Tab] = look::tile;
    c[ImGuiCol_TabHovered] = mix(look::raised, look::accent, 0.45f);
    c[ImGuiCol_TabSelected] = look::accentDeep;
}

} // namespace

int main(int argc, char** argv)
{
    Args a;
    for (int i = 1; i < argc; ++i) {
        const std::string k = argv[i];
        auto val = [&]() { return i + 1 < argc ? std::string(argv[++i]) : std::string(); };
        if (k == "--config") a.config = val();
        else if (k == "--seed") a.seed = std::strtoull(val().c_str(), nullptr, 10);
        else if (k == "--team") a.team = val();
        else if (k == "--stops") a.stops = std::atoi(val().c_str());
        else if (k == "--screen") a.screen = val();
        else if (k == "--view") a.view = val();
        else if (k == "--shot") { a.shot = val(); a.shotMode = true; }
        else if (k == "--open") a.open = true;
        else if (k == "--step-days") a.stepDays = std::atoi(val().c_str()); // Continue, then N days stepped (the Home walk)
        else if (k == "--save") a.save = val();
        else if (k == "--picks") a.picks = std::atoi(val().c_str());
        else if (k == "--to-my-pick") a.toMine = true;
        else if (k == "--plan") a.planShot = true;
        else if (k == "--to-expiring") a.toExpiring = true;
        else if (k == "--to-fa") a.toFa = true;
        else if (k == "--no-director") a.noDirector = true;
        else if (k == "--classic") a.classic = true;
        else if (k == "--accent") a.accent = val();
        else if (k == "--elite") a.elite = val();
        else if (k == "--to-week") a.toWeek = std::atoi(val().c_str());
        else if (k == "--load") a.load = val();
        else if (k == "--crash-test") a.crashTest = true; // M7
        else if (k == "--setup") a.setupStep = val();     // M7: the new-league setup at this step
        else if (k == "--size") { a.width = std::atoi(val().c_str()); a.height = std::atoi(val().c_str()); }
    }
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(a.width, a.height, "Football Sim - UI prototype");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    rlImGuiSetup(true);
    ImGui::GetIO().IniFilename = nullptr; // no imgui.ini next to the exe: the frame is fixed
    // the accent choices (style mock-ups): main, soft (text and titles), deep (fills), text on the main
    struct Accent { const char* name; ImVec4 main, soft, deep, on; };
    static const Accent accents[] = {
        {"cobalt", {0.26f, 0.47f, 0.96f, 1}, {0.60f, 0.73f, 1.0f, 1}, {0.12f, 0.21f, 0.46f, 1}, {1, 1, 1, 1}},
        {"indigo", {0.42f, 0.42f, 0.93f, 1}, {0.70f, 0.70f, 1.0f, 1}, {0.19f, 0.19f, 0.45f, 1}, {1, 1, 1, 1}},
        {"fuchsia", {0.86f, 0.30f, 0.70f, 1}, {0.95f, 0.62f, 0.86f, 1}, {0.36f, 0.10f, 0.30f, 1}, {1, 1, 1, 1}},
        {"steel", {0.48f, 0.60f, 0.76f, 1}, {0.72f, 0.80f, 0.90f, 1}, {0.18f, 0.23f, 0.31f, 1}, {0.05f, 0.07f, 0.10f, 1}},
        {"ice", {0.45f, 0.68f, 1.0f, 1}, {0.70f, 0.83f, 1.0f, 1}, {0.13f, 0.24f, 0.42f, 1}, {0.04f, 0.08f, 0.16f, 1}},
        {"platinum", {0.80f, 0.83f, 0.88f, 1}, {0.90f, 0.92f, 0.95f, 1}, {0.24f, 0.26f, 0.31f, 1}, {0.08f, 0.09f, 0.11f, 1}},
        {"magenta", {0.88f, 0.36f, 0.78f, 1}, {0.95f, 0.66f, 0.90f, 1}, {0.36f, 0.12f, 0.33f, 1}, {1, 1, 1, 1}},
        {"violet", {0.553f, 0.361f, 1.0f, 1}, {0.733f, 0.639f, 1.0f, 1}, {0.302f, 0.188f, 0.588f, 1}, {1, 1, 1, 1}},
        {"teal", {0.08f, 0.72f, 0.65f, 1}, {0.45f, 0.88f, 0.82f, 1}, {0.04f, 0.30f, 0.29f, 1}, {0.02f, 0.10f, 0.10f, 1}},
        {"blue", {0.23f, 0.51f, 0.96f, 1}, {0.58f, 0.75f, 1.0f, 1}, {0.10f, 0.22f, 0.48f, 1}, {1, 1, 1, 1}},
        {"cyan", {0.13f, 0.83f, 0.93f, 1}, {0.55f, 0.92f, 0.98f, 1}, {0.04f, 0.30f, 0.36f, 1}, {0.02f, 0.09f, 0.12f, 1}},
        {"gold", {0.92f, 0.70f, 0.03f, 1}, {0.99f, 0.86f, 0.42f, 1}, {0.38f, 0.28f, 0.03f, 1}, {0.10f, 0.07f, 0.0f, 1}},
        {"softgold", {0.78f, 0.63f, 0.30f, 1}, {0.88f, 0.78f, 0.55f, 1}, {0.32f, 0.26f, 0.12f, 1}, {0.10f, 0.08f, 0.03f, 1}}, // gold, less bright and less saturated
        {"champagne", {0.84f, 0.75f, 0.54f, 1}, {0.91f, 0.85f, 0.71f, 1}, {0.33f, 0.29f, 0.20f, 1}, {0.10f, 0.09f, 0.06f, 1}}, // pale, close to grey-gold
        {"brass", {0.70f, 0.56f, 0.30f, 1}, {0.82f, 0.71f, 0.50f, 1}, {0.28f, 0.22f, 0.11f, 1}, {0.09f, 0.07f, 0.03f, 1}}, // darker, antique
        {"coral", {0.96f, 0.36f, 0.33f, 1}, {1.0f, 0.66f, 0.62f, 1}, {0.44f, 0.13f, 0.13f, 1}, {1, 1, 1, 1}},
    };
    for (const auto& ac : accents)
        if (a.accent == ac.name) {
            look::accent = ac.main;
            look::accentSoft = ac.soft;
            look::accentDeep = ac.deep;
            look::onAccent = ac.on;
        }
    if (!a.elite.empty()) look::eliteDiamond = false;
    if (a.elite == "violet") look::elite = ImVec4(0.62f, 0.42f, 0.98f, 1);
    else if (a.elite == "cyan") look::elite = ImVec4(0.16f, 0.78f, 0.90f, 1);
    else if (a.elite == "blue") look::elite = ImVec4(0.27f, 0.52f, 0.98f, 1);
    style();

    App app;
    // M7: crash reports stay on this computer (<documents>/Football/Crashes); the App settings' file beside them
    const std::string docs = game_documents_dir();
    crash_install(docs.empty() ? "" : docs + "/Crashes", "", "Football prototype");
    if (const std::string said = crash_pending(docs.empty() ? "" : docs + "/Crashes"); !said.empty()) app.message = said;
    app.settingsFile = docs.empty() ? "" : docs + "/settings.json";
    app.appSet = load_app_settings(app.settingsFile);
    ImGui::GetIO().FontGlobalScale = app.appSet.uiScale / 100.0f;
    if (a.crashTest) { // the crash-report check: a deliberate crash
        volatile int* nil = nullptr;
        *nil = 1;
    }
    if (!a.setupStep.empty()) app.setupArgs["step"] = a.setupStep;
    if (a.shotMode && !a.setupStep.empty()) { // the setup check: the new-league page, no league built
        app.setupArgs["step"] = a.setupStep;
    } else if (a.shotMode || a.open) {
        // A screenshot check: everything synchronous, then one picture
        SessionOptions o;
        o.config = a.config;
        o.seed = a.seed;
        o.team = a.team;
        if (!a.load.empty()) {
            std::string err;
            app.s = GameSession::load(a.load, err);
            if (!app.s) {
                std::fprintf(stderr, "load failed: %s\n", err.c_str());
                return 2;
            }
            app.on_stop();
            app.message = "Loaded: " + a.load;
        } else {
            app.s = std::make_unique<GameSession>(o);
            app.go("Home", "Calendar");
        }
        for (int k = 0; k < a.stops; ++k) {
            app.s->advance();
            app.on_stop();
        }
        if (a.toExpiring) {
            app.s->fast_forward(expiring_stop_day(app.w()));
            app.on_stop();
        }
        if (a.toWeek > 0) {
            // the stats check: the season simmed through week N (the day after its games)
            const auto& wg = app.w().year.weekGames;
            if (static_cast<int>(wg.size()) >= a.toWeek) app.s->fast_forward(wg[static_cast<std::size_t>(a.toWeek - 1)] + 1);
            app.on_stop();
        }
        if (a.toFa) {
            // the free-agency check: opening day played, then an offer at his ask to the best free agent you can afford
            app.s->fast_forward(app.w().year.nextStart);
            app.s->advance();
            app.on_stop();
            std::vector<const Player*> fas;
            for (const auto& p : app.w().st.players)
                if (p.status == Status::FreeAgent && p.age <= 32) fas.push_back(&p);
            std::stable_sort(fas.begin(), fas.end(), [](const Player* x, const Player* y) { return x->overall > y->overall; });
            const Money room = cap_room(app.w(), app.me(), cap_season(app.w()));
            for (const Player* p : fas) {
                const Ask k = app.s->ask(p->id);
                if (k.apy <= 0 || k.apy * 2 > room) continue;
                Offer bid;
                bid.years = std::max(1, k.years);
                bid.apy = k.apy;
                if (app.s->fa_offer(p->id, bid).empty()) {
                    app.faPlayer = p->id;
                    break;
                }
            }
        }
        // the draft room check: picks made, or picks up to yours
        for (int k = 0; k < a.picks; ++k) app.s->draft_next();
        if (a.toMine) app.s->draft_to_mine();
        if (a.planShot) {
            // the game plan check: a plan of yours (blitz, man, the QB dial, the backs' rotation)
            PlanChoice c;
            c.blitzRate = 0.45;
            c.manRate = 0.20;
            c.qb = 2;
            c.rotation["RB"] = "keep_fresh";
            app.s->set_plan(c);
        }
        if (!a.save.empty()) {
            const std::string err = app.s->save(a.save);
            if (!err.empty()) {
                std::fprintf(stderr, "save failed: %s\n", err.c_str());
                return 2;
            }
        }
        app.stopTime = -10;
        app.v2 = !a.classic;
        if (a.noDirector)
            for (auto& st : app.s->w().st.staff)
                if (st.teamId == app.me() && st.role == "Director of analytics") st.leaving = true;
        if (!a.screen.empty()) {
            const auto slash = a.screen.find('/');
            app.go(a.screen.substr(0, slash), slash == std::string::npos ? "" : a.screen.substr(slash + 1));
            if (app.screen.empty()) app.screen = "Calendar";
        }
        if (!a.view.empty()) {
            if (a.view.rfind("arg:", 0) == 0) app.page_action(app.section, app.screen, a.view); // a built page's args, e.g. arg:tab=Hall of Fame (M6)
            else if (a.view.rfind("tidbits:", 0) == 0) {
                // the best-rated player your director has tidbits on (the C5 page check)
                const Player* best = nullptr;
                for (const auto& p : app.w().st.players)
                    if (p.status == Status::Roster && (!best || p.overall > best->overall) && !player_tidbits(app.w(), app.me(), p.id).empty()) best = &p;
                if (best) app.player = best->id;
                app.playerView = a.view.substr(8);
            } else if (a.view.rfind("player:", 0) == 0) {
                // the starting QB's page (over whatever screen the stop opened)
                const auto& chart = app.w().teams.at(app.me()).depth.chart;
                app.player = chart.at("base_off").at("QB").front();
                app.playerView = a.view.substr(7);
            } else if (app.screen == "Recap") app.recapView = a.view;
            else if (app.screen == "Reports") app.reportView = a.view;
            else if (a.view.rfind("filter:", 0) == 0) {
                // filter:<key>:<min percentile>, e.g. filter:m:epa_db:75 (free agency and the trade finder)
                const std::string rest = a.view.substr(7);
                const auto c = rest.rfind(':');
                HubFilter f;
                f.key = rest.substr(0, c);
                f.minPct = std::stof(rest.substr(c + 1));
                app.faFilter = app.tradeFilter = f;
                app.tradeFindOpen = true;
            }
            else if (app.screen == "Stats") app.hubStats = a.view;
            else if (app.screen == "Advanced") app.hubAdv = a.view;
            else if (a.view.rfind("player:", 0) == 0) {
                // the starting QB's page
                const auto& chart = app.w().teams.at(app.me()).depth.chart;
                app.player = chart.at("base_off").at("QB").front();
                app.playerView = a.view.substr(7);
            } else if (a.view == "box" && app.s->last_game()) app.boxGame = app.s->last_game()->gameId;
            else if (a.view == "detail") app.keepDetail = true;
            else if (a.view == "saves") app.saveOpen = app.keepSaves = true;
            else if (a.view == "neg") {
                // the negotiation check: the best player whose deal ends first
                const Player* best = nullptr;
                int bestEnd = 1 << 30;
                for (const Player* p : app.w().on_team(app.me(), Status::Roster)) {
                    auto c = app.w().contracts.find(p->id);
                    const int end = c == app.w().contracts.end() ? 1 << 30 : c->second.last_real_season();
                    if (end < bestEnd || (end == bestEnd && best && p->overall > best->overall)) { bestEnd = end; best = p; }
                }
                if (best) app.negPlayer = best->id;
            }
        }
    }
    if (a.stepDays >= 0) { // the day-at-a-time Continue, N days in (or to the stop)
        app.stopTime = -10;
        app.start_continue();
        for (int k = 0; k < a.stepDays && app.stepping; ++k) {
            app.stepNext = 0;
            app.step_day();
        }
        std::printf("step-days: today %s, stepping %d, stop %s\n", date_label(app.w().today).c_str(), app.stepping ? 1 : 0, app.s->stop().label.c_str());
    }
    int frames = 0;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{24, 26, 31, 255});
        rlImGuiBegin();
        app.frame();
        rlImGuiEnd();
        if (a.shotMode && ++frames == 4) {
            Image img = LoadImageFromScreen();
            ExportImage(img, a.shot.c_str());
            UnloadImage(img);
            EndDrawing();
            break;
        }
        EndDrawing();
    }
    if (app.s) app.s->stop_request = true;
    if (app.worker.joinable()) app.worker.join();
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
