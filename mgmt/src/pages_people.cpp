// M5 "The people and the building" (roadmap 2026-12-12): Team Locker room (talks, team meetings, promises,
// discipline, mentoring #8); Business Owner (goals and standing), Finances (budget, facilities, season tickets) and
// Fans. Words, never the hidden numbers (#24): moods by level, the room by its word, the owner by his labels. "Why"
// comes from the log lines your club's decisions wrote (owner_deal, budget, trade requests, talks, meetings).

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/budget.h"
#include "footballmgmt/business.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/room.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/talks.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

Cell btn_cell(std::vector<Button> b)
{
    Cell c;
    c.buttons = std::move(b);
    return c;
}

std::string jstr(const Json& j, const char* k)
{
    if (!j.is_object() || !j.contains(k)) return "";
    const Json& v = j.at(k);
    if (v.is_string()) return v.get<std::string>();
    if (v.is_number_integer()) return std::to_string(v.get<long long>());
    if (v.is_number()) return fmt("%.1f", v.get<double>());
    if (v.is_boolean()) return v.get<bool>() ? "yes" : "no";
    return "";
}

// Your club's log lines of these kinds this league year, newest first: the "why" behind a decision.
Block why_block(const World& w, const std::string& team, const std::set<std::string>& kinds, const std::string& title, std::size_t max = 12)
{
    Block b = table_block(title, {col("Date", 90), col("What happened")});
    for (auto it = w.log.rbegin(); it != w.log.rend() && b.rows.size() < max; ++it) {
        if (it->day < w.year.start) break;
        if (it->teamId != team || !kinds.count(it->kind)) continue;
        const Player* p = it->playerId.empty() ? nullptr : w.player(it->playerId);
        const std::string text = (p ? p->name() + ": " : "") + (it->line.empty() ? it->detail : it->line);
        b.rows.push_back({cell(date_label(it->day), Tone::Muted), cell(text)});
    }
    b.empty = "Nothing yet this league year.";
    return b;
}

// ---- Locker room

void locker_page(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const LockerRoom& L = w.teams.at(me).locker;
    Block h = text_block("The room", {span("The Room: " + L.atmosphere, L.atmosphere == "Toxic" || L.atmosphere == "Tense" ? Tone::Warn : Tone::Good, true),
                                      span("The leaders are " + leaders_stance(w, me) + " with you", Tone::Muted)});
    std::string caps;
    for (const auto& c : L.captains)
        if (const Player* pl = w.player(c)) caps += (caps.empty() ? "" : ", ") + pl->name();
    if (!caps.empty()) h.text.push_back(span("Captains: " + caps, Tone::Muted));
    p.blocks.push_back(h);
    // a team meeting
    std::vector<Button> mt;
    for (const char* t : {"rally", "demand", "calm", "explain", "praise"}) {
        std::string lab = t;
        lab[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(lab[0])));
        mt.push_back({lab, act({"room", "meeting", t})});
    }
    p.blocks.push_back(buttons_block(mt, "Call a team meeting (its tone)"));
    // one player: talk, promise, mentor
    const std::string who = arg(a, "player");
    if (const Player* pl = who.empty() ? nullptr : w.player(who); pl && pl->teamId == me) {
        const Json& lvl = morale_level(w, who);
        Block one = text_block(pl->position + " " + pl->name(), {span("Mood: " + lvl.value("label", lvl.value("id", std::string()))), span("Standing in the room: " + tier_label(tier_of(w, me, who)), Tone::Muted)});
        if (w.files.at(who).tradeRequested) one.text.push_back(span("He has asked for a trade", Tone::Bad, true));
        p.blocks.push_back(one);
        Block t = table_block("Talk to him (your staff's read of how it lands)", {col("Approach", 140), col("What you'd say"), col("Likely", 110), col("", 70)});
        for (const auto& o : talk_options(w, me, who, ""))
            t.rows.push_back({cell(o.label, Tone::Plain, true), cell(o.line, Tone::Muted), cell(o.likelihood), btn_cell({{"Say it", act({"room", "talk", who, o.approach})}})});
        p.blocks.push_back(t);
        std::vector<Button> pr = {{"Promise: he starts", act({"room", "promise", who, "start"})}, {"Promise: extension talks", act({"room", "promise", who, "extension_talks"})},
                                  {"Promise: no trade", act({"room", "promise", who, "no_trade"})}};
        p.blocks.push_back(buttons_block(pr, "A promise (breaking one costs his trust and your owner's)"));
        if (can_mentee(w, *pl)) {
            Block m = table_block("A mentor for him", {col("Mentor"), col("Fit", 120), col("", 80)});
            for (const Player* x : w.on_team(me, Status::Roster)) {
                if (x->id == who || !can_mentor(w, *x, *pl)) continue;
                const double e = mentor_effectiveness(w, me, *x, *pl) * mentor_dilution(w, me, x->id);
                const bool cur = L.mentorOf.count(who) && L.mentorOf.at(who) == x->id;
                m.rows.push_back({player_cell(w, x->id, true), cell(mentor_fit_word(w, e)), btn_cell({{cur ? "His mentor" : "Pair them", act({"room", "mentor", who, x->id}), cur}})});
            }
            if (L.mentorOf.count(who)) m.rows.push_back({cell("No mentor", Tone::Muted), cell(""), btn_cell({{"End it", act({"room", "mentor", who, ""})}})});
            m.empty = "Nobody on your 53 can mentor him.";
            p.blocks.push_back(m);
        }
        p.blocks.push_back(buttons_block({{"Back to the room", "arg:player="}}));
        return;
    }
    // the players: mood, standing, flags
    Block t = table_block("Your players", {col("Player"), col("Mood", 110), col("Standing", 120), col("Mentor", 150), col("", 80)});
    for (const Player* pl : w.on_team(me, Status::Roster)) {
        const Json& lvl = morale_level(w, pl->id);
        const std::string id = lvl.value("id", std::string());
        const bool trade = w.files.at(pl->id).tradeRequested;
        std::string men;
        if (L.mentorOf.count(pl->id))
            if (const Player* m = w.player(L.mentorOf.at(pl->id))) men = m->name();
        t.rows.push_back({player_cell(w, pl->id, true), cell(lvl.value("label", id) + (trade ? " (wants a trade)" : ""), id == "unhappy" || id == "checked_out" || trade ? Tone::Bad : Tone::Plain),
                          cell(tier_label(tier_of(w, me, pl->id)), Tone::Muted), cell(men, Tone::Muted), btn_cell({{"Talk", "arg:player=" + pl->id}})});
    }
    p.blocks.push_back(t);
    // promises
    Block pr = table_block("Your promises", {col("Player"), col("Promise", 160), col("Status", 260)});
    for (const auto& x : w.promises) {
        if (x.team != me || x.resolved) continue;
        pr.rows.push_back({player_cell(w, x.playerId, true), cell(x.kind), cell(promise_status_word(w, x) + ": " + promise_progress(w, x), Tone::Muted)});
    }
    pr.empty = "No open promises.";
    p.blocks.push_back(pr);
    p.blocks.push_back(why_block(w, me, {"talk", "talk_offered", "team_meeting", "trade_request", "promise_broken", "promise_kept", "promise", "discipline", "mentor", "holdout",
                                         "extension_refused", "resign_refused"},
                                 "What happened in the room"));
}

// ---- Business: the owner

void owner_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    Json v = owner_view(w, me);
    const OwnerState& o = w.teams.at(me).owner;
    Block h = text_block("Your owner", {span("Standing: " + standing_label(w, o.standing), Tone::Plain, true)});
    if (v.contains("expectation")) h.text.push_back(span("He expects: " + (v["expectation"].is_object() ? jstr(v["expectation"], "label") + " " + jstr(v["expectation"], "line") : jstr(v, "expectation")), Tone::Muted));
    if (!o.vision.label.empty()) h.text.push_back(span("His vision: " + o.vision.label, Tone::Muted));
    p.blocks.push_back(h);
    Block g = table_block("This season's goals", {col("Goal"), col("Tier", 100), col("Progress", 120)});
    for (const auto& x : v.value("goals", Json::array()))
        g.rows.push_back({cell(jstr(x, "text").empty() ? jstr(x, "label") : jstr(x, "text")), cell(jstr(x, "tier"), Tone::Muted), cell(jstr(x, "progress"), jstr(x, "progress") == "Behind" || jstr(x, "progress") == "Missed" ? Tone::Bad : Tone::Good)});
    g.empty = "No goals set yet.";
    p.blocks.push_back(g);
    Block ar = table_block("How he judges you", {col("Area", 160), col("Now", 140), col("Trend", 100), col("Why")});
    for (const auto& x : v.value("areas", Json::array()))
        ar.rows.push_back({cell(jstr(x, "name").empty() ? jstr(x, "area") : jstr(x, "name")), cell(jstr(x, "label")), cell(jstr(x, "trend"), Tone::Muted), cell(jstr(x, "why"), Tone::Muted)});
    p.blocks.push_back(ar);
    // M8: your team's direction (#80): yours to set any time; your staff suggest one
    {
        const TeamFile& tf = w.teams.at(me);
        const DirectionSuggestion sug = suggest_direction(w, me);
        Block d = text_block("Your direction", {span(tf.direction.empty() ? "None declared" : direction_label(w, tf.direction), Tone::Plain, true),
                                                span("Your staff suggest " + direction_label(w, sug.id) + ": " + sug.reason, Tone::Muted)});
        p.blocks.push_back(d);
        std::vector<Button> bs;
        for (const auto& id : direction_ids()) bs.push_back({direction_label(w, id), act({"direction", id}), tf.direction == id});
        p.blocks.push_back(buttons_block(bs));
    }
    p.blocks.push_back(buttons_block({{"Ask for more money", act({"owner", "talk", "money"})}, {"Ask for patience", act({"owner", "talk", "patience"})},
                                      {"Ask about the facilities", act({"owner", "talk", "facilities"})}},
                                     "Talk to him"));
    Block why = table_block("What moved his view", {col("Date", 90), col("Area", 100), col("Why")});
    for (auto it = o.lines.rbegin(); it != o.lines.rend() && why.rows.size() < 15; ++it) why.rows.push_back({cell(date_label(it->day), Tone::Muted), cell(it->area), cell(it->text)});
    why.empty = "Nothing yet.";
    p.blocks.push_back(why);
    p.blocks.push_back(why_block(w, me, {"owner_deal", "owner_budget", "owner_talk", "owner_meeting", "owner_goal"}, "Your asks and his answers"));
}

// ---- Business: the money (budget, facilities, season tickets)

void finances_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const Json v = budget_view(w, me);
    Block h = text_block("This league year's budget", {span(fmt("Total $%.1fM", v.value("total", 0.0)), Tone::Plain, true), span(jstr(v, "letter"), Tone::Muted), span(jstr(v, "comfort"), Tone::Muted)});
    if (v.contains("ask")) h.text.push_back(span("Your ask: " + jstr(v["ask"], "area") + " $" + jstr(v["ask"], "amount") + "M - " + jstr(v["ask"], "answer"), Tone::Warn));
    p.blocks.push_back(h);
    Block t = table_block("Areas ($M)", {col("Area", 120), col("Budget", 80, true), col("Committed", 90, true), col("Free", 80, true), col("Floor", 70, true), col("Ceiling", 80, true), col("", 380)});
    for (const auto& x : v.value("areas", Json::array())) {
        const std::string id = jstr(x, "id");
        Cell b;
        for (const auto& y : v.value("areas", Json::array()))
            if (jstr(y, "id") != id) b.buttons.push_back({"Move $1M to " + jstr(y, "label"), act({"budget", "move", id, jstr(y, "id"), "1"})});
        b.buttons.push_back({"Ask the owner for $2M", act({"budget", "ask", id, "2"})});
        t.rows.push_back({cell(jstr(x, "label"), Tone::Plain, true), cell(jstr(x, "money")), cell(jstr(x, "committed"), Tone::Muted), cell(jstr(x, "free"), x.value("free", 0.0) < 0 ? Tone::Bad : Tone::Good),
                          cell(jstr(x, "floor"), Tone::Muted), cell(jstr(x, "ceiling"), Tone::Muted), b});
    }
    p.blocks.push_back(t);
    // facilities
    const Json f = facilities_view(w, me);
    Block fb = table_block("Facilities", {col("Facility", 180), col("Level", 90, true), col("Condition", 460), col("", 200)}); // (M8: the condition line was squeezed)
    // M8 fix: facilities_view lists groups, each with its parts (it has no "facilities" list): one row a part
    for (const auto& g : f.value("groups", Json::array()))
        for (const auto& x : g.value("parts", Json::array())) {
            const std::string part = jstr(x, "id");
            fb.rows.push_back({cell(jstr(x, "label").empty() ? part : jstr(x, "label")), cell(jstr(x, "word")), cell(jstr(x, "why"), Tone::Muted),
                               btn_cell({{"Upgrade", act({"facility", "upgrade", part})}, {"Renovate", act({"facility", "renovate", part})}})});
        }
    fb.empty = "No facilities listed.";
    p.blocks.push_back(fb);
    // season tickets
    const Json st = season_tickets_view(w, me);
    Block sb = text_block("Season tickets", {});
    // M8 fix: plain lines, not the view's raw keys
    auto num = [&](const char* k) { return st.value(k, 0LL); };
    if (st.contains("note")) sb.text.push_back(span(jstr(st, "note"), Tone::Muted));
    else {
        sb.text.push_back(span(fmt("%lld holders for the %d season, %lld seats; %lld unsold, %lld on the waiting list", num("holders"), st.value("season", 0), num("seats"),
                                   num("unsold"), num("waiting"))));
        const double rr = st.value("renewalRate", -1.0);
        sb.text.push_back(span((rr >= 0 ? fmt("%.1f%% renewed", rr) : std::string("No renewals yet")) +
                                   fmt("; %lld lapsed, %lld from the waiting list, %lld new sales", num("lapsed"), num("fromList"), num("newSales")),
                               Tone::Muted));
        sb.text.push_back(span(fmt("Revenue $%.1fM; prices set by ", st.value("revenueM", 0.0)) + jstr(st, "setBy"), Tone::Muted));
        if (!jstr(st, "risk").empty()) sb.text.push_back(span(jstr(st, "risk"), Tone::Warn));
    }
    p.blocks.push_back(sb);
    p.blocks.push_back(buttons_block({{"Set the prices yourself", act({"tickets", "take", "1"})}, {"Business staff set them", act({"tickets", "take", "0"})},
                                      {"Standard price -5%", act({"tickets", "price", "standard", "0.95"})}, {"Standard price +5%", act({"tickets", "price", "standard", "1.05"})}}));
    // M8: the business priority and the levers (any layer but off; the ranges are business.json's)
    if (business_layer(w) != "off") {
        const BusinessState& b = w.teams.at(me).business;
        Block pr = text_block("Running the business", {span("Your business staff run the levers to a priority" + std::string(b.priorityByUser ? " you set." : " (theirs, from the owner's motive)."), Tone::Muted)});
        p.blocks.push_back(pr);
        std::vector<Button> pb;
        for (const auto& [id, label] : std::vector<std::pair<std::string, std::string>>{{"fill_seats", "Fill the seats"}, {"balanced", "Balanced"}, {"profit", "Profit"}})
            pb.push_back({label, act({"biz", "priority", id}), b.priority == id});
        if (b.priorityByUser) pb.push_back({"Staff pick it", act({"biz", "priority", "staff", "0"})});
        p.blocks.push_back(buttons_block(pb));
        Block lv = table_block("Prices", {col("Lever", 200), col("Now", 140), col("Set by", 110), col("", 360)});
        auto row = [&](const std::string& id, const std::string& label, const std::string& now, bool mine, double value, double step) {
            Cell c;
            c.buttons.push_back({"-5%", act({"biz", "lever", id, fmt("%.4f", value - step)})});
            c.buttons.push_back({"+5%", act({"biz", "lever", id, fmt("%.4f", value + step)})});
            if (mine) c.buttons.push_back({"Staff set it", act({"biz", "lever", id, "0", "0"})});
            lv.rows.push_back({cell(label), cell(now), cell(mine ? "you" : "your staff", Tone::Muted), c});
        };
        row("game_ticket", "Single-game tickets", fmt("%+.0f%% of the season price", b.gamePriceShift * 100), b.gamePriceByUser, b.gamePriceShift, 0.05);
        row("concessions", "Concessions", fmt("%.2f of the reference", b.concessionPrice), b.concessionsByUser, b.concessionPrice, 0.05);
        row("merch", "Merchandise", fmt("%.2f of the reference", b.merchPrice), b.merchByUser, b.merchPrice, 0.05);
        p.blocks.push_back(lv);
    }
    p.blocks.push_back(why_block(w, me, {"budget_move", "budget_ask", "owner_budget", "owner_deal", "facility", "facility_project", "season_tickets", "budget_letter",
                                         "business_priority", "business_lever", "direction"},
                                 "What the money did"));
}

// ---- Business: the fans

void fans_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    Block f = table_block("What your fans are saying", {col("Date", 90), col("Who", 120), col("What")});
    for (const FanLine* l : fan_lines(w, me, 20)) f.rows.push_back({cell(date_label(l->day), Tone::Muted), cell(l->type, Tone::Muted), cell(l->text)});
    f.empty = "Nothing yet.";
    p.blocks.push_back(f);
    if (const RadioShow* r = latest_radio(w, me)) {
        Block rb = table_block("Talk radio, " + date_label(r->day), {col("Caller", 120), col("Said")});
        for (const auto& [who, said] : r->calls) rb.rows.push_back({cell(who, Tone::Muted), cell(said)});
        p.blocks.push_back(rb);
    }
}

} // namespace

bool people_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Team" && p.screen == "Locker room") {
        locker_page(s, p, a);
        return true;
    }
    if (p.section == "Business") {
        if (p.screen == "Owner") owner_page(s, p);
        else if (p.screen == "Finances") finances_page(s, p);
        else if (p.screen == "Fans") fans_page(s, p);
        else return false;
        return true;
    }
    return false;
}

bool people_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    const World& w = s.w();
    auto name = [&](const std::string& id) {
        const Player* pl = w.player(id);
        return pl ? pl->name() : id;
    };
    if (f[0] == "room" && f.size() >= 3) {
        if (f[1] == "meeting") msg = "Team meeting: " + s.meeting(f[2], "");
        else if (f[1] == "talk" && f.size() >= 4) {
            std::string reply;
            const std::string out = s.talk_to(f[2], f[3], &reply);
            msg = name(f[2]) + ": " + (out == "land" ? "it landed" : out == "backfire" ? "it backfired" : out == "nothing" ? "it didn't move him" : out) + (reply.empty() ? "" : " - \"" + reply + "\"");
        } else if (f[1] == "promise" && f.size() >= 4) {
            PromiseSpec sp;
            sp.commitment = f[3];
            const std::string err = s.promise(f[2], sp);
            msg = err.empty() ? "Promised " + name(f[2]) + ": " + f[3] : err;
        } else if (f[1] == "mentor" && f.size() >= 4) {
            const std::string err = s.mentor(f[2], f[3]);
            msg = err.empty() ? (f[3].empty() ? name(f[2]) + ": no mentor" : name(f[3]) + " mentors " + name(f[2])) : err;
        } else return false;
        return true;
    }
    if (f[0] == "owner" && f.size() >= 3 && f[1] == "talk") {
        const std::string out = s.owner_talk(f[2]);
        msg = out.empty() ? "You've used your asks this season" : out == "yes" ? "He said yes" : out == "no" ? "He said no" : "He said yes, if: " + out.substr(std::min<std::size_t>(out.size(), 7));
        return true;
    }
    if (f[0] == "budget" && f.size() >= 4) {
        if (f[1] == "move" && f.size() >= 5) {
            const std::string err = s.budget_move(f[2], f[3], std::stod(f[4]));
            msg = err.empty() ? "Moved $" + f[4] + "M" : err;
        } else if (f[1] == "ask") msg = "The owner: " + s.budget_ask_owner(f[2], std::stod(f[3]), 0.0);
        else return false;
        return true;
    }
    if (f[0] == "facility" && f.size() >= 3) {
        const std::string err = f[1] == "upgrade" ? s.facility_upgrade(f[2]) : s.facility_renovate(f[2]);
        msg = err.empty() ? "Project started" : err;
        return true;
    }
    if (f[0] == "direction" && f.size() >= 2) { // M8: "direction	<id>"
        const std::string err = s.set_direction(f[1]);
        msg = err.empty() ? "Direction: " + direction_label(w, f[1]) : err;
        return true;
    }
    if (f[0] == "biz" && f.size() >= 3) { // M8: "biz	priority	<id>[	0]" | "biz	lever	<lever>	<value>[	0]"
        const bool you = !(f.size() >= 5 && f[4] == "0") && !(f[1] == "priority" && f.size() >= 4 && f[3] == "0");
        std::string err;
        if (f[1] == "priority") err = s.set_business_priority(f[2], you);
        else if (f[1] == "lever" && f.size() >= 4) err = s.set_business_lever(f[2], std::stod(f[3]), you);
        else return false;
        msg = err.empty() ? (you ? "Set" : "Back with your business staff") : err;
        return true;
    }
    if (f[0] == "tickets" && f.size() >= 3) {
        if (f[1] == "take") msg = s.season_tickets_take_over(f[2] == "1").empty() ? "Done" : "Not now";
        else if (f[1] == "price" && f.size() >= 4) {
            const std::string err = s.season_ticket_price(f[2], std::stod(f[3]));
            msg = err.empty() ? "Price set" : err;
        } else return false;
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
