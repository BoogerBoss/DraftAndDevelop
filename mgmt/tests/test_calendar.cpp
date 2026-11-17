#include <doctest/doctest.h>

#include "footballmgmt/calendar.h"

using namespace fmgmt;

TEST_CASE("calendar: the year runs in the design's order with data-driven step counts")
{
    const League L = load_league(DataDir(), "default-32");
    const Calendar C = load_calendar(DataDir(), L);
    const std::vector<std::string> order = {"season_end", "awards", "staff_hiring", "re_signing", "combine", "free_agency",
                                            "draft", "undrafted", "training_camp", "final_cuts", "regular_season", "playoffs"};
    REQUIRE(C.phases.size() == order.size());
    for (std::size_t i = 0; i < order.size(); ++i) CHECK(C.phases[i].id == order[i]);
    CHECK(C.phases[static_cast<std::size_t>(C.phase_index("training_camp"))].steps == 4);   // 4 preseason games
    CHECK(C.phases[static_cast<std::size_t>(C.phase_index("regular_season"))].steps == 17); // 16 games + bye
    CHECK(C.phases[static_cast<std::size_t>(C.phase_index("playoffs"))].steps == 4);        // WC, div, conf, final
    CHECK(C.steps_per_year() == 1 + 1 + 1 + 1 + 1 + 2 + 1 + 1 + 4 + 1 + 17 + 4);
    CHECK(C.label(C.start(2027)) == "2027 · Training camp and preseason · Preseason game 1");
}

TEST_CASE("calendar: a full cycle visits every stop once and starts the next league year at staff hiring")
{
    const League L = load_league(DataDir(), "default-32");
    const Calendar C = load_calendar(DataDir(), L);
    CalendarState s = C.start(2027);
    int deadlines = 0;
    std::vector<std::string> seen;
    for (int i = 0; i < C.steps_per_year(); ++i) {
        std::vector<CalendarEvent> fired;
        const CalendarState n = C.next(s, &fired);
        for (const auto& e : fired) {
            if (e.id == "trade_deadline") {
                ++deadlines;
                CHECK(C.phase(s).id == "regular_season");
                CHECK(s.step + 1 == 8); // after week 8
            }
        }
        if (C.phase(n).id == "staff_hiring" && n.step == 0) CHECK(n.season == 2028);
        if (C.phase(n).id == "playoffs") CHECK(n.season == 2027);
        seen.push_back(C.label(n));
        s = n;
    }
    CHECK(deadlines == 1);
    CHECK(s == C.start(2028)); // one full year later
    CHECK(seen.back() == "2028 · Training camp and preseason · Preseason game 1");
}

TEST_CASE("calendar: sim to next decision skips the stops that need nothing")
{
    const League L = load_league(DataDir(), "default-32");
    const Calendar C = load_calendar(DataDir(), L);
    // From the last playoff round: season end and awards need nothing -> stops at staff hiring.
    CalendarState s{2027, C.phase_index("playoffs"), 3};
    int passed = 0;
    const CalendarState n = C.sim_to_next_decision(s, [&](const CalendarState&, const std::vector<CalendarEvent>&) { ++passed; });
    CHECK(C.phase(n).id == "staff_hiring");
    CHECK(n.season == 2028);
    CHECK(passed == 3);
    // A custom rule: only the draft matters.
    const CalendarState d = C.sim_to_next_decision(n, {}, [&](const CalendarState& x) { return C.phase(x).id == "draft"; });
    CHECK(C.phase(d).id == "draft");
    // In season every week is a stop.
    CalendarState w{2027, C.phase_index("regular_season"), 2};
    const CalendarState w2 = C.sim_to_next_decision(w);
    CHECK(C.phase(w2).id == "regular_season");
    CHECK(w2.step == 3);
}

TEST_CASE("calendar: the 8-team league has its own lengths and deadline")
{
    const League L = load_league(DataDir(), "stage4-8");
    const Calendar C = load_calendar(DataDir(), L);
    CHECK(C.phases[static_cast<std::size_t>(C.phase_index("regular_season"))].steps == 14);
    CHECK(C.phases[static_cast<std::size_t>(C.phase_index("playoffs"))].steps == 2);
    REQUIRE(C.events.size() == 1);
    CHECK(C.events[0].afterStep == 7);
}
