#pragma once

// #5 Relationships and memory (group 7 G1; docs/design/proposals/05-player-relationships.md; data locker/relations.json).
//
// One store for every pair of people: World::ties, keyed "from|to", one opinion each way (not mutual) on -100..+100,
// shown only as #42's words (Hostile, Wary, Neutral, Good, Close). A tie is a seed plus dated reasons; a reason's size
// today follows its fade (a year-by-year schedule for the heaviest, else linear over a few seasons). Nothing is
// permanent. People: a player's or staff member's id, an agent's id, "you" (the user), or "team:XXX" (the franchise).
// #42's agent <-> GM relationships (P19) live in the same store: World::agentRelations is gone.
//
// What forms ties (A3), what you do to players (A4), practice fights (A5), what ties change (A6: morale, free agency,
// groups), the voice links (A6b) and the fog (A7) are here; chemistry and buy-in read the store in #87.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- the store
std::string person_team(const std::string& team);                          // "team:XXX"
// The decision-maker for a team: "you" for your team, else its GM's staff id.
std::string decision_maker(const World& w, const std::string& team);
double tie_score(const World& w, const std::string& from, const std::string& to);   // -100..+100 (seed + reasons now)
double tie_score(const World& w, const Tie& t);                                      // the same, for a tie already found
std::string tie_word(const World& w, double score);                                  // Hostile .. Close
// Adds a reason (data kind: a `you` entry, or a formation kind with an explicit size). `cause` is the line shown.
void tie_reason(World& w, const std::string& from, const std::string& to, const std::string& kind, double size, const std::string& cause,
                const std::vector<double>& schedule = {}, double seasons = 0);
// A reason from relations.json `you` (sized by his personality), on his ties with the team's decision-maker and the
// team. Trust spreads from leaders (A4). Returns the size applied.
double you_reason(World& w, const std::string& team, const std::string& playerId, const std::string& kind, const std::string& cause = "", double scale = 1.0);

// ---- player ties
struct NotableTie {
    std::string other, word;
    double score = 0;
    std::vector<std::string> reasons; // "Same college (2027)"
};
// A player's notable ties with other players (his strongest goodKept good and badKept bad), strongest first.
std::vector<NotableTie> notable_ties(const World& w, const std::string& playerId);
int friends_on_team(const World& w, const std::string& playerId, const std::string& team); // Good or Close teammates
bool hostile_with(const World& w, const std::string& a, const std::string& b);              // either way

// ---- daily, weekly, yearly
void relations_daily(World& w);       // the first of each month in season: job rivals and clashes; agents' clients; trimming
void relations_week(World& w, const std::string& team); // after a game: the morale reasons ties carry (friends, hostile in the room)
void relations_season_end(World& w);  // social groups, duos and lines, titles; apart fades; trimming
void relations_seed_team(World& w, const std::string& team); // college and country starts for players who share a roster
// The transaction log since the last call: cuts while hurt, tags, fines, first starts, trades on request, ...
void relations_scan_log(World& w);

// ---- A5 practice fights (a contact day for one team; intensity from the session; camp x1.5)
void practice_fights(World& w, const std::string& team, double intensity, bool camp);

// ---- injury settlement (A4): cut a hurt player with a settlement. "" if done (or why not); `accepted` set.
std::string cut_with_settlement(World& w, const std::string& team, const std::string& playerId, double extraWeeks, bool& accepted);
bool settlement_blocks(const World& w, const std::string& team, const std::string& playerId); // can't re-sign yet

// ---- A6 free agency and re-signing: the multiplier on his ask for this team (his ties with it and with you), and
// the interest factor (friends there raise it, a Hostile teammate there lowers it sharply).
double relation_ask_factor(const World& w, const std::string& playerId, const std::string& team);
double relation_interest(const World& w, const std::string& playerId, const std::string& team);

// ---- A7 fog: the word your staff would show for a tie between two of your players (as good as their morale reads)
std::string staff_tie_word(const World& w, const std::string& team, const std::string& from, const std::string& to);

} // namespace fmgmt
