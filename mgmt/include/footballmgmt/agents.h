#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// #42 agents as people (proposals/42-agents-as-people.md; data contracts/agents.json). About 120 agents in a few
// big agencies and many independents, each a person (personality, mind traits, Negotiation and Relationships), with
// clients, a style read from his personality, relationships with each GM (per person) that move both ways and fade,
// and hooks into talks, free agency, holdouts, trade requests, rookies and the undrafted scramble.

// League start: the agents, their agencies, and an agent for every player (stars mostly at the big agencies).
void generate_agents(World& w);
// A player without an agent gets one (new prospects before the draft; anyone a migration left without one).
void assign_agent(World& w, const std::string& playerId);
// The agent (nullptr if none).
const Agent* agent_for(const World& w, const std::string& playerId);
const Agent* agent_by_id(const World& w, const std::string& agentId);

// A1 style from personality: quick | fair | tough, and his own point inside the band (0..1).
std::string agent_style_of(const World& w, const Agent& a);
// A1 Negotiation: how he prices his client, as a multiplier on the ask (1 +/- his misread; consistency adds the odd
// big one). Fixed per agent, client and season.
double agent_price_read(const World& w, const std::string& playerId);

// A2 relationships, per person (the GM; "you" once there is a user team): -100..+100.
double agent_relation_score(const World& w, const std::string& agentId, const std::string& personId);
std::string relation_word(const World& w, double score); // Hostile | Wary | Neutral | Good | Close
// The agent's relationship with a team's front office (its GM) plus his clients' view of the team, on -100..+100.
double agent_team_relation(const World& w, const std::string& playerId, const std::string& team);
// The same, with the agent's clients (player ids in agentOf's order) already found: a daily loop finds them once.
double agent_team_relation(const World& w, const std::string& playerId, const std::string& team, const std::vector<std::string>* clients);
// An event between a player's agent and a team's GM (data `relationship.events`: fair_offer, deal_done, lowball,
// insult, promise_kept, promise_broken, verbal_broken, verbal_honoured, role_given, role_broken, trade_granted,
// cut_before_guarantee, traded_after_signing ...). Logged with its reason; the opening ask and patience read it.
void agent_event(World& w, const std::string& playerId, const std::string& team, const std::string& event);
// Season end: every relationship fades toward neutral (a third a season); careers move (retire, new agents).
void agents_season_end(World& w);

// A3 the opening ask's relationship term (Close -4 %, Hostile +6 %) and the player's feeling for the team (a happy
// loyal player on the team gives a hometown discount; an unhappy one adds a premium), as one multiplier.
double agent_opening_factor(const World& w, const std::string& playerId, const std::string& team);
// Rounds: his patience (resilience) on top of the style's base.
int agent_patience_rounds(const World& w, const std::string& playerId);

// A4 free agency: shopping clients to teams with a need and room (daily), the honesty of the considering list,
// steering toward teams he likes, leaks as rumours.
void agents_daily(World& w);
double agent_honesty(const World& w, const std::string& playerId);          // professionalism, 0..1
double agent_steer(const World& w, const std::string& playerId, const std::string& team); // signing-reason weight, about -0.05..+0.05
bool agent_hardliner(const World& w, const std::string& playerId);

// A5: holdout and trade-request odds from the agent.
double agent_holdout_push(const World& w, const std::string& playerId);    // added to the holdout chance
bool agent_goes_public(const World& w, const std::string& playerId, const std::string& salt);

// A6: a drafted rookie's signing delay in days (most 0; a tough agent sometimes holds out a top pick).
int rookie_signing_delay(const World& w, const std::string& playerId, int overallPick);

// A7 fog: what a team knows of an agent (public facts always; style, hardline and honesty after dealings or with a
// strong business staff).
bool agent_known(const World& w, const std::string& agentId, const std::string& team);

} // namespace fmgmt
