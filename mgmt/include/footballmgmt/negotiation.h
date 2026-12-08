#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"
#include "footballmgmt/agents.h"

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
    // #45 A11: the guaranteed money his standing asks for (0 = no anchor), his band and the deals his agent points to
    Money guaranteed = 0;
    std::string band;
    std::vector<std::string> comparables;
};
struct Offer {
    int years = 1;
    Money apy = 0;
    std::vector<std::string> promises; // start | no_trade | extension
    std::string shape = "even";        // #45 A1: cap_friendly | even | team_friendly | max_guarantees
    int voidYears = 0;                 // #45 A1: 0-4 void years on top
    Money escalator = 0;               // #45 A4: a negotiated escalator a year (0 none)
    std::string role;                  // #45 A6: a role term (star | starter | rotation | backup | bottom; "" none)
};
// #45 A2: what this offer's structure is worth to him against the market's own shape at the same money and length
// (1 = the same; above 1 = he values it more). Offers are judged at apy x this factor.
double offer_value_factor(const World& w, const std::string& team, const Player& p, const Offer& o);
// #45 A11: the offer's guaranteed money is well under what his standing asks for (a lowball, whatever the total).
bool guarantee_lowball(const World& w, const std::string& team, const Player& p, const Offer& o, const Ask& a);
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

// --- #40 pay cuts and taking less (Rob 2026-12-01; negotiation.json "payCut")
// His chance of not being cut: his place in his group on the roster and his pay against his market (at `overall`).
double stay_chance(const World& w, const Player& p, double overall);
// What he expects to keep of his deal's real years from season `from` on (pay = what the years pay; keep = guaranteed +
// the rest x stay + the rest's fallback if cut). `overall` < 0: his own; a team passes its read of him (fog).
struct KeepView { Money pay = 0, keep = 0, market = 0; int years = 0; double stay = 1.0; };
KeepView expected_keep(const World& w, const std::string& playerId, int from, double overall = -1);
// The largest pay cut a year (a Rework's payCut) that leaves his pay from this season at or above his expected keep;
// 0 when he'd take none. `overall` as above (an AI team's estimate is not his answer).
Money acceptable_pay_cut(const World& w, const std::string& playerId, double overall = -1);
// Being asked to take less than he's paid (a pay cut, or an extension offer under his current pay): the mood reason, its
// size by how fair the new pay is against his market and his financial ambition; his agent hears it.
void pay_cut_sting(World& w, const std::string& team, const std::string& playerId, Money newApy);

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
void holdouts_minicamp(World& w); // #40 A9
// Tuning (Rob, 2026-11-21: stars reach FA too often): a premium star is a top-N player (the team's view) at a
// premium position (#9: QB, WR, CB, Edge, LT) inside that position's age limit (negotiation.json starRetention.premium).
// AI teams re-sign, extend and tag these more readily.
bool premium_star(const World& w, const std::string& team, const Player& p);
// #40 principle 2: the team's own read of a player's overall and upside (potential - overall), for the AI's gates.
double seen_overall(const World& w, const std::string& team, const Player& p);
double seen_upside(const World& w, const std::string& team, const Player& p);
void ai_resign(World& w);          // at the negotiating window: expiring players
void ai_core_extensions(World& w); // at camp: young core players entering their final year
void ai_tag_extensions(World& w);  // on the July tag deadline: tagged stars into long deals (tuning, 2026-11-21)
int ai_room_extensions(World& w);  // at camp: room-rich teams (or behind the cash floor) extend early and front-load

// AV5 (#9 section 8): talks with memory. The agent opens with his inflated terms (tough +15-25 %, fair +5-10 %,
// quick 0-5 %, plus leverage); rounds by agent style +/- the relationship; each offer uses rounds by its gap to his
// current ask (close, counter, lowball, insult; a repeat or a step down counts as a lowball); out of rounds he walks
// and a cooling-off starts; after it he returns with base - 1 rounds. Meeting his current terms signs. The state is
// the player-team pair's for the league year. Settings: negotiation.json `talks`.
using TalkState = World::TalkState;
struct TalkResult {
    bool accepted = false;
    std::string kind;    // accept | close | counter | lowball | insult | walk | cooling | unwilling
    int roundsLeft = 0;
    Money askNow = 0;    // his current ask (the gap meter reads it)
    int coolUntil = -1;     // the day he takes calls again
    int coolUntilHour = -1; // the same, in hours (day x 24 + hour; opening day's cooling-off is 6 hours)
    std::string message; // the agent's line
};
struct ValuationBand { Money lo = 0, mid = 0, hi = 0; }; // "Our valuation": your staff's read of his price
std::string agent_of(const World& w, const std::string& playerId);
std::string agent_style(const World& w, const std::string& playerId); // quick | fair | tough
int agent_relationship(const World& w, const std::string& playerId, const std::string& team); // -2 .. +2 (#24 attitude ladder)
Money opening_ask(const World& w, const std::string& team, const std::string& playerId); // pre-fills the offer form
ValuationBand our_valuation(const World& w, const std::string& team, const Player& p);
TalkState& talk_state(World& w, const std::string& team, const std::string& playerId);
TalkResult submit_offer(World& w, const std::string& team, const std::string& playerId, const Offer& o);
void withdraw_offer(World& w, const std::string& team, const std::string& playerId);
// AI GMs and the delegated GM: the same talks, up to `limit` a year; signs the extension when he accepts.
bool ai_extend(World& w, const std::string& team, const std::string& playerId, int years, Money limit);

} // namespace fmgmt
