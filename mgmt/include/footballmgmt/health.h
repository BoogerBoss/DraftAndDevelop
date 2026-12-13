#pragma once

#include "footballmgmt/facilities.h"

// Health, seasonal fog bands, coach traits and facilities (Topic 4 C-D, #11, T1, P3, P5, P6; MG26).
//
// Injuries remain a placeholder generator (sim-integration-notes 3.4): the sim will supply contact events;
// inflict_injury() is the hook it calls with an injury type (#33: 35 types, tiers by games out). Everything else here (recovery
// ranges behind the fog, re-injury, treatment, the Wednesday report, playing hurt, wear, rotation, travel
// fatigue, seasonal bands, coach traits, facilities) is the management layer's own.

#include <string>
#include <utility>

#include "footballmgmt/world.h"

namespace fmgmt {

// --- injuries
// Hurts a player (#33): an injury type (drawn by share x his position's leaning x re-injury when empty),
// games out from the type's outcomes (x proneness and wear), its tier, injury rust, the team's fogged
// recovery range; from Severe the permanent loss (until the progression rebuild), the cliff chance and
// proneness. 0 games = a knock (logged as "knock", no time lost).
void inflict_injury(World& w, const std::string& team, const std::string& playerId, const std::string& source, Rng& r, const std::string& type = "",
                    const std::string& tierClass = "");
// #93: an injury the sim had on a play: the type drawn from #33's table limited to that body area, the games out limited
// to the class the game played it as (minor: up to 1 game, moderate: 2-3, serious: 4 and up), then inflicted as any
// other; an aggravation in the game adds #33's setback.
void inflict_game_injury(World& w, const std::string& team, const GameInjuryReport& g, Rng& r);
// #93: his in-game injury-chance weight for the sim (1 = average): injury_weight x the re-injury window x the team's
// prevention (the position's risk comes from his contacts in the sim).
double in_game_injury_risk(const World& w, const Player& p, const PlayerFile& f, const std::string& team);
// #33: the tier for true games out (Minor 0-1, Moderate 2-3, Serious 4-8, Severe 9-16, Major 17+).
std::string injury_tier(const World& w, int games);
// #33: how likely he is to be the one hurt: injury_weight x his position's rate / 20 x the re-injury window
// (+1 while playing hurt).
double injury_pick_weight(const World& w, const Player& p, const PlayerFile& f);
// #33 7c: "free" (Minor), "cleared" (Moderate, the doctor clears him) or "" (can't play hurt).
// Queue 20: is this new injury nagging (a lingering Minor / Moderate type; chance by proneness and healing)?
bool roll_nagging(const World& w, const Player& p, const std::string& type, const std::string& tier, Rng& r);
std::string playing_hurt_eligibility(const World& w, const PlayerFile& f);
// #33 7c: his willingness to play hurt (1-20: toughness, resilience, competitiveness; mood nudges it).
double playing_hurt_will(const World& w, const Player& p);
// #33 7c: lowers a copy's ratings by the playing-hurt dip (his injury type's ratings; toughness softens it).
void apply_hurt_dip(const World& w, Player& p);
// #33 7b: proneness and healing by age; the concussion window; last season's injuries clear.
void health_new_league_year(World& w);
// #33 9: a new class's injured prospects (current injury, history, concussions); at camp the current ones
// join their team hurt.
void roll_prospect_injuries(World& w);
void college_injuries_at_camp(World& w);
// Weekly: treatment, ranges narrowing, re-injury windows, playing-hurt decisions, the Wednesday report.
void health_week(World& w, const std::string& team, int week);
// The staff pop-up (Rob 2026-12-12): the head coach's rests for this week's game, read the day before (player, why);
// rest_hurt_players makes them (calls "sit" for health_week). A club whose calls are held plays the rest if able.
std::vector<std::pair<std::string, std::string>> head_coach_rests(const World& w, const std::string& team, int week);
void rest_hurt_players(World& w, const std::string& team, int week);
// #94: game day, before inactives: the readiness roll for each Doubtful and Questionable player on this week's report.
// Ready: he plays as called (playing hurt, with #33 7c's dip). Not ready: he sits. Out never plays.
void health_game_day(World& w, const std::string& team, int week);
// After a game: wear from snaps (x his group, rotation, toughness and prevention), aggravation for those who
// played hurt.
void health_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares);
// #32: a player's injury-chance weight from his state: (1 + 0.8 F) x (1 + 0.6 W) x (1 + 0.5 R).
double injury_weight(const World& w, const PlayerFile& f);
// #32: the team's prevention (head athletic trainer and S&C coach): injuries and wear from hits x (1.1 - 0.2 x prevention / 20).
double prevention_mult(const World& w, const std::string& team);
// #32: how much wear each hit adds for him (1.2 - 0.4 x toughness / 99).
double toughness_mult(const World& w, const Player& p);
// #32: the recovery staff (physios' and S&C coach's Conditioning, 60 / 40; 1-20) and the medical centre's multiplier.
double recovery_staff(const World& w, const std::string& team);
double medical_centre_mult(const World& w, const std::string& team);
// Every day outside camp and the season: fatigue recovers, wear clears and rust builds a week at a time (#32).
void health_daily(World& w);
// The placeholder result's travel penalty for the away team (strength points).
double travel_penalty(const World& w, const std::string& home, const std::string& away);
// #132 Q7: the same, for the leg the team actually flies to this game of the season's schedule ("where he flew from"):
// from home, or - inside a road block across the Atlantic - only the hop from the last game's city. The transatlantic
// flight is paid once a trip, on the flight out (it stands for the flight home too). 0 when the team doesn't travel.
double travel_penalty(const World& w, const Game& g, const std::string& team);
// Rotation adjustment to the backup's share for a group this week (keep fresh / grind).
double rotation_backup_share(const World& w, const std::string& team, const std::string& group);

// --- seasonal fog bands: what the team sees of its own player's overall (centre, half-width)
std::pair<double, double> season_band(const World& w, const std::string& team, const Player& p);
// The new-year reset for `team`'s read of another team's player (Rob 2026-12-07): 1 from the new league year until he
// plays, fading to 0 over seasonBands.othersRevealSnaps of his snaps this season (preseason and regular season, plus
// `team`'s joint practices against him).
double others_new_year_open(const World& w, const std::string& team, const Player& p);
// The reset's extra width on other teams' reads: othersWiden from othersWidenFrom (the offseason programme) on, else 0.
double others_new_year_widen(const World& w);

// --- coach traits
void assign_coach_traits(World& w); // once, at the franchise start (deterministic per staff member)
// Sum (additive fields) or product (multiplier fields) of a trait field over a team's coaches; for
// devCoaching the trait's group / maxAge filters apply to the player.
double trait_add(const World& w, const std::string& team, const std::string& field, const Player* p = nullptr);
double trait_mult(const World& w, const std::string& team, const std::string& field);
// Development's coaching input for a player (side coordinator, traits, training facilities).
double coaching_input(const World& w, const std::string& team, const Player& p);

// --- facilities: #78 (group 9 M4) moved them to facilities.h (included here for the readers)

} // namespace fmgmt
