// FS9: #24 one wording standard - the ladders, one lookup, words in owner goals, letters for everyone not on your team.
#include <doctest/doctest.h>

#include "footballmgmt/culture.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/owner.h"

using namespace fmgmt;

TEST_CASE("ladders: one lookup for every ladder; the same word means the same everywhere (#24)")
{
    Franchise f(DataDir(), {"stage4-8", 2828});
    const World& w = f.w();
    CHECK(label_for(w, "attitude", 85) == "Very high");
    CHECK(label_for(w, "attitude", 50) == "Neutral");
    CHECK(label_for(w, "attitude", 10) == "Very low");
    CHECK(standing_label(w, 62) == label_for(w, "attitude", 62)); // owner standing and approval read the same ladder
    CHECK(approval_label(w, 62) == "High");
    CHECK(label_for(w, "amount", 0, "0-100") == "None"); // #24 Q2: None below Low
    CHECK(label_for(w, "amount", 90, "0-100") == "Very strong");
    CHECK(label_for(w, "likelihood", 0.5) == "Possible");
    CHECK(label_for(w, "likelihood", 0.9) == "Very likely");
    CHECK(label_for(w, "risk", 0.3) == "Moderate");
    CHECK(label_for(w, "knowledge", 17, "1-20") == "Expert");
    CHECK(label_for(w, "quality", 10, "1-20") == "C+"); // letters, not quality words (#24 Q1)
    CHECK(label_for(w, "coachLoad", 1.2) == "Stretched");
    CHECK(step_for(w, "attitude", 85) > step_for(w, "attitude", 50)); // word columns sort by step
    CHECK(label_for(w, "no-such-ladder", 1).empty());
    CHECK(bipolar_label(w, 2, "Impatient", "Patient") == "Very impatient");
    CHECK(bipolar_label(w, 10, "Impatient", "Patient") == "Balanced");
    CHECK(bipolar_label(w, 14, "Impatient", "Patient") == "Patient");
    CHECK(bipolar_label(w, 18, "Gunslinger", "Game manager", true) == "Strongly game manager");
    CHECK(letter_range(w.fog, 72, 88) == w.fog.letter(72) + " to " + w.fog.letter(88));
    CHECK(letter_range(w.fog, 81, 83) == w.fog.letter(81)); // one letter at the floor
    CHECK(display_name(w, "stadiumAtmosphere") == "Home-field advantage");
    // owner goals carry words for attitude targets, never a number (#24 Q5)
    for (const auto& t : w.L.teams) {
        const auto& o = w.teams.at(t.id).owner;
        for (const char* k : {"approval ", "Fans ", "Home-field advantage "})
            if (o.vision.label.find(k) != std::string::npos) CHECK(o.vision.label.find("or better") != std::string::npos);
        CHECK(o.vision.label.find('{') == std::string::npos);
    }
}
