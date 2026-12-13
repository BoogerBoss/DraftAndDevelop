// M7 "Ready to ship" (roadmap 2026-12-12): team logos drawn by management, the settings menu and new-league setup
// (09-ui-flow 7a/7b) with presets that lock at the start, the Front Office Handbook, Why? panels that keep the fog,
// first-season hints, one base difficulty, and renaming and deleting saves (7c).

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>

#include "footballmgmt/crash_report.h"
#include "footballmgmt/data.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/logo.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/settings.h"
#include "footballmgmt/world.h"

using namespace fmgmt;

namespace {

std::string page_text(const ui::Page& p)
{
    std::string t = p.banner;
    for (const auto& b : p.blocks) {
        t += "\n#" + b.title;
        for (const auto& s : b.text) t += "\n" + s.text;
        for (const auto& r : b.rows)
            for (const auto& c : r)
                for (const auto& l : c.lines) t += "\n" + l.text;
        for (const auto& x : b.buttons) t += "\n[" + x.label + "]";
    }
    return t;
}

bool has_logo(const ui::Page& p)
{
    for (const auto& b : p.blocks)
        for (const auto& r : b.rows)
            for (const auto& c : r)
                if (!c.logo.empty()) return true;
    return false;
}

std::filesystem::path temp_dir(const std::string& name)
{
    const auto d = std::filesystem::temp_directory_path() / ("fmgmt_m7_" + name);
    std::error_code ec;
    std::filesystem::remove_all(d, ec);
    std::filesystem::create_directories(d);
    return d;
}

} // namespace

TEST_CASE("M7 logos: every mark in logos.json draws, in its team's two colors")
{
    const DataDir dir;
    const Json j = dir.load("league/logos.json");
    for (const auto& m : j.at("logos")) {
        const std::string id = m.value("id", "");
        CAPTURE(id);
        const LogoImage img = logo_image("", logo_key(id, "#FF0000", "#00FF00"), 64);
        REQUIRE(img.size == 64);
        REQUIRE(img.rgba.size() == 64u * 64u * 4u);
        int opaque = 0, red = 0, green = 0;
        for (std::size_t i = 0; i < img.rgba.size(); i += 4) {
            if (img.rgba[i + 3] < 250) continue;
            ++opaque;
            if (img.rgba[i] > 200 && img.rgba[i + 1] < 60) ++red;
            if (img.rgba[i + 1] > 200 && img.rgba[i] < 60) ++green;
        }
        CHECK(opaque > 64 * 64 / 4); // a mark fills a good part of its square
        CHECK(red > 50);             // both colors show
        CHECK(green > 50);
        CHECK(img.rgba[3] < 200);    // the corner is outside every mark's badge (transparent or the edge's antialiasing)
    }
    CHECK(logo_image("", "", 32).rgba.empty());
    CHECK(logo_image("", "no-such-logo|#000000|#FFFFFF", 32).rgba.empty());
}

TEST_CASE("M7 logos: every team's key, and the standings, schedule and team bar carry them")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.simGames = false;
    GameSession s(o);
    for (const auto& t : s.w().L.teams) {
        const std::string k = logo_key(s.w(), t.id);
        CAPTURE(t.id);
        CHECK(!k.empty());
        CHECK(!logo_image("", k, 32).rgba.empty());
    }
    CHECK(has_logo(ui::page(s, "League", "Standings", {})));
    CHECK(has_logo(ui::page(s, "League", "Schedule and results", {})));
    CHECK(!ui::shell(s).logo.empty());
}

TEST_CASE("M7 setup: league and rules presets, seed and difficulty go into the save and lock; Modern plays 17 games")
{
    ui::PageArgs a{{"config", "default-32"}, {"leaguePreset", "modern"}, {"rules", "modern-pro"}, {"seed", "31"}, {"hints", "off"}, {"name", "Pat"}};
    const ui::SetupChoice c = ui::setup_choice(a);
    CHECK(c.leaguePreset == "modern");
    CHECK(c.rules == "modern-pro");
    CHECK(c.seed == 31u);
    CHECK_FALSE(c.hints);
    CHECK(c.difficulty == "standard");
    for (const char* step : {"You", "League", "Rules", "Your experience", "Delegation", "Summary"}) {
        ui::PageArgs b = a;
        b["step"] = step;
        const ui::Page p = ui::setup_page(b, "", {"default-32", "stage4-8"});
        CAPTURE(step);
        CHECK(p.screen == step);
        CHECK(p.blocks.size() >= 2);
    }
    CHECK(ui::setup_choice({{"config", "stage4-8"}, {"leaguePreset", "modern"}}).leaguePreset.empty()); // a 32-team format only

    SessionOptions o;
    o.config = "default-32";
    o.seed = c.seed;
    o.rules = c.rules;
    o.leaguePreset = c.leaguePreset;
    o.hints = c.hints;
    o.simGames = false;
    GameSession s(o);
    CHECK(s.w().rules.id == "modern-pro");
    CHECK(s.w().rules.leagueAndCap.seasonGames == 17);
    CHECK(s.w().rules.leagueAndCap.preseasonGames == 3);
    std::map<std::string, int> games;
    for (const auto& g : s.w().season.schedule.games) ++games[g.home], ++games[g.away];
    for (const auto& [t, n] : games) CHECK(n == 17);

    // the League tab shows it, read-only; the save keeps it
    const std::string league = page_text(ui::settings_page(&s, AppSettings{}, "League", {}));
    CHECK(league.find("17 games, 3 preseason") != std::string::npos);
    CHECK(league.find("Modern pro") != std::string::npos);
    CHECK(league.find("Standard") != std::string::npos);
    const auto d = temp_dir("setup");
    const std::string path = (d / "s.sav").string();
    s.choose_team(s.w().L.teams.front().id);
    REQUIRE(s.save(path).empty());
    std::string err;
    auto back = GameSession::load(path, err);
    REQUIRE(back);
    CHECK(back->options().rules == "modern-pro");
    CHECK(back->options().leaguePreset == "modern");
    CHECK(back->options().difficulty == "standard");
    CHECK_FALSE(back->options().hints);
    CHECK(back->w().rules.leagueAndCap.seasonGames == 17);
}

TEST_CASE("M7 difficulty: one level, Standard, from the data; the plumbing lists every level")
{
    const auto L = difficulty_levels("");
    REQUIRE(L.size() == 1);
    CHECK(L[0].id == "standard");
    CHECK(L[0].name == "Standard");
    CHECK(L[0].available);
    CHECK(difficulty_name("", "standard") == "Standard");
}

TEST_CASE("M7 first-season guidance: a hint the first time at a major stop, once; Got it and Turn off stick in the save")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.simGames = false;
    GameSession s(o);
    s.choose_team(s.w().L.teams.front().id);
    // walk to the first stop that has a hint
    std::string id;
    for (int k = 0; k < 40 && id.empty(); ++k) {
        s.fast_forward(s.next_stop().day);
        id = s.open_hint();
    }
    REQUIRE(!id.empty());
    REQUIRE(hint_for(id));
    auto pops = ui::staff_popups(s);
    bool shown = false;
    for (const auto& u : pops) shown = shown || u.kind == "hint";
    CHECK(shown);
    CHECK(ui::page_act(s, "Home", "To-do", "hint\tseen\t" + id).empty());
    CHECK(s.open_hint().empty());
    CHECK(s.options().hintsSeen.count(id));
    // the Game tab turns them off and brings them back
    ui::page_act(s, "Settings", "Game", "game\thints\treset");
    CHECK(s.open_hint() == id);
    ui::page_act(s, "Settings", "Game", "game\thints\toff");
    CHECK(s.open_hint().empty());
    CHECK(page_text(ui::settings_page(&s, AppSettings{}, "Game", {})).find("First-season guidance") != std::string::npos);
}

TEST_CASE("M7 Handbook: every section builds from the active rules; search finds a rating's definition")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.simGames = false;
    GameSession s(o);
    s.choose_team(s.w().L.teams.front().id);
    for (const char* sec : {"Key dates", "Rulebook", "Concepts", "Ratings", "Contract helper", "Systems"}) {
        CAPTURE(sec);
        CHECK(ui::page_built("Handbook", sec));
        const ui::Page p = ui::page(s, "Handbook", sec, {});
        CHECK(p.built);
        CHECK(p.blocks.size() >= 4);
    }
    // the rulebook is written from this league's rules (stage4-8: 14 games)
    const std::string cap = page_text(ui::page(s, "Handbook", "Rulebook", {{"tab", "Cap and contracts"}}));
    CHECK(cap.find("14 regular-season games") != std::string::npos);
    const std::string pen = page_text(ui::page(s, "Handbook", "Rulebook", {{"tab", "Penalties"}}));
    CHECK(pen.find("yards") != std::string::npos);
    const std::string q = page_text(ui::page(s, "Handbook", "Ratings", {{"q", "top speed"}}));
    CHECK(q.find("Speed") != std::string::npos);
    CHECK(q.find("Ratings > Player ratings") != std::string::npos);
}

TEST_CASE("M7 Why?: overall, morale and cap space; the overall is your staff's read, never the truth")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.simGames = false;
    GameSession s(o);
    s.choose_team(s.w().L.teams.front().id);
    const World& w = s.w();
    const Player* mine = nullptr;
    const Player* theirs = nullptr;
    for (const auto& p : w.st.players) {
        if (!mine && p.teamId == s.team() && p.status == Status::Roster) mine = &p;
        if (!theirs && !p.teamId.empty() && p.teamId != s.team() && p.status == Status::Roster && shown_overall(w, p) != p.overall) theirs = &p;
    }
    REQUIRE(mine);
    REQUIRE(theirs);
    for (const Player* p : {mine, theirs}) {
        const ui::Page pg = ui::page(s, "Why", "Overall", {{"id", p->id}});
        CHECK(pg.built);
        bool read = false;
        for (const auto& b : pg.blocks)
            for (const auto& r : b.rows)
                if (r.size() == 2 && !r[0].lines.empty() && r[0].lines[0].text == "Your staff's read") {
                    read = true;
                    CHECK(r[1].lines[0].text == shown_overall_text(w, *p));
                }
        CHECK(read);
    }
    const std::string t = page_text(ui::page(s, "Why", "Overall", {{"id", theirs->id}}));
    CHECK(t.find("Definition") == std::string::npos); // the definition is the text itself, not a label
    CHECK(t.find("More info") != std::string::npos);
    CHECK(page_text(ui::page(s, "Why", "Morale", {{"id", mine->id}})).find("How it's built") != std::string::npos);
    CHECK(page_text(ui::page(s, "Why", "Morale", {{"id", theirs->id}})).find("your own players only") != std::string::npos);
    CHECK(page_text(ui::page(s, "Why", "Cap space", {})).find("Cap space") != std::string::npos);
    // the person page and the cap page link to them
    CHECK(page_text(ui::page(s, "People", "Person", {{"id", mine->id}})).find("[Why? overall]") != std::string::npos);
    CHECK(page_text(ui::page(s, "Transactions", "Cap", {})).find("[Why? cap space]") != std::string::npos);
}

TEST_CASE("M7 saves: rename and delete (after an are-you-sure), and the App settings file")
{
    const auto d = temp_dir("saves");
    const std::string a = (d / "First.sav").string();
    std::ofstream(a) << "x";
    std::ofstream((d / "Taken.sav").string()) << "y";
    CHECK(!ui::save_rename(a, "Taken").empty()); // a name already used is refused
    CHECK(!ui::save_rename(a, "  ").empty());
    CHECK(ui::save_rename(a, "Second try").empty());
    CHECK(std::filesystem::exists(d / "Second try.sav"));
    CHECK_FALSE(std::filesystem::exists(a));
    // the page asks first
    std::vector<ui::SaveRow> rows{{"Second try", (d / "Second try.sav").string(), true, "Team", "Mar 1 2027", "default-32"}};
    const ui::Page ask = ui::saves_page(rows, false, "x", d.string(), {{"confirm", rows[0].path}});
    CHECK(page_text(ask).find("Are you sure?") != std::string::npos);
    CHECK(page_text(ui::saves_page(rows, false, "x", d.string(), {})).find("Are you sure?") == std::string::npos);
    CHECK(ui::save_delete(rows[0].path).empty());
    CHECK_FALSE(std::filesystem::exists(d / "Second try.sav"));
    CHECK(!ui::save_delete(rows[0].path).empty());

    const std::string f = (d / "sub" / "settings.json").string();
    AppSettings app = load_app_settings(f); // missing: defaults
    CHECK(app.uiScale == 100);
    CHECK(apply_app_setting(app, "uiScale", "125").empty());
    CHECK(!apply_app_setting(app, "uiScale", "300").empty());
    CHECK(apply_app_setting(app, "reduceMotion", "on").empty());
    CHECK(save_app_settings(f, app).empty());
    const AppSettings back = load_app_settings(f);
    CHECK(back.uiScale == 125);
    CHECK(back.reduceMotion);
    CHECK(page_text(ui::settings_page(nullptr, back, "League", {})).find("UI scale") != std::string::npos); // no league: the App tab
}

TEST_CASE("M7 crash reports: a minidump and a log on this computer, said once on the next start")
{
    const auto d = temp_dir("crash");
    crash_note("a line the log keeps");
    const std::string dump = crash_write(d.string(), "", "test", nullptr);
#ifdef _WIN32
    CHECK(!dump.empty());
    CHECK(std::filesystem::exists(dump));
#endif
    const std::string said = crash_pending(d.string());
#ifdef _WIN32
    CHECK(said.find("crashed") != std::string::npos);
    CHECK(said.find("Nothing was sent") != std::string::npos);
#endif
    CHECK(crash_pending(d.string()).empty()); // said once
}
