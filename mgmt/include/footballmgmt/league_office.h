#pragma once

// Group 10 M3: #83 the league office - one person, the commissioner (docs/design/proposals/83-league-office.md).
// - The commissioner is a person (personality, mind) with two leanings shown as words: Strictness (lenient <-> strict)
//   and Consistency (erratic <-> consistent; his mind's consistency). He changes only when he retires or the owners
//   vote him out at the annual meeting.
// - Rulings keep each offence's range; strictness picks the point, the player's history and how public he is push
//   it, consistency sets the noise. No appeals. Rulings are news with a quote; yours are to-dos.
// - Who gets in trouble: professionalism on a steep curve (a 20 never, a 1 about every other year); offseason weeks
//   roll league incidents at half the in-season rate.
// - The ballot hook for #18: he picks the top 3 proposals and takes a stance.
// Data: data/league/office.json. Discipline rolls: culture.cpp.

#include <string>
#include <vector>

#include "footballmgmt/rng.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// ---- who gets in trouble
double office_prof_mult(const Json& O, double professionalism); // the curve's odds multiplier
double office_prof_mult(const World& w, const Player& p);

// ---- rulings (pure: the soak's model rows run them without a league)
struct RulingInput {
    std::string kind;          // conduct | recreational | ped
    int strictness = 10, consistency = 10;
    int priorIncidents = 0;    // his earlier league incidents
    int pedOffence = 0;        // his earlier PED offences (the ladder's step)
    double profile = 0;        // how public he is, 0-1
};
struct RulingOutcome {
    int games = 0;
    Money fine = 0;
    double point = 0, expected = 0; // where in the range (0-1), and where without noise
};
RulingOutcome office_ruling(const Json& O, const RulingInput& in, Rng& r);

// ---- the league
void office_new_league_year(World& w, int season);     // first call: the commissioner in office; then approval, retirement
void office_annual_meeting(World& w);                  // the owners' vote when approval is very low
// A ruling on an incident under investigation (culture.cpp's daily step): decides, records, news with a quote.
OfficeRuling office_rule(World& w, Player& p, const std::string& kind);
// Offseason weeks: league incidents at half the in-season rate (every rostered player).
void office_offseason_week(World& w);
std::string strictness_word(const World& w, int v);
std::string consistency_word(const World& w, int v);
int commissioner_consistency(const Commissioner& c);

// ---- the ballot hook (#18, M4)
struct BallotItem {
    std::string id;
    double score = 0;          // how strongly the triggers call for it
    bool safety = false;       // a player-safety item
    std::string stance;        // filled: supports | neutral | opposes
};
// The commissioner's top `size` items (by score, a strict one leaning to safety items), each with his stance.
std::vector<BallotItem> office_ballot(const World& w, std::vector<BallotItem> items);

// The League office card: the commissioner, his two words, the owners' approval word, recent rulings, the eras.
Json office_view(const World& w, int recent = 20);

} // namespace fmgmt
