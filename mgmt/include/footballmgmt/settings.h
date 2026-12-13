#pragma once

// M7 settings (docs/design/09-ui-flow.md Segment 7): the three tabs of the settings menu (7a) and what new league
// setup (7b) picks.
//   - League (this save): the league preset, the rules preset and the difficulty. Picked at setup and locked when the
//     save starts (7a: "Everything on the League tab locks at setup"); a save keeps them in its header.
//   - Game (this save, any time): first-season guidance on or off, and which hints have been seen. Kept in the save.
//   - App (every save): display settings, kept in a settings file in the player's documents folder.
// Difficulty (#51): the Difficulty and Settings Bible is a stub, so the one level, Standard, is today's game; the
// level table (data/difficulty/levels.json) is where later levels go once the bible rules them.

#include <set>
#include <string>
#include <vector>

// No nlohmann here: front.h (Unreal's one door) reaches this header through screen_pages.h.

namespace fmgmt {

// ---- League presets (7b step 2): Classic 16 games and 4 preseason, Modern 17 and 3 (the presets "to be tuned later")
struct LeaguePreset {
    std::string id, name, description;
    int seasonGames = 0, preseasonGames = 0;
};
const std::vector<LeaguePreset>& league_presets();
const LeaguePreset* league_preset(const std::string& id); // null for "" or unknown

// ---- Difficulty (#51): one level now
struct DifficultyLevel {
    std::string id, name, description;
    bool available = true; // a level listed but not built yet is shown greyed out
};
// dataDir "" = the default data folder
std::vector<DifficultyLevel> difficulty_levels(const std::string& dataDir);
// The level's name ("Standard"); the id itself for an unknown one
std::string difficulty_name(const std::string& dataDir, const std::string& id);

// ---- Game tab: first-season guidance (Rob 2026-12-12 roadmap M7): a short hint the first time you reach each major
// stop. Ids: draft, free_agency, cutdown, game_day, expiring, preseason_plan, trade_deadline.
struct Hint {
    std::string id, title;
    std::vector<std::string> lines;
    std::string more; // its Handbook entry ("go:Handbook/Key dates?..."), "" = none
};
const Hint* hint_for(const std::string& id);
const std::vector<Hint>& hints();

// ---- App tab (all saves)
struct AppSettings {
    int uiScale = 100;          // percent: 90 | 100 | 110 | 125
    bool reduceMotion = false;  // Continue steps a day at a time with a pause; on, it goes straight to the stop
    bool hintsForNewSaves = true; // first-season guidance on for a new league (each save then has its own switch)
};
// The settings file: <documents>/Football/settings.json (the front passes the folder). Missing or unreadable: defaults.
AppSettings load_app_settings(const std::string& path);
std::string save_app_settings(const std::string& path, const AppSettings& a); // "" or why not
// A settings command from the App tab ("app\t<key>\t<value>"): applied to `a`; "" or why not.
std::string apply_app_setting(AppSettings& a, const std::string& key, const std::string& value);

} // namespace fmgmt
