#pragma once

// #45 contract structure, engine part one (A1-A3, A11): offers carry the whole structure; a player values each part of
// a deal by his own weights; he prices his future by what he believes; better players anchor their ask on the
// contracts of the players they compare themselves with. Settings: contracts/structure.json.
//
// A1 Quick-offer shapes (your staff fill the structure; `even` is the market's own shape, as built before #45):
//   cap_friendly    back-loaded base, a bigger signing bonus spread over more years: a low cap hit now
//   even            the market's shape (bonus by tier, guarantees by tier, base rising a little each year)
//   team_friendly   front-loaded cash, a smaller bonus, cheap later years
//   max_guarantees  more of it guaranteed, a lower total
// plus void years (0-4) and length. Advanced (year by year) edits a built Contract directly.
//
// A2 His value of a deal (US dollars he'd call it worth): every part, every year, discounted by when it's paid:
//   signing bonus x 1.00 · fully guaranteed base x 0.95 · injury-only guarantee x ~0.80 · non-guaranteed base x (1 - his
//   own read of the chance he's cut before it's paid, compounding by year) · roster and workout bonuses like that
//   year's base (a little more for being paid early) · incentives x his own odds of hitting them.
//   The weights come from his traits: financial ambition (total money), a security need (guarantees, years: his
//   contract-length preference), confidence (ego, competitiveness: incentives and his own cut risk), age and injury
//   history (guarantees).
//
// A3 He prices his future: his own read of his potential (true potential plus noise that narrows with age, shifted up by
// ego and ambition, pulled toward today by a security need) runs through the market with that belief in place of
// today's overall; a young player with a big gap asks a higher price, a short "prove it" deal, or (milestone 5)
// escalators, by his traits.
//
// A11 Asks anchored on comparables: each position's contracts ranked by money a year and by guarantees at signing,
// older deals by their share of the cap when signed; his standing is his believed rank; the best ask to reset the
// market, the top 5-10 a little above their peers, the top 25 above similarly ranked peers, depth players no anchor.
// Guarantees follow the same anchor; an offer well under his standing's guarantee is a lowball.

#include <string>
#include <vector>

#include "footballmgmt/contracts.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// --- A1
extern const char* const kOfferShapes[4]; // cap_friendly, even, team_friendly, max_guarantees
bool valid_shape(const std::string& shape);
// The terms your staff build for `shape` at `apy` over `years` (void years added on top).
ContractTerms shape_terms(const World& w, const Player& p, Money apy, int years, const std::string& shape, int voidYears = 0);

// --- A2
struct PartWeights {
    double bonus = 1.0, fullGuar = 0.95, injuryGuar = 0.80, early = 1.02;
    double discount = 0.04;          // a year's money is worth (1 - discount)^t today
    std::vector<double> keepChance;  // by contract year: his read of the chance he's still paid that year
    double incentive = 0.5;          // his odds of an incentive (milestone 5 reads each one)
};
PartWeights part_weights(const World& w, const Player& p, const std::string& team, int years);
// His value of a whole contract (from the first season it covers).
double value_to_player(const World& w, const Player& p, const Contract& c, const PartWeights& pw);
// His value of terms with `team` from `firstSeason` (built the way the deal would be).
double value_to_player(const World& w, const Player& p, const std::string& team, const ContractTerms& t, int firstSeason);

// --- A3
// His own read of his overall `yearsAhead` seasons from now (0 = today's belief of himself).
double self_belief(const World& w, const Player& p, int yearsAhead);
// The market's price at an overall (market_apy with `overall` in place of his).
Money market_apy_at(const World& w, const Player& p, int season, double overall);

// --- A11
struct MarketRow {
    std::string playerId, teamId;
    double apyShare = 0, guarShare = 0; // of the cap the season it was signed
};
// Each position's current contracts (veteran deals, extensions, tags), best money a year first. Cached per day.
const std::vector<MarketRow>& market_table(const World& w, const std::string& posKey);
std::string position_key(const Player& p);
struct Standing {
    int rank = 0;                // his believed rank at his position (1 = best)
    std::string band;            // best | top10 | top25 | none
    Money anchorApy = 0, anchorGuar = 0; // the anchor in this season's dollars (0 = no anchor)
    std::vector<std::string> comparables; // the deals his agent points to
};
// `overallRead`: whose read of him sets his rank (default: his own self-belief; a team passes its own read).
Standing standing(const World& w, const Player& p, int season, double overallRead = -1);
// Guaranteed money at signing of a contract (signing bonus + guaranteed base).
Money guaranteed_at_signing(const Contract& c);

} // namespace fmgmt
