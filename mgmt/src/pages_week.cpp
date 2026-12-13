// Game week's pages (plan step 6, batch 1): Home's Calendar, Recap, Game plan and Reports, and Team's Depth chart.
// Moved from the UI prototype's screens (tools/proto: calendar, recap, recap_wp, game_plan, reports_screen, depth),
// the same content and wording.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <optional>

#include "footballmgmt/analytics.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/hub_play.h"
#include "footballmgmt/player.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/world.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

void standings_blocks(const GameSession& s, Page& p, bool compact); // pages_league.cpp

namespace {

const char* const kMonths[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

// ---- Calendar

void calendar(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    if (const std::string box = arg(a, "box"); !box.empty()) {
        p.blocks.push_back(buttons_block({{"Back to the month", "arg:box="}}));
        box_score_blocks(s, box, p);
        return;
    }
    const int off = arg_int(a, "month");
    const CivilDate today = civil(w.today);
    int y = today.year, m = today.month + off;
    while (m > 12) { m -= 12; ++y; }
    while (m < 1) { m += 12; --y; }
    p.blocks.push_back(buttons_block({{"<", fmt("arg:month=%d", off - 1)},
                                      {fmt("%s %d", kMonths[m - 1], y), "", true},
                                      {">", fmt("arg:month=%d", off + 1)},
                                      {"Today", "arg:month=0", false, off != 0}}));
    const int first = day_number(y, m, 1);
    int last = first;
    while (civil(last + 1).month == m) ++last;
    Block t = table_block("", {});
    for (const char* d : {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"}) t.cols.push_back(col(d));
    t.rowHeight = 96;
    std::vector<Cell> row(static_cast<std::size_t>(weekday(first)));
    for (auto& c : row) c.dim = true;
    for (int d = first; d <= last; ++d) {
        Cell c;
        const bool isToday = d == w.today;
        c.mark = isToday;
        c.dim = d < w.today;
        c.lines.push_back({fmt("%d%s", civil(d).day, isToday ? "  today" : ""), isToday ? Tone::Accent : d < w.today ? Tone::Muted : Tone::Plain, isToday});
        // our games -> deadlines and key dates -> the stops
        const int wk = w.year.week_of(d);
        if (wk > 0 && w.year.weekGames[static_cast<std::size_t>(wk - 1)] == d)
            for (const auto& g : w.season.schedule.games)
                if (g.week == wk && (g.home == me || g.away == me)) {
                    const bool home = g.home == me;
                    std::string res;
                    for (const auto& r : w.season.results)
                        if (r.gameId == g.id) {
                            const int us = home ? r.homeScore : r.awayScore, them = home ? r.awayScore : r.homeScore;
                            res = fmt("  %s %d-%d", us > them ? "W" : us < them ? "L" : "T", us, them);
                            c.action = "arg:box=" + g.id;
                        }
                    c.lines.push_back({(home ? "vs " : "@ ") + (home ? g.away : g.home) + res, Tone::Accent, true});
                }
        int shown = 0, more = 0;
        for (const YearEvent* e : w.year.on(d)) {
            if (shown < 2) { c.lines.push_back({e->name.substr(0, 22), Tone::Bad}); ++shown; }
            else ++more;
        }
        if (d == w.year.tradeDeadline) c.lines.push_back({"Trade deadline", Tone::Bad});
        if (more) c.lines.push_back({fmt("+%d", more), Tone::Muted});
        if (d > w.today) {
            const Stop st = s.stop_on(d, true);
            if (st.kind == StopKind::MondayRecap) c.lines.push_back({"stop: recap", Tone::Good});
            else if (st.kind == StopKind::Saturday) c.lines.push_back({"stop: decisions", Tone::Good});
            else if (st.kind != StopKind::None && st.kind != StopKind::GameDay) c.lines.push_back({"STOP", st.hard ? Tone::Bad : Tone::Good, true});
        }
        row.push_back(c);
        if (row.size() == 7) {
            t.rows.push_back(row);
            row.clear();
        }
    }
    if (!row.empty()) {
        while (row.size() < 7) {
            row.emplace_back();
            row.back().dim = true;
        }
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

// ---- Recap

std::string clk(int q, int c) { return fmt("%s %d:%02d", q >= 5 ? "OT" : fmt("Q%d", q).c_str(), c / 600, (c / 10) % 60); }

void director_note(const GameSession& s, Page& p, bool brief)
{
    const World& w = s.w();
    const double q = director_quality(w, s.team());
    if (q < 0) {
        p.blocks.push_back(text_block("", {span("No director of analytics: no tidbits and no game-day advice. Every number is still public (hire one on the staff chart).", Tone::Warn)}));
        return;
    }
    const Staff* d = analytics_director(w, s.team());
    if (brief) {
        p.blocks.push_back(text_block("", {span(fmt("Director of analytics: %s, quality %.0f %%.", d ? d->name().c_str() : "?", 100 * q), Tone::Muted)}));
        return;
    }
    p.blocks.push_back(text_block("", {span(fmt("Director of analytics: %s, quality %.0f %% (his fit x the film and analytics facility). Quality sets how many tidbits "
                                                "he writes (about 2-5 a report), how well he picks them, how often he reads luck as skill, and how much context he adds.",
                                                d ? d->name().c_str() : "?", 100 * q),
                                            Tone::Muted)}));
}

void recap_wp(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    const GameResult* gr = s.last_game();
    const SimBoxScore* b = gr ? s.engine().box(gr->gameId) : nullptr;
    if (!b) {
        p.blocks.push_back(text_block("", {span("No game yet.", Tone::Muted)}));
        return;
    }
    const GameWp g = hub_game_wp(w, *b, 8);
    if (g.home.empty()) {
        p.blocks.push_back(text_block("", {span("No play records for this game (seasons before last keep only the box score).", Tone::Muted)}));
        return;
    }
    const bool homeMe = b->home == me;
    auto mine = [&](double home) { return homeMe ? home : 1.0 - home; };
    Block c;
    c.kind = Block::Kind::Chart;
    c.title = fmt("%s %d, %s %d", team_name(w, b->away).c_str(), b->score[1], team_name(w, b->home).c_str(), b->score[0]);
    c.text.push_back(span(fmt("Your win probability before every play (the public model%s).", g.fitted ? "" : "; not fitted yet: placeholders"), Tone::Muted));
    for (double h : g.home) c.chart.ys.push_back(mine(h));
    for (std::size_t i = 1; i < g.quarter.size(); ++i)
        if (g.quarter[i] != g.quarter[i - 1]) c.chart.marks.push_back({static_cast<int>(i), g.quarter[i] >= 5 ? "OT" : fmt("Q%d", g.quarter[i])});
    for (std::size_t k = 0; k < g.swings.size(); ++k) c.chart.points.push_back({g.swings[k].play + 1, std::to_string(k + 1)});
    c.chart.axis = {"100", "50", "0"};
    p.blocks.push_back(c);

    Block sw = table_block("Key plays (by how far they swung your win probability)", {col("#", 30), col("When", 80), col("Team", 56), col("Play"), col("Your WP", 190)});
    for (std::size_t k = 0; k < g.swings.size(); ++k) {
        const WpSwing& x = g.swings[k];
        const double a = mine(x.before), cc = mine(x.after);
        sw.rows.push_back({cell(std::to_string(k + 1), Tone::Accent, true), cell(clk(x.quarter, x.clock), Tone::Muted), cell(x.team), cell(x.text),
                           cell(fmt("%.0f %% -> %.0f %% (%+.0f)", 100 * a, 100 * cc, 100 * (cc - a)), cc > a ? Tone::Good : Tone::Bad)});
    }
    p.blocks.push_back(sw);

    p.blocks.push_back(text_block("4th downs: the call against the model", {}));
    director_note(s, p, true);
    const bool director = director_quality(w, me) >= 0;
    const bool on = director && s.advice_on();
    p.blocks.push_back(buttons_block({{on ? "Game-day advice: on" : "Game-day advice: off", "advice", on, director}}));
    p.blocks.push_back(text_block("", {span("Your director's line at each of your 4th downs, 2-point tries and timeouts in games you run. Gold: what he'd have said on your calls; * the model's pick.", Tone::Muted)}));
    if (g.decisions.empty()) {
        p.blocks.push_back(text_block("", {span("No 4th-down calls in this game.", Tone::Muted)}));
        return;
    }
    Block fd = table_block("", {col("When", 80), col("Team", 56), col("Situation", 170), col("Call", 90), col("The model: each option's win probability for the side with the ball"), col("WP lost", 80, true)});
    for (const WpDecision& x : g.decisions) {
        const bool ours = x.team == me;
        std::string opts;
        for (const auto& o : x.model.options) {
            const std::string ch = o.chance >= 0 ? fmt(" (%.0f %% to %s)", 100 * o.chance, o.option == "go" ? "convert" : "make") : "";
            opts += fmt("%s%s%s %.0f %%%s", opts.empty() ? "" : "    ", o.option == x.model.pick ? "* " : "", o.option.c_str(), 100 * o.wp, ch.c_str());
        }
        Cell m = cell(opts);
        if (ours && director && s.advice_on()) m.lines.push_back({x.line, Tone::Accent});
        fd.rows.push_back({cell(clk(x.quarter, x.clock), Tone::Muted), cell(x.team, ours ? Tone::Accent : Tone::Plain, ours),
                           cell(fmt("4th & %d, %s %d", x.distance, x.yardline < 50 ? "own" : "their", x.yardline < 50 ? x.yardline : 100 - x.yardline)),
                           cell(x.chose), m,
                           x.wpLost > 0.0005 ? cell(fmt("%.1f %%", 100 * x.wpLost), x.wpLost >= 0.02 ? Tone::Bad : Tone::Warn) : cell("-", Tone::Good)});
    }
    p.blocks.push_back(fd);
}

void recap(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const std::string view = arg(a, "view", "Our game");
    p.blocks.push_back(tabs("view", {"Our game", "Win probability", "Scores", "Standings", "Around the league"}, view));
    int week = 0;
    for (const auto& r : w.season.results) week = std::max(week, r.week);
    if (const std::string box = arg(a, "box"); !box.empty() && view == "Scores") {
        p.blocks.push_back(buttons_block({{"Back to the scores", "arg:box="}}));
        box_score_blocks(s, box, p);
        return;
    }
    if (view == "Our game") {
        const GameResult* g = s.last_game();
        if (!g) p.blocks.push_back(text_block("", {span("No game yet.", Tone::Muted)}));
        else box_score_blocks(s, g->gameId, p);
    } else if (view == "Win probability") {
        recap_wp(s, p);
    } else if (view == "Scores") {
        Block t = table_block(fmt("Week %d", week), {col("Game", 470), col("By quarter", 230), col("Top performers"), col("", 70)});
        for (const auto& r : w.season.results) {
            if (r.week != week) continue;
            const bool ours = r.home == me || r.away == me;
            Cell game = cell(fmt("%s %d  at  %s %d", team_name(w, r.away).c_str(), r.awayScore, team_name(w, r.home).c_str(), r.homeScore), ours ? Tone::Accent : Tone::Plain, ours);
            const SimBoxScore* b = s.engine().box(r.gameId);
            Cell q, top, box;
            if (b) {
                auto qs = [&](int side) {
                    const auto& x = b->quarters[static_cast<std::size_t>(side)];
                    return fmt("%d %d %d %d%s", x[0], x[1], x[2], x[3], x[4] ? fmt(" OT %d", x[4]).c_str() : "");
                };
                q = cell(qs(1) + " / " + qs(0), Tone::Muted);
                for (int side : {1, 0})
                    for (const auto& pl : b->players[static_cast<std::size_t>(side)])
                        if (pl.passAtt > 0) {
                            const Player* pp = w.player(pl.playerId);
                            top.lines.push_back({fmt("%s %d/%d %d yds%s", pp ? pp->name().c_str() : "?", pl.completions, pl.passAtt, pl.passYards,
                                                     pl.interceptions ? fmt(", %d INT", pl.interceptions).c_str() : ""),
                                                 Tone::Muted});
                        }
                box.buttons.push_back({"box", "arg:box=" + r.gameId});
            }
            t.rows.push_back({game, q, top, box});
        }
        t.empty = "No games yet.";
        p.blocks.push_back(t);
    } else if (view == "Standings") {
        standings_blocks(s, p, false);
    } else {
        Block h = text_block("Headlines this week", {});
        for (std::size_t i = w.news.size(); i > 0 && h.text.size() < 30; --i) {
            const NewsItem& it = w.news[i - 1];
            if (it.day < w.today - 8) break;
            if (it.tier != "headline") continue;
            h.text.push_back(span(it.headline));
        }
        if (h.text.empty()) h.text.push_back(span("No headlines.", Tone::Muted));
        p.blocks.push_back(h);
        const std::string opp = s.next_game().opponent;
        std::vector<const Player*> hurt;
        for (const auto& pl : w.st.players)
            if (!pl.teamId.empty() && pl.status == Status::Roster && w.files.at(pl.id).injuryGames >= 2 && pl.overall >= 72) hurt.push_back(&pl);
        std::stable_sort(hurt.begin(), hurt.end(), [&](const Player* x, const Player* y) {
            return (x->teamId == opp) > (y->teamId == opp) || ((x->teamId == opp) == (y->teamId == opp) && x->overall > y->overall);
        });
        Block inj = table_block("Notable injuries (upcoming opponents first)", {col("Team", 70), col("Player"), col("Out", 220)});
        for (std::size_t i = 0; i < hurt.size() && i < 12; ++i) {
            const PlayerFile& f = w.files.at(hurt[i]->id);
            inj.rows.push_back({cell(hurt[i]->teamId, hurt[i]->teamId == opp ? Tone::Accent : Tone::Plain), player_cell(w, hurt[i]->id, true),
                                cell(fmt("about %.0f-%.0f games", f.injuryLo, f.injuryHi), Tone::Muted)});
        }
        inj.empty = "None.";
        p.blocks.push_back(inj);
        Block tx = table_block("Transactions this week", {col("Team", 70), col("Move", 90), col("Player"), col("Detail")});
        for (std::size_t i = w.log.size(); i > 0 && tx.rows.size() < 20; --i) {
            const Transaction& t = w.log[i - 1];
            if (t.day < w.today - 8) break;
            if (t.kind != "trade" && t.kind != "sign" && t.kind != "claim") continue;
            tx.rows.push_back({cell(t.teamId), cell(t.kind, Tone::Muted), player_cell(w, t.playerId, true), cell(t.detail, Tone::Muted)});
        }
        tx.empty = "None.";
        p.blocks.push_back(tx);
    }
}

// ---- Depth chart

const std::vector<DepthPackage>& packages(const World& w, const std::string& me)
{
    const auto& t = w.teams.at(me);
    return t.packages.empty() ? w.depthData.packages : t.packages;
}

// M8 (#7): the starter at `slot` who was promised a start and would lose it to `incoming` (or to an empty spot): the
// promise's warning ("" none). The base package only and never a hurt starter, as depth.cpp counts a benching.
std::string bench_warning(const World& w, const std::string& team, const std::string& package, const std::string& slot, const std::string& incoming)
{
    if (w.depthData.packages.empty() || package != w.depthData.packages.front().id) return "";
    const auto& chart = w.teams.at(team).depth.chart;
    const auto pc = chart.find(package);
    if (pc == chart.end()) return "";
    const auto it = pc->second.find(slot);
    if (it == pc->second.end() || it->second.empty() || it->second.front().empty() || it->second.front() == incoming) return "";
    const std::string cur = it->second.front();
    const Player* sp = w.player(cur);
    if (!sp || w.injured(*sp) || !promised_start(w, team, cur)) return "";
    return promise_warning(w, team, cur);
}

// The warning as a note after the move ("Bench anyway?" asked before, on the pick)
std::string bench_note(std::string warning)
{
    const std::string q = " Bench anyway?";
    if (warning.size() >= q.size() && warning.compare(warning.size() - q.size(), q.size(), q) == 0) warning.resize(warning.size() - q.size());
    return warning.empty() ? warning : "  Note: " + warning;
}

void depth(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const auto& pk = packages(w, me);
    if (pk.empty()) return;
    const TeamDepth& D = w.teams.at(me).depth;
    // who can play a role (depth.cpp's rule for your chart: a graded role, or a fallback group)
    auto fits = [&](const Player& pl, const std::string& role) {
        for (const auto& r : w.pd.graded_roles(pl.group))
            if (r == role) return true;
        if (auto fb = w.depthData.fallbackGroups.find(role); fb != w.depthData.fallbackGroups.end())
            for (const auto& g : fb->second)
                if (pl.group == g) return true;
        return false;
    };
    const bool mine = D.owned;
    auto label_of = [&](const std::string& id) {
        for (const auto& q : pk)
            if (q.id == id) return q.label;
        return id;
    };
    // who runs it (Rob 2026-12-07, rulebook 60): yours (holes stay until you fill them) or the head coach's (read-only)
    if (mine)
        p.blocks.push_back(text_block("", {span("You run the depth chart. ", Tone::Accent, true),
                                           span("A player who leaves leaves an open spot; new players go on only where you put them.", Tone::Muted)}));
    else
        p.blocks.push_back(text_block("", {span("The head coach runs the depth chart. ", Tone::Accent, true),
                                           span("It follows every roster move. Take it over to change it (it's yours as it stands).", Tone::Muted)}));
    p.blocks.push_back(buttons_block({mine ? Button{"Hand it to the head coach", act({"depth", "delegate", "1"})} : Button{"Take it over", act({"depth", "delegate", "0"})}}));
    const auto holes = s.depth_holes();
    if (!holes.empty()) {
        std::string list;
        for (const auto& [pkg, sl] : holes) list += (list.empty() ? "" : ", ") + label_of(pkg) + " " + sl;
        p.blocks.push_back(text_block("", {span(fmt("%d empty starting spot%s: ", static_cast<int>(holes.size()), holes.size() == 1 ? "" : "s"), Tone::Bad, true),
                                           span(list, Tone::Bad)}));
        p.blocks.push_back(text_block("", {span("Fill them, or hand the chart to the head coach, before the first preseason game: Continue holds there until then.", Tone::Muted)}));
    }

    const int n = static_cast<int>(pk.size());
    const int i = ((arg_int(a, "pkg") % n) + n) % n;
    const DepthPackage& P = pk[static_cast<std::size_t>(i)];
    int open = 0;
    for (const auto& h : holes) open += h.first == P.id;
    p.blocks.push_back(buttons_block({{"<", fmt("arg:pkg=%d;pick=", i - 1)}, {P.label + " (" + P.side + ")" + (open ? fmt(" - %d open", open) : ""), "", true}, {">", fmt("arg:pkg=%d;pick=", i + 1)}}));
    p.blocks.push_back(text_block("", {span(fmt("Package %d of %d.", i + 1, n) + (mine ? " Pick a spot to put a player there (the one there moves down); Empty clears it." : ""), Tone::Muted)}));
    p.face = {{"Previous package", fmt("arg:pkg=%d;pick=", i - 1)}, {"Next package", fmt("arg:pkg=%d;pick=", i + 1)}};
    auto pc = D.chart.find(P.id);
    auto ids_of = [&](const std::string& slot) -> const std::vector<std::string>& {
        static const std::vector<std::string> none;
        if (pc == D.chart.end()) return none;
        auto it = pc->second.find(slot);
        return it == pc->second.end() ? none : it->second;
    };
    auto at = [&](const std::string& slot, std::size_t k) {
        const auto& v = ids_of(slot);
        return k < v.size() ? v[k] : std::string();
    };

    // the pick ("slot/rank/occupant"): shown while that spot still holds who it held (placing someone ends it)
    const std::string pick = arg(a, "pick");
    if (mine && !pick.empty()) {
        const auto f1 = pick.find('/'), f2 = pick.find('/', f1 == std::string::npos ? 0 : f1 + 1);
        if (f1 != std::string::npos && f2 != std::string::npos) {
            const std::string sid = pick.substr(0, f1), occ = pick.substr(f2 + 1);
            const int rank = std::atoi(pick.c_str() + f1 + 1);
            const DepthSlot* slot = nullptr;
            for (const auto& sl : P.slots)
                if (sl.id == sid) slot = &sl;
            if (slot && at(sid, static_cast<std::size_t>(rank)) == occ) {
                std::vector<std::pair<double, const Player*>> pool;
                for (const auto& pl : w.st.players)
                    if (pl.teamId == me && (pl.status == Status::Roster || pl.status == Status::PracticeSquad) && fits(pl, slot->role))
                        pool.push_back({role_overall(w.pd, pl, slot->role), &pl});
                std::stable_sort(pool.begin(), pool.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
                if (rank == 0) // M8: benching a promised starter asks first
                    if (const std::string warn = bench_warning(w, me, P.id, sid, ""); !warn.empty()) p.blocks.push_back(text_block("", {span(warn, Tone::Warn, true)}));
                Block t = table_block(fmt("Put a player at %s %s, #%d", P.label.c_str(), sid.c_str(), rank + 1),
                                      {col("Player"), col("At " + slot->role, 140, true), col("Now", 160), col("", 170)});
                for (const auto& [ovr, pl] : pool) {
                    std::string now;
                    for (const auto& ss : P.slots) {
                        const auto& v = ids_of(ss.id);
                        for (std::size_t k = 0; k < v.size(); ++k)
                            if (v[k] == pl->id) now += (now.empty() ? "" : ", ") + ss.id + fmt(" #%d", static_cast<int>(k) + 1);
                    }
                    Cell who = player_cell(w, pl->id, true, pl->status == Status::PracticeSquad ? "practice squad" : "");
                    Cell put;
                    put.buttons.push_back({"Put him here", act({"depth", "set", P.id, sid, std::to_string(rank), pl->id})});
                    t.rows.push_back({who, cell(fmt("%d", static_cast<int>(std::lround(ovr))), Tone::Plain, true), cell(now, Tone::Muted), put});
                }
                p.blocks.push_back(buttons_block({{"Cancel", fmt("arg:pick=")}}));
                p.blocks.push_back(t);
            }
        }
    }

    Block t = table_block(P.label, {col("Slot", 90), col("Role", 150), col("Starter", 320), col("Backups")});
    for (const auto& slot : P.slots) {
        const auto& ids = ids_of(slot.id);
        // one spot: the player (or "open"); yours: a button that opens the pick, and Empty
        auto spot = [&](std::size_t k, Cell& c) {
            const std::string id = at(slot.id, k);
            const std::string pickArg = fmt("arg:pick=%s/%d/%s", slot.id.c_str(), static_cast<int>(k), id.c_str());
            const Player* pl = id.empty() ? nullptr : w.player(id);
            std::string lab = pl ? fmt("%s %d", pl->name().c_str(), static_cast<int>(std::lround(role_overall(w.pd, *pl, slot.role)))) : "- open -";
            if (pl && w.files.at(id).injuryGames > 0) lab += " (hurt)";
            if (mine) {
                c.buttons.push_back({lab, pickArg, pick.rfind(fmt("%s/%d/", slot.id.c_str(), static_cast<int>(k)), 0) == 0});
                if (pl) c.buttons.push_back({"Empty", act({"depth", "blank", P.id, slot.id, std::to_string(k)})});
            } else c.lines.push_back({lab, pl ? Tone::Plain : Tone::Muted, false});
        };
        Cell starter;
        if (mine) spot(0, starter);
        else if (!at(slot.id, 0).empty()) {
            starter = player_cell(w, at(slot.id, 0));
            if (const Player* pl = w.player(at(slot.id, 0))) starter.rating = static_cast<int>(std::lround(role_overall(w.pd, *pl, slot.role)));
        } else starter = cell("- open -", Tone::Muted);
        if (at(slot.id, 0).empty() && mine) starter.lines.push_back({"open starting spot", Tone::Bad, true});
        Cell backs;
        for (std::size_t k = 1; k < ids.size(); ++k) spot(k, backs);
        if (mine && static_cast<int>(std::max<std::size_t>(ids.size(), 1)) < w.depthData.depth) backs.buttons.push_back({"+", fmt("arg:pick=%s/%d/", slot.id.c_str(), static_cast<int>(std::max<std::size_t>(ids.size(), 1)))});
        t.rows.push_back({cell(slot.id, Tone::Plain, true), cell(slot.role, Tone::Muted), starter, backs});
    }
    p.blocks.push_back(t);
}

// ---- Game plan

std::string pct(double v) { return fmt("%.0f%%", v * 100); }
std::string dial(int d) { return d < 0 ? fmt("%+d safe", d) : d > 0 ? fmt("%+d bold", d) : "0 even"; }
std::string rot_name(const std::string& r) { return r == "keep_fresh" ? "Keep fresh" : r == "grind" ? "Grind" : "Normal"; }

void game_plan(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const PlanChoice& pc = s.plan_choice();
    const auto ng = s.next_game();
    Block intro = text_block("", {});
    if (ng.week) intro.text.push_back(span(fmt("Next game: week %d, %s %s", ng.week, ng.home ? "vs" : "at", team_name(w, ng.opponent).c_str()), Tone::Plain, true));
    else intro.text.push_back(span("No regular-season game left this season.", Tone::Muted));
    intro.text.push_back(span("Each part you set is used for every game until you hand it back; the rest stays your staff's call.", Tone::Muted));
    intro.text.push_back(span("Your staff draw up their plan on game day; the table shows the last one beside what was used.", Tone::Muted));
    p.blocks.push_back(intro);

    const PlanRecord* last = s.plan_records().empty() ? nullptr : &s.plan_records().back();
    GamePlan staff;
    TeamFile::PlanDials staffDials;
    if (last) {
        staff = last->staff;
        staffDials = last->staffDials;
    }
    auto mineBtn = [](const std::string& part, bool mine) {
        return std::vector<Button>{{"Staff", act({"plan", part, "staff"}), !mine}, {"Yours", act({"plan", part, "mine"}), mine}};
    };
    auto valueCell = [&](const std::string& part, bool mine, const std::string& value) {
        Cell c;
        c.buttons = mineBtn(part, mine);
        if (mine) {
            c.buttons.push_back({"-", act({"plan", part, "step", "-1"})});
            c.buttons.push_back({value, "", true, true});
            c.buttons.push_back({"+", act({"plan", part, "step", "1"})});
        } else {
            c.lines.push_back({"staff decide", Tone::Muted});
        }
        return c;
    };
    const std::vector<Column> cols = {col("", 160), col("Yours", 380), col(last ? "Staff, last game" : "Staff", 150), col("What reads it")};

    Block calls = table_block("Calls", cols);
    auto rate = [&](const char* label, const char* part, const char* what, const std::optional<double>& v, double st) {
        calls.rows.push_back({cell(label, Tone::Plain, true), valueCell(part, v.has_value(), v ? pct(*v) : ""), last ? cell(pct(st)) : cell("-", Tone::Muted), cell(what, Tone::Muted)});
    };
    rate("Pass rate", "passRate", "the game's run/pass balance, with the play-caller's own lean on top (he can fight it or add to it); also your offence's identity and how opponents read you", pc.passRate, staff.passRate);
    rate("Play action", "playAction", "management: how opponents read you", pc.playAction, staff.playAction);
    rate("Blitz rate", "blitzRate", "the sim: your defence's aggression (Cover 0, fire zones, Cover 1 robber)", pc.blitzRate, staff.blitzRate);
    rate("Man coverage", "manRate", "the sim: man calls (Cover 1, 2-Man, Cover 0) against zone", pc.manRate, staff.manRate);
    p.blocks.push_back(calls);

    Block dials = table_block("Unit dials", cols);
    auto dl = [&](const char* label, const char* part, const char* what, const std::optional<int>& v, int st) {
        dials.rows.push_back({cell(label, Tone::Plain, true), valueCell(part, v.has_value(), v ? dial(*v) : ""), last ? cell(fmt("%+d", st)) : cell("-", Tone::Muted), cell(what, Tone::Muted)});
    };
    dl("Quarterback", "qb", "the sim, through his tendencies: deep shots, aggression, scrambling; fewer throwaways", pc.qb, staffDials.qb);
    dl("Defence", "defence", "the sim, through tendencies: aggression, ball hawking, shooting gaps, going for the sack", pc.defence, staffDials.defence);
    dl("Ball carriers", "carriers", "the sim, through tendencies: reaching for the line, seeking contact", pc.carriers, staffDials.carriers);
    dl("Returners", "returners", "the sim, through tendencies: fewer fair catches", pc.returners, staffDials.returners);
    p.blocks.push_back(dials);

    Block rot = table_block("Rotation", cols);
    for (const char* grp : {"RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S"}) {
        auto it = pc.rotation.find(grp);
        const bool mine = it != pc.rotation.end();
        const std::string staffRot = staff.rotation.count(grp) ? staff.rotation.at(grp) : "normal";
        Cell c;
        c.buttons.push_back({"Staff", act({"plan", "rot", grp, "staff"}), !mine});
        for (const char* r : {"keep_fresh", "normal", "grind"}) c.buttons.push_back({rot_name(r), act({"plan", "rot", grp, r}), mine && it->second == r});
        rot.rows.push_back({cell(grp, Tone::Plain, true), c, last ? cell(rot_name(staffRot)) : cell("-", Tone::Muted),
                            cell("management: the starters' wear and the backups' share of snaps", Tone::Muted)});
    }
    p.blocks.push_back(rot);

    Block feat = table_block("Featured", cols);
    {
        const bool mine = pc.featured.has_value();
        Cell c;
        c.buttons = mineBtn("featured", mine);
        if (mine) {
            const auto& f = *pc.featured;
            for (std::size_t k = 0; k < 2; ++k) {
                const Player* cur = k < f.size() ? w.player(f[k]) : nullptr;
                c.buttons.push_back({"<", act({"plan", "feat", std::to_string(k), "-1"})});
                c.buttons.push_back({cur ? cur->group + " " + cur->name() : "(none)", "", true, true});
                c.buttons.push_back({">", act({"plan", "feat", std::to_string(k), "1"})});
            }
        } else {
            c.lines.push_back({"staff decide", Tone::Muted});
        }
        std::string names;
        for (const auto& id : staff.featured) names += (names.empty() ? "" : ", ") + (w.player(id) ? w.player(id)->last : id);
        feat.rows.push_back({cell("Featured players", Tone::Plain, true), c, last ? cell(names) : cell("-", Tone::Muted),
                             cell("kept in the plan; nothing reads it yet (the sim has no featured-player field)", Tone::Muted)});
    }
    p.blocks.push_back(feat);

    p.blocks.push_back(buttons_block({{"Hand it all back to the staff", act({"plan", "reset"}), false, !pc.empty()}}));
    p.face = {{"Hand it all back", act({"plan", "reset"}), false, !pc.empty()}};
    if (last && (last->used.blitzRate != last->staff.blitzRate || last->usedDials.qb != last->staffDials.qb || last->used.passRate != last->staff.passRate ||
                 last->used.manRate != last->staff.manRate))
        p.blocks.push_back(text_block("", {span(fmt("Last game (week %d vs %s) used: pass %.0f%%, blitz %.0f%%, man %.0f%%, dials QB %+d / D %+d / carriers %+d / returners %+d",
                                                    last->week, last->opponent.c_str(), last->used.passRate * 100, last->used.blitzRate * 100, last->used.manRate * 100,
                                                    last->usedDials.qb, last->usedDials.defence, last->usedDials.carriers, last->usedDials.returners),
                                                Tone::Muted)}));
}

// the plan's commands: "plan <part> mine|staff", "plan <part> step <+-1>", "plan rot <group> <rotation|staff>",
// "plan feat <k> <+-1>", "plan reset"
std::string plan_act(GameSession& s, const std::vector<std::string>& f)
{
    PlanChoice c = s.plan_choice();
    const PlanRecord* last = s.plan_records().empty() ? nullptr : &s.plan_records().back();
    GamePlan staff;
    TeamFile::PlanDials staffDials;
    if (last) {
        staff = last->staff;
        staffDials = last->staffDials;
    }
    const std::string part = f.size() > 1 ? f[1] : "";
    const std::string what = f.size() > 2 ? f[2] : "";
    struct Rate { const char* id; std::optional<double> PlanChoice::*v; double GamePlan::*st; double lo, hi; };
    static const Rate rates[] = {{"passRate", &PlanChoice::passRate, &GamePlan::passRate, 0.30, 0.80},
                                 {"playAction", &PlanChoice::playAction, &GamePlan::playAction, 0.0, 0.50},
                                 {"blitzRate", &PlanChoice::blitzRate, &GamePlan::blitzRate, 0.05, 0.60},
                                 {"manRate", &PlanChoice::manRate, &GamePlan::manRate, 0.0, 0.80}};
    struct Dial { const char* id; std::optional<int> PlanChoice::*v; int TeamFile::PlanDials::*st; };
    static const Dial dials[] = {{"qb", &PlanChoice::qb, &TeamFile::PlanDials::qb},
                                 {"defence", &PlanChoice::defence, &TeamFile::PlanDials::defence},
                                 {"carriers", &PlanChoice::carriers, &TeamFile::PlanDials::carriers},
                                 {"returners", &PlanChoice::returners, &TeamFile::PlanDials::returners}};
    if (part == "reset") {
        c = PlanChoice{};
    } else if (part == "rot" && f.size() > 3) {
        if (f[3] == "staff") c.rotation.erase(what);
        else c.rotation[what] = f[3];
    } else if (part == "featured") {
        c.featured = what == "mine" ? std::optional<std::vector<std::string>>(staff.featured) : std::nullopt;
    } else if (part == "feat" && f.size() > 3 && c.featured) {
        std::vector<const Player*> skill;
        for (const Player* pl : s.w().on_team(s.team(), Status::Roster))
            if (pl->group == "WR" || pl->group == "TE" || pl->group == "RB") skill.push_back(pl);
        std::stable_sort(skill.begin(), skill.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
        auto& v = *c.featured;
        const std::size_t k = std::min<std::size_t>(static_cast<std::size_t>(std::stoi(what)), 1);
        const std::string other = v.size() > 1 - k ? v[1 - k] : "";
        // the choices: (none), then the skill players best first (not the one in the other slot)
        std::vector<std::string> opts{""};
        for (const Player* pl : skill)
            if (pl->id != other) opts.push_back(pl->id);
        int at = 0;
        for (std::size_t i = 0; i < opts.size(); ++i)
            if (k < v.size() && opts[i] == v[k]) at = static_cast<int>(i);
        const int n = static_cast<int>(opts.size());
        const std::string next = opts[static_cast<std::size_t>(((at + std::stoi(f[3])) % n + n) % n)];
        if (k < v.size()) {
            if (next.empty()) v.erase(v.begin() + static_cast<std::ptrdiff_t>(k));
            else v[k] = next;
        } else if (!next.empty()) {
            v.push_back(next);
        }
    } else {
        bool done = false;
        for (const Rate& r : rates)
            if (part == r.id) {
                done = true;
                if (what == "mine") c.*(r.v) = staff.*(r.st);
                else if (what == "staff") c.*(r.v) = std::nullopt;
                else if (what == "step" && f.size() > 3 && (c.*(r.v)).has_value())
                    c.*(r.v) = std::clamp(std::round((*(c.*(r.v)) + 0.05 * std::stoi(f[3])) * 100) / 100, r.lo, r.hi);
            }
        for (const Dial& d : dials)
            if (part == d.id) {
                done = true;
                if (what == "mine") c.*(d.v) = staffDials.*(d.st);
                else if (what == "staff") c.*(d.v) = std::nullopt;
                else if (what == "step" && f.size() > 3 && (c.*(d.v)).has_value()) c.*(d.v) = std::clamp(*(c.*(d.v)) + std::stoi(f[3]), -3, 3);
            }
        if (!done) return "Game plan: no part " + part;
    }
    const std::string err = s.set_plan(c);
    if (!err.empty()) return "Game plan: " + err;
    return s.plan_choice().empty() ? "Game plan: your staff decide everything" : "Game plan saved: used from your next game";
}

// ---- Reports

void reports(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const std::string view = arg(a, "view", "Opponent");
    p.blocks.push_back(tabs("view", {"Opponent", "Practice"}, view));
    director_note(s, p, false);
    const bool director = director_quality(w, me) >= 0;
    auto tidbits = [&](const std::string& title, const std::vector<const Tidbit*>& list) {
        Block t = table_block(title, {col("Tag", 110), col("On", 230), col("Tidbit")});
        for (const Tidbit* x : list) {
            Cell on = x->subject.rfind("team:", 0) == 0 ? cell(team_name(w, x->subject.substr(5))) : player_cell(w, x->subject, true);
            t.rows.push_back({cell(x->tag, x->tag == "Regression" ? Tone::Warn : Tone::Accent), on, cell(x->text)});
        }
        p.blocks.push_back(t);
    };
    if (view == "Opponent") {
        const auto ng = s.next_game();
        if (ng.opponent.empty()) {
            p.blocks.push_back(text_block("", {span("No game ahead: the opponent report comes with the next game on the schedule.", Tone::Muted)}));
            return;
        }
        p.blocks.push_back(text_block(fmt("Opponent report: %s %s, week %d", ng.home ? "vs" : "at", team_name(w, ng.opponent).c_str(), ng.week), {}));
        if (w.analytics.on) {
            const int season = hub_default_season(w);
            const AnPercentiles P = hub_percentiles(w, season);
            const std::string key = "team:" + ng.opponent;
            const auto v = P.val.find(key);
            const auto pcs = P.pct.find(key);
            if (v != P.val.end() && pcs != P.pct.end()) {
                const auto& defs = an_metrics(w);
                const auto& pc = pcs->second;
                std::vector<std::size_t> idx;
                for (std::size_t i = 0; i < defs.size() && i < v->second.size() && i < pc.size(); ++i)
                    if (defs[i].team && !std::isnan(v->second[i]) && pc[i] >= 0) idx.push_back(i);
                std::stable_sort(idx.begin(), idx.end(), [&](std::size_t x, std::size_t y) { return std::abs(pc[x] - 50) > std::abs(pc[y] - 50); });
                if (idx.size() > 8) idx.resize(8);
                Block t = table_block(fmt("Their most striking numbers, %d (public: every club sees these)", season), {col("Metric"), col("Value", 110, true), col("Percentile", 190), col("Band", 120)});
                for (std::size_t i : idx) {
                    const MetricDef& m = defs[i];
                    Cell bar = cell(fmt("%.0f", pc[i]));
                    bar.bar = pc[i] / 100.0;
                    bar.barTone = m.better == "style" ? Tone::Muted : pc[i] >= 67 ? Tone::Good : pc[i] <= 33 ? Tone::Bad : Tone::Warn;
                    t.rows.push_back({cell(m.name), cell(an_format(m, v->second[i])), bar, cell(m.band, Tone::Muted)});
                }
                p.blocks.push_back(t);
            }
        }
        if (!director) {
            p.blocks.push_back(text_block("Tidbits", {span("No director: no tidbits.", Tone::Muted)}));
            return;
        }
        int week = 0;
        const auto list = hub_report(w, me, "opponent", ng.opponent, &week);
        if (list.empty()) p.blocks.push_back(text_block("Tidbits", {span("None yet: your director writes it after each week's games, on the next opponent.", Tone::Muted)}));
        else {
            p.blocks.push_back(text_block("Tidbits", {span(fmt("Written after week %d. Regression: a luck number he flags as likely to fall back.", week), Tone::Muted)}));
            tidbits("", list);
        }
    } else {
        int week = 0;
        const std::string title = "Practice report: Tendencies (your own team, as your director reads the numbers)";
        if (!director) p.blocks.push_back(text_block(title, {span("No director: no tendencies.", Tone::Muted)}));
        else {
            const auto list = hub_report(w, me, "practice", "", &week);
            if (list.empty()) p.blocks.push_back(text_block(title, {span("None yet: your director writes it after each week's games.", Tone::Muted)}));
            else {
                p.blocks.push_back(text_block(title, {span(fmt("Written after week %d.", week), Tone::Muted)}));
                tidbits("", list);
            }
        }
        // the practice notes (#25): the latest week's reads on your players, the notable first
        int latest = -1;
        for (const auto& n : w.teams.at(me).practiceNotes)
            if (n.season == w.year.season) latest = std::max(latest, n.week);
        std::vector<const PracticeNote*> notes;
        for (const auto& n : w.teams.at(me).practiceNotes) {
            const Player* pl = w.player(n.playerId);
            if (n.season == w.year.season && n.week == latest && pl && pl->teamId == me) notes.push_back(&n);
        }
        std::stable_sort(notes.begin(), notes.end(), [](const PracticeNote* x, const PracticeNote* y) { return x->notable > y->notable; });
        Block t = table_block(latest < 0 ? "Practice notes" : latest == 0 ? "Practice notes (camp)" : fmt("Practice notes, week %d", latest),
                              {col("Player", 260), col("Practice", 230), col("Note")});
        for (const PracticeNote* x : notes) t.rows.push_back({player_cell(w, x->playerId, true), cell(x->participation, Tone::Muted), cell(x->note, x->notable ? Tone::Accent : Tone::Plain)});
        t.empty = "No practice notes yet this season.";
        p.blocks.push_back(t);
    }
}

} // namespace

bool week_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Home" && p.screen == "Calendar") calendar(s, p, a);
    else if (p.section == "Home" && p.screen == "Recap") recap(s, p, a);
    else if (p.section == "Home" && p.screen == "Game plan") game_plan(s, p);
    else if (p.section == "Home" && p.screen == "Reports") reports(s, p, a);
    else if (p.section == "Team" && p.screen == "Depth chart") depth(s, p, a);
    else return false;
    return true;
}

bool week_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    if (f[0] == "plan") {
        msg = plan_act(s, f);
        return true;
    }
    if (f[0] == "advice") {
        s.set_advice_on(!s.advice_on());
        msg = s.advice_on() ? "Game-day advice on" : "Game-day advice off";
        return true;
    }
    if (f[0] == "depth" && f.size() >= 3) {
        if (f[1] == "move" && f.size() >= 5) {
            const Player* pl = nullptr;
            const auto& chart = s.w().teams.at(s.team()).depth.chart;
            if (auto pc = chart.find(f[2]); pc != chart.end())
                if (auto it = pc->second.find(f[3]); it != pc->second.end()) {
                    const std::size_t k = static_cast<std::size_t>(std::stoi(f[4]));
                    if (k < it->second.size()) pl = s.w().player(it->second[k]);
                }
            const std::string name = pl ? pl->name() : "";
            const std::string warn = bench_warning(s.w(), s.team(), f[2], f[3], pl ? pl->id : "");
            msg = s.move_depth(f[2], f[3], std::stoi(f[4]), 0);
            if (msg.empty()) msg = name + " starts at " + f[3] + bench_note(warn);
        } else if (f[1] == "clear" && f.size() >= 4) {
            msg = s.clear_depth(f[2], f[3]);
            if (msg.empty()) msg = f[3] + ": the staff's pick";
        } else if (f[1] == "set" && f.size() >= 6) { // package, slot, rank, player
            const int rank = std::stoi(f[4]);
            const std::string warn = rank == 0 ? bench_warning(s.w(), s.team(), f[2], f[3], f[5]) : "";
            msg = s.set_depth_at(f[2], f[3], rank, f[5]);
            const Player* pl = s.w().player(f[5]);
            if (msg.empty()) msg = (pl ? pl->name() : f[5]) + fmt(" is #%d at ", rank + 1) + f[3] + bench_note(warn);
        } else if (f[1] == "blank" && f.size() >= 5) {
            const std::string warn = std::stoi(f[4]) == 0 ? bench_warning(s.w(), s.team(), f[2], f[3], "") : "";
            msg = s.blank_depth(f[2], f[3], std::stoi(f[4]));
            if (msg.empty()) msg = f[3] + fmt(" #%d is open", std::stoi(f[4]) + 1) + bench_note(warn);
        } else if (f[1] == "delegate") {
            const bool hc = f[2] == "1";
            msg = s.delegate_depth(hc);
            if (msg.empty()) msg = hc ? "The head coach runs the chart: he fills the open spots and follows every move" : "The depth chart is yours";
        }
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
