// M7 settings pages (screen_pages.h; docs/design/09-ui-flow.md Segment 7): the settings menu (7a), new league setup
// (7b) and the saves' rename and delete (7c). Only what the game has is offered; the rest of 7a's list is named as
// "not built yet" so nobody looks for it.

#include <algorithm>
#include <filesystem>
#include <map>
#include <random>

#include "footballmgmt/committee.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/league.h"
#include "footballmgmt/rules.h"
#include "footballmgmt/settings.h"
#include "pages_common.h"

namespace fmgmt::ui {

using namespace pg;

namespace {

std::string pct(double v) { return fmt("%.0f %%", v * 100); }

// The rules presets in the data folder with their names, read once a folder.
std::vector<std::pair<std::string, std::string>> preset_names(const std::string& dataDir)
{
    static std::map<std::string, std::vector<std::pair<std::string, std::string>>> cache;
    auto& out = cache[dataDir];
    if (!out.empty()) return out;
    try {
        const DataDir dir = dataDir.empty() ? DataDir() : DataDir(dataDir);
        for (const auto& id : rule_presets(dir)) {
            try {
                out.push_back({id, load_rules(dir, id).name});
            } catch (...) {
            }
        }
    } catch (...) {
    }
    return out;
}

std::string config_rules(const std::string& dataDir, const std::string& config)
{
    try {
        const DataDir dir = dataDir.empty() ? DataDir() : DataDir(dataDir);
        return dir.load("league/configs/" + config + ".json").value("rules", "classic-pro");
    } catch (...) {
        return "classic-pro";
    }
}

std::string preset_label(const std::string& dataDir, const std::string& id)
{
    for (const auto& [k, n] : preset_names(dataDir))
        if (k == id) return n;
    return id;
}

Button choice(const std::string& label, const std::string& key, const std::string& value, const std::string& cur, bool enabled = true)
{
    Button b{label, "arg:" + key + "=" + value, value == cur};
    b.enabled = enabled;
    return b;
}

Block input_block(std::string title, std::string text, std::string value, std::vector<Button> bs)
{
    Block b;
    b.kind = Block::Kind::Input;
    b.title = std::move(title);
    if (!text.empty()) b.text.push_back(span(std::move(text), Tone::Muted));
    b.input = std::move(value);
    b.buttons = std::move(bs);
    return b;
}

void row(Block& t, const std::string& what, const std::string& value, const std::string& note, Tone tone = Tone::Plain)
{
    t.rows.push_back({cell(what), cell(value, tone, true), cell(note, Tone::Muted)});
}

} // namespace

// ------------------------------------------------------------------ 7a the settings menu

Page settings_page(const GameSession* s, const AppSettings& app, const std::string& tab0, const PageArgs& a)
{
    (void)a;
    Page p;
    p.section = "Settings";
    const std::string tab = s ? (tab0.empty() ? "League" : tab0) : "App";
    p.screen = tab;
    std::vector<Button> tabs;
    for (const char* t : {"League", "Game", "App"}) {
        Button b{t, std::string("go:Settings/") + t, tab == t};
        b.enabled = s || std::string(t) == "App";
        tabs.push_back(b);
    }
    p.blocks.push_back(buttons_block(tabs));

    if (tab == "League" && s) {
        const World& w = s->w();
        const SessionOptions& o = s->options();
        p.blocks.push_back(text_block("", {span("This save's league. Everything here was picked at setup and locked when the save started: rules then "
                                                "change only by the competition committee's votes (or Commissioner mode).",
                                                Tone::Muted)}));
        Block t = table_block("League", {col("Setting", 220), col("This save", 260), col("")});
        const LeaguePreset* lp = league_preset(o.leaguePreset);
        row(t, "League", w.L.configName, w.L.configDescription);
        row(t, "Season", fmt("%d games, %d preseason", w.rules.leagueAndCap.seasonGames, w.rules.leagueAndCap.preseasonGames),
            lp ? "League preset: " + lp->name : "the league's own format");
        row(t, "Rules", w.rules.name, o.rules.empty() ? "the league's own preset" : "picked at setup");
        row(t, "Difficulty", difficulty_name(w.dir.root(), o.difficulty), "management and on-field: one level for now");
        row(t, "Seed", std::to_string(o.seed), "the same seed and choices make the same league");
        row(t, "Commissioner mode", w.committee.commissionerMode ? "On (permanent badge)" : "Off", "turned on by overriding a committee vote");
        p.blocks.push_back(t);
        Block r = table_block("Realism sliders", {col("Slider", 220), col("This save", 260), col("")});
        const Sliders& sl = w.rules.sliders;
        row(r, "Injuries", sl.injuries ? pct(sl.injuryRate) : "Off", "100 % is realistic");
        row(r, "Penalties", pct(sl.penaltyRate), "");
        row(r, "Fatigue", sl.fatigue ? pct(sl.fatigueRate) : "Off", "");
        row(r, "Rust", pct(sl.rustStrength), "");
        row(r, "Official errors", pct(sl.officialErrorRate), "can only be lowered");
        row(r, "Weather", sl.weather ? "On" : "Off", "");
        row(r, "Betting lines", sl.bettingLines ? "On" : "Off", "the book's lines, futures and every mention");
        p.blocks.push_back(r);
        p.blocks.push_back(buttons_block({{"The rulebook (Handbook)", "go:Handbook/Rulebook"}}));
        p.blocks.push_back(text_block("Not built yet", {span("Business layer switch, gameplay sliders, Events, and difficulty levels past Standard "
                                                             "(the Difficulty and Settings Bible is a stub).",
                                                             Tone::Muted)}));
    } else if (tab == "Game" && s) {
        const SessionOptions& o = s->options();
        p.blocks.push_back(text_block("", {span("This save, any time.", Tone::Muted)}));
        Block g = table_block("First-season guidance", {col("", 0), col("", 360)});
        Cell on;
        on.buttons.push_back({"On", act({"game", "hints", "on"}), o.hints});
        on.buttons.push_back({"Off", act({"game", "hints", "off"}), !o.hints});
        g.rows.push_back({cell("A short hint the first time you reach each major stop (game day, the trade deadline, expiring contracts, free "
                               "agency, the draft, the preseason plan, the cut-down)."),
                          on});
        Cell again;
        again.buttons.push_back({fmt("Show them again (%d seen)", static_cast<int>(o.hintsSeen.size())), act({"game", "hints", "reset"})});
        again.buttons.back().enabled = !o.hintsSeen.empty();
        g.rows.push_back({cell("Hints you've closed stay closed; this brings them all back.", Tone::Muted), again});
        p.blocks.push_back(g);
        Block d = table_block("Delegation", {col("", 0), col("", 360)});
        Cell dl;
        dl.buttons.push_back({"Staff > Duties", "go:Staff/Duties"});
        d.rows.push_back({cell(fmt("Every area starts yours. %d handed to your staff so far: hand more from the staff pop-up or take them back from the to-do list.",
                                   static_cast<int>(s->delegated().size()))),
                          dl});
        p.blocks.push_back(d);
        p.blocks.push_back(text_block("Save points", {span("Autosaves at every stop (three slots in turn); no week rewind (7c).", Tone::Muted)}));
        p.blocks.push_back(text_block("Not built yet", {span("Game-day involvement defaults, what stops Continue, alert muting, the untimed draft "
                                                             "switch and free-agency step length.",
                                                             Tone::Muted)}));
    } else {
        p.blocks.push_back(text_block("", {span("Every save. Kept in the settings file in your documents folder.", Tone::Muted)}));
        Block t = table_block("Display", {col("", 0), col("", 420)});
        Cell sc;
        for (int v : {90, 100, 110, 125}) sc.buttons.push_back({fmt("%d %%", v), act({"app", "uiScale", std::to_string(v)}), app.uiScale == v});
        t.rows.push_back({cell("UI scale: the size of every screen's text and controls."), sc});
        Cell mo;
        mo.buttons.push_back({"Day by day", act({"app", "reduceMotion", "off"}), !app.reduceMotion});
        mo.buttons.push_back({"Straight to the stop", act({"app", "reduceMotion", "on"}), app.reduceMotion});
        t.rows.push_back({cell("Continue: walk the calendar a day at a time, or go straight to the next stop."), mo});
        Cell hn;
        hn.buttons.push_back({"On", act({"app", "hintsForNewSaves", "on"}), app.hintsForNewSaves});
        hn.buttons.push_back({"Off", act({"app", "hintsForNewSaves", "off"}), !app.hintsForNewSaves});
        t.rows.push_back({cell("First-season guidance for a new league (each save has its own switch on the Game tab)."), hn});
        p.blocks.push_back(t);
        Block u = table_block("Units", {col("", 0), col("", 420)});
        u.rows.push_back({cell("Yards and pounds."), cell("Fixed", Tone::Muted)});
        p.blocks.push_back(u);
        p.blocks.push_back(buttons_block({{"Reset to default", act({"app", "reset", ""})}}));
        p.blocks.push_back(text_block("Not built yet", {span("Text size, resolution and 3D graphics, audio, key bindings, accessibility "
                                                             "(shapes beside colors, subtitles), language.",
                                                             Tone::Muted)}));
    }
    return p;
}

namespace pg {

// Game-tab commands and the hints' buttons: true when it was theirs.
bool settings_act(GameSession& s, const std::vector<std::string>& f, std::string& msg)
{
    if (f[0] == "game" && f.size() >= 3 && f[1] == "hints") {
        if (f[2] == "reset") {
            SessionOptions& o = const_cast<SessionOptions&>(s.options());
            o.hintsSeen.clear();
            msg = "The first-season hints will show again";
        } else {
            s.set_hints(f[2] == "on");
            msg = f[2] == "on" ? "First-season guidance on" : "First-season guidance off";
        }
        return true;
    }
    if (f[0] == "hint" && f.size() >= 2) { // the hint pop-up: "hint\tseen\t<id>" | "hint\toff\t<id>"
        if (f.size() >= 3) s.hint_seen(f[2]);
        if (f[1] == "off") s.set_hints(false);
        msg = f[1] == "off" ? "First-season guidance off (Settings > Game turns it back on)" : "";
        return true;
    }
    return false;
}

// The hint due at this stop as a pop-up (after any staff pop-up)
void hint_popup(const GameSession& s, std::vector<Popup>& out)
{
    const std::string id = s.open_hint();
    const Hint* h = id.empty() ? nullptr : hint_for(id);
    if (!h) return;
    Popup u;
    u.kind = "hint";
    u.title = h->title;
    for (const auto& l : h->lines) u.lines.push_back(span(l));
    u.lines.push_back(span("Hints can be turned off here or in Settings > Game.", Tone::Muted));
    u.buttons.push_back({"Got it", act({"hint", "seen", id}), false, true, true});
    if (!h->more.empty()) u.buttons.push_back({"More in the Handbook", h->more});
    u.buttons.push_back({"Turn hints off", act({"hint", "off", id})});
    out.push_back(u);
}

} // namespace pg

// ------------------------------------------------------------------ 7b new league setup

SetupChoice setup_choice(const PageArgs& a, bool hintsDefault)
{
    SetupChoice c;
    c.config = arg(a, "config", c.config);
    c.name = arg(a, "name");
    c.rules = arg(a, "rules");
    c.leaguePreset = arg(a, "leaguePreset");
    c.difficulty = arg(a, "difficulty", c.difficulty);
    c.start = arg(a, "start");
    if (c.start != "just_hired") c.start.clear();
    c.hints = arg(a, "hints", hintsDefault ? "on" : "off") == "on";
    try {
        const std::string sd = arg(a, "seed");
        if (!sd.empty()) c.seed = std::stoull(sd);
    } catch (...) {
    }
    if (c.config != "default-32") c.leaguePreset.clear(); // the presets are 32-team formats (a smaller league keeps its own)
    return c;
}

Page setup_page(const PageArgs& a, const std::string& dataDir, const std::vector<std::string>& configs)
{
    Page p;
    p.section = "Setup";
    const std::vector<std::string> steps = {"You", "League", "Rules", "Your experience", "Delegation", "Summary"};
    std::string step = arg(a, "step", "You");
    if (std::find(steps.begin(), steps.end(), step) == steps.end()) step = "You";
    p.screen = step;
    const SetupChoice c = setup_choice(a, arg(a, "hintsDefault", "on") == "on");
    const std::string cfgRules = config_rules(dataDir, c.config);
    const std::string rulesId = c.rules.empty() ? cfgRules : c.rules;
    p.banner = "New league";
    p.bannerText.push_back(span("Every step has a default: Start with defaults goes straight to the summary. Your team is picked once the league is built.", Tone::Muted));
    p.blocks.push_back(tabs("step", steps, step));

    std::size_t at = 0;
    while (steps[at] != step) ++at;
    auto nav = [&](bool last) {
        std::vector<Button> bs;
        if (at > 0) bs.push_back({"Back", "arg:step=" + steps[at - 1]});
        if (!last) {
            Button n{"Next", "arg:step=" + steps[at + 1]};
            n.primary = true;
            bs.push_back(n);
            bs.push_back({"Start with defaults", "arg:step=Summary"});
        }
        p.blocks.push_back(buttons_block(bs));
        if (!last) p.face.push_back({"Next", "arg:step=" + steps[at + 1]});
    };

    if (step == "You") {
        p.blocks.push_back(input_block("You", "Your name as President of Football Operations (optional).", c.name, {{"Set name", "arg:name="}}));
        nav(false);
    } else if (step == "League") {
        std::vector<Button> lc;
        for (const auto& id : configs) lc.push_back(choice(id, "config", id, c.config));
        if (lc.size() > 1) p.blocks.push_back(buttons_block(lc, "League"));
        std::vector<Button> pr{choice("As this league is set up", "leaguePreset", "", c.leaguePreset)};
        for (const auto& lp : league_presets()) pr.push_back(choice(lp.name + ": " + lp.description, "leaguePreset", lp.id, c.leaguePreset, c.config == "default-32"));
        p.blocks.push_back(buttons_block(pr, "League preset"));
        if (c.config != "default-32") p.blocks.push_back(text_block("", {span("The presets are 32-team formats; this league keeps its own season.", Tone::Muted)}));
        std::random_device rd;
        const std::string rnd = std::to_string(rd() % 100000);
        p.blocks.push_back(input_block("Seed", "The league's seed: the same seed and choices make the same league.", std::to_string(c.seed),
                                       {{"Set seed", "arg:seed="}, {"Random", "arg:seed=" + rnd}}));
        nav(false);
    } else if (step == "Rules") {
        std::vector<Button> rs;
        for (const auto& [id, name] : preset_names(dataDir)) { // the league's own preset is the empty choice
            Button b{name + (id == cfgRules ? " (this league's)" : ""), "arg:rules=" + (id == cfgRules ? std::string() : id), id == rulesId};
            rs.push_back(b);
        }
        Button custom{"Custom", ""};
        custom.enabled = false;
        rs.push_back(custom);
        p.blocks.push_back(buttons_block(rs, "Rules preset"));
        p.blocks.push_back(text_block("", {span("Rules lock when the save starts; after that they change only by the competition committee's votes. "
                                                "Custom rules aren't built yet.",
                                                Tone::Muted)}));
        try {
            const DataDir dir = dataDir.empty() ? DataDir() : DataDir(dataDir);
            const Rules r = load_rules(dir, rulesId);
            p.blocks.push_back(text_block(r.name, {span(r.description)}));
        } catch (...) {
        }
        nav(false);
    } else if (step == "Your experience") {
        std::vector<Button> ds;
        for (const auto& d : difficulty_levels(dataDir)) ds.push_back(choice(d.name, "difficulty", d.id, c.difficulty, d.available));
        p.blocks.push_back(buttons_block(ds, "Difficulty"));
        for (const auto& d : difficulty_levels(dataDir))
            if (d.id == c.difficulty) p.blocks.push_back(text_block("", {span(d.description, Tone::Muted)}));
        p.blocks.push_back(buttons_block({choice("On", "hints", "on", c.hints ? "on" : "off"), choice("Off", "hints", "off", c.hints ? "on" : "off")},
                                         "First-season guidance"));
        p.blocks.push_back(buttons_block({choice("Pick your team", "start", "", c.start), choice("Just hired: start out of work on Black Monday", "start", "just_hired", c.start)},
                                         "Start point"));
        p.blocks.push_back(text_block("", {span("Realism sliders and Events stay at the league's defaults (not built as choices yet). Everything here but the "
                                                "guidance locks when the save starts.",
                                                Tone::Muted)}));
        nav(false);
    } else if (step == "Delegation") {
        p.blocks.push_back(text_block("Delegation", {span("Every area starts yours. Whenever your staff would act for your club in an area you haven't handed "
                                                          "them, a pop-up asks first: their fix this once, hand them the area, or leave it to you."),
                                                     span("The Hands-on / Balanced / President presets aren't built yet.", Tone::Muted)}));
        nav(false);
    } else {
        Block t = table_block("Summary", {col("", 200), col("", 0), col("", 90)});
        auto line = [&](const std::string& what, const std::string& v, const std::string& stepName) {
            Cell e;
            e.buttons.push_back({"Edit", "arg:step=" + stepName});
            t.rows.push_back({cell(what, Tone::Muted), cell(v, Tone::Plain, true), e});
        };
        const LeaguePreset* lp = league_preset(c.leaguePreset);
        line("You", c.name.empty() ? "(no name)" : c.name, "You");
        line("League", c.config, "League");
        line("Season", lp ? lp->name + ": " + lp->description : "as this league is set up", "League");
        line("Seed", std::to_string(c.seed), "League");
        line("Rules", preset_label(dataDir, rulesId) + " (locked when the save starts)", "Rules");
        line("Difficulty", difficulty_name(dataDir, c.difficulty), "Your experience");
        line("First-season guidance", c.hints ? "On" : "Off", "Your experience");
        line("Start point", c.start == "just_hired" ? "Just hired (out of work)" : "Pick your team", "Your experience");
        p.blocks.push_back(t);
        Button go{c.start == "just_hired" ? "Build the league" : "Build the league and pick your team", act({"setup", "start"})};
        go.primary = true;
        p.blocks.push_back(buttons_block({{"Back", "arg:step=Delegation"}, go}));
        p.face.push_back({"Build", go.action});
    }
    return p;
}

// ------------------------------------------------------------------ 7c saves: rename and delete

std::string save_rename(const std::string& path, const std::string& newName)
{
    namespace fs = std::filesystem;
    std::string clean;
    for (char ch : newName)
        if (std::isalnum(static_cast<unsigned char>(ch)) || ch == ' ' || ch == '-' || ch == '_') clean += ch;
    while (!clean.empty() && clean.back() == ' ') clean.pop_back();
    while (!clean.empty() && clean.front() == ' ') clean.erase(clean.begin());
    if (clean.empty()) return "type a name (letters, digits, spaces, - and _)";
    std::error_code ec;
    const fs::path from = fs::path(path);
    if (!fs::exists(from, ec)) return "that save isn't there any more";
    const fs::path to = from.parent_path() / fs::path(clean + from.extension().string());
    if (to == from) return "";
    if (fs::exists(to, ec)) return "a save called " + clean + " already exists";
    fs::rename(from, to, ec);
    return ec ? "couldn't rename: " + ec.message() : "";
}

std::string save_delete(const std::string& path)
{
    namespace fs = std::filesystem;
    std::error_code ec;
    const fs::path f = fs::path(path);
    if (!fs::exists(f, ec)) return "that save isn't there any more";
    fs::remove(f, ec);
    return ec ? "couldn't delete: " + ec.message() : "";
}

} // namespace fmgmt::ui
