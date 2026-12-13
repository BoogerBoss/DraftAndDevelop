// The Team batch's pages (plan step 6, batch 2): Team's Roster and Injuries, Staff's Staff chart and Staff log.
// Moved from the UI prototype's screens (tools/proto: roster2, injuries, staff_chart, staff_log), the same content
// and wording. The roster's search box waits for a text field the controller can use (the group pills filter it).

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/knowledge.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/roster.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

// ---- Roster

void roster(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const auto all = w.on_team(me, Status::Roster);
    const int cs = cap_season(w);
    const std::string group = arg(a, "group");
    const std::string confirm = arg(a, "confirm");

    p.blocks.push_back(text_block("", {span("Roster", Tone::Plain, true),
                                       span(fmt("%zu of %d  ·  practice squad %d  ·  cap room %s", all.size(), roster_limit(w), w.count(me, Status::PracticeSquad),
                                                money(cap_room(w, me, cs)).c_str()),
                                            Tone::Muted)}));
    // the group pills, with counts
    std::map<std::string, int> count;
    for (const Player* pl : all) ++count[pl->group];
    std::vector<Button> pills{{fmt("All  %zu", all.size()), "arg:group=", group.empty()}};
    for (const auto& g : w.pd.groupOrder)
        if (count.count(g)) pills.push_back({fmt("%s  %d", g.c_str(), count[g]), "arg:group=" + (group == g ? std::string() : g), group == g});
    p.blocks.push_back(buttons_block(pills));

    // the numbers strip
    int hurt = 0, expiring = 0;
    double age = 0, ovr = 0;
    for (const Player* pl : all) {
        hurt += w.files.at(pl->id).injuryGames > 0;
        age += pl->age;
        ovr += pl->overall;
        const auto c = w.contracts.find(pl->id);
        expiring += c != w.contracts.end() && c->second.last_real_season() <= w.year.season;
    }
    const double n = static_cast<double>(std::max<std::size_t>(1, all.size()));
    Block k;
    k.kind = Block::Kind::Kpis;
    k.kpis = {{"Players", fmt("%zu", all.size()), fmt("of %d", roster_limit(w)), Tone::Plain},
              {"Average age", fmt("%.1f", age / n), "years", Tone::Plain},
              {"Average overall", fmt("%.0f", ovr / n), "the 53", Tone::Plain},
              {"Injured", fmt("%d", hurt), "out now", hurt ? Tone::Warn : Tone::Good},
              {"Contracts ending", fmt("%d", expiring), fmt("after %d", w.year.season), expiring ? Tone::Warn : Tone::Plain}};
    p.blocks.push_back(k);

    // the players: filtered, grouped, best first in each group
    std::vector<const Player*> players;
    for (const Player* pl : all)
        if (group.empty() || pl->group == group) players.push_back(pl);
    const auto& order = w.pd.groupOrder;
    std::stable_sort(players.begin(), players.end(), [&](const Player* x, const Player* y) {
        const auto ix = std::find(order.begin(), order.end(), x->group) - order.begin(), iy = std::find(order.begin(), order.end(), y->group) - order.begin();
        return ix != iy ? ix < iy : x->overall > y->overall;
    });
    const int season = hub_default_season(w);
    const AnPercentiles P = hub_percentiles(w, season);
    const std::vector<Column> cols = {col("Player"), col("Age", 50, true), col("Overall", 70), col("Potential", 80), col("Health", 170), col("Morale", 140),
                                      col("Contract", 140), col(fmt("WAR %d", season), 170), col("", 250)};
    std::string cur;
    Block t;
    for (const Player* pl : players) {
        if (pl->group != cur) { // each group its own panel, its count in the title
            if (!cur.empty()) p.blocks.push_back(t);
            cur = pl->group;
            t = table_block(fmt("%s   %d", cur.c_str(), count[cur]), cols);
        }
        Cell name;
        name.group = pl->position.size() <= 3 ? pl->position : pl->group;
        name.lines = {{pl->name(), Tone::Plain, true}, {pl->archetype, Tone::Muted}};
        name.action = "go:People/Person?id=" + pl->id;
        // #25 (Rob 2026-12-12): your own players by their season bands, never the truth
        const std::string ovText = shown_overall_text(w, *pl);
        Cell ov;
        if (ovText.find('-') == std::string::npos) ov.rating = shown_overall(w, *pl); // exact: the rating chip
        else ov = cell(ovText);
        Cell pot = cell(shown_potential_text(w, *pl), Tone::Muted);
        const PlayerFile& f = w.files.at(pl->id);
        Cell health = f.injuryGames > 0 ? cell(fmt("Out %.0f-%.0f games", f.injuryLo, f.injuryHi), Tone::Bad)
                      : f.playingThrough ? cell("Playing hurt", Tone::Warn)
                                         : cell("Healthy", Tone::Good);
        health.bar = f.wear;
        health.barTone = f.wear > 0.6 ? Tone::Warn : Tone::Accent;
        const double m = mood_score(w, pl->id);
        Cell mood = cell(morale_level(w, pl->id).value("label", std::string("?")), m >= 5 ? Tone::Good : m >= -3 ? Tone::Accent : m >= -8 ? Tone::Warn : Tone::Bad);
        Cell con;
        if (const auto c = w.contracts.find(pl->id); c != w.contracts.end()) {
            const int end = c->second.last_real_season();
            con.lines = {{money(c->second.apy()), Tone::Plain, true}, {fmt(end <= w.year.season ? "ends after %d" : "through %d", end), end <= w.year.season ? Tone::Warn : Tone::Muted}};
        }
        Cell war;
        double v = 0;
        float pct = -1;
        if (hub_stat_value(w, P, season, pl->id, "m:war", v, pct) && pct >= 0) {
            war = cell(fmt("%.0f", pct));
            war.bar = pct / 100.0;
            war.barTone = pct >= 67 ? Tone::Good : pct <= 33 ? Tone::Bad : Tone::Warn;
        } else {
            war = cell("small sample", Tone::Muted);
        }
        Cell acts;
        if (confirm == pl->id) {
            Button rel{"Release", act({"release", pl->id})};
            rel.primary = true;
            acts.buttons = {rel, {"Keep", "arg:confirm="}};
        } else {
            acts.buttons = {{"Contract...", "go:Transactions/Contract?player=" + pl->id}, {"Release...", "arg:confirm=" + pl->id}};
        }
        t.rows.push_back({name, cell(std::to_string(pl->age)), ov, pot, health, mood, con, war, acts});
    }
    if (!cur.empty()) p.blocks.push_back(t);
    // X / Y: the group pills back and forth
    std::vector<std::string> groups{""};
    for (const auto& g : order)
        if (count.count(g)) groups.push_back(g);
    int at = 0;
    for (std::size_t i = 0; i < groups.size(); ++i)
        if (groups[i] == group) at = static_cast<int>(i);
    const int ng = static_cast<int>(groups.size());
    p.face = {{"Previous group", "arg:group=" + groups[static_cast<std::size_t>((at + ng - 1) % ng)]}, {"Next group", "arg:group=" + groups[static_cast<std::size_t>((at + 1) % ng)]}};
}

// ---- Injuries

void injuries(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const bool reserve = arg(a, "reserve") == "1";
    p.blocks.push_back(buttons_block({{"Include reserve lists", reserve ? "arg:reserve=0" : "arg:reserve=1", reserve}}));
    std::vector<const Player*> list;
    for (const Player* pl : w.on_team(me, Status::Roster))
        if (w.files.at(pl->id).injuryGames > 0 || w.files.at(pl->id).playingThrough) list.push_back(pl);
    if (reserve)
        for (const Player* pl : w.on_team(me, Status::Reserve)) list.push_back(pl);
    Block t = table_block("Injuries", {col("Name", 300), col("Pos", 60), col("Injury", 150), col("Type", 150), col("Tier", 110), col("Expected out", 140), col("List", 110), col("Note")});
    for (const Player* pl : list) {
        const PlayerFile& f = w.files.at(pl->id);
        t.rows.push_back({player_cell(w, pl->id), cell(pl->position), cell(f.injuryPart), cell(f.injuryType), cell(f.injuryTier),
                          f.injuryGames > 0 ? cell(fmt("%.0f-%.0f games", f.injuryLo, f.injuryHi)) : cell(""),
                          cell(pl->status == Status::Reserve ? to_string(f.reserve) : "Active", pl->status == Status::Reserve ? Tone::Warn : Tone::Plain),
                          cell(f.playingThrough ? "playing through it" : f.reinjuryUntil > w.today ? "re-injury window" : "", Tone::Muted)});
    }
    t.empty = "Nobody hurt.";
    p.blocks.push_back(t);
    p.face = {{reserve ? "Hide reserve lists" : "Include reserve lists", reserve ? "arg:reserve=0" : "arg:reserve=1"}};
}

// ---- Staff chart, Staff log

void staff_chart(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    p.blocks.push_back(text_block("", {span("Staff are AI-run for now (hiring, duties and practice are delegated).", Tone::Muted)}));
    Block t = table_block("Your staff", {col("Name"), col("Role", 260), col("Age", 60, true), col("Fit for role", 160)});
    for (const auto& st : w.st.staff) {
        if (st.teamId != me) continue;
        auto it = st.roleFit.find(st.role);
        const double fit = it == st.roleFit.end() ? 0.0 : it->second;
        Cell f = cell(fmt("%.1f", fit));
        f.bar = fit / 20.0;
        f.barTone = fit >= 14 ? Tone::Good : fit >= 9 ? Tone::Accent : Tone::Warn;
        t.rows.push_back({cell(st.first + " " + st.last, Tone::Plain, true), cell(st.role, Tone::Muted), cell(std::to_string(st.age)), f});
    }
    p.blocks.push_back(t);
    Block d = table_block("Who handles what", {col("Duty", 320), col("Holders")});
    for (const auto& [duty, holders] : w.teams.at(me).duties) {
        std::string h;
        for (const auto& id : holders)
            for (const auto& st : w.st.staff)
                if (st.id == id) h += (h.empty() ? "" : ", ") + st.first + " " + st.last;
        d.rows.push_back({cell(duty), h.empty() ? cell("you", Tone::Warn) : cell(h)});
    }
    p.blocks.push_back(d);
}

void staff_log(const GameSession& s, Page& p, const PageArgs& a)
{
    const auto& log = s.staff_log();
    const std::size_t shown = static_cast<std::size_t>(std::max(100, arg_int(a, "more", 100)));
    p.blocks.push_back(text_block("", {span("Everything your staff decided for you (newest first).", Tone::Muted)}));
    Block t = table_block("Staff log", {col("Date", 130), col("What")});
    for (std::size_t i = 0; i < log.size() && i < shown; ++i) {
        const StaffNote& n = log[log.size() - 1 - i];
        t.rows.push_back({cell(date_label(n.day), Tone::Muted), cell(n.text)});
    }
    t.empty = "Nothing yet.";
    p.blocks.push_back(t);
    if (log.size() > shown) {
        p.blocks.push_back(buttons_block({{fmt("Show %zu more (of %zu)", std::min<std::size_t>(100, log.size() - shown), log.size()), fmt("arg:more=%zu", shown + 100)}}));
        p.face = {{"Show more", fmt("arg:more=%zu", shown + 100)}};
    }
}

} // namespace

bool team_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Team" && p.screen == "Roster") roster(s, p, a);
    else if (p.section == "Team" && p.screen == "Injuries") injuries(s, p, a);
    else if (p.section == "Staff" && p.screen == "Staff chart") staff_chart(s, p);
    else if (p.section == "Staff" && p.screen == "Staff log") staff_log(s, p, a);
    else return false;
    return true;
}

bool team_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    if (f[0] == "release" && f.size() >= 2) {
        const Player* pl = s.w().player(f[1]);
        const std::string name = pl ? pl->name() : f[1];
        msg = s.release(f[1]);
        if (msg.empty()) msg = "Released " + name;
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
