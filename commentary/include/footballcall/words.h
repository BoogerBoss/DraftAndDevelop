#pragma once

// How the booth says numbers, spots and places (#110 C6). Yardage is spotted, not measured (Rob 2026-11-29): every
// gain is approximate and each phrase carries the range it claims, so a test can check it brackets the truth. Field
// goals, the score, the clock and down and distance are exact.

#include <string>

namespace fcall {

// 0..999 in words: "seven", "twenty-one", "one hundred and four".
std::string number_words(int n);
// "first", "second" ... "thirty-second" (1..39), else the number.
std::string ordinal_words(int n);
// A team's record: "six and two", "six, two and one" (wins, losses, ties); a zero is "oh" ("nine and oh").
std::string record_words(int wins, int losses, int ties);
// A season's yards, rounded down as a broadcast says them: "over eighteen hundred yards", "over two thousand
// yards", "over three hundred yards"; under a hundred, spotted ("about seventy yards").
std::string season_yards_words(int yards);
// Upper-cases the first letter.
std::string capitalise(std::string s);

// A spotted gain: the words and the range of true yards [lo, hi] they claim.
struct Spotted {
    std::string text; // "about seven", "nearly forty", "no gain", "a loss of about three"
    double lo = 0, hi = 0;
    bool contains(double yards) const { return yards >= lo - 1e-9 && yards <= hi + 1e-9; } // (its ends included: a loss mirrors the range)
};
// A gain (or loss, negative) as the booth says it: no gain under half a yard either way; "about a yard"; "about N"
// to nine; from ten, to the nearest five with "nearly" (short of it), "about" (within half a yard) or "just over".
Spotted spot_gain(double yards);
// The same, as a bare distance ("about forty", "nearly twenty"): for air yards and drives.
Spotted spot_distance(double yards);
// A hedge for a gain near the line to gain: "about a yard, maybe two" - the two whole yards around it.
Spotted hedge_gain(double yards);

// The spot: a yard line (yards from the offense's own goal, 1..99) named by the team whose half it's in, "the
// Freedom thirty-five"; 50 is "midfield".
std::string spot_words(int yardline, const std::string& offense, const std::string& defence);
// "first and ten", "third and four", "second and goal", "fourth and one".
std::string down_distance_words(int down, int distance, int yardline);
// "eleven minutes left", "two minutes and ten seconds left", "forty seconds left".
std::string clock_words(double seconds);
// The score from one side: "fourteen to seven", "tied at ten".
std::string score_words(int a, int b);

// Across the field (y in yards from the middle, + the offense's left; pro hashes are 3.08 yd either side of the
// middle, the numbers' bottoms 7 yd in from the sideline). zone 0 between the hashes, 1 hash to numbers, 2 outside
// the numbers.
int zone_of(double y);
std::string zone_words(double y); // "over the middle", "on the left", "toward the right sideline"
std::string side_words(double y); // "left", "right", "middle"

// A route's spoken name: "the out", "a slant", "the go route" ...
std::string route_words(int route);
// A coverage's spoken name: "cover three", "quarters", "man coverage with a single safety" ...
std::string coverage_words(int coverage);
// A carrier move's word: "juke", "spin", "stiff-arm", "truck", "dive".
std::string move_words(int move);
// A foul's words: "holding", "pass interference", "a false start"...
std::string foul_words(int foul);

} // namespace fcall
