// M7 settings (settings.h): league presets, the difficulty table, first-season hints and the app settings file.

#include "footballmgmt/settings.h"

#include "footballmgmt/data.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fmgmt {

const std::vector<LeaguePreset>& league_presets()
{
    // 09-ui-flow 7b step 2 (Rob 2026-11-18): both presets "to be tuned later" (Topic 1 #1-7)
    static const std::vector<LeaguePreset> P = {
        {"classic", "Classic", "16 games and a bye, 4 preseason games", 16, 4},
        {"modern", "Modern", "17 games and a bye, 3 preseason games (the current real format)", 17, 3},
    };
    return P;
}

const LeaguePreset* league_preset(const std::string& id)
{
    for (const auto& p : league_presets())
        if (p.id == id) return &p;
    return nullptr;
}

std::vector<DifficultyLevel> difficulty_levels(const std::string& dataDir)
{
    std::vector<DifficultyLevel> out;
    try {
        const DataDir dir = dataDir.empty() ? DataDir() : DataDir(dataDir);
        for (const auto& l : dir.load("difficulty/levels.json").at("levels"))
            out.push_back({l.value("id", ""), l.value("name", ""), l.value("description", ""), l.value("available", true)});
    } catch (...) {
    }
    if (out.empty()) out.push_back({"standard", "Standard", "The game as built: no help and no handicaps either way.", true});
    return out;
}

std::string difficulty_name(const std::string& dataDir, const std::string& id)
{
    for (const auto& l : difficulty_levels(dataDir))
        if (l.id == id) return l.name;
    return id;
}

const std::vector<Hint>& hints()
{
    // Short and factual: what the stop is, what you usually do there, where to look. The Handbook's Key dates hold
    // each one afterwards (09-ui-flow 6f: the intro card is saved there after you first see it).
    static const std::vector<Hint> H = {
        {"game_day", "Your first game day",
         {"Today your club plays. Check the depth chart and your 48 before kickoff: a hole in the chart holds Continue.",
          "Play it yourself, watch it, or sim it from Home. The result is final: there's no replaying a week.",
          "Monday's recap shows how it went, the other scores and the standings."},
         "go:Handbook/Key dates?tab=Regular season"},
        {"trade_deadline", "Trade deadline day",
         {"The last day for trades this season. Offers come in on your to-do list; you can make your own from Transactions > Trades.",
          "After today, rosters change only through free agents, waivers and the practice squad."},
         "go:Handbook/Key dates?tab=Regular season"},
        {"expiring", "Expiring contracts",
         {"Players whose deals end this year are listed under Transactions > Expiring contracts.",
          "For each one: re-sign, tag, tender or let him walk. Left undecided, he usually walks into free agency."},
         "go:Handbook/Key dates?tab=Offseason"},
        {"free_agency", "Free agency opens",
         {"Every club bids at once. Make offers from Transactions > Free agency; players decide at the end of each day.",
          "Your cap room is the limit: the Cap screen shows what you have and what next year looks like.",
          "Your staff bid only in the areas you hand them."},
         "go:Handbook/Key dates?tab=Offseason"},
        {"draft", "The draft",
         {"Picks run one at a time. When you're on the clock, pick from the board, or let your staff pick.",
          "Your scouts' grades are estimates: the meter beside a grade says how sure they are.",
          "Undrafted players can be signed once the draft ends."},
         "go:Handbook/Key dates?tab=Offseason"},
        {"preseason_plan", "The preseason plan",
         {"Book joint practices and preseason games. The head coaches book whatever you leave open."},
         "go:Handbook/Key dates?tab=Offseason"},
        {"cutdown", "Cut-down day",
         {"Rosters go to 53 today. Release players yourself from Team > Roster.",
          "Anyone you don't release yourself is a staff call, and the staff pop-up asks you first.",
          "Released players go on waivers; some may fit your practice squad."},
         "go:Handbook/Key dates?tab=Offseason"},
    };
    return H;
}

const Hint* hint_for(const std::string& id)
{
    for (const auto& h : hints())
        if (h.id == id) return &h;
    return nullptr;
}

AppSettings load_app_settings(const std::string& path)
{
    AppSettings a;
    try {
        std::ifstream f(path, std::ios::binary);
        if (!f) return a;
        std::stringstream ss;
        ss << f.rdbuf();
        const Json j = Json::parse(ss.str(), nullptr, true, true);
        a.uiScale = j.value("uiScale", a.uiScale);
        a.reduceMotion = j.value("reduceMotion", a.reduceMotion);
        a.hintsForNewSaves = j.value("hintsForNewSaves", a.hintsForNewSaves);
        if (a.uiScale != 90 && a.uiScale != 100 && a.uiScale != 110 && a.uiScale != 125) a.uiScale = 100;
    } catch (...) {
        return AppSettings{};
    }
    return a;
}

std::string save_app_settings(const std::string& path, const AppSettings& a)
{
    try {
        std::error_code ec;
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ec);
        const Json j = {{"uiScale", a.uiScale}, {"reduceMotion", a.reduceMotion}, {"hintsForNewSaves", a.hintsForNewSaves}};
        std::ofstream f(path, std::ios::binary | std::ios::trunc);
        if (!f) return "can't write " + path;
        f << j.dump(2);
        return f ? "" : "can't write " + path;
    } catch (const std::exception& e) {
        return e.what();
    }
}

std::string apply_app_setting(AppSettings& a, const std::string& key, const std::string& value)
{
    if (key == "uiScale") {
        const int v = std::atoi(value.c_str());
        if (v != 90 && v != 100 && v != 110 && v != 125) return "UI scale is 90, 100, 110 or 125 %";
        a.uiScale = v;
        return "";
    }
    if (key == "reduceMotion") {
        a.reduceMotion = value == "on";
        return "";
    }
    if (key == "hintsForNewSaves") {
        a.hintsForNewSaves = value == "on";
        return "";
    }
    if (key == "reset") {
        a = AppSettings{};
        return "";
    }
    return "unknown setting " + key;
}

} // namespace fmgmt
