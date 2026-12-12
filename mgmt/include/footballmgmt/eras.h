#pragma once

// #123 Scheme eras (docs/design/proposals/123-scheme-eras.md, approved 2026-12-01). No new trend engine: #18 section 7
// (committee.h) moves the schemes, #117 the college classes, #18's rule changes the stat environment. This module
// only detects, names and records the long swings. Settings: data/league/eras.json.
// - An era: one scheme family above 35 % of the clubs (offence or defence) for 4+ straight seasons, or the league's
//   style (pass rate, points a game, play-action share, man rate) clearly moved for 4+ seasons. Named from templates
//   ("the Air Raid years"); it ends when the shift fades; quiet stretches are transition years.
// - The almanac's Eras page (era_view): the timeline of scheme shares and style numbers with each era marked; per era
//   the defining teams and champions, their coaches, the rule changes inside it, the stars of its style; your seasons.
// - The era index (100 = his era's league average) for the main stats, by season and career.
// - The set history ships its eras (FLA 1946-2026) and its scheme mix by decade; the league starts in today's mix.
// - News: a season-end line on the league timeline when an era starts or ends (#118's Results and awards group).

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// One season's league picture: the clubs' family shares on each side and the style numbers.
struct EraSeason {
    int season = 0;
    std::map<std::string, double> offence, defence; // family -> share of the clubs
    std::map<std::string, double> style;            // passRate | points | playAction | manRate (missing = not known)
};

// One era. key: "offence:<family>" | "defence:<family>" | "style:<metric>+" | "style:<metric>-".
struct SchemeEra {
    std::string key;
    int from = 0, to = 0;   // seasons; to = 0 while it runs
    std::string name;       // "the Air Raid years" (lower case; era_title capitalises and adds the span)
    bool plural = true;     // "are over" / "is over"
    bool seeded = false;    // from the set history (ended before the save)
    bool carried = false;   // the set history's running era, carried on into the save
    double baseline = 0;    // a style era: the baseline it moved away from
};

// The detection over a run of consecutive seasons (pure: settings = eras.json). `running`: a set-history era still
// running when the rows start (its key; "" = none, the league starts in transition).
std::vector<SchemeEra> detect_eras(const Json& settings, const Json& schemes, const std::vector<EraSeason>& rows, const std::string& running = "",
                                   int runningFrom = 0);
// "The Air Raid years (2031-2039)"; running: "(2031- )".
std::string era_title(const SchemeEra& e);
// An era's name from its key and the templates ("the Air Raid years").
std::string era_name(const Json& settings, const Json& schemes, const std::string& key, bool* plural = nullptr);

// The league's seasons so far (from the committee's scheme seasons, the results and the sim's team counts).
std::vector<EraSeason> era_seasons(const World& w);
// Every era: the set history's, then the save's (detected over era_seasons).
std::vector<SchemeEra> all_eras(const World& w);
// The era running in a season (the earliest-starting when two run; nullptr = transition).
const SchemeEra* era_of_season(const std::vector<SchemeEra>& eras, int season);

// After the awards (franchise.cpp, with the State of the League report): detects again and puts a line on the timeline
// for each era that started or ended (kind "era").
void eras_season_end(World& w);

// Era index of one stat for a player-season: 100 x his per-game number / the era's qualifying per-game mean (-1: he
// doesn't qualify, or no sim stats that season). Stat ids: eras.json index.stats.
double era_index(const World& w, const std::string& playerId, int season, const std::string& stat);
// A player's indexes by season and career (games-weighted over his qualifying seasons): the career and records pages.
Json era_index_card(const World& w, const std::string& playerId);

// The soak's centre check: for each era with sim stats (and each transition year), the mean index of its qualifying
// player-seasons for a stat ("key@from" or "transition@season" -> mean; 100 by construction when the means agree).
std::map<std::string, double> era_index_centres(const World& w, const std::string& stat);

// The almanac's Eras page.
Json era_view(const World& w);

} // namespace fmgmt
