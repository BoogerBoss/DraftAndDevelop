// M3 "Build the roster yourself" (roadmap 2026-12-12): the pages for every roster move of your own club.
// Transactions: Cap (four seasons, every contract, options and tags), Waivers, Practice squad, Undrafted.
// Scouting: Board (your director's board: tiers, pins, don't draft), Combine, College and Pro (scout jobs), Shortlists.
// Each area says who runs it: you (the default, your staff touch nothing) or your staff (handed over on the page).
// Every number a page shows of a player is your club's read (fog), never the truth.

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/cap_planner.h"
#include "footballmgmt/consensus.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/fa_pool.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/measurables.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/staff_career.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

// Who runs an area: one line and the switch.
void who_block(const GameSession& s, Page& p, const std::string& area, const std::string& what)
{
    const bool staff = s.roster_delegated(area);
    p.blocks.push_back(text_block("", {span(staff ? "Your staff run " + what + " for you." : "You run " + what + ": your staff make none of these moves.",
                                            staff ? Tone::Muted : Tone::Good)}));
    p.blocks.push_back(buttons_block({{staff ? "Take it back" : "Hand it to your staff", act({"roster", "delegate", area, staff ? "0" : "1"})}}));
}

std::string read_text(const World& w, const Player& pl) { return shown_overall_text(w, pl); }

// ---- Cap: four seasons, every contract, the options and the public tags

void cap_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    who_block(s, p, "contracts", "your contracts (tags, extensions, front-loads, dead-weight cuts, options)");
    const CapPlan& plan = cap_plan(w, me);
    Block cap = table_block("The cap, four seasons (your GM's read)", {col("Season", 80), col("Cap", 110, true), col("Committed", 110, true), col("Dead", 100, true),
                                                                       col("Rollover", 100, true), col("Room", 110, true)});
    for (const auto& y : plan.seasons) {
        if (y.season == 0) continue;
        cap.rows.push_back({cell(std::to_string(y.season)), cell(money(y.cap)), cell(money(y.committed)), cell(money(y.dead), y.dead > 0 ? Tone::Warn : Tone::Muted),
                            cell(money(y.rollover), Tone::Muted), cell(money(y.room), y.room < 0 ? Tone::Bad : Tone::Good, true)});
    }
    p.blocks.push_back(cap);
    p.blocks.push_back(buttons_block({{"Why? cap space", "go:Why/Cap space"}})); // M7

    const int sNow = cap_season(w);
    struct Row { const Player* pl; const Contract* c; Money hit; };
    std::vector<Row> rows;
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == me)
            if (const Player* pl = w.player(id)) rows.push_back({pl, &c, cap_hit(w, c, sNow)});
    std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.hit > b.hit; });
    Block t = table_block(fmt("Every contract (%zu)", rows.size()), {col("Player"), col("Kind", 100), col("Through", 70, true), col(std::to_string(sNow), 100, true),
                                                                     col(std::to_string(sNow + 1), 100, true), col("Option", 230), col("Tag", 300)});
    for (const auto& r : rows) {
        const Contract& c = *r.c;
        Cell opt = cell("", Tone::Muted);
        if (c.fifthYearOption && !c.optionDecided && sNow - c.first_season() == 3) {
            opt = cell("fifth year: " + money(fifth_year_option_amount(w, r.pl->id)));
            opt.buttons = {{"exercise", act({"roster", "fifth", r.pl->id, "1"})}, {"decline", act({"roster", "fifth", r.pl->id, "0"})}};
        } else if (c.teamOptionSeason == sNow + 1 && !c.fifthYearOption) {
            opt = cell(fmt("team option %d", sNow + 1));
            opt.buttons = {{"exercise", act({"roster", "teamopt", r.pl->id, "1"})}, {"decline", act({"roster", "teamopt", r.pl->id, "0"})}};
        }
        Cell tag = cell(tag_of(w, r.pl->id).empty() ? "-" : tag_of(w, r.pl->id), tag_of(w, r.pl->id).empty() ? Tone::Muted : Tone::Accent);
        if (c.kind != "practice_squad")
            for (const auto& d : w.depthData.tags) tag.buttons.push_back({d.label, act({"roster", "tag", r.pl->id, tag_of(w, r.pl->id) == d.id ? "" : d.id}), tag_of(w, r.pl->id) == d.id});
        Cell nm = player_cell(w, r.pl->id, true);
        nm.buttons.push_back({"deal", "go:Transactions/Contract?player=" + r.pl->id});
        t.rows.push_back({nm, cell(c.kind, Tone::Muted), cell(std::to_string(c.last_real_season())), cell(money(r.hit)), cell(money(cap_hit(w, c, sNow + 1)), Tone::Muted), opt, tag});
    }
    p.blocks.push_back(t);
    who_block(s, p, "tags", "your public player tags");
}

// ---- Waivers

void waivers_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    who_block(s, p, "waivers", "your waiver claims");
    const auto order = waiver_order(w);
    const auto at = std::find(order.begin(), order.end(), me);
    p.blocks.push_back(text_block("", {span(fmt("Claims are decided by the waiver order: you are %d of %zu.", at == order.end() ? 0 : static_cast<int>(at - order.begin()) + 1, order.size()),
                                            Tone::Muted)}));
    Block t = table_block("On waivers", {col("Player"), col("Age", 46, true), col("Your read", 90), col("Waived by", 120), col("Clears", 110), col("", 140)});
    for (const auto& pl : w.st.players) {
        if (pl.status != Status::Waivers) continue;
        const PlayerFile& f = w.files.at(pl.id);
        const auto wi = w.waiverInterest.find(pl.id);
        const bool mine = wi != w.waiverInterest.end() && wi->second.count(me);
        Cell b;
        if (f.waivedBy != me) b.buttons = {{mine ? "Claimed: withdraw" : "Claim", act({"roster", "claim", pl.id, mine ? "0" : "1"}), mine}};
        t.rows.push_back({player_cell(w, pl.id, true), cell(std::to_string(pl.age)), cell(read_text(w, pl)), cell(team_name(w, f.waivedBy), Tone::Muted),
                          cell(date_label(f.waiverDay + 1), Tone::Muted), b});
    }
    t.empty = "Nobody is on waivers.";
    p.blocks.push_back(t);
}

// ---- Practice squad

void practice_squad_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    who_block(s, p, "practice_squad", "your practice squad");
    // hurt players on your 53: the reserve lists are yours (the cut-down's included)
    {
        Block h = table_block("Hurt on your 53: reserve lists", {col("Player"), col("Out (doctor)", 100, true), col("", 360)});
        for (const Player* pl : w.on_team(me, Status::Roster)) {
            const PlayerFile& f = w.files.at(pl->id);
            if (f.injuryGames <= 0) continue;
            Cell b;
            b.buttons = {{"Injured reserve", act({"roster", "reserve", pl->id, "ir", "0"})}, {"IR, to return", act({"roster", "reserve", pl->id, "ir", "1"})},
                         {"PUP", act({"roster", "reserve", pl->id, "pup", "0"})}};
            h.rows.push_back({player_cell(w, pl->id, true), cell(fmt("%.0f games", doctor_expected(f))), b});
        }
        h.empty = "Nobody on your 53 is hurt.";
        p.blocks.push_back(h);
    }
    const auto ps = w.on_team(me, Status::PracticeSquad);
    const int size = w.rules.roster.practiceSquadSize + w.rules.roster.practiceSquadInternationalSlot;
    Block t = table_block(fmt("Your practice squad (%zu of %d)", ps.size(), size), {col("Player"), col("Age", 46, true), col("Your read", 90), col("", 420)});
    for (const Player* pl : ps) {
        Cell b;
        b.buttons = {{"Promote to the 53", act({"roster", "promote", pl->id})}, {"Protect this week", act({"roster", "protect", pl->id, "1"})},
                     {"Unprotect", act({"roster", "protect", pl->id, "0"})}, {"Release", act({"roster", "release", pl->id})}};
        t.rows.push_back({player_cell(w, pl->id, true), cell(std::to_string(pl->age)), cell(read_text(w, *pl)), b});
    }
    t.empty = "Nobody on your practice squad.";
    p.blocks.push_back(t);
    // free agents who could join it: young players first, by your read
    std::vector<const Player*> fa;
    for (const auto& pl : w.st.players)
        if (pl.status == Status::FreeAgent && pl.yearsPro <= 3) fa.push_back(&pl);
    std::stable_sort(fa.begin(), fa.end(), [&](const Player* a, const Player* b) { return shown_overall(w, *a) > shown_overall(w, *b); });
    Block f = table_block("Free agents who could sign to it (best by your read)", {col("Player"), col("Age", 46, true), col("Pro", 46, true), col("Your read", 90), col("", 160)});
    for (std::size_t i = 0; i < fa.size() && i < 40; ++i) {
        Cell b;
        b.buttons = {{"Sign to the squad", act({"roster", "pssign", fa[i]->id}), false, static_cast<int>(ps.size()) < size}};
        f.rows.push_back({player_cell(w, fa[i]->id, true), cell(std::to_string(fa[i]->age)), cell(std::to_string(fa[i]->yearsPro)), cell(read_text(w, *fa[i])), b});
    }
    f.empty = "No free agents.";
    p.blocks.push_back(f);
}

// ---- Undrafted: your bids in the scramble, then the class's leftovers

void undrafted_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    who_block(s, p, "udfa", "your undrafted signings");
    const Json& U = w.dir.cached("draft/udfa.json");
    const Money budget = static_cast<Money>(U.value("budgetShare", 0.00088) * static_cast<double>(league_cap(w, cap_season(w))));
    std::vector<const Player*> left, signable;
    for (const auto& pl : w.st.players) {
        if (pl.status == Status::DraftProspect && pl.classYear <= w.year.season) left.push_back(&pl);
        if (pl.status == Status::FreeAgent && pl.yearsPro == 0 && pl.classYear == w.year.season) signable.push_back(&pl);
    }
    auto by_read = [&](const Player* a, const Player* b) { return shown_overall(w, *a) > shown_overall(w, *b); };
    std::stable_sort(left.begin(), left.end(), by_read);
    std::stable_sort(signable.begin(), signable.end(), by_read);
    Money bid = 0;
    for (const auto& [id, b] : w.userUdfaBids) bid += b;
    p.blocks.push_back(text_block("", {span(fmt("The scramble is on %s, the day after the draft: every club bids signing bonuses from a budget of %s; each player picks "
                                                "the money, then the chance to play, then the club. Your bids: %s.",
                                                date_label(w.year.day_of("udfa")).c_str(), money(budget).c_str(), money(bid).c_str()),
                                            Tone::Muted)}));
    if (!left.empty()) {
        const Money minBid = U.value("minBid", 0);
        Block t = table_block("Undrafted prospects (bid before the scramble)", {col("Player"), col("Age", 46, true), col("Your read", 90), col("Your bid", 100, true), col("", 360)});
        for (std::size_t i = 0; i < left.size() && i < 60; ++i) {
            const Player* pl = left[i];
            const auto it = w.userUdfaBids.find(pl->id);
            const Money mine = it == w.userUdfaBids.end() ? 0 : it->second;
            Cell b;
            for (Money m : {std::max<Money>(minBid, 5000), Money{25000}, Money{75000}, Money{150000}})
                b.buttons.push_back({money(m), act({"roster", "udfabid", pl->id, std::to_string(m)}), mine == m});
            if (mine > 0) b.buttons.push_back({"withdraw", act({"roster", "udfabid", pl->id, "0"})});
            t.rows.push_back({player_cell(w, pl->id, true), cell(std::to_string(pl->age)), cell(read_text(w, *pl)), cell(mine ? money(mine) : "-", mine ? Tone::Accent : Tone::Muted), b});
        }
        p.blocks.push_back(t);
    }
    Block f = table_block("Undrafted free agents of this class (sign on a rookie minimum)", {col("Player"), col("Age", 46, true), col("Your read", 90), col("", 120)});
    for (std::size_t i = 0; i < signable.size() && i < 60; ++i) {
        Cell b;
        b.buttons = {{"Sign", act({"roster", "udfasign", signable[i]->id})}};
        f.rows.push_back({player_cell(w, signable[i]->id, true), cell(std::to_string(signable[i]->age)), cell(read_text(w, *signable[i])), b});
    }
    f.empty = left.empty() ? "None of this class is unsigned." : "The scramble hasn't run yet.";
    p.blocks.push_back(f);
}

// ---- Scouting: the board

void board_page(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    p.blocks.push_back(text_block("", {span("Your director's board. Tiers are his round grades (1-7), 8 priority free agent, 9 don't draft. Your marks steer every "
                                            "pick your staff would make, and the board you draft from.",
                                            Tone::Muted)}));
    const auto rows = director_rows(w, me);
    const int shown = std::max(50, arg_int(a, "more", 120));
    Block t = table_block(fmt("Board (%zu)", rows.size()), {col("#", 46, true), col("Player"), col("Tier", 60, true), col("Public", 70, true), col("Versus", 70, true),
                                                            col("Need", 60, true), col("", 420)});
    for (std::size_t i = 0; i < rows.size() && static_cast<int>(i) < shown; ++i) {
        const DirectorRow& r = rows[i];
        Cell b;
        b.buttons = {{"tier -", act({"board", "tier", r.playerId, std::to_string(std::max(1, r.tier - 1))})},
                     {"tier +", act({"board", "tier", r.playerId, std::to_string(std::min(9, r.tier + 1))})},
                     {r.pinned ? "pinned" : "pin", act({"board", "pin", r.playerId, r.pinned ? "0" : "1"}), r.pinned},
                     {r.dontDraft ? "don't draft" : "drop", act({"board", "dont", r.playerId, r.dontDraft ? "0" : "1"}), r.dontDraft}};
        Cell nm = player_cell(w, r.playerId, true, r.split ? "scouts split" : "");
        t.rows.push_back({cell(std::to_string(r.rank)), nm, cell(r.tier == 8 ? "PFA" : r.tier == 9 ? "no" : std::to_string(r.tier)),
                          cell(r.consensus ? std::to_string(r.consensus) : "-", Tone::Muted), cell(r.versus ? fmt("%+d", r.versus) : "-", r.versus > 0 ? Tone::Good : Tone::Muted),
                          cell(fmt("%.1f", r.need), Tone::Muted), b});
    }
    t.empty = "No class on the board.";
    p.blocks.push_back(t);
    if (static_cast<int>(rows.size()) > shown) p.blocks.push_back(buttons_block({{"Show more", fmt("arg:more=%d", shown + 120)}}));
}

// ---- Scouting: the combine (the workout readings every club sees)

void combine_page(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const std::string g = arg(a, "group");
    std::vector<std::string> groups = {""};
    for (const auto& x : w.pd.groupOrder) groups.push_back(x);
    Block pills = buttons_block({}, "Group");
    for (const auto& x : groups) pills.buttons.push_back({x.empty() ? "All" : x, "arg:group=" + x, x == g});
    p.blocks.push_back(pills);
    std::vector<const Player*> cls;
    for (const auto& pl : w.st.players)
        if (pl.status == Status::DraftProspect && pl.classYear <= w.year.season + 1 && (g.empty() || pl.group == g)) cls.push_back(&pl);
    std::stable_sort(cls.begin(), cls.end(), [&](const Player* x, const Player* y) { return shown_overall(w, *x) > shown_overall(w, *y); });
    Block t = table_block(fmt("The class (%zu): workout readings", cls.size()), {col("Player"), col("Ht", 60), col("Wt", 56, true), col("40", 60, true), col("Bench", 60, true),
                                                                                col("Vert", 60, true), col("Broad", 60, true), col("Cone", 60, true), col("Shuttle", 66, true)});
    auto num = [](double v, const char* f) { return v > 0 ? fmt(f, v) : std::string("-"); };
    for (std::size_t i = 0; i < cls.size() && i < 150; ++i) {
        const Measurables m = measurables(w, *cls[i], me);
        t.rows.push_back({player_cell(w, cls[i]->id, true), cell(height_text(m.heightIn)), cell(num(m.weightLb, "%.0f")), cell(num(m.forty, "%.2f")),
                          cell(m.bench > 0 ? std::to_string(m.bench) : "-"), cell(num(m.vertical, "%.1f")), cell(num(m.broad, "%.0f")), cell(num(m.cone, "%.2f")),
                          cell(num(m.shuttle, "%.2f"))});
    }
    t.empty = "No class yet.";
    p.blocks.push_back(t);
}

// ---- Scouting: college and pro jobs

void scouting_jobs_page(const GameSession& s, Page& p, const PageArgs& a, bool prospects)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const TeamFile& tf = w.teams.at(me);
    const bool autoOn = tf.scoutPlan.tiers.empty() ? true : tf.scoutPlan.on;
    p.blocks.push_back(text_block("", {span(autoOn ? "Auto-assign is on: your director fills your scouts' open time from his standing plan, after the jobs you make."
                                                   : "Auto-assign is off: your scouts work only the jobs you make.",
                                            Tone::Muted)}));
    p.blocks.push_back(buttons_block({{autoOn ? "Turn Auto-assign off" : "Turn Auto-assign on", act({"scout", "auto", autoOn ? "0" : "1"})}}));
    Block sc = table_block(prospects ? "College scouts" : "Pro scouts", {col("Scout"), col("Role", 160), col("Queue", 80, true), col("A week", 80, true)});
    for (const Staff* st : team_scouts(w, me, prospects)) {
        int q = 0;
        if (auto it = tf.scoutQueue.find(st->id); it != tf.scoutQueue.end()) q = static_cast<int>(it->second.size());
        sc.rows.push_back({cell(st->name()), cell(st->role, Tone::Muted), cell(std::to_string(q)), cell(std::to_string(scout_capacity(w, *st)))});
    }
    sc.empty = "No scouts funded.";
    p.blocks.push_back(sc);
    // new jobs
    Block mk = buttons_block({}, "New job");
    if (prospects) {
        mk.buttons = {{"Top 50 of the public board", act({"scout", "part", "1", "50"})}, {"Ranks 51-120", act({"scout", "part", "51", "120"})},
                      {"Ranks 121-250", act({"scout", "part", "121", "250"})}, {"Hidden gems", act({"scout", "gems"})}};
    } else {
        std::vector<std::string> others;
        for (const auto& t : w.L.teams)
            if (t.id != me) others.push_back(t.id);
        const int n = static_cast<int>(others.size());
        const int k = n ? ((arg_int(a, "team") % n) + n) % n : 0;
        if (n) {
            mk.buttons = {{"<", fmt("arg:team=%d", k - 1)}, {"Scout " + team_name(w, others[static_cast<std::size_t>(k)]) + "'s roster", act({"scout", "roster", others[static_cast<std::size_t>(k)]})},
                          {">", fmt("arg:team=%d", k + 1)}};
            for (const auto& g : w.pd.groupOrder) mk.buttons.push_back({"Search: " + g, act({"scout", "search", g})});
        }
    }
    p.blocks.push_back(mk);
    Block jobs = table_block("Jobs", {col("Job"), col("Scout", 180), col("Done", 90, true), col("", 90)});
    for (auto it = tf.scoutJobs.rbegin(); it != tf.scoutJobs.rend(); ++it) {
        const ScoutJob& j = *it;
        if (j.prospects != prospects) continue;
        const Staff* st = j.scoutId.empty() ? nullptr : find_staff(w, j.scoutId);
        jobs.rows.push_back({cell(j.label.empty() ? j.type : j.label, j.automatic ? Tone::Muted : Tone::Plain), cell(st ? st->name() : "auto", Tone::Muted),
                             cell(fmt("%d / %d", j.done, j.total)), cell(j.finished ? "done" : j.automatic ? "director" : "yours", j.finished ? Tone::Good : Tone::Muted)});
        if (jobs.rows.size() >= 40) break;
    }
    jobs.empty = "No jobs yet.";
    p.blocks.push_back(jobs);
    Block rep = table_block("This week's report", {col("Player"), col("Job", 200), col("Found", 260)});
    for (const auto& l : tf.scoutReport) {
        const Player* pl = w.player(l.playerId);
        if (!pl || (pl->status == Status::DraftProspect) != prospects) continue;
        std::string found;
        for (const auto& u : l.unlocked) found += (found.empty() ? "" : "; ") + u;
        rep.rows.push_back({player_cell(w, l.playerId, true), cell(l.jobLabel, Tone::Muted), cell(found.empty() ? "-" : found, found.empty() ? Tone::Muted : Tone::Plain)});
        if (rep.rows.size() >= 40) break;
    }
    rep.empty = "Nothing this week.";
    p.blocks.push_back(rep);
}

// ---- Scouting: shortlists

void shortlists_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    p.blocks.push_back(buttons_block({{"New list", act({"list", "new", fmt("List %d", static_cast<int>(w.shortlists.size()) + 1)})}}));
    bool any = false;
    for (const auto& l : w.shortlists) {
        if (l.team != me) continue;
        any = true;
        const bool mine = l.managedBy != "staff";
        Block t = table_block(l.name + (mine ? "  (managed by you)" : "  (managed by your staff)"), {col("Player"), col("Status", 110), col("Your read", 90), col("", 220)});
        for (const auto& e : l.entries) {
            const Player* pl = w.player(e.playerId);
            if (!pl) continue;
            Cell b;
            b.buttons = {{e.pinned ? "unpin" : "pin", act({"list", e.pinned ? "unpin" : "pin", std::to_string(l.id), pl->id}), e.pinned},
                         {"remove", act({"list", "remove", std::to_string(l.id), pl->id})}};
            t.rows.push_back({player_cell(w, pl->id, true), cell(pl->teamId.empty() ? "free" : team_name(w, pl->teamId), Tone::Muted), cell(read_text(w, *pl)), b});
        }
        t.empty = "Empty.";
        p.blocks.push_back(t);
        p.blocks.push_back(buttons_block({{mine ? "Hand to your staff" : "Manage it yourself", act({"list", "managed", std::to_string(l.id), mine ? "staff" : "me"})}}));
    }
    if (!any) p.blocks.push_back(text_block("", {span("No lists yet. Add players from the Waivers, Practice squad, Undrafted and Pro pages, or make a list.", Tone::Muted)}));
}

} // namespace

bool roster_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Transactions") {
        if (p.screen == "Cap") cap_page(s, p);
        else if (p.screen == "Waivers") waivers_page(s, p);
        else if (p.screen == "Practice squad") practice_squad_page(s, p);
        else if (p.screen == "Undrafted") undrafted_page(s, p);
        else return false;
        return true;
    }
    if (p.section == "Scouting") {
        if (p.screen == "Board") board_page(s, p, a);
        else if (p.screen == "Combine") combine_page(s, p, a);
        else if (p.screen == "College") scouting_jobs_page(s, p, a, true);
        else if (p.screen == "Pro") scouting_jobs_page(s, p, a, false);
        else if (p.screen == "Shortlists") shortlists_page(s, p);
        else return false;
        return true;
    }
    return false;
}

bool roster_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    const World& w = s.w();
    auto name = [&](const std::string& id) {
        const Player* pl = w.player(id);
        return pl ? pl->name() : id;
    };
    auto done = [&](const std::string& err, const std::string& ok) { msg = err.empty() ? ok : err; };
    if (f[0] == "roster" && f.size() >= 2) {
        const std::string& k = f[1];
        if (k == "delegate" && f.size() >= 4) done(s.delegate_roster(f[2], f[3] == "1"), f[3] == "1" ? "Handed to your staff" : "Yours again: your staff make none of these moves");
        else if (k == "fifth" && f.size() >= 4) done(s.fifth_year_option(f[2], f[3] == "1"), name(f[2]) + ": fifth-year option " + (f[3] == "1" ? "exercised" : "declined"));
        else if (k == "teamopt" && f.size() >= 4) done(s.team_option(f[2], f[3] == "1"), name(f[2]) + ": team option " + (f[3] == "1" ? "exercised" : "declined"));
        else if (k == "tag" && f.size() >= 3) done(s.set_player_tag(f[2], f.size() >= 4 ? f[3] : ""), name(f[2]) + ": tag set");
        else if (k == "claim" && f.size() >= 4) done(s.claim_waiver(f[2], f[3] == "1"), f[3] == "1" ? "Claim in for " + name(f[2]) + " (decided by the waiver order)" : "Claim withdrawn");
        else if (k == "promote" && f.size() >= 3) done(s.ps_promote(f[2]), name(f[2]) + " promoted to the 53");
        else if (k == "protect" && f.size() >= 4) done(s.ps_protect(f[2], std::stoi(f[3])), name(f[2]) + (f[3] == "0" ? " unprotected" : " protected this week"));
        else if (k == "release" && f.size() >= 3) done(s.release(f[2]), name(f[2]) + " released");
        else if (k == "reserve" && f.size() >= 5) done(s.reserve(f[2], f[3], f[4] == "1"), name(f[2]) + " placed on reserve");
        else if (k == "pssign" && f.size() >= 3) done(s.ps_sign(f[2]), name(f[2]) + " signed to the practice squad");
        else if (k == "udfabid" && f.size() >= 4) done(s.udfa_bid(f[2], std::stoll(f[3])), f[3] == "0" ? "Bid withdrawn" : "Bid on " + name(f[2]) + ": " + money(std::stoll(f[3])));
        else if (k == "udfasign" && f.size() >= 3) done(s.udfa_sign(f[2]), name(f[2]) + " signed");
        else return false;
        return true;
    }
    if (f[0] == "board" && f.size() >= 4) {
        if (f[1] == "tier") done(s.board_tier(f[2], std::stoi(f[3])), name(f[2]) + ": tier " + f[3]);
        else if (f[1] == "pin") done(s.board_pin(f[2], f[3] == "1"), name(f[2]) + (f[3] == "1" ? " pinned" : " unpinned"));
        else if (f[1] == "dont") done(s.board_dont_draft(f[2], f[3] == "1"), name(f[2]) + (f[3] == "1" ? ": don't draft" : ": back on the board"));
        else return false;
        return true;
    }
    if (f[0] == "scout" && f.size() >= 2) {
        if (f[1] == "auto" && f.size() >= 3) { done(s.scout_auto(f[2] == "1"), f[2] == "1" ? "Auto-assign on" : "Auto-assign off"); return true; }
        ScoutJob j;
        if (f[1] == "part" && f.size() >= 4) { j.type = "draft_part"; j.rankFrom = std::stoi(f[2]); j.rankTo = std::stoi(f[3]); j.label = "Ranks " + f[2] + "-" + f[3]; }
        else if (f[1] == "gems") { j.type = "gems"; j.label = "Hidden gems"; }
        else if (f[1] == "roster" && f.size() >= 3) { j.type = "roster"; j.team = f[2]; j.prospects = false; j.label = team_name(w, f[2]) + "'s roster"; j.focus = "tape"; }
        else if (f[1] == "search" && f.size() >= 3) { j.type = "search"; j.prospects = false; j.filters = Json{{"group", f[2]}}; j.label = "Search: " + f[2]; j.focus = "tape"; }
        else return false;
        done(s.scout_job(j), "Job made: " + j.label);
        return true;
    }
    if (f[0] == "list" && f.size() >= 3) {
        if (f[1] == "new") done(s.shortlist_new(f[2]), "List made");
        else if (f[1] == "managed" && f.size() >= 4) done(s.shortlist_managed(std::stoi(f[2]), f[3]), f[3] == "me" ? "You manage the list" : "Your staff manage the list");
        else if (f.size() >= 4) done(s.shortlist_edit(f[1], std::stoi(f[2]), f[3]), name(f[3]) + ": " + f[1]);
        else return false;
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
