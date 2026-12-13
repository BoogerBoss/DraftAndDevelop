// M4 "Run the team week to week" (roadmap 2026-12-12): Home Practice, Training, Camp and Offseason plans; Team
// Development (the development report); Staff Hiring and Duties. Every screen reads your staff's view: ratings
// through the fog (shown_overall), growth by source by sign only (#30), the training line the Training tab shows.

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/duties.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/progression.h"
#include "footballmgmt/staff_career.h"
#include "pages_common.h"

namespace fmgmt::ui::pg {

namespace {

const Json& PJ(const World& w) { return w.practiceData; }

// A view's field as text (strings, numbers, bools; an object's "label"); "" when missing.
std::string js(const Json& j, const char* k)
{
    if (!j.is_object() || !j.contains(k)) return "";
    const Json& v = j.at(k);
    if (v.is_string()) return v.get<std::string>();
    if (v.is_number_integer()) return std::to_string(v.get<long long>());
    if (v.is_number()) return fmt("%.1f", v.get<double>());
    if (v.is_boolean()) return v.get<bool>() ? "yes" : "no";
    if (v.is_object()) return js(v, "label").empty() ? js(v, "text") : js(v, "label");
    return "";
}

Cell btn_cell(std::vector<Button> b)
{
    Cell c;
    c.buttons = std::move(b);
    return c;
}

std::string preset_label(const World& w, const std::string& id)
{
    const Json& PR = PJ(w).at("presets");
    return PR.contains(id) ? PR.at(id).value("label", id) : id;
}

std::vector<const Player*> my_players(const World& w, const std::string& me)
{
    std::vector<const Player*> out;
    for (const Status st : {Status::Roster, Status::PracticeSquad})
        for (const Player* p : w.on_team(me, st)) out.push_back(p);
    return out;
}

// ---- Practice: your standing week, each coming week, the rep plan, the camp programme, the weeks run

void practice_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    const TeamFile& tf = w.teams.at(me);
    stop_banner(s, p);
    const bool staff = tf.practicePlan.empty();
    p.blocks.push_back(text_block("", {span(staff ? "Your staff plan each week's practice (you set none)." : "You run practice: your standing week is " + preset_label(w, tf.practicePlan) +
                                                    (tf.practiceRepPlan.empty() ? "" : ", reps " + PJ(w).at("repPlans").at(tf.practiceRepPlan).value("label", tf.practiceRepPlan)) + ".",
                                            staff ? Tone::Muted : Tone::Good),
                                       span(practice_limits_line(w, me), Tone::Muted)}));
    std::vector<Button> wk;
    for (const auto& [id, x] : PJ(w).at("presets").items()) {
        if (id.rfind("camp_", 0) == 0 || id == "bye" || id == "short_week") continue;
        wk.push_back({x.value("label", id), act({"practice", "standing", id}), tf.practicePlan == id});
    }
    wk.push_back({"Staff plan", act({"practice", "standing", ""}), staff});
    p.blocks.push_back(buttons_block(wk, "Your standing week"));
    std::vector<Button> reps;
    for (const auto& [id, x] : PJ(w).at("repPlans").items()) reps.push_back({x.value("label", id), act({"practice", "reps", id}), tf.practiceRepPlan == id});
    reps.push_back({"The week's own", act({"practice", "reps", ""}), tf.practiceRepPlan.empty()});
    p.blocks.push_back(buttons_block(reps, "Reps (first team / second / scout)"));
    // the coming weeks
    Block t = table_block("The coming weeks", {col("Week", 60), col("Game", 150), col("Practice", 200), col("", 420)});
    const int n = static_cast<int>(w.year.weekGames.size());
    int shown = 0;
    for (int week = 1; week <= n && shown < 6; ++week) {
        if (w.year.weekGames[static_cast<std::size_t>(week - 1)] < w.today) continue;
        ++shown;
        const Game* g = nullptr;
        for (const auto& x : w.season.schedule.games)
            if (x.week == week && (x.home == me || x.away == me)) g = &x;
        PracticeWeek own;
        std::string why;
        const bool mine = own_practice_week(w, me, week, own, &why);
        const std::string label = mine ? preset_label(w, own.preset) + (tf.practiceWeeks.count(week) ? " (this week's own)" : "") : why.empty() ? "Staff plan" : "Staff plan: yours " + why;
        Cell b;
        if (practice_week_locked(w, week)) { // under way: what it opened with
            t.rows.push_back({cell(std::to_string(week)), cell(g ? (g->home == me ? "vs " + team_name(w, g->away) : "at " + team_name(w, g->home)) : "Bye", g ? Tone::Plain : Tone::Muted),
                              cell(label, mine ? Tone::Good : Tone::Muted), cell("under way: locked", Tone::Muted)});
            continue;
        }
        for (const char* id : {"standard", "no_pads", "recovery", "development"})
            b.buttons.push_back({preset_label(w, id), act({"practice", "week", std::to_string(week), id}), tf.practiceWeeks.count(week) && tf.practiceWeeks.at(week) == id});
        if (tf.practiceWeeks.count(week)) b.buttons.push_back({"Clear", act({"practice", "week", std::to_string(week), ""})});
        t.rows.push_back({cell(std::to_string(week)), cell(g ? (g->home == me ? "vs " + team_name(w, g->away) : "at " + team_name(w, g->home)) : "Bye", g ? Tone::Plain : Tone::Muted),
                          cell(label, mine ? Tone::Good : Tone::Muted), b});
    }
    t.empty = "No regular-season weeks left this season.";
    p.blocks.push_back(t);
    // camp
    std::vector<Button> camp;
    for (const auto& [id, x] : PJ(w).at("camp").at("programmes").items()) {
        (void)x;
        std::string lab = id;
        if (!lab.empty()) lab[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(lab[0])));
        camp.push_back({lab, act({"practice", "camp", id}), tf.campProgramme == id});
    }
    p.blocks.push_back(buttons_block(camp, tf.campProgrammeSet ? "Camp programme (yours)" : "Camp programme (the staff's default until you pick)"));
    // the weeks run
    Block log = table_block("This season's practice", {col("Week", 60), col("Week run", 180), col("Grade", 70, true), col("Full / limited / out", 160, true), col("Injuries", 80, true)});
    for (auto it = tf.practiceLog.rbegin(); it != tf.practiceLog.rend() && log.rows.size() < 8; ++it)
        log.rows.push_back({cell(it->week ? std::to_string(it->week) : "Camp"), cell(preset_label(w, it->kind)), cell(fmt("%.1f", it->meanGrade)),
                            cell(fmt("%d / %d / %d", it->full, it->limited, it->dnp), Tone::Muted), cell(std::to_string(it->injuries), it->injuries ? Tone::Warn : Tone::Muted)});
    log.empty = "No practice weeks run yet this season.";
    p.blocks.push_back(log);
}

// ---- Training: each player's individual option (#133)

void training_page(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const std::string who = arg(a, "player");
    if (!who.empty()) { // one player's options
        const Json t = s.training(who);
        const Player* pl = w.player(who);
        if (pl && t.is_object()) {
            Block h = text_block(pl->position + " " + pl->name(), {span("Now: " + (js(t, "label").empty() ? std::string("none") : js(t, "label")) +
                                                                       (js(t, "setBy").empty() ? "" : " (set by " + js(t, "setBy") + ")"))});
            if (t.contains("line")) h.text.push_back(span(js(t, "line"), Tone::Good));
            if (t.contains("suggestion")) h.text.push_back(span("His coaches suggest " + js(t["suggestion"], "option") + ": " + js(t["suggestion"], "reason"), Tone::Muted));
            p.blocks.push_back(h);
            std::vector<Button> b{{"His coaches' pick", act({"training", "set", who, "staff"})}, {"None", act({"training", "set", who, ""})}};
            for (const auto& o : t.value("offered", Json::array())) b.push_back({js(o, "label"), act({"training", "set", who, js(o, "id")}), js(o, "id") == js(t, "option")});
            p.blocks.push_back(buttons_block(b, "His option"));
            p.blocks.push_back(buttons_block({{"Back to the team", "arg:player="}}));
            return;
        }
    }
    Block t = table_block("Individual training (one option a player; his coaches' pick unless you set it)", {col("Player"), col("Option", 150), col("Set by", 70), col("This season", 260), col("", 90)});
    for (const Player* pl : my_players(w, me)) {
        const Json j = s.training(pl->id);
        const std::string lab = js(j, "label");
        t.rows.push_back({player_cell(w, pl->id, true), cell(lab.empty() ? "none" : lab, lab.empty() ? Tone::Muted : Tone::Plain), cell(js(j, "setBy"), Tone::Muted),
                          cell(js(j, "line"), Tone::Muted), btn_cell({{"Change", "arg:player=" + pl->id}})});
    }
    p.blocks.push_back(t);
}

// ---- Camp: the theme (#127) and the position battles

void camp_page(const GameSession& s, Page& p)
{
    stop_banner(s, p);
    const Json v = s.camp_theme();
    Block h = text_block("Camp theme", {});
    if (v.value("named", false)) h.text.push_back(span("This camp: " + js(v, "label") + " (named by " + js(v, "by") + ")", Tone::Good, true));
    else h.text.push_back(span(v.value("pickOpen", false) ? "Pick this camp's theme before camp opens; your head coach's suggestion stands if you don't." : "The pick opens a week before camp.", Tone::Muted));
    if (v.contains("suggestion") && !v["suggestion"].empty()) h.text.push_back(span("Your head coach suggests " + js(v["suggestion"], "label") + ": " + js(v["suggestion"], "reason"), Tone::Muted));
    if (!js(v, "pick").empty()) h.text.push_back(span("Your pick: " + js(v, "pick")));
    if (!js(v, "report").empty()) h.text.push_back(span(js(v, "report")));
    p.blocks.push_back(h);
    if (v.value("pickOpen", false)) {
        Block t = table_block("Themes", {col("Theme", 170), col("What it does"), col("", 90)});
        for (const auto& th : v.value("themes", Json::array()))
            t.rows.push_back({cell(js(th, "label"), Tone::Plain, true), cell(js(th, "text"), Tone::Muted),
                              btn_cell({{"Pick", act({"camp", "theme", js(th, "id")}), js(th, "id") == js(v, "pick")}})});
        p.blocks.push_back(t);
    }
    Block b = table_block("Position battles", {col("Spot", 150), col("Players"), col("Leader (your coach's read)", 200)});
    for (const auto& x : v.value("battles", Json::array())) {
        std::string names;
        for (const auto& pl : x.value("players", Json::array())) names += (names.empty() ? "" : ", ") + js(pl, "name");
        b.rows.push_back({cell(js(x, "package") + " " + js(x, "slot")), cell(names), cell(js(x, "read"), Tone::Muted)});
    }
    b.empty = "No position battles named.";
    p.blocks.push_back(b);
}

// ---- Offseason plans (#128)

void offseason_plans_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    stop_banner(s, p);
    const Json v = s.offseason_plans();
    const bool open = v.value("open", false);
    p.blocks.push_back(text_block("", {span(open ? "Plans are open: set each player's, or one for a group." : "Plans open at your season's end (after your futures to-do) and run to the end of OTAs.",
                                            open ? Tone::Good : Tone::Muted)}));
    if (open) p.blocks.push_back(buttons_block({{"Everyone: their coaches' picks", act({"oplan", "group", "", "staff"})}}));
    Block t = table_block("Offseason plans", {col("Player"), col("Plan", 170), col("Set by", 70), col("Coaches suggest", 220), col("Result", 120), col("", 300)});
    for (const auto& r : v.value("players", Json::array())) {
        const std::string id = js(r, "player");
        Cell b;
        if (open) {
            b.buttons.push_back({"Coaches' pick", act({"oplan", "set", id, "staff", "0"})});
            if (r.contains("weightGoals") && r["weightGoals"].is_array())
                for (const auto& g : r["weightGoals"]) {
                    const int lb = g.is_number() ? g.get<int>() : g.is_object() ? g.value("lb", 0) : 0;
                    if (std::abs(lb) == 6) b.buttons.push_back({fmt("%+d lb", lb), act({"oplan", "set", id, "weight", std::to_string(lb)})});
                }
            b.buttons.push_back({"None", act({"oplan", "set", id, "", "0"})});
        }
        std::string sug;
        if (r.contains("suggestion") && r["suggestion"].is_object()) sug = js(r["suggestion"], "label").empty() ? js(r["suggestion"], "option") : js(r["suggestion"], "label");
        t.rows.push_back({player_cell(w, id, true), cell(js(r, "label").empty() ? js(r, "option") : js(r, "label")), cell(js(r, "setBy"), Tone::Muted), cell(sug, Tone::Muted),
                          cell(js(r, "result")), b});
    }
    t.empty = "No players.";
    p.blocks.push_back(t);
}

// ---- Development: why each player grew (or fell back) this season

void development_page(const GameSession& s, Page& p)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    p.blocks.push_back(text_block("", {span("This season's growth by source (shown by sign: what lifted him, what held him back), his individual training, and his last practice grade as your coach read it.",
                                            Tone::Muted)}));
    Block t = table_block("Development report", {col("Player"), col("Read", 60, true), col("Development", 150), col("Grew from", 200), col("Held back by", 150), col("Training", 260)});
    for (const Player* pl : my_players(w, me)) {
        const PlayerFile& f = w.files.at(pl->id);
        std::string up, down;
        for (const auto& [k, v] : f.devSources) {
            if (v > 0.05) up += (up.empty() ? "" : ", ") + k;
            else if (v < -0.05) down += (down.empty() ? "" : ", ") + k;
        }
        const Json tr = s.training(pl->id);
        t.rows.push_back({player_cell(w, pl->id, true), cell(shown_overall_text(w, *pl)), cell(read_development_label(w, w.userTeam, *pl), Tone::Muted), cell(up.empty() ? "-" : up, up.empty() ? Tone::Muted : Tone::Good),
                          cell(down.empty() ? "-" : down, down.empty() ? Tone::Muted : Tone::Warn), cell(js(tr, "line"), Tone::Muted)});
    }
    p.blocks.push_back(t);
}

// ---- Hiring: your open seats, the candidates, your staff

void hiring_page(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const bool staff = s.roster_delegated("hiring");
    p.blocks.push_back(text_block("", {span(staff ? "Your staff fill your open seats." : "You hire: an open seat stays open until you fill it (if camp opens with one still open, your staff fill it).",
                                            staff ? Tone::Muted : Tone::Good)}));
    p.blocks.push_back(buttons_block({{staff ? "Take hiring back" : "Hand hiring to your staff", act({"roster", "delegate", "hiring", staff ? "0" : "1"})}}));
    const auto open = s.open_seats();
    std::string role = arg(a, "role", open.empty() ? "" : open.front());
    if (!open.empty()) {
        std::vector<Button> b;
        for (const auto& r : open) b.push_back({r, "arg:role=" + r, r == role});
        p.blocks.push_back(buttons_block(b, fmt("Open seats (%zu)", open.size())));
    }
    if (!role.empty()) {
        Block c = table_block("Candidates: " + role, {col("Name", 180), col("Now", 160), col("Age", 46, true), col("Reputation", 110), col("Fit (perceived)", 100, true), col("Asks", 100, true), col("", 80)});
        for (const Staff* x : s.hire_candidates(role))
            c.rows.push_back({cell(x->name(), Tone::Plain, true), cell(x->teamId.empty() ? "out of work" : x->role + ", " + team_name(w, x->teamId), Tone::Muted), cell(std::to_string(x->age)),
                              cell(reputation_word(w, x->reputation)), cell(fmt("%.0f", perceived_fit(w, *x, role))), cell(money(market_value(w, *x, role))),
                              btn_cell({{"Hire", act({"staff", "hire", x->id, role}), false, true, true}})});
        c.empty = "Nobody available for this role now.";
        p.blocks.push_back(c);
    }
    Block mine = table_block("Your staff", {col("Name", 180), col("Role", 200), col("Age", 46, true), col("Deal to", 70, true), col("", 80)});
    for (const auto& x : w.st.staff) {
        if (x.teamId != me) continue;
        Cell b;
        if (x.role != "General manager" && !x.leaving) b.buttons = {{"Fire", act({"staff", "fire", x.id})}};
        mine.rows.push_back({cell(x.name()), cell(x.role + (x.leaving ? " (leaving)" : ""), x.leaving ? Tone::Warn : Tone::Plain), cell(std::to_string(x.age)), cell(std::to_string(x.contractEnd), Tone::Muted), b});
    }
    p.blocks.push_back(mine);
}

// ---- Duties: who coaches what (04 A4)

void duties_page(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    stop_banner(s, p);
    const std::string sel = arg(a, "duty");
    const TeamFile& tf = w.teams.at(me);
    Block t = table_block("Coaching duties", {col("Duty", 220), col("Held by"), col("Set by", 70), col("", 160)});
    for (const auto& d : duty_defs(w)) {
        std::string names;
        for (const Staff* x : duty_holders(w, me, d.id)) names += (names.empty() ? "" : ", ") + x->name() + " (" + x->role + ")";
        Cell b;
        b.buttons = {{"Choose", "arg:duty=" + d.id, d.id == sel}};
        if (tf.userDuties.count(d.id)) b.buttons.push_back({"Staff's", act({"duty", "clear", d.id})});
        t.rows.push_back({cell(d.label, Tone::Plain, d.id == sel), cell(names.empty() ? "uncovered" : names, names.empty() ? Tone::Warn : Tone::Plain),
                          cell(tf.userDuties.count(d.id) ? "you" : "staff", Tone::Muted), b});
    }
    p.blocks.push_back(t);
    if (const DutyDef* d = sel.empty() ? nullptr : duty_def(w, sel)) {
        Block c = table_block("Give " + d->label + " to", {col("Coach", 180), col("Role", 200), col("Load", 100), col("", 200)});
        std::set<std::string> holders;
        for (const Staff* x : duty_holders(w, me, d->id)) holders.insert(x->id);
        for (const auto& x : w.st.staff) {
            if (x.teamId != me || !is_coach(w, x)) continue;
            Cell b;
            b.buttons = {{"Him alone", act({"duty", "set", d->id, x.id})}};
            if (d->shareable && !holders.count(x.id)) {
                std::string ids = x.id;
                for (const auto& h : holders) ids += "," + h;
                b.buttons.push_back({"Add him", act({"duty", "set", d->id, ids})});
            }
            c.rows.push_back({cell(x.name(), Tone::Plain, holders.count(x.id) > 0), cell(x.role, Tone::Muted), cell(load_word(w, x)), b});
        }
        p.blocks.push_back(c);
    }
}

} // namespace

bool running_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section == "Home") {
        if (p.screen == "Practice") practice_page(s, p);
        else if (p.screen == "Training") training_page(s, p, a);
        else if (p.screen == "Camp") camp_page(s, p);
        else if (p.screen == "Offseason plans") offseason_plans_page(s, p);
        else return false;
        return true;
    }
    if (p.section == "Team" && p.screen == "Development") {
        development_page(s, p);
        return true;
    }
    if (p.section == "Staff") {
        if (p.screen == "Hiring") hiring_page(s, p, a);
        else if (p.screen == "Duties") duties_page(s, p, a);
        else return false;
        return true;
    }
    return false;
}

bool running_act(GameSession& s, const std::string& screen, const std::vector<std::string>& f, std::string& msg)
{
    (void)screen;
    const World& w = s.w();
    auto done = [&](const std::string& err, const std::string& ok) { msg = err.empty() ? ok : err; };
    auto name = [&](const std::string& id) {
        const Player* pl = w.player(id);
        return pl ? pl->name() : id;
    };
    if (f[0] == "practice" && f.size() >= 3) {
        if (f[1] == "standing") done(s.set_practice(f[2]), f[2].empty() ? "Practice handed to your staff" : "Your standing week: " + preset_label(w, f[2]));
        else if (f[1] == "reps") done(s.set_rep_plan(f[2]), "Reps set");
        else if (f[1] == "camp") done(s.set_camp_programme(f[2]), "Camp programme: " + f[2]);
        else if (f[1] == "week" && f.size() >= 4) done(s.set_practice_week(std::stoi(f[2]), f[3]), f[3].empty() ? "Week " + f[2] + ": back to your standing week" : "Week " + f[2] + ": " + preset_label(w, f[3]));
        else return false;
        return true;
    }
    if (f[0] == "training" && f.size() >= 4 && f[1] == "set") {
        done(s.set_training(f[2], f[3]), name(f[2]) + ": training set");
        return true;
    }
    if (f[0] == "camp" && f.size() >= 3 && f[1] == "theme") {
        done(s.set_camp_theme(f[2]), "Camp theme picked");
        return true;
    }
    if (f[0] == "oplan" && f.size() >= 4) {
        if (f[1] == "group") done(s.apply_offseason_plan(f[2], f[3]), "Plans set");
        else if (f[1] == "set" && f.size() >= 5) done(s.set_offseason_plan(f[2], f[3], std::stoi(f[4])), name(f[2]) + ": plan set");
        else return false;
        return true;
    }
    if (f[0] == "staff" && f.size() >= 3) {
        if (f[1] == "hire" && f.size() >= 4) {
            const Staff* x = find_staff(w, f[2]);
            const std::string who = x ? x->name() : f[2];
            done(s.hire(f[2], f[3]), who + " hired: " + f[3]);
        } else if (f[1] == "fire") {
            const Staff* x = find_staff(w, f[2]);
            const std::string who = x ? x->name() : f[2];
            done(s.fire(f[2]), who + " fired: his seat is open");
        } else return false;
        return true;
    }
    if (f[0] == "duty" && f.size() >= 3) {
        if (f[1] == "clear") done(s.set_duty(f[2], {}), "Back to your staff's layout");
        else if (f[1] == "set" && f.size() >= 4) {
            std::vector<std::string> ids;
            std::string cur;
            for (const char c : f[3] + ",") {
                if (c == ',') {
                    if (!cur.empty()) ids.push_back(cur);
                    cur.clear();
                } else cur += c;
            }
            done(s.set_duty(f[2], ids), "Duty set");
        } else return false;
        return true;
    }
    return false;
}

} // namespace fmgmt::ui::pg
