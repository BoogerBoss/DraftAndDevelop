#pragma once

// #127 Camp theme (proposals/127-training-camp-focuses.md). Numbers: data/practice/practice.json "campTheme" (the
// proposal's starting numbers; the rest marked "placeholder (#127)").
//
// One theme a team, named when camp opens and announced in the news. The head coach suggests one with a reason a week
// before camp (logs "camp_theme_suggest"); you pick until camp opens, else his suggestion stands. AI teams' head
// coaches roll one by their coaching style and run <-> pass lean (#95), the team's direction (#80) and a new scheme.
// Ten themes:
// - rating themes (Ground and pound, Red zone, Drop back pass, Turnover battle; Business as usual's three reads and
//   The You You Could Be's cost): a per-player game-day delta the bridge adds where it reads ratings (sim_team.h
//   Reader::r), on game days of regular-season weeks 1-4 only. Two-sided: `offence` lifts offensive players,
//   `defence` defensive ones, `all` everyone. Business as usual also makes penalties about 10 % less likely
//   (Reader::penalties);
// - Install (scheme learning x, schemes.cpp scheme_knowledge_week), Conditioning (injury proneness -3 and the in-game
//   risk in weeks 1-4, health.cpp; out of shape fixed at the first preseason game), 1 on 1s (the #28 read x2,
//   reports.cpp band_narrowing; sharper battle reads), Marathon not a race (mood +5 fading to week 4; pair chemistry
//   x1.5, room.cpp), The You You Could Be (a 75 % roll a player: +1 potential on every rating before his peak),
//   Business as usual (mood -5 held until week 4, then lifted with the buffs).
// Position battles every camp: up to 6 named spots (2-3 players), a split of first-team reps and preseason snaps, the
// position coach's fogged weekly read, closed at the cut-down (the winner; the loser's mood by ego).
// Not built: the code of conduct meeting (#107) the theme is named at; Conditioning's stamina recovery +10 % (no
// management-side dial: the sim no longer reads a recovery rating).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct CampThemeDef {
    std::string id, label, kind, text;
    // per rating index: the game-day delta for an offensive player (offence + all), a defensive one (defence + all) and
    // anyone else (specialists: all)
    std::vector<int> offence, defence, other;
    bool ratings = false;              // any rating delta
    Json raw;                          // the data entry (the theme's own numbers)
};
const std::vector<CampThemeDef>& camp_themes(const World& w);
const CampThemeDef* camp_theme_def(const World& w, const std::string& id); // nullptr = unknown

// --- the calendar
int camp_theme_suggest_day(const World& w);   // camp - suggestDays
int camp_theme_end_day(const World& w);       // week `weeks`' game day (the theme ends after it)
// The theme a team has named for this season ("" = none yet).
const std::string& camp_theme_of(const World& w, const std::string& team);
// Named this season and not yet past week 4's game (Install, 1 on 1s, Marathon run from camp to here).
bool camp_theme_running(const World& w, const std::string& team, const std::string& id);
// A game day (or a day of the week) of regular-season weeks 1..weeks this season: the rating buffs are on.
bool camp_theme_game_weeks(const World& w);

// --- the head coach's pick
struct CampThemeSuggestion {
    std::string id, reason, coach;
    std::vector<std::pair<std::string, double>> weights; // every theme's AI weight
};
CampThemeSuggestion camp_theme_suggestion(const World& w, const std::string& team);
// The AI roll (weighted by camp_theme_suggestion's weights).
std::string camp_theme_ai_pick(const World& w, const std::string& team, Rng& r);
// Your pick for the coming camp ("" or "staff" = the head coach's suggestion). Open from the suggestion day until camp
// opens (the theme is named then). "" = done, else why not.
std::string set_camp_theme(World& w, const std::string& team, const std::string& id);
bool camp_theme_pick_open(const World& w);
// Names a team's theme now (camp opening): announces it, starts its camp effects (moods, The You You Could Be's rolls).
void name_camp_theme(World& w, const std::string& team, const std::string& id, const std::string& by);

// --- hooks read by the other systems (0 / 1 when not running)
// The bridge's game-day delta on rating `idx` for him (sim_team.h Reader::r): weeks 1-4 game days only.
// The per-rating table for his side (nullptr = nothing today).
const std::vector<int>* camp_theme_game_deltas(const World& w, const Player& p);
// The delta a rating carries from his team's theme this season, shown from naming through week 4 (the API's "Camp
// theme" marker); 0 = none.
int camp_theme_boost(const World& w, const Player& p, int idx);
// Penalties (the bridge's 0-100 discipline): Business as usual's ~10 % fewer fouls on game days of weeks 1-4.
int camp_theme_penalties(const World& w, const Player& p, int discipline);
int camp_theme_proneness(const World& w, const Player& p, int proneness);   // Conditioning, weeks 1-4 (kept 1-20)
double camp_theme_injury_mult(const World& w, const Player& p);              // Conditioning, weeks 1-4
double camp_theme_learning_mult(const World& w, const Player& p);            // Install: scheme learning x
double camp_theme_exposure_mult(const World& w, const std::string& team);    // 1 on 1s: the #28 read x
double camp_theme_chemistry_mult(const World& w, const std::string& team);   // Marathon: pair chemistry x (camp to week 4)
bool camp_theme_marathon_season(const World& w, const std::string& team);    // Marathon was this season's theme (its camp share)

// --- position battles
// Names a battle at package/slot among 2-3 of his players (the slot's role). "" = done, else why not.
std::string name_battle(World& w, const std::string& team, const std::string& package, const std::string& slot, const std::vector<std::string>& players,
                        const std::string& by = "you");
std::string drop_battle(World& w, const std::string& team, const std::string& package, const std::string& slot);
// The open battle he's in this season (nullptr = none).
const PositionBattle* battle_of(const World& w, const std::string& team, const std::string& playerId);
// His practice-rep factor in a battle (1 = none): 1/n of the first-team reps, the rest at second-team value.
double battle_rep_factor(const World& w, const std::string& team, const std::string& playerId, double firstValue, double secondValue);
// His preseason snap share in a battle (-1 = none): 1/n of the starter's share, the rest at the second string's.
double battle_snap_share(const World& w, const std::string& team, const std::string& playerId, double first, double second);
bool battles_open(const World& w); // the naming window: the suggestion day to the cut-down

// --- the day loop
// Daily: the suggestion (logs "camp_theme_suggest"), the battles' weekly reads in camp ("battle_read"), Conditioning's
// out-of-shape fix at the first preseason game, the theme's end after week 4's game (Business as usual's morale).
void camp_theme_daily(World& w);
// Camp opening: every team's theme named (yours: your pick or the suggestion), AI battles named.
void camp_theme_camp_open(World& w);
// The cut-down (before the cuts): the battles closed (winners, the losers' moods), the end-of-camp report line a team
// (logs "camp_theme_report").
void camp_theme_cutdown(World& w);

// --- what you see
// The camp screen and team page: the theme, its text, who named it, the suggestion and reason, the themes to pick
// from, the window, whether the buffs are on, the boosted players (ratings carrying the "Camp theme" marker), the
// battles, The You You Could Be's rolls, the end-of-camp line.
Json camp_theme_view(const World& w, const std::string& team);
// The league's picks this season (soak): theme -> teams.
Json camp_theme_summary(const World& w);

} // namespace fmgmt
