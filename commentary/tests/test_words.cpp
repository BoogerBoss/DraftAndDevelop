// The booth's words (#110 C6): spotted yardage brackets the truth; spots, downs and the score read right.
#include <doctest/doctest.h>

#include "footballcall/words.h"

using namespace fcall;

TEST_CASE("numbers in words")
{
    CHECK(number_words(0) == "zero");
    CHECK(number_words(7) == "seven");
    CHECK(number_words(21) == "twenty-one");
    CHECK(number_words(40) == "forty");
    CHECK(number_words(104) == "one hundred and four");
}

TEST_CASE("every gain is spotted, and the words claim a range that holds the truth")
{
    for (int i = -150; i <= 990; ++i) {
        const double y = i / 10.0;
        const Spotted s = spot_gain(y);
        CHECK_MESSAGE(s.contains(y), y << " said as " << s.text);
        const Spotted h = hedge_gain(y);
        if (y >= 1) CHECK_MESSAGE(h.contains(y), y << " hedged as " << h.text);
    }
    CHECK(spot_gain(0.2).text == "no gain");
    CHECK(spot_gain(1.1).text == "about a yard");
    CHECK(spot_gain(6.8).text == "about seven");
    CHECK(spot_gain(38.4).text == "nearly forty");
    CHECK(spot_gain(40.2).text == "about forty");
    CHECK(spot_gain(27.0).text == "just over twenty-five");
    CHECK(spot_gain(-3.2).text == "a loss of about three");
    CHECK(hedge_gain(1.4).text == "about a yard, maybe two");
    // By size, no number (Rob 2026-12-01).
    CHECK(size_gain(3, 0).text == "a short gain");
    CHECK(size_gain(7, 0).text == "a decent gain");
    CHECK(size_gain(14, 1).text == "a good gain");
    CHECK(size_gain(25, 0).text == "a big gain");
    CHECK(size_gain(48, 0).text == "a huge gain");
    CHECK(size_gain(-2, 0).text == "a loss");
    for (double y = -15; y <= 80; y += 0.25) CHECK(size_gain(y, int(y * 4) & 1).contains(y));
    CHECK(throw_where_words(32, 22) == "deep down the left sideline");
    CHECK(throw_where_words(4, -22) == "out to the right");
    CHECK(throw_where_words(14, 0) == "over the middle");
    // A team's own half (Rob 2026-12-01).
    CHECK(own_side("Statesmen at the Statesmen twenty-four.", "Statesmen", "Freedom") == "Statesmen at their own twenty-four.");
    CHECK(own_side("Fair catch. Freedom at the Freedom twenty-one.", "Statesmen", "Freedom") == "Fair catch. Freedom at their own twenty-one.");
    CHECK(own_side("First and ten, the Freedom thirty-one.", "Statesmen", "Freedom") == "First and ten, the Freedom thirty-one.");
    CHECK(own_side("Statesmen at the Freedom forty-one.", "Statesmen", "Freedom") == "Statesmen at the Freedom forty-one.");
    CHECK(own_side("Freedom score. Statesmen at the Statesmen goal line.", "Statesmen", "Freedom") ==
          "Freedom score. Statesmen at the Statesmen goal line.");
    // named later in the sentence (week 14 replay, 2026-12-04), but not when the other team is in it too
    CHECK(own_side("From the Forge forty-four, the Forge start a new drive.", "Skyline", "Forge") ==
          "From their own forty-four, the Forge start a new drive.");
    CHECK(own_side("First and ten at the Forge forty-four for Birchland and the Forge.", "Skyline", "Forge") ==
          "First and ten at their own forty-four for Birchland and the Forge.");
    CHECK(own_side("The Skyline punt to the Forge thirty, and the Forge take over.", "Skyline", "Forge") ==
          "The Skyline punt to the Forge thirty, and the Forge take over.");
    CHECK(own_side("At the Forge forty. The Forge have it.", "Skyline", "Forge") == "At the Forge forty. The Forge have it.");
}

TEST_CASE("spots, downs, clock and score")
{
    CHECK(spot_words(35, "Freedom", "Founders") == "the Freedom thirty-five");
    CHECK(spot_words(72, "Freedom", "Founders") == "the Founders twenty-eight");
    CHECK(spot_words(50, "Freedom", "Founders") == "midfield");
    CHECK(down_distance_words(3, 4, 40) == "third and four");
    CHECK(down_distance_words(1, 6, 94) == "first and goal");
    CHECK(score_words(14, 0) == "fourteen to nothing");
    CHECK(score_words(10, 10) == "tied at ten");
    CHECK(clock_words(130) == "just over two minutes left");
    CHECK(clock_words(551.4) == "just over nine minutes left");
    CHECK(clock_words(588) == "just under ten minutes left");
    CHECK(clock_words(77.9) == "a minute and seventeen seconds left"); // the screen's 1:17, not 1:18
    CHECK(clock_words(1.5) == "one second left");
    CHECK(clock_words(60.2) == "a minute left");
    CHECK(clock_words(61) == "a minute and one second left");
    CHECK(zone_words(0.5) == "over the middle");
    CHECK(zone_words(-24) == "toward the right sideline");
    CHECK(zone_words(10) == "on the left");
}

TEST_CASE("records, ordinals and a season's yards (#110 C3 stories)")
{
    CHECK(record_words(6, 2, 0) == "six and two");
    CHECK(record_words(6, 2, 1) == "six, two and one");
    CHECK(record_words(9, 0, 0) == "nine and oh");
    CHECK(ordinal_words(5) == "fifth");
    CHECK(ordinal_words(23) == "twenty-third");
    CHECK(season_yards_words(1850) == "over eighteen hundred yards");
    CHECK(season_yards_words(2000) == "two thousand yards");
    CHECK(season_yards_words(2075) == "over two thousand yards");
    CHECK(season_yards_words(340) == "over three hundred yards");
    CHECK(season_yards_words(160) == "over a hundred yards");
    CHECK(season_yards_words(290) == "nearly three hundred yards");
    CHECK(season_yards_words(985) == "nearly a thousand yards");
}
