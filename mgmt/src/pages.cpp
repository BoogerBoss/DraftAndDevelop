// The built screens as pages (screen_pages.h): the dispatch, the shared pieces (the stop banner, a player's cell, the
// box score). Each batch of screens has its own file (pages_week.cpp, pages_team.cpp, pages_moves.cpp,
// pages_league.cpp, pages_draft.cpp), moved from the UI prototype's screens (tools/proto) with its wording.

#include "footballmgmt/knowledge.h"
#include "footballmgmt/logo.h"
#include "footballmgmt/screen_pages.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/world.h"
#include "pages_common.h"
#include "pages_stats.h"

namespace fmgmt::ui {

namespace pg {

const std::string& team_name(const World& w, const std::string& id) { return w.L.team(id).fullName; }

Cell team_cell(const World& w, const std::string& id, const std::string& before, Tone tone, bool bold)
{
    Cell c = cell(before + team_name(w, id), tone, bold);
    c.logo = logo_key(w, id);
    return c;
}

Cell player_cell(const World& w, const std::string& playerId, bool group, const std::string& after)
{
    Cell c;
    const Player* p = w.player(playerId);
    if (!p) {
        c.lines.push_back({playerId.empty() ? "-" : playerId, Tone::Muted});
        return c;
    }
    c.rating = shown_overall(w, *p); // M1: the user's club's read (exact for his own players)
    c.action = "go:People/Person?id=" + playerId; // his page (a page may set its own click instead)
    if (group) c.group = p->group;
    c.lines.push_back({p->name(), Tone::Plain});
    if (!after.empty()) c.lines.back().text += "  " + after;
    return c;
}

// Where a pop-up's area is worked on
std::string staff_area_screen(const std::string& area)
{
    if (area == "cutdown" || area == "room" || area == "cover") return "go:Team/Roster";
    if (area == "cap" || area == "contracts" || area == "tags") return "go:Transactions/Cap";
    if (area == "hiring") return "go:Staff/Hiring";
    if (area == "draft") return "go:Scouting/Draft room";
    if (area == "waivers") return "go:Transactions/Waivers";
    if (area == "practice_squad") return "go:Transactions/Practice squad";
    if (area == "udfa") return "go:Transactions/Undrafted";
    if (area == "free_agency" || area == "offer_sheets" || area == "tenders" || area == "tryouts") return "go:Transactions/Free agency";
    if (area == "futures") return "go:Transactions/Practice squad";
    if (area == "expiring") return "go:Transactions/Expiring contracts";
    if (area == "hurt" || area == "injured_list") return "go:Team/Injuries";
    if (area == "positions") return "go:Team/Roster";
    if (area == "captains" || area == "mentoring" || area == "meetings" || area == "talks" || area == "code") return "go:Team/Locker room";
    if (area == "training") return "go:Home/Training";
    if (area == "duties") return "go:Staff/Duties";
    if (area == "practice") return "go:Home/Practice";
    if (area == "camp_theme" || area == "camp_programme") return "go:Home/Camp";
    if (area == "offseason_plans") return "go:Home/Offseason plans";
    if (area == "scouting") return "go:Scouting/Board";
    if (area == "preseason") return "go:Home/Preseason plan";
    if (area == "owner_talk") return "go:Business/Owner";
    if (area == "sponsor" || area == "business" || area == "community") return "go:Business/Finances";
    if (area == "agent_bundles") return "go:Transactions/Negotiation";
    if (area == "staff_requests") return "go:Staff/Hiring";
    return "go:Home/To-do";
}

void staff_popups(const GameSession& s, Page& p)
{
    p.popups = ui::staff_popups(s);
}

} // namespace pg

std::vector<Popup> staff_popups(const GameSession& s)
{
    std::vector<Popup> out;
    const auto open = s.staff_popups();
    if (open.empty()) {
        pg::hint_popup(s, out); // M7: first-season guidance, behind any staff pop-up
        return out;
    }
    const TodoItem& t = *open.front();
    Popup u;
    u.title = t.text;
    u.wall = t.wall;
    u.more = static_cast<int>(open.size()) - 1;
    u.lines.push_back({"Your staff would:", Tone::Muted});
    for (std::size_t i = 0; i < t.options.size() && i < 12; ++i) u.lines.push_back({"  " + t.options[i]});
    if (t.options.size() > 12) u.lines.push_back({"  and " + std::to_string(t.options.size() - 12) + " more", Tone::Muted});
    u.lines.push_back({t.wall ? "Leave it to you and Continue holds until it's settled (the game can't go on without it). Where: " + pg::staff_area_screen(t.area).substr(3) + "."
                              : "Leave it to you and nothing is done.",
                       Tone::Muted});
    const std::string id = std::to_string(t.id);
    u.buttons.push_back({"Your staff's fix, this once", pg::act({"staffpop", id, "fix"}), false, true, true});
    u.buttons.push_back({"Hand " + GameSession::staff_area_label(t.area) + " to your staff", pg::act({"staffpop", id, "delegate"})});
    u.buttons.push_back({"Leave it to me", pg::act({"staffpop", id, "mine"})});
    out.push_back(u);
    pg::hint_popup(s, out);
    if (out.size() > 1) out.front().more = u.more + 1;
    return out;
}

namespace pg {

void stop_banner(const GameSession& s, Page& p)
{
    const Stop& st = s.stop();
    if (st.kind == StopKind::None && st.label.empty()) return;
    p.banner = st.label;
    p.bannerTone = st.hard ? Tone::Bad : Tone::Accent;
    std::string say;
    switch (st.kind) {
    case StopKind::GameDay: say = "Game day. Check the depth chart; Continue plays the game and stops at Monday's recap."; break;
    case StopKind::MondayRecap: say = "The week's recap: your game, the scores, the standings and the league's news."; break;
    case StopKind::Saturday: say = "The day before the game: decisions are waiting on your to-do list."; break;
    case StopKind::FreeAgency:
        say = st.hard ? "Free agency opens today. Make offers from Free agency: they go into opening day's hours against every other team's. "
                        "Your staff bid only if you hand free agency to them (Free agency)."
                      : "Free agency goes on: players decide at the end of each day. Raise, hold or pull your offers.";
        break;
    case StopKind::Expiring: say = "Expiring contracts: decide re-sign, tag, tender or let walk for each player whose contract ends. Left undecided, a player walks into free agency unless you take your staff's word (the pop-up)."; break;
    case StopKind::Draft: say = "The draft is on: Next pick makes one pick at a time, Draft picks a player when you're on the clock, and Finish today lets every team (yours by your staff) make the rest of today's picks."; break;
    case StopKind::Cutdown: say = "Cut-down to 53 today. Release anyone yourself from the Roster first; your staff cut the rest."; break;
    case StopKind::TradeDeadline: say = "Trade deadline day: the last day for trades this season (Transactions > Trades)."; break;
    case StopKind::Playoffs: say = "The playoffs: Continue plays every round (management plays them in one day)."; break;
    case StopKind::SeasonOver: say = "The season is over: the bracket and the final standings. Continue goes into the offseason."; break;
    case StopKind::PreseasonPlan: say = "The Preseason plan: book your joint practices and preseason games with any club; Continue and the head coaches book the rest."; break;
    case StopKind::DepthChart: say = "Continue is held: your depth chart has empty starting spots. Fill them, or hand the chart to the head coach."; break;
    case StopKind::CheckIn: say = "Game-day check-in: the doctor's report is in. Set your 48 for today's game (Team > Game-day 48), or take the staff's."; break;
    case StopKind::Career: say = "Your career: openings, interviews and offers wait for you (Home > Career)."; break;
    case StopKind::Start:
        say = "Your league is ready. Continue sims to the next stop. Every move for your club is yours: your staff act only in the areas you hand them, "
              "and anywhere else they'd act, a pop-up asks you first (their fix this once, hand them the area, or leave it to you).";
        break;
    case StopKind::StaffMove: say = "Your staff would act for your club: the pop-up says what they'd do. Their fix this once, hand them the area, or leave it to you."; break;
    default: break;
    }
    if (!say.empty()) p.bannerText.push_back({say, Tone::Plain});
    for (const auto& l : s.last_sim) p.bannerText.push_back({l, Tone::Muted});
}

void box_score_blocks(const GameSession& s, const std::string& gameId, Page& p)
{
    const World& w = s.w();
    const SimBoxScore* b = s.engine().box(gameId);
    if (!b) {
        p.blocks.push_back(text_block("Box score", {span("No box score for this game (played before the sim took over, or by the placeholder).", Tone::Muted)}));
        return;
    }
    const std::string title = team_name(w, b->away) + " at " + team_name(w, b->home) + (b->playoff ? "  (playoffs)" : fmt("  (week %d)", b->week));
    Block q = table_block(title, {col("", 0), col("1", 56, true), col("2", 56, true), col("3", 56, true), col("4", 56, true), col("OT", 56, true), col("Final", 70, true)});
    for (int side : {1, 0}) {
        std::vector<Cell> r{team_cell(w, side ? b->away : b->home)};
        for (int k = 0; k < 5; ++k) r.push_back(cell(std::to_string(b->quarters[static_cast<std::size_t>(side)][static_cast<std::size_t>(k)])));
        r.push_back(cell(std::to_string(b->score[static_cast<std::size_t>(side)]), Tone::Accent, true));
        q.rows.push_back(r);
    }
    p.blocks.push_back(q);
    if (b->tieBroken) p.blocks.push_back(text_block("", {span("Tied after overtime with ties off: settled by the bridge.", Tone::Muted)}));

    const auto& A = b->stats[1];
    const auto& H = b->stats[0];
    Block ts = table_block("Team stats", {col(b->away, 120, true), col("", 0), col(b->home, 120)});
    auto row = [&](const char* what, const std::string& a, const std::string& h) { ts.rows.push_back({cell(a), cell(what, Tone::Muted), cell(h)}); };
    auto n = [](int v) { return std::to_string(v); };
    auto top = [](fsim::Scalar x) { const int t = static_cast<int>(x); return fmt("%d:%02d", t / 60, t % 60); };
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
    p.blocks.push_back(ts);

    Block kp = text_block("Key plays", {});
    for (const auto& k : b->keyPlays) kp.text.push_back(span(k));
    if (kp.text.empty()) kp.text.push_back(span("None.", Tone::Muted));
    kp.lane = 1;
    p.blocks.push_back(kp);
    p.side = 0.42f;

    for (int side : {1, 0}) {
        std::vector<StatRow> rows;
        for (const auto& pl : b->players[static_cast<std::size_t>(side)]) rows.push_back({pl.playerId.empty() ? "Stand-ins" : "", pl.playerId, pl.line});
        bool first = true;
        for (const auto& c : stat_cats()) {
            Block t = stat_block(w, c, rows, true, 0);
            if (t.rows.empty()) continue;
            if (first) t.title = team_name(w, side ? b->away : b->home);
            first = false;
            p.blocks.push_back(t);
        }
    }
}

} // namespace pg

Page page(const GameSession& s, const std::string& section, const std::string& screen, const PageArgs& args)
{
    Page p;
    p.section = section;
    p.screen = screen;
    const bool done = pg::week_page(s, p, args) || pg::team_page(s, p, args) || pg::moves_page(s, p, args) || pg::league_page(s, p, args) ||
                      pg::draft_page(s, p, args) || pg::home_page(s, p, args) || pg::you_page(s, p, args) || pg::roster_page(s, p, args) || pg::running_page(s, p, args) || pg::people_page(s, p, args) ||
                      pg::history_page(s, p, args) || pg::handbook_page(s, p, args) || pg::why_page(s, p, args);
    if (!done && section == "Settings") { // M7: the App tab's values are the front's (settings_page with its file)
        Page sp = settings_page(&s, AppSettings{}, screen, args);
        sp.popups = ui::staff_popups(s);
        return sp;
    }
    if (!done) p.built = false;
    pg::staff_popups(s, p);
    return p;
}

std::string page_act(GameSession& s, const std::string& section, const std::string& screen, const std::string& action)
{
    (void)section;
    const auto f = pg::fields(action);
    std::string msg;
    try {
        if (f[0] == "staffpop" && f.size() >= 3) { // the staff pop-up: "staffpop	<todo>	fix|delegate|mine"
            int id = -1;
            try {
                id = std::stoi(f[1]);
            } catch (...) {
            }
            msg = s.staff_answer(id, f[2]);
            if (msg.empty()) msg = f[2] == "fix" ? "Your staff made the moves" : f[2] == "delegate" ? "Handed to your staff" : "Left to you";
            return msg;
        }
        if (pg::settings_act(s, f, msg)) return msg;
        if (pg::week_act(s, screen, f, msg) || pg::team_act(s, screen, f, msg) || pg::moves_act(s, screen, f, msg) || pg::league_act(s, screen, f, msg) ||
            pg::draft_act(s, screen, f, msg) || pg::home_act(s, screen, f, msg) || pg::you_act(s, screen, f, msg) || pg::roster_act(s, screen, f, msg) || pg::running_act(s, screen, f, msg) || pg::people_act(s, screen, f, msg))
            return msg;
    } catch (const std::exception& e) {
        return e.what();
    }
    return "Unknown action: " + f[0];
}

bool page_built(const std::string& section, const std::string& screen)
{
    static const std::set<std::string> built = {
        "Home/Calendar", "Home/Recap", "Home/Game plan", "Home/Reports", "Team/Depth chart",
        "Team/Roster", "Team/Injuries", "Staff/Staff chart", "Staff/Staff log",
        "Transactions/Free agency", "Transactions/Trades", "Transactions/Expiring contracts", "Transactions/Negotiation", "Transactions/Transaction log",
        "League/Standings", "League/Schedule and results", "League/Stats", "League/Advanced", "League/News",
        "Scouting/Draft room", "Scouting/Draft results",
        "Transactions/Cap", "Transactions/Waivers", "Transactions/Practice squad", "Transactions/Undrafted", // M3
        "Scouting/Board", "Scouting/Combine", "Scouting/College", "Scouting/Pro", "Scouting/Shortlists",
        "Home/Practice", "Home/Training", "Home/Camp", "Home/Offseason plans", "Team/Development", "Staff/Hiring", "Staff/Duties", // M4
        "Team/Locker room", "Business/Owner", "Business/Finances", "Business/Fans", // M5
        "League/History", // M6
        "Settings/League", "Settings/Game", "Settings/App", // M7
        "Handbook/Key dates", "Handbook/Rulebook", "Handbook/Concepts", "Handbook/Ratings", "Handbook/Contract helper", "Handbook/Systems",
        "Why/Overall", "Why/Cap space", "Why/Morale",
        "Home/To-do", "Home/Saves", "Home/Preseason plan", "Team/Game-day 48", "Home/Career", "Transactions/Contract", "People/Person",
    };
    return built.count(section + "/" + screen) > 0;
}

} // namespace fmgmt::ui
