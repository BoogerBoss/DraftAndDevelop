// The pages for the management features built after the prototype's screens (the UI port, Rob 2026-12-09): Team's
// Game-day 48 (the check-in), Home's Career (your seat: openings, interviews, offers, approaches), the person page
// (#71, with #184's body and drills) and a player's Contract options (#40 A2: extension, rework, restructure). The
// prototype draws these same pages (tools/proto), so the spec and Unreal show one thing.

#include <algorithm>
#include <cctype>
#include <cmath>
#include <map>
#include <set>
#include <sstream>

#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/progression.h"
#include "pages_common.h"
#include "pages_stats.h"

namespace fmgmt::ui::pg {

namespace {

std::vector<std::string> split_ids(const std::string& s)
{
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == ',') {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}

std::string join_ids(const std::vector<std::string>& v)
{
    std::string s;
    for (const auto& x : v) s += (s.empty() ? "" : ",") + x;
    return s;
}

Tone designation_tone(const std::string& d)
{
    return d == "Out" ? Tone::Bad : d == "Doubtful" ? Tone::Warn : d == "Questionable" ? Tone::Accent : Tone::Muted;
}

// ---- Game-day 48 (the check-in, Rob 2026-12-08)

void game_day_48(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    if (me.empty() || !w.teams.count(me)) return;
    const TeamFile& tf = w.teams.at(me);
    const auto& R = w.rules.roster;
    const bool setToday = tf.activesDay == w.today;
    const bool open = s.in_seat() && tf.activesOwned && w.morningDay == w.today && (s.actives_due() || setToday);

    // whose 48
    Block own = text_block("", {});
    if (!s.in_seat())
        own.text.push_back(span("You're out of work: the club's head coach sets its 48.", Tone::Muted));
    else if (!tf.activesOwned)
        own.text.push_back(span("The head coach sets your 48 every game day. Take them back to set them yourself at each game-day check-in.", Tone::Muted));
    else if (!open)
        own.text.push_back(span("You set your 48 at the game-day check-in, on the morning of each regular-season game, once the doctor's report is in. "
                                "Continue stops there until they're set.",
                                Tone::Muted));
    else if (setToday)
        own.text.push_back(span(fmt("Your 48 are set for today's game (%zu active). You can still change them before kickoff.", tf.actives.size()), Tone::Good, true));
    else
        own.text.push_back(span("Game-day check-in: the doctor's report is in. Set your 48 for today's game, or take the staff's.", Tone::Warn, true));
    p.blocks.push_back(own);
    if (s.in_seat()) {
        std::vector<Button> b;
        if (tf.activesOwned) b.push_back({"Hand the 48 to the head coach", act({"actives", "delegate", "1"})});
        else b.push_back({"Set the 48 yourself", act({"actives", "delegate", "0"})});
        p.blocks.push_back(buttons_block(b));
    }

    // the doctor's report: this week's lines for your players
    const InjuryReportWeek* rep = nullptr;
    if (!tf.injuryReports.empty() && tf.injuryReports.back().season == w.year.season) rep = &tf.injuryReports.back();
    std::map<std::string, std::string> desig;
    Block dr = table_block(rep ? fmt("The doctor's report: week %d", rep->week) : "The doctor's report",
                           {col("Player"), col("Injury", 150), col("Wed", 70), col("Thu", 70), col("Fri", 70), col("Game status", 130), col("Note")}, 0);
    if (rep)
        for (const auto& l : rep->lines) {
            desig[l.playerId] = l.designation;
            Cell st = cell(l.designation.empty() ? "-" : l.designation, designation_tone(l.designation), true);
            std::string inj = l.type.empty() ? l.bodyPart : l.type;
            std::replace(inj.begin(), inj.end(), '_', ' ');
            if (!l.type.empty() && l.type.find(l.bodyPart) == std::string::npos) inj = l.bodyPart + " (" + inj + ")";
            dr.rows.push_back({player_cell(w, l.playerId, true), cell(inj), cell(l.practice[0], Tone::Muted),
                               cell(l.practice[1], Tone::Muted), cell(l.practice[2], Tone::Muted), st, cell(!l.timeline.empty() ? l.timeline : l.note, Tone::Muted)});
        }
    dr.empty = "Nobody on the report.";
    if (!open && !rep) dr.empty = "No report yet this season.";
    p.blocks.push_back(dr);
    if (!open) return;

    // the draft: today's set (or the staff's), with your changes on top (sit= / dress=)
    std::vector<std::string> base = setToday ? tf.actives : s.actives_proposal();
    const std::vector<std::string> staff = s.actives_proposal();
    const auto sit = split_ids(arg(a, "sit")), dress = split_ids(arg(a, "dress"));
    const std::set<std::string> sitSet(sit.begin(), sit.end());
    std::vector<std::string> draft; // (base + dress) - sit
    std::set<std::string> in;
    for (const auto& id : base)
        if (!sitSet.count(id) && in.insert(id).second) draft.push_back(id);
    for (const auto& id : dress)
        if (!sitSet.count(id) && in.insert(id).second) draft.push_back(id);
    const bool changed = in != std::set<std::string>(base.begin(), base.end());

    int ol = 0, ps = 0;
    for (const auto& id : draft)
        if (const Player* pl = w.player(id)) {
            ol += pl->group == "OL";
            ps += pl->status == Status::PracticeSquad;
        }
    const int limit = ol >= 8 ? R.gameDayActives : R.gameDayActivesWithoutEightOffensiveLinemen;
    const bool over = static_cast<int>(draft.size()) > limit;
    Block k;
    k.kind = Block::Kind::Kpis;
    k.title = "Your 48";
    k.kpis = {{"Active", fmt("%zu", draft.size()), fmt("of %d", limit), over ? Tone::Bad : static_cast<int>(draft.size()) == limit ? Tone::Good : Tone::Warn},
              {"Offensive line", fmt("%d", ol), ol >= 8 ? "8 or more: 48 allowed" : "under 8: 47 allowed", ol >= 8 ? Tone::Plain : Tone::Warn},
              {"Elevated", fmt("%d", ps), fmt("of %d a game", R.elevationsPerGame), ps > R.elevationsPerGame ? Tone::Bad : Tone::Plain},
              {"Inactive", fmt("%d", static_cast<int>(w.on_team(me, Status::Roster).size()) - (static_cast<int>(draft.size()) - ps)), "of your 53", Tone::Plain}};
    p.blocks.push_back(k);

    std::vector<Button> go;
    Button set{changed || !setToday ? fmt("Set these %zu", draft.size()) : "Set", act({"actives", "set", join_ids(draft)})};
    set.primary = true;
    set.enabled = changed || !setToday;
    go.push_back(set);
    go.push_back({"Take the staff's 48", act({"actives", "confirm"}), false, !(setToday && tf.actives == staff && !changed)});
    if (changed) go.push_back({"Undo my changes", "arg:sit=;dress="});
    p.blocks.push_back(buttons_block(go));

    auto status = [&](const Player& pl) -> Cell {
        if (auto it = desig.find(pl.id); it != desig.end() && !it->second.empty()) return cell(it->second, designation_tone(it->second), true);
        if (w.injured(pl)) return cell("Out", Tone::Bad, true);
        if (pl.status == Status::PracticeSquad) {
            const PlayerFile& f = w.files.at(pl.id);
            return cell(fmt("practice squad: %d of %d elevations used", f.elevations, R.elevationsPerPlayerPerSeason), Tone::Muted);
        }
        return cell("", Tone::Muted);
    };
    auto without = [](const std::vector<std::string>& v, const std::string& id) {
        std::vector<std::string> o;
        for (const auto& x : v)
            if (x != id) o.push_back(x);
        return o;
    };
    // a change to the draft: each puts the man on one list and off the other (stale lists after a set stay harmless)
    auto sit_action = [&](const std::string& id) {
        auto s2 = without(sit, id);
        s2.push_back(id);
        return "arg:sit=" + join_ids(s2) + ";dress=" + join_ids(without(dress, id));
    };
    auto dress_action = [&](const std::string& id) {
        auto d2 = without(dress, id);
        d2.push_back(id);
        return "arg:dress=" + join_ids(d2) + ";sit=" + join_ids(without(sit, id));
    };

    const auto& order = w.pd.groupOrder;
    auto by_group = [&](std::vector<const Player*>& v) {
        std::stable_sort(v.begin(), v.end(), [&](const Player* x, const Player* y) {
            const auto ix = std::find(order.begin(), order.end(), x->group) - order.begin(), iy = std::find(order.begin(), order.end(), y->group) - order.begin();
            return ix != iy ? ix < iy : x->overall > y->overall;
        });
    };
    std::vector<const Player*> act48, rest;
    for (const auto& id : draft)
        if (const Player* pl = w.player(id)) act48.push_back(pl);
    for (Status st : {Status::Roster, Status::PracticeSquad})
        for (const Player* pl : w.on_team(me, st))
            if (!in.count(pl->id)) rest.push_back(pl);
    by_group(act48);
    by_group(rest);

    Block t = table_block(fmt("Active today   %zu", act48.size()), {col("Player"), col("Position", 170), col("Game status", 300), col("", 150)});
    for (const Player* pl : act48) {
        Cell b;
        b.buttons = {{"Make inactive", sit_action(pl->id)}};
        Cell who = player_cell(w, pl->id, true, pl->status == Status::PracticeSquad ? "elevated" : "");
        who.action = "go:People/Person?id=" + pl->id;
        t.rows.push_back({who, cell(pl->position, Tone::Muted), status(*pl), b});
    }
    p.blocks.push_back(t);
    Block u = table_block(fmt("Inactive   %zu", rest.size()), {col("Player"), col("Position", 170), col("Game status", 300), col("", 150)});
    for (const Player* pl : rest) {
        Cell b;
        const bool out = (desig.count(pl->id) && desig[pl->id] == "Out") || (w.injured(*pl) && !desig.count(pl->id));
        b.buttons = {{pl->status == Status::PracticeSquad ? "Elevate" : "Dress him", dress_action(pl->id), false, !out}};
        Cell who = player_cell(w, pl->id, true, pl->status == Status::PracticeSquad ? "practice squad" : "");
        who.action = "go:People/Person?id=" + pl->id;
        who.dim = out;
        u.rows.push_back({who, cell(pl->position, Tone::Muted), status(*pl), b});
    }
    u.empty = "Everyone is active.";
    p.blocks.push_back(u);
    p.face = {{"Take the staff's 48", act({"actives", "confirm"})}};
}

// ---- Career (your seat, #16; Rob 2026-12-09)

const Json* interview_question(const World& w, const std::string& qid)
{
    const Json& iv = w.dir.cached("owner/interviews.json");
    if (iv.contains("questions"))
        for (const auto& q : iv.at("questions"))
            if (q.value("id", std::string()) == qid) return &q;
    return nullptr;
}

std::string stage_word(int stage)
{
    switch (stage) {
    case 0: return "waiting for the season's end";
    case 1: return "first interviews";
    case 2: return "second interviews";
    case 3: return "an offer is out";
    default: return "filled";
    }
}

void career(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const You& y = s.you();
    stop_banner(s, p);
    const int season = w.year.season;

    // you
    Block me = text_block("You", {}, 0);
    if (!y.active) {
        me.text.push_back(span("No career is running in this league.", Tone::Muted));
        p.blocks.push_back(me);
        return;
    }
    me.text.push_back(span(y.name, Tone::Plain, true));
    if (y.retired) me.text.push_back(span("Retired.", Tone::Muted));
    else if (y.team.empty())
        me.text.push_back(span(y.seeking ? "Out of work, looking for a seat." : "Out of work, sitting this hiring cycle out.", Tone::Warn));
    else
        me.text.push_back(span(fmt("Head of football at %s since %d. %s a year, through %d.", team_name(w, y.team).c_str(), y.seatSince, money(y.salary).c_str(), y.contractEnd)));
    me.text.push_back(span(fmt("Reputation %.1f of 10   ·   career earnings $%.1fM", y.reputation, y.earningsM), Tone::Muted));
    p.blocks.push_back(me);

    std::vector<Button> mine;
    if (!y.retired) {
        if (y.team.empty()) mine.push_back({y.seeking ? "Sit this cycle out" : "Look for a seat", act({"career", "sitout", y.seeking ? "1" : "0"})});
        if (arg(a, "retire") == "ask") {
            Button r{"Retire for good", act({"career", "retire"})};
            r.primary = true;
            mine.push_back(r);
            mine.push_back({"Keep going", "arg:retire="});
        } else {
            mine.push_back({"Retire...", "arg:retire=ask"});
        }
    }
    if (!mine.empty()) p.blocks.push_back(buttons_block(mine));

    // offers
    const auto offers = s.job_offers();
    Block of = table_block("Offers", {col("Club"), col("Years", 70, true), col("Their offer", 140, true), col("Their vision", 260), col("Conditions", 220), col("Reply by", 120), col("", 260)});
    for (const auto& o : offers) {
        Cell b;
        Button take{"Accept", act({"career", "accept", std::to_string(o.id), "0"})};
        take.primary = true;
        b.buttons = {take, {"Decline", act({"career", "decline", std::to_string(o.id)})}};
        std::string cond;
        for (const auto& c : o.conditions) cond += (cond.empty() ? "" : ", ") + c;
        of.rows.push_back({cell(team_name(w, o.team), Tone::Plain, true), cell(std::to_string(o.years)), cell(money(o.ask)),
                           cell(o.vision + (o.visionYears ? fmt(" in %d years", o.visionYears) : ""), Tone::Muted), cell(cond.empty() ? "none" : cond, Tone::Muted),
                           cell(date_label(o.deadline), Tone::Warn), b});
    }
    of.empty = "No offers.";
    p.blocks.push_back(of);

    // interviews: each question's replies as buttons (q<id>_<question>=<reply>), then send them all
    for (const auto& iv : s.job_interviews()) {
        Block t = table_block(fmt("Interview: %s  (%s round, answer by %s)", team_name(w, iv.team).c_str(), iv.stage <= 1 ? "first" : "second", date_label(iv.deadline).c_str()),
                              {col("The owner asks", 380), col("Your answer")});
        std::map<std::string, std::string> answers;
        for (const auto& qid : iv.questions) {
            const Json* q = interview_question(w, qid);
            const std::string key = fmt("q%d_", iv.id) + qid;
            const std::string chosen = arg(a, key);
            if (!chosen.empty()) answers[qid] = chosen;
            Cell r;
            if (q && q->contains("replies"))
                for (const auto& rep : q->at("replies")) {
                    const std::string rid = rep.value("id", std::string());
                    r.buttons.push_back({rep.value("text", rid), "arg:" + key + "=" + rid, chosen == rid});
                }
            t.rows.push_back({cell(q ? q->value("text", qid) : qid), r});
        }
        p.blocks.push_back(t);
        std::string sent;
        for (const auto& [k, v] : answers) sent += (sent.empty() ? "" : ";") + k + "=" + v;
        Button go{answers.size() == iv.questions.size() ? "Give your answers" : fmt("Answer every question (%zu of %zu)", answers.size(), iv.questions.size()),
                  act({"career", "interview", std::to_string(iv.id), sent})};
        go.primary = true;
        go.enabled = answers.size() == iv.questions.size();
        p.blocks.push_back(buttons_block({go}));
    }

    // approaches: clubs asking your owner to talk to you
    Block ap = table_block("Clubs asking to talk to you", {col("Club"), col("Your owner", 160), col("Reply by", 120), col("", 420)});
    for (const auto& x : s.job_approaches()) {
        Cell b;
        const std::string id = std::to_string(x.id);
        b.buttons = {{"Listen", act({"career", "approach", id, "listen"})}, {"Decline", act({"career", "approach", id, "decline"})},
                     {"Decline publicly", act({"career", "approach", id, "decline_publicly"})}};
        ap.rows.push_back({cell(team_name(w, x.team), Tone::Plain, true), cell(x.granted ? "gave permission" : "hasn't said", Tone::Muted), cell(date_label(x.deadline), Tone::Warn), b});
    }
    ap.empty = "No approaches.";
    p.blocks.push_back(ap);

    // openings
    Block op = table_block("Open seats", {col("Club"), col("Why it's open", 160), col("The search", 220), col("", 220)});
    for (const auto& team : s.job_openings()) {
        const SeatSearch* srch = nullptr;
        for (const auto& x : w.seatSearches)
            if (x.team == team && x.stage < 4) srch = &x;
        Cell b;
        if (y.team == team) b = cell("your club", Tone::Muted);
        else if (y.interest.count(team)) b = cell("you asked", Tone::Good);
        else if (!y.retired) b.buttons = {{y.team.empty() ? "Ask about the job" : "Ask your owner to apply", act({"career", "interest", team})}};
        op.rows.push_back({cell(team_name(w, team), Tone::Plain, true), cell(srch ? srch->why : "", Tone::Muted), cell(srch ? stage_word(srch->stage) : "", Tone::Muted), b});
    }
    op.empty = "No open seats right now (they open after clubs' seasons end).";
    p.blocks.push_back(op);
    if (!y.team.empty())
        p.blocks.push_back(text_block("", {span("Employed, you ask your owner before you apply anywhere: asking costs you with him, and he can refuse.", Tone::Muted)}));

    // your career so far
    Block hist = table_block("Your career", {col("Seasons", 130), col("Club"), col("Role", 200), col("What happened")});
    for (auto it = y.career.rbegin(); it != y.career.rend(); ++it)
        hist.rows.push_back({cell(it->to ? fmt("%d-%d", it->from, it->to) : fmt("%d-", it->from), Tone::Muted), cell(team_name(w, it->team)), cell(it->role, Tone::Muted), cell(it->note, Tone::Muted)});
    hist.empty = fmt("Your first seat (season %d).", season);
    p.blocks.push_back(hist);
}

// ---- Contract options (#40 A2; Rob 2026-12-09): one player's deal, year by year, and what you can do with it

// A money stepper: "- $0.25M" / "+ $0.25M" around the value (arg key in thousands of dollars).
Cell money_stepper(const std::string& key, long long k, long long stepK, long long maxK)
{
    Cell c = cell(money(k * 1000), Tone::Plain, true);
    c.buttons = {{fmt("- $%.2fM", stepK / 1000.0), fmt("arg:%s=%lld", key.c_str(), std::max(0LL, k - stepK)), false, k > 0},
                 {fmt("+ $%.2fM", stepK / 1000.0), fmt("arg:%s=%lld", key.c_str(), std::min(maxK, k + stepK)), false, k + stepK <= maxK}};
    return c;
}

void contract_options(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    const Player* pl = w.player(arg(a, "player"));
    if (!pl) {
        p.blocks.push_back(text_block("", {span("Pick a player from the Roster (Contract...) to see his deal and what you can do with it.", Tone::Muted)}));
        return;
    }
    const int cs = cap_season(w);
    p.blocks.push_back(text_block("", {span(pl->name(), Tone::Plain, true),
                                       span(fmt("%s  ·  age %d  ·  overall %d  ·  %s", pl->position.c_str(), pl->age, pl->overall, team_name(w, pl->teamId).c_str()), Tone::Muted),
                                       span(fmt("Your cap room this season: %s", money(cap_room(w, me, cs)).c_str()), Tone::Muted)}));
    const auto cit = w.contracts.find(pl->id);
    if (cit == w.contracts.end()) {
        p.blocks.push_back(text_block("", {span("No contract.", Tone::Muted)}));
        return;
    }
    const Contract& c = cit->second;
    Block yrs = table_block(fmt("His deal (%s)", c.kind.c_str()), {col("Season", 90), col("Base", 110, true), col("Bonus charge", 120, true), col("Roster bonus", 120, true),
                                                                  col("Guaranteed", 120, true), col("Cap hit", 120, true), col("", 160)});
    for (const auto& y : c.years) {
        if (y.season < cs) continue;
        Cell note = cell(y.isVoid ? "void year" : y.option ? "team option" : "", Tone::Muted);
        yrs.rows.push_back({cell(std::to_string(y.season), y.season == cs ? Tone::Accent : Tone::Plain, y.season == cs), cell(money(y.base)), cell(money(y.proration)),
                            cell(money(y.rosterBonus)), cell(money(y.guaranteed), y.guaranteed > 0 ? Tone::Good : Tone::Muted), cell(money(cap_hit(w, c, y.season)), Tone::Plain, true), note});
        if (y.isVoid || y.option) yrs.rows.back()[0].dim = true;
    }
    p.blocks.push_back(yrs);
    if (pl->teamId != me) return;

    const auto kinds = s.deals(pl->id);
    Block d = table_block("What you can do", {col("", 160), col("")});
    bool canRework = false, canRestructure = false;
    for (const auto& k : kinds) {
        const std::string label = k.kind == "extension" ? "Extension" : k.kind == "rework" ? "Rework this season" : k.kind == "restructure" ? "Restructure" : k.kind;
        Cell what = k.allowed ? cell("open", Tone::Good) : cell(k.why, Tone::Muted);
        if (k.allowed && k.kind == "extension") what.buttons = {{"Negotiate an extension", "go:Transactions/Negotiation?player=" + pl->id}};
        d.rows.push_back({cell(label, Tone::Plain, true), what});
        if (k.kind == "rework") canRework = k.allowed;
        if (k.kind == "restructure") canRestructure = k.allowed;
    }
    p.blocks.push_back(d);
    const ContractYear* now = c.year(cs);
    const long long baseK = now ? now->base / 1000 : 0;

    if (canRework) {
        const long long raise = arg_int(a, "raise"), guar = arg_int(a, "guar"), cut = arg_int(a, "cut");
        Block r = table_block("Rework this season", {col("", 240), col("")});
        r.rows.push_back({cell("A raise this season"), money_stepper("raise", raise, 250, 50000)});
        r.rows.push_back({cell("More of it guaranteed"), money_stepper("guar", guar, 250, baseK)});
        r.rows.push_back({cell("A pay cut (he has to say yes)"), money_stepper("cut", cut, 250, baseK)});
        p.blocks.push_back(r);
        Button go{cut > 0 ? "Ask him to take the cut" : "Rework the deal", act({"deal", "rework", pl->id, std::to_string(raise * 1000), std::to_string(guar * 1000), std::to_string(cut * 1000)})};
        go.primary = true;
        go.enabled = raise > 0 || guar > 0 || cut > 0;
        p.blocks.push_back(buttons_block({go}));
        p.blocks.push_back(text_block("", {span("A pay cut needs his yes (he won't go below what he expects to keep), and asking stings either way.", Tone::Muted)}));
    }
    if (canRestructure) {
        const long long amt = arg_int(a, "amt");
        const int voids = std::clamp(arg_int(a, "void"), 0, 4);
        Block r = table_block("Restructure", {col("", 240), col("")});
        r.rows.push_back({cell("Base salary turned into a bonus"), money_stepper("amt", amt, 500, baseK)});
        Cell v = cell(fmt("%d", voids), Tone::Plain, true);
        for (int k = 0; k <= 4; ++k) v.buttons.push_back({std::to_string(k), fmt("arg:void=%d", k), k == voids});
        r.rows.push_back({cell("Void years added"), v});
        p.blocks.push_back(r);
        Button go{"Restructure", act({"deal", "restructure", pl->id, std::to_string(amt * 1000), std::to_string(voids)})};
        go.primary = true;
        go.enabled = amt > 0;
        p.blocks.push_back(buttons_block({go}));
        p.blocks.push_back(text_block("", {span("The bonus is charged evenly over the deal's remaining years (void years included), which frees cap room now and leaves "
                                                "dead money if he's gone before they're through.",
                                                Tone::Muted)}));
    }
}

// ---- the person page (#71; #184's body and drills): management's page model (person_page.h) as blocks

// "moraleWhy" -> "Morale why"
std::string human(const std::string& k)
{
    std::string o;
    for (std::size_t i = 0; i < k.size(); ++i) {
        const char c = k[i];
        if (c == '_') o += ' ';
        else if (std::isupper(static_cast<unsigned char>(c)) && i > 0) o += static_cast<char>(' '), o += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        else o += c;
    }
    if (!o.empty()) o[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(o[0])));
    return o;
}

// An id worded: a team's name, a person's name; anything else as it is.
std::string nice(const World& w, const std::string& v)
{
    for (const auto& t : w.L.teams)
        if (t.id == v) return t.fullName;
    if (const Player* p = w.player(v)) return p->name();
    if (const Staff* s = find_staff(w, v)) return s->name();
    return v;
}

std::string scalar(const World& w, const OJson& v)
{
    if (v.is_string()) return nice(w, v.get<std::string>());
    if (v.is_boolean()) return v.get<bool>() ? "yes" : "no";
    if (v.is_number_integer()) return std::to_string(v.get<long long>());
    if (v.is_number()) {
        std::ostringstream o;
        o << std::round(v.get<double>() * 10) / 10;
        return o.str();
    }
    if (v.is_array()) {
        std::string s;
        for (const auto& x : v) s += (s.empty() ? "" : ", ") + (x.is_primitive() ? scalar(w, x) : std::string("..."));
        return s;
    }
    if (v.is_object()) {
        std::string s;
        for (auto it = v.begin(); it != v.end(); ++it)
            if (it.value().is_primitive()) s += (s.empty() ? "" : ", ") + human(it.key()) + " " + scalar(w, it.value());
        return s;
    }
    return "";
}

bool all_scalar(const OJson& o)
{
    for (auto it = o.begin(); it != o.end(); ++it)
        if (!it.value().is_primitive() && !(it.value().is_array() && std::all_of(it.value().begin(), it.value().end(), [](const OJson& x) { return x.is_primitive(); })))
            return false;
    return true;
}

// Any value of a tab: text lines, a key/value table, a table of rows, or (nested) titled parts.
void json_blocks(const World& w, const std::string& title, const OJson& v, Page& p, int depth = 0)
{
    if (v.is_null() || (v.is_array() && v.empty()) || (v.is_object() && v.empty()) || (v.is_string() && v.get<std::string>().empty())) return;
    if (v.is_primitive() || (v.is_array() && std::all_of(v.begin(), v.end(), [](const OJson& x) { return x.is_primitive(); }))) {
        p.blocks.push_back(text_block("", {span(human(title) + ": " + scalar(w, v))}));
        return;
    }
    if (v.is_array()) { // rows: the columns are the first rows' keys with plain values
        std::vector<std::string> keys;
        for (const auto& r : v)
            if (r.is_object())
                for (auto it = r.begin(); it != r.end(); ++it)
                    if ((it.value().is_primitive() || it.value().is_array()) && std::find(keys.begin(), keys.end(), it.key()) == keys.end() && keys.size() < 8) keys.push_back(it.key());
        std::vector<Column> cols;
        for (const auto& k : keys) cols.push_back(col(human(k)));
        Block t = table_block(human(title), cols);
        for (const auto& r : v) {
            if (!r.is_object()) continue;
            std::vector<Cell> row;
            for (const auto& k : keys) row.push_back(cell(r.contains(k) ? scalar(w, r.at(k)) : ""));
            t.rows.push_back(row);
            if (t.rows.size() >= 40) break;
        }
        p.blocks.push_back(t);
        return;
    }
    if (all_scalar(v)) {
        Block t = table_block(human(title), {col("", 220), col("")});
        t.header = false;
        for (auto it = v.begin(); it != v.end(); ++it) t.rows.push_back({cell(human(it.key()), Tone::Muted), cell(scalar(w, it.value()))});
        p.blocks.push_back(t);
        return;
    }
    if (depth < 3)
        for (auto it = v.begin(); it != v.end(); ++it) json_blocks(w, depth == 0 && title.empty() ? it.key() : (title.empty() ? it.key() : title + ": " + human(it.key())), it.value(), p, depth + 1);
}

// #184: the body and the drills (a workout reading for other clubs' players, exact for yours)
void body_block(const OJson& b, Page& p)
{
    auto s = [&](const char* k) { return b.contains(k) ? (b.at(k).is_string() ? b.at(k).get<std::string>() : b.at(k).dump()) : std::string(); };
    Block t = table_block("Body", {col("", 140), col("", 150), col("", 160), col("")}, 1);
    t.header = false;
    t.rows.push_back({cell("Height", Tone::Muted), cell(s("height"), Tone::Plain, true), cell("Weight", Tone::Muted), cell(s("weightLb") + " lb", Tone::Plain, true)});
    t.rows.push_back({cell("Arm", Tone::Muted), cell(s("arm")), cell("Hand", Tone::Muted), cell(s("hand"))});
    t.rows.push_back({cell(s("throws")), cell(""), cell(""), cell("")});
    p.blocks.push_back(t);
    if (!b.contains("forty")) return;
    const bool exact = b.value("exact", false);
    Block d = table_block(exact ? "Drills" : "Drills (workout readings)", {col("", 140), col("", 150), col("", 160), col("")}, 1);
    d.header = false;
    d.rows.push_back({cell("40", Tone::Muted), cell(s("forty") + " s", Tone::Plain, true), cell("10-yd split", Tone::Muted), cell(s("split") + " s")});
    d.rows.push_back({cell("Short shuttle", Tone::Muted), cell(s("shuttle") + " s"), cell("3-cone", Tone::Muted), cell(s("cone") + " s")});
    d.rows.push_back({cell("Bench", Tone::Muted), cell(s("bench") + " reps"), cell("Vertical", Tone::Muted), cell(s("vertical") + " in")});
    d.rows.push_back({cell("Broad jump", Tone::Muted), cell(s("broad") + " in"), cell("Radar", Tone::Muted), cell(s("mph") + " mph")});
    p.blocks.push_back(d);
}

void person(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string id = arg(a, "id");
    const OJson pg = person_page(w, id, s.team());
    if (pg.empty()) {
        p.blocks.push_back(text_block("", {span(id.empty() ? "Pick a person (a player's or a staff member's name) to see his page." : "Nobody by that id.", Tone::Muted)}));
        return;
    }
    const OJson& h = pg.at("header");
    Block head = text_block("", {span(h.value("name", id), Tone::Plain, true)});
    std::string line = h.value("roleLine", std::string());
    if (h.contains("team") && h.at("team").is_string()) line += (line.empty() ? "" : "   ·   ") + nice(w, h.at("team").get<std::string>());
    if (h.contains("age")) line += fmt("   ·   age %d", h.at("age").get<int>());
    head.text.push_back(span(line, Tone::Muted));
    if (h.contains("personality") && !h.at("personality").is_null()) head.text.push_back(span("Personality: " + scalar(w, h.at("personality"))));
    if (h.contains("tie") && h.at("tie").is_object() && h.at("tie").contains("word")) head.text.push_back(span("Your tie: " + h.at("tie").value("word", std::string()), Tone::Muted));
    if (h.contains("grade") && !h.at("grade").empty()) { // overall and potential (numbers for your own, a band through your knowledge)
        const OJson& g = h.at("grade");
        const auto v = [&](const char* k) { return g.contains(k) && !g.at(k).is_null() ? scalar(w, g.at(k)) : std::string(); };
        std::string gl;
        if (!v("overall").empty()) gl = "Overall " + v("overall");
        if (!v("potential").empty()) gl += (gl.empty() ? "" : "   ·   ") + std::string("potential ") + v("potential");
        if (!v("verdict").empty()) gl = v("verdict");
        if (!v("fit").empty()) gl = "Fit " + v("fit");
        if (!v("reputation").empty()) gl += (gl.empty() ? "" : "   ·   ") + std::string("reputation: ") + v("reputation");
        if (!v("words").empty()) gl += (gl.empty() ? "" : "   ·   ") + v("words");
        if (g.contains("exact") && g.at("exact").is_boolean() && !g.at("exact").get<bool>() && !gl.empty()) gl += "   (your staff's read)";
        if (!gl.empty()) head.text.push_back(span(gl, Tone::Accent));
    }
    if (h.contains("contract") && h.at("contract").is_object() && h.at("contract").contains("apyM")) {
        const OJson& c = h.at("contract");
        const int yrs = c.value("years", 0);
        head.text.push_back(span(fmt("Contract: $%.2fM a year, cap hit $%.2fM this season, %d year%s left (through %d), %s%s", c.value("apyM", 0.0), c.value("capHitM", 0.0), yrs,
                                     yrs == 1 ? "" : "s", c.value("through", 0), c.value("kind", std::string()).c_str(), c.value("noTrade", false) ? ", no-trade clause" : ""),
                                 Tone::Muted));
    }
    if (h.contains("flags"))
        for (const auto& f : h.at("flags")) head.text.push_back(span(scalar(w, f), Tone::Warn, true));
    p.blocks.push_back(head);
    if (const Player* pl = w.player(id)) { // M7: the Why? panel for his overall (and his morale, for your own players)
        std::vector<Button> why{{"Why? overall", "go:Why/Overall?id=" + id}};
        if (pl->teamId == s.team()) why.push_back({"Why? morale", "go:Why/Morale?id=" + id});
        p.blocks.push_back(buttons_block(why));
    }
    if (const Player* pl = w.player(id)) { // his contract options (yours), his analytics card (any player with a team)
        std::vector<Button> hb;
        if (pl->teamId == s.team()) hb.push_back({"Contract...", "go:Transactions/Contract?player=" + id});
        if (!pl->teamId.empty()) hb.push_back({"Analytics card", "go:League/Advanced?tab=Player card;team=" + pl->teamId + ";player=" + id});
        if (!hb.empty()) p.blocks.push_back(buttons_block(hb));
    }

    // the tabs
    std::string tab = arg(a, "tab", "profile");
    std::vector<Button> tabsRow;
    const OJson* body = nullptr;
    for (const auto& t : pg.at("tabs")) {
        const std::string tid = t.value("id", std::string());
        tabsRow.push_back({t.value("title", tid), "arg:tab=" + tid, tid == tab});
        if (tid == tab) body = &t.at("body");
    }
    // a player's page also has the prototype's Game log and Health views (the sim's box scores, his file)
    const Player* pl = w.player(id);
    if (pl) {
        tabsRow.push_back({"Game log", "arg:tab=game_log", tab == "game_log"});
        if (pl->teamId == s.team()) tabsRow.push_back({"Health", "arg:tab=health", tab == "health"});
        if (pl->teamId == s.team()) tabsRow.push_back({"Growth", "arg:tab=growth", tab == "growth"}); // M4: why he grew
    }
    p.blocks.push_back(buttons_block(tabsRow));
    if (pl && tab == "stats") { // the sim's season lines as the Stats screens show them
        const auto it = s.engine().seasonStats.find(id);
        std::vector<StatRow> rows;
        fsim::StatLine total{};
        if (it != s.engine().seasonStats.end())
            for (const auto& [season, ss] : it->second) {
                rows.push_back({fmt("%d %s (%d g)", season, ss.team.c_str(), ss.games), "", ss.line});
                add_stat_line(total, ss.line);
            }
        if (rows.size() > 1) rows.push_back({"Career", "", total});
        if (rows.empty()) p.blocks.push_back(text_block("", {span("No games in the sim yet.", Tone::Muted)}));
        for (const auto& c : stat_cats())
            if (Block t = stat_block(w, c, rows, false, 0); !t.rows.empty()) p.blocks.push_back(t);
        return;
    }
    if (pl && tab == "game_log") { // one row a game this season (the season arg picks another)
        const int season = arg_int(a, "season", w.year.season);
        std::vector<int> seasons;
        for (const auto& [gid, b] : s.engine().boxes)
            if (std::find(seasons.begin(), seasons.end(), b.season) == seasons.end()) seasons.push_back(b.season);
        std::sort(seasons.begin(), seasons.end());
        std::vector<Button> sb;
        for (int y : seasons) sb.push_back({std::to_string(y), fmt("arg:season=%d", y), y == season});
        if (!sb.empty()) p.blocks.push_back(buttons_block(sb));
        std::vector<const SimBoxScore*> games;
        for (const auto& [gid, b] : s.engine().boxes)
            if (b.season == season)
                for (const auto& side : b.players)
                    for (const auto& x : side)
                        if (x.playerId == id && (games.empty() || games.back() != &b)) games.push_back(&b);
        std::stable_sort(games.begin(), games.end(), [](const SimBoxScore* x, const SimBoxScore* y) { return x->playoff != y->playoff ? y->playoff : x->week < y->week; });
        std::vector<StatRow> rows;
        for (const SimBoxScore* b : games) {
            std::size_t side = 1;
            for (const auto& x : b->players[0])
                if (x.playerId == id) side = 0;
            const int us = b->score[side], them = b->score[1 - side];
            StatRow r{fmt("%s %s %s  %s %d-%d", b->playoff ? "Playoffs" : fmt("Wk %d", b->week).c_str(), side == 0 ? "vs" : "at", (side == 0 ? b->away : b->home).c_str(),
                          us > them ? "W" : us < them ? "L" : "T", us, them),
                      "", {}};
            for (const auto& x : b->players[side])
                if (x.playerId == id) add_stat_line(r.line, x.line);
            rows.push_back(r);
        }
        if (rows.empty()) p.blocks.push_back(text_block("", {span(fmt("No sim games for him in %d.", season), Tone::Muted)}));
        for (const auto& c : stat_cats())
            if (Block t = stat_block(w, c, rows, false, 0); !t.rows.empty()) p.blocks.push_back(t);
        return;
    }
    if (pl && tab == "growth") { // M4: this season's growth by source (#30, by sign), his training, his practice
        const PlayerFile& f = w.files.at(id);
        Block g = text_block("Growth this season", {span(read_development_label(w, w.userTeam, *pl), Tone::Plain, true)});
        static const std::map<std::string, std::string> words = {{"natural", "his natural growth (age and ceiling)"}, {"practice", "practice"}, {"games", "game snaps"},
                                                                 {"study", "film and study"}, {"recovery", "getting back from injury"}, {"age", "age"}};
        for (const auto& [k, v] : f.devSources) {
            if (v > 0.05) g.text.push_back(span("Lifted by " + (words.count(k) ? words.at(k) : k), Tone::Good));
            else if (v < -0.05) g.text.push_back(span("Held back by " + (words.count(k) ? words.at(k) : k), Tone::Warn));
        }
        if (f.devSources.empty()) g.text.push_back(span("No growth recorded yet this season.", Tone::Muted));
        const Json tr = s.training(id);
        if (tr.contains("line")) g.text.push_back(span("Individual training: " + tr.value("line", std::string())));
        else if (!tr.value("label", std::string()).empty()) g.text.push_back(span("Individual training: " + tr.value("label", std::string()), Tone::Muted));
        if (f.extraDays > 0) g.text.push_back(span(fmt("Extra work after practice: stayed %d of %d days", f.extraStayed, f.extraDays), Tone::Muted));
        const TeamFile& tf = w.teams.at(s.team());
        for (auto it = tf.practiceNotes.rbegin(); it != tf.practiceNotes.rend(); ++it)
            if (it->playerId == id && it->season == w.year.season) {
                g.text.push_back(span(fmt("Practice, week %d (your coach's read): %s", it->week, it->note.c_str()), Tone::Muted));
                break;
            }
        p.blocks.push_back(g);
        return;
    }
    if (pl && tab == "health") {
        const PlayerFile& f = w.files.at(id);
        Block hb = text_block("Health", {});
        if (f.injuryGames > 0)
            hb.text.push_back(span(fmt("Hurt: %s (%s, %s): expected out %.0f-%.0f games", f.injuryPart.c_str(), f.injuryType.c_str(), f.injuryTier.c_str(), f.injuryLo, f.injuryHi), Tone::Bad, true));
        else
            hb.text.push_back(span(f.playingThrough ? "Healthy (playing through a minor injury)" : "Healthy", Tone::Good, true));
        hb.text.push_back(span(fmt("Season wear %.0f%%   ·   fatigue %.0f%%   ·   rust %.0f%%", 100 * f.wear, 100 * f.fatigue, 100 * f.rust)));
        hb.text.push_back(span(fmt("Concussions in the last three seasons: %zu", f.concussions.size()), f.concussions.empty() ? Tone::Muted : Tone::Warn));
        if (f.reinjuryUntil > w.today) hb.text.push_back(span("Re-injury window (" + f.reinjuryPart + ") until " + date_label(f.reinjuryUntil), Tone::Warn));
        p.blocks.push_back(hb);
        Block inj = table_block("This season's injuries", {col("Injury"), col("Games out", 120, true)});
        for (const auto& [what, games] : f.seasonInjuries) inj.rows.push_back({cell(what), cell(std::to_string(games))});
        inj.empty = "None this season.";
        p.blocks.push_back(inj);
        return;
    }
    if (!body) return;
    if (tab == "profile") {
        p.side = 0.36f;
        if (body->contains("body")) body_block(body->at("body"), p);
        if (body->contains("verdict") && body->at("verdict").is_string() && !body->at("verdict").get<std::string>().empty())
            p.blocks.push_back(text_block("", {span(body->at("verdict").get<std::string>(), Tone::Accent, true)}));
        if (body->contains("ratings") && body->at("ratings").is_object() && !body->at("ratings").empty() && body->at("ratings").begin().value().is_array()) {
            for (auto it = body->at("ratings").begin(); it != body->at("ratings").end(); ++it) {
                Block t = table_block(it.key(), {col("", 260), col("", 80), col("")});
                t.header = false;
                for (const auto& r : it.value()) {
                    Cell v;
                    v.rating = r.value("value", 0);
                    t.rows.push_back({cell(r.value("label", std::string()), r.value("key", false) ? Tone::Plain : Tone::Muted, r.value("key", false)), v,
                                      cell(r.value("drill", std::string()), Tone::Muted)});
                }
                p.blocks.push_back(t);
            }
        }
        for (auto it = body->begin(); it != body->end(); ++it)
            if (it.key() != "body" && it.key() != "verdict" && !(it.key() == "ratings" && it.value().is_object() && !it.value().empty() && it.value().begin().value().is_array()))
                json_blocks(w, it.key(), it.value(), p, 1);
        for (auto& b : p.blocks)
            if (b.lane == 0 && b.kind == Block::Kind::Table && (b.title == "Traits" || b.title == "Grade")) b.lane = 1;
    } else {
        for (auto it = body->begin(); it != body->end(); ++it) json_blocks(w, it.key(), it.value(), p, 1);
    }
}

} // namespace

bool you_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Team" && p.screen == "Game-day 48") game_day_48(s, p, a);
    else if (p.section == "Home" && p.screen == "Career") career(s, p, a);
    else if (p.section == "Transactions" && p.screen == "Contract") contract_options(s, p, a);
    else if (p.section == "People" && p.screen == "Person") person(s, p, a);
    else return false;
    return true;
}

bool you_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    if (f[0] == "actives" && f.size() >= 2) {
        if (f[1] == "set" && f.size() >= 3) {
            const auto ids = split_ids(f[2]);
            msg = s.set_actives(ids);
            if (msg.empty()) msg = fmt("Your 48 are set: %zu active", ids.size());
        } else if (f[1] == "confirm") {
            msg = s.confirm_actives();
            if (msg.empty()) msg = "The staff's 48 are set";
        } else if (f[1] == "delegate" && f.size() >= 3) {
            const bool hc = f[2] == "1";
            msg = s.delegate_actives(hc);
            if (msg.empty()) msg = hc ? "The head coach sets the 48 from now on" : "You set the 48 at each game-day check-in";
        } else {
            return false;
        }
        return true;
    }
    if (f[0] == "deal" && f.size() >= 4) { // "deal\trework\t<player>\t<raise>\t<guarantee>\t<cut>" | "deal\trestructure\t<player>\t<amount>\t<void years>"
        auto n = [&](std::size_t i) -> long long {
            try {
                return f.size() > i ? std::stoll(f[i]) : 0;
            } catch (...) {
                return 0;
            }
        };
        const Player* pl = s.w().player(f[2]);
        const std::string name = pl ? pl->name() : f[2];
        if (f[1] == "rework") {
            msg = s.rework(f[2], n(3), n(4), n(5));
            if (msg.empty()) msg = n(5) > 0 ? name + " took the pay cut" : "Reworked " + name + "'s deal";
        } else if (f[1] == "restructure") {
            msg = s.restructure_deal(f[2], n(3), static_cast<int>(n(4)));
            if (msg.empty()) msg = "Restructured " + name + "'s deal";
        } else {
            return false;
        }
        return true;
    }
    if (f[0] == "career" && f.size() >= 2) {
        auto num = [&](std::size_t i) {
            try {
                return f.size() > i ? std::stoi(f[i]) : -1;
            } catch (...) {
                return -1;
            }
        };
        const std::string what = f[1];
        if (what == "accept") {
            long long salary = 0;
            try {
                salary = f.size() > 3 ? std::stoll(f[3]) : 0;
            } catch (...) {
            }
            msg = s.job_accept(num(2), salary);
            if (msg.empty()) msg = "You took the job";
        } else if (what == "decline") {
            msg = s.job_decline(num(2));
            if (msg.empty()) msg = "Declined";
        } else if (what == "interview" && f.size() >= 4) {
            std::map<std::string, std::string> answers; // "question=reply;question=reply"
            std::string cur;
            auto flush = [&]() {
                const auto eq = cur.find('=');
                if (eq != std::string::npos) answers[cur.substr(0, eq)] = cur.substr(eq + 1);
                cur.clear();
            };
            for (char c : f[3]) {
                if (c == ';') flush();
                else cur += c;
            }
            flush();
            msg = s.job_interview(num(2), answers);
            if (msg.empty()) msg = "Your answers are in";
        } else if (what == "approach" && f.size() >= 4) {
            msg = s.job_approach(num(2), f[3]);
            if (msg.empty()) msg = f[3] == "listen" ? "You'll listen" : f[3] == "decline" ? "Declined" : "Declined, publicly";
        } else if (what == "interest" && f.size() >= 3) {
            msg = s.job_interest(f[2]);
            if (msg.empty()) msg = "You asked about the job";
        } else if (what == "sitout" && f.size() >= 3) {
            msg = s.job_sit_out(f[2] == "1");
            if (msg.empty()) msg = f[2] == "1" ? "You sit this hiring cycle out" : "You're looking for a seat";
        } else if (what == "retire") {
            msg = s.retire();
            if (msg.empty()) msg = "You've retired";
        } else {
            return false;
        }
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
