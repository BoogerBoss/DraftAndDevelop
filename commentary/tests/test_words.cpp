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
    CHECK(clock_words(130) == "two minutes and ten seconds left");
    CHECK(zone_words(0.5) == "over the middle");
    CHECK(zone_words(-24) == "toward the right sideline");
    CHECK(zone_words(10) == "on the left");
}
