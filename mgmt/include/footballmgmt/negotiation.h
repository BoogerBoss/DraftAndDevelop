#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Negotiation (Topic 3 #24-29, R4, R13, P10; MG20): transparent asks driven by the player's market
// value and his preferences (fogged for the team), the team's behavioural reputation and its GM's
// skill; promises with a credibility score; holdouts and hold-ins; the cooling-off period.

struct AskReason {
    std::string key;   // preference key or "reputation" / "gm" / "promises"
    double share = 0;  // + asks more, - asks less
};
struct Ask {
    Money apy = 0;
    int years = 1;
    bool willing = true;   // false: won't talk (tests the market, tagged after the deadline, cooling-off, ...)
    std::string why;
    std::vector<AskReason> reasons;
};
struct Offer {
    int years = 1;
    Money apy = 0;
    std::vector<std::string> promises; // start | no_trade | extension
};
struct NegotiationResult {
    bool accepted = false;
    Ask ask;
    std::string message;
};

// What the player asks this team for (the truth). Promises in the offer are valued by credibility.
// MG24M veteran ask anchoring: his share (personality, honours), the fade today, and the anchor in dollars.
double veteran_anchor_share(const World& w, const Player& p);
double veteran_anchor_fade(const World& w);
Money veteran_anchor(const World& w, const Player& p);
// MG27: how a team fits one of his preferences (-1..1) and how much it matters to him (1-20).
double preference_fit(const World& w, const std::string& team, const Player& p, const std::string& key, int dir);
int preference_importance(const Player& p, const std::string& key, int* direction = nullptr);
Ask player_ask(const World& w, const std::string& playerId, const std::string& team, const std::vector<std::string>& promises = {});
// How this team reads his preferences (1-20): own players clearly over time, others roughly (fog).
std::map<std::string, int> believed_preferences(const World& w, const std::string& team, const std::string& playerId);
// Would he sign this? (no side effects)
NegotiationResult evaluate_offer(const World& w, const std::string& team, const std::string& playerId, const Offer& o);
// Offer an extension to one of the team's players; signs it when accepted (contracts.h rules apply).
NegotiationResult negotiate_extension(World& w, const std::string& team, const std::string& playerId, const Offer& o);

// --- reputation (R4)
void rep_event(World& w, const std::string& team, const std::string& pattern, double amount = 1.0);
void update_reputation_tags(World& w); // season end
double rep_effect(const World& w, const std::string& team, const std::string& what); // ask | faInterest | tradeCaution
int credibility(const World& w, const std::string& team);

// --- promises (#26)
std::string make_promise(World& w, const std::string& team, const std::string& playerId, const std::string& kind, int dueSeason);
void resolve_promises(World& w); // season end

// --- holdouts (R13) and AI re-signing through negotiation
void holdouts_at_camp(World& w);
void holdouts_daily(World& w);
void ai_resign(World& w);          // at the negotiating window: expiring players
void ai_core_extensions(World& w); // at camp: young core players entering their final year
int ai_room_extensions(World& w);  // at camp: room-rich teams (or behind the cash floor) extend early and front-load

} // namespace fmgmt
