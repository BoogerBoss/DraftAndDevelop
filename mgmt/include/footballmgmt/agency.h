#pragma once

#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// #65 agency business (proposals/65-agency-business.md, approved 2026-12-01; settings data/contracts/agency.json;
// rulebook 67). Agents compete for clients the way teams compete for players: prospects pick agents by odds (A1),
// players switch agents after a notice period (A2), agents poach each other's clients (A3), agencies grow, shrink,
// start, fold and rarely merge (A4), and an agent with two clients in one team's talks may offer them as one package
// (A5). It reaches a team only as news, the Agent page, the agents list and packages in talks (nothing to manage).

// The agencies from #42's data (generate_agents calls it; an older world without them builds them from its agents).
void agency_init(World& w);
const Agency* agency_by_name(const World& w, const std::string& name);
// A prospect has declared for his class (its declaration deadline has passed); undeclared prospects have no agent yet.
bool prospect_declared(const World& w, const Player& p);

// A1: every declared prospect without an agent is pitched by agents (work ethic and agency size set how many; big
// agencies take the top of the class first, independents their ties and the passed-over) and picks one by odds.
// Returns how many signed. agents_daily runs it whenever such prospects exist.
int agency_recruit(World& w);
// The recruiting score of an agent for a player (track record, Relationships and reputation, ties, the player's
// personality); the same score drives switching and poaching.
double agency_pitch_score(const World& w, const Agent& a, const Player& p);
// An agent's (agency's) track record, 0..1 against the league's best.
double agency_track_record(const World& w, const Agent& a);

// A2: his odds of leaving his agent this season (the reasons, his personality and the timing), and the main reason in
// words ("unhappy with his last deal", "left unsigned", "his agent is at odds with his team", "wants a bigger agency",
// "wants a change").
double agent_switch_odds(const World& w, const Player& p, std::string* reason = nullptr);
// Before a big contract: a starter whose deal ends this league year or next.
bool before_big_contract(const World& w, const Player& p);
// A switch starts its notice (the player can't sign until it ends); `to` "" = he picks by the recruiting odds.
void start_agent_switch(World& w, const std::string& playerId, const std::string& to, const std::string& kind, const std::string& reason);
// In a notice period (the day it ends, or -1).
int agent_notice_until(const World& w, const std::string& playerId);
// The statement deal (A2): a new agent's first opening ask for this client runs higher (0 when it doesn't apply).
double agency_statement_bump(const World& w, const std::string& playerId);
// Soak: a talk's opening inflation (his opening over his own price), noted when a statement deal applies.
void agency_note_opening(World& w, const std::string& playerId, double inflation);

// A5: a standing package's factor on a team's offers to this player (discount accepted: worth more to him; leverage
// refused and followed through: worth less). 1 when none.
double agency_offer_factor(const World& w, const std::string& team, const std::string& playerId);
// Open packages to a team (yours: answered in talks).
std::vector<const BundleOffer*> bundles_for(const World& w, const std::string& team, bool openOnly);
// Answer a package (accept or decline); "" or why not. A leverage package accepted signs the lesser client's offer.
std::string answer_bundle(World& w, int bundleId, const std::string& team, bool accept);
// The staff's answer to a package (an AI team's, and the staff pop-up's one-time fix on a package's last day: left
// alone, yours are declined when the day passes)
bool staff_takes_bundle(const World& w, const BundleOffer& b);
void bundles_staff_answer(World& w, const std::string& team);

// The daily pass (agents_daily calls it): notices that end, the first-of-the-month switching and poaching rolls, the
// day's packages, deals' agents noted for track records.
void agency_daily(World& w);
// The season-end pass (agents_season_end calls it): strength, hiring, leaving, starting, folding, merging; grudges fade.
void agency_season_end(World& w);
// A retiring agent's clients (A4 careers): handed to his agency's other agents, or they choose again.
void agency_hand_on_clients(World& w, const std::string& agentId, const std::string& why);

// Views (fog: switches and agency moves are public; why a player switched, and rival pitches to your players, through
// your business side: your own players, or an agent your front office knows).
OJson agencies_view(const World& w);                                               // the agents list: sizes and trend
OJson agent_client_history(const World& w, const std::string& agentId, const std::string& viewer);
OJson agent_agency_history(const World& w, const std::string& agentId);
OJson player_agent_line(const World& w, const std::string& playerId, const std::string& viewer); // contract tab
OJson bundles_view(const World& w, const std::string& team);
OJson agency_export(const World& w, const std::string& viewer);                    // franchise-agencies.json

} // namespace fmgmt
