// The built screens as pages (screen_pages.h): the dispatch, the shared pieces (the stop banner, a player's cell, the
// box score). Each batch of screens has its own file (pages_week.cpp, pages_team.cpp, pages_moves.cpp,
// pages_league.cpp, pages_draft.cpp), moved from the UI prototype's screens (tools/proto) with its wording.

#include "footballmgmt/knowledge.h"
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
                        "Your staff bid for anyone you leave to them."
                      : "Free agency goes on: players decide at the end of each day. Raise, hold or pull your offers.";
        break;
    case StopKind::Expiring: say = "Expiring contracts: decide re-sign, tag, tender or let walk for each player whose contract ends. Continue and your staff take their own word for the rest."; break;
    case StopKind::Draft: say = "The draft is on: Next pick makes one pick at a time, Draft picks a player when you're on the clock, and Finish today lets every team (yours by your staff) make the rest of today's picks."; break;
    case StopKind::Cutdown: say = "Cut-down to 53 today. Release anyone yourself from the Roster first; your staff cut the rest."; break;
    case StopKind::TradeDeadline: say = "Trade deadline day: the last day for trades this season (Transactions > Trades)."; break;
    case StopKind::Playoffs: say = "The playoffs: Continue plays every round (management plays them in one day)."; break;
    case StopKind::SeasonOver: say = "The season is over: the bracket and the final standings. Continue goes into the offseason."; break;
    case StopKind::PreseasonPlan: say = "The Preseason plan: book your joint practices and preseason games with any club; Continue and the head coaches book the rest."; break;
    case StopKind::DepthChart: say = "Continue is held: your depth chart has empty starting spots. Fill them, or hand the chart to the head coach."; break;
    case StopKind::CheckIn: say = "Game-day check-in: the doctor's report is in. Set your 48 for today's game (Team > Game-day 48), or take the staff's."; break;
    case StopKind::Career: say = "Your career: openings, interviews and offers wait for you (Home > Career)."; break;
    case StopKind::Start: say = "Your league is ready. Continue sims to the next stop; your staff handle what isn't handed to you."; break;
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
        std::vector<Cell> r{cell(team_name(w, side ? b->away : b->home))};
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
                      pg::draft_page(s, p, args) || pg::home_page(s, p, args) || pg::you_page(s, p, args) || pg::roster_page(s, p, args) || pg::running_page(s, p, args) || pg::people_page(s, p, args);
    if (!done) p.built = false;
    return p;
}

std::string page_act(GameSession& s, const std::string& section, const std::string& screen, const std::string& action)
{
    (void)section;
    const auto f = pg::fields(action);
    std::string msg;
    try {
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
        "Home/To-do", "Home/Saves", "Home/Preseason plan", "Team/Game-day 48", "Home/Career", "Transactions/Contract", "People/Person",
    };
    return built.count(section + "/" + screen) > 0;
}

} // namespace fmgmt::ui
