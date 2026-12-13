cmake_minimum_required(VERSION 3.25)
project(FootballMgmt VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Management library (Topics 1 and 2): league, schedule, standings, calendar, people, fog, staff.
# Pure C++, no Unreal. Uses only the sim's header-only PCG32 (sim/include/footballsim/rng.h).
include(FetchContent)
FetchContent_Declare(nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")
FetchContent_MakeAvailable(nlohmann_json)

add_library(footballmgmt
    src/data.cpp
    src/measurables.cpp
    src/rules.cpp
    src/jersey.cpp
    src/logo.cpp
    src/settings.cpp
    src/crash_report.cpp
    src/league.cpp
    src/schedule.cpp
    src/standings.cpp
    src/calendar.cpp
    src/cap_planner.cpp
    src/contract_value.cpp
    src/contract_bets.cpp
    src/fa_engine.cpp
    src/trade_tools.cpp
    src/udfa_scramble.cpp
    src/expiring.cpp
    src/season.cpp
    src/player.cpp
    src/generator.cpp
    src/development.cpp
    src/progression.cpp
    src/weekly.cpp
    src/leaguegen.cpp
    src/soak.cpp
    src/fog.cpp
    src/staff.cpp
    src/scouting.cpp
    src/export.cpp
    src/dates.cpp
    src/world.cpp
    src/roster.cpp
    src/franchise.cpp
    src/franchise_export.cpp
    src/depth.cpp
    src/contract_data.cpp
    src/contracts.cpp
    src/ai_contracts.cpp
    src/draft.cpp
    src/consensus.cpp
    src/draft_ai.cpp
    src/draft_grades.cpp
    src/scout_review.cpp
    src/gm_philosophy.cpp
    src/agents.cpp
    src/agency.cpp
    src/roster_view.cpp
    src/plan_mode.cpp
    src/roster_games.cpp
    src/trade3.cpp
    src/fa_pool.cpp
    src/injured_list.cpp
    src/direction.cpp
    src/hot_seat.cpp
    src/trade_review.cpp
    src/relations.cpp
    src/room.cpp
    src/promises.cpp
    src/talks.cpp
    src/mentoring.cpp
    src/escalation.cpp
    src/posts.cpp
    src/fan_voice.cpp
    src/tendencies.cpp
    src/staff_career.cpp
    src/staff_life.cpp
    src/staff_morale.cpp
    src/staff_requests.cpp
    src/staff_ties.cpp
    src/seat.cpp
    src/person_page.cpp
    src/hall_of_fame.cpp
    src/legacy.cpp
    src/analytics.cpp
    src/hub.cpp
    src/budget.cpp
    src/sponsors.cpp
    src/facilities.cpp
    src/league_timeline.cpp
    src/cap_economy.cpp
    src/league_office.cpp
    src/spring_league.cpp
    src/brand.cpp
    src/stadium.cpp
    src/season_tickets.cpp
    src/prof.cpp
    src/committee.cpp
    src/eras.cpp
    src/season_review.cpp
    src/contract_grades.cpp
    src/negotiation.cpp
    src/free_agency.cpp
    src/trades.cpp
    src/franchise_soak.cpp
    src/almanac.cpp
    src/schemes.cpp
    src/class_tiers.cpp
    src/practice.cpp
    src/offseason_plan.cpp
    src/camp_theme.cpp
    src/preseason.cpp
    src/reports.cpp
    src/duties.cpp
    src/knowledge.cpp
    src/scoutjobs.cpp
    src/ladders.cpp
    src/likelihood.cpp
    src/projection.cpp
    src/valuation.cpp
    src/audit.cpp
    src/news.cpp
    src/av_soak.cpp
    src/sense_soak.cpp
    src/health.cpp
    src/mood.cpp
    src/locker.cpp
    src/culture.cpp
    src/discipline.cpp
    src/story.cpp
    src/owner.cpp
    src/business.cpp
    src/odds.cpp
    src/follow.cpp
    src/tx_history.cpp
    src/news_filters.cpp
)
target_include_directories(footballmgmt PUBLIC include ${CMAKE_CURRENT_SOURCE_DIR}/../sim/include)
target_link_libraries(footballmgmt PUBLIC nlohmann_json::nlohmann_json)
# Where the data files live, for tests and as the report tool's default.
target_compile_definitions(footballmgmt PUBLIC FMGMT_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../data")

# The play layer (ui-prototype): the sim bridge (management's games played by the sim), the game session
# (stops, to-dos, commands), the front, and the commentary booth's feed (#110). Its own library so the
# management library stays free of the sim.
if(TARGET footballsim)
    add_library(footballmgmt_play src/sim_bridge.cpp src/game_session.cpp src/front.cpp src/booth_feed.cpp src/analytics_ingest.cpp src/hub_play.cpp src/screen_views.cpp src/pages.cpp src/pages_week.cpp src/pages_team.cpp src/pages_moves.cpp src/pages_roster.cpp src/pages_running.cpp src/pages_people.cpp src/pages_history.cpp src/pages_settings.cpp src/pages_handbook.cpp src/pages_why.cpp src/staff_moves.cpp src/pages_league.cpp src/pages_draft.cpp src/pages_home.cpp src/pages_you.cpp src/save.cpp src/watch.cpp)
    # M1 saves: save_io_gen.inc lists every struct's fields; regenerated from the headers when Python is here (the
    # checked-in copy otherwise), so a new field is saved without anyone remembering to.
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        file(GLOB FMGMT_SAVE_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/footballmgmt/*.h)
        add_custom_command(OUTPUT ${CMAKE_CURRENT_SOURCE_DIR}/src/save_io_gen.inc ${CMAKE_CURRENT_SOURCE_DIR}/src/save_io_headers.inc
            COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/../tools/gen_save_io.py
            DEPENDS ${FMGMT_SAVE_HEADERS} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/gen_save_io.py
            COMMENT "save_io_gen.inc from the mgmt headers")
        target_sources(footballmgmt_play PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/save_io_gen.inc)
    endif()
    if(MSVC)
        set_source_files_properties(src/save.cpp PROPERTIES COMPILE_OPTIONS /bigobj)
    endif()
    target_link_libraries(footballmgmt_play PUBLIC footballmgmt footballsim footballcall)
    if(MSVC)
        target_compile_options(footballmgmt_play PRIVATE /W4 /permissive- /utf-8 /fp:precise)
    endif()
endif()

if(MSVC)
    target_compile_options(footballmgmt PRIVATE /W4 /permissive- /utf-8 /fp:precise)
else()
    target_compile_options(footballmgmt PRIVATE -Wall -Wextra -Wpedantic)
endif()

option(FOOTBALLMGMT_BUILD_TESTS "Build the management tests" ON)
if(FOOTBALLMGMT_BUILD_TESTS)
    FetchContent_Declare(doctest
        URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.12.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
    FetchContent_MakeAvailable(doctest)

    enable_testing()
    add_executable(footballmgmt_tests
        tests/main.cpp
        tests/test_data.cpp
        tests/test_rules.cpp
        tests/test_league.cpp
        tests/test_schedule.cpp
        tests/test_standings.cpp
        tests/test_calendar.cpp
        tests/test_season.cpp
        tests/test_player.cpp
        tests/test_person_rolls.cpp
        tests/test_generator.cpp
        tests/test_development.cpp
        tests/test_aging.cpp
        tests/test_role_shift.cpp
        tests/test_schemes.cpp
        tests/test_talent_flow.cpp
    tests/test_knowledge.cpp
        tests/test_market.cpp
        tests/test_practice.cpp
        tests/test_training.cpp
        tests/test_offseason_plan.cpp
        tests/test_camp_theme.cpp
        tests/test_reports.cpp
        tests/test_duties.cpp
        tests/test_fogknow.cpp
        tests/test_scoutjobs.cpp
        tests/test_ladders.cpp
        tests/test_answers.cpp
        tests/test_valuation.cpp
        tests/test_cap_planner.cpp
        tests/test_expiring.cpp
        tests/test_contract_value.cpp
        tests/test_contract_bets.cpp
        tests/test_fa_engine.cpp
        tests/test_trade_tools.cpp
        tests/test_ps_pay.cpp
        tests/test_health.cpp
        tests/test_mood.cpp
        tests/test_locker.cpp
        tests/test_culture.cpp
        tests/test_discipline107.cpp
        tests/test_story.cpp
        tests/test_owner.cpp
        tests/test_owner15.cpp
        tests/test_budget49.cpp
        tests/test_sponsors_b7.cpp
        tests/test_facilities78.cpp
        tests/test_timeline10.cpp
    tests/test_cap17.cpp
    tests/test_office83.cpp
    tests/test_spring84.cpp
    tests/test_brand23.cpp
    tests/test_stadium104.cpp
    tests/test_session_decisions.cpp
    tests/test_committee18.cpp
    tests/test_eras123.cpp
    tests/test_season_review124.cpp
        tests/test_business.cpp
        tests/test_soak.cpp
        tests/test_fog.cpp
        tests/test_staff.cpp
        tests/test_export.cpp
        tests/test_roster.cpp
        tests/test_depth.cpp
        tests/test_contracts.cpp
        tests/test_pay_cuts.cpp
        tests/test_draft.cpp
        tests/test_consensus38.cpp
        tests/test_draft_ai109.cpp
        tests/test_draft_grades76.cpp
        tests/test_scout_review111.cpp
        tests/test_gm_philosophy.cpp
        tests/test_agents.cpp
        tests/test_agency65.cpp
        tests/test_roster_mgmt.cpp
        tests/test_tendencies.cpp
        tests/test_contract_grades.cpp
        tests/test_plan_mode.cpp
        tests/test_roster_games.cpp
        tests/test_trade3.cpp
        tests/test_fa_pool.cpp
        tests/test_injured_list.cpp
        tests/test_nagging.cpp
        tests/test_direction.cpp
        tests/test_sense114_115.cpp
        tests/test_hot_seat.cpp
        tests/test_fog_debug.cpp
        tests/test_trade_probes.cpp
        tests/test_trade_carousel.cpp
        tests/test_preseason.cpp
        tests/test_preseason_plan.cpp
        tests/test_roster_cover.cpp
        tests/test_relations.cpp
        tests/test_room.cpp
        tests/test_promises.cpp
        tests/test_talks.cpp
        tests/test_mentoring.cpp
        tests/test_escalation.cpp
        tests/test_voices.cpp
        tests/test_approval41.cpp
        tests/test_injury_report94.cpp
        tests/test_rookie_scale.cpp tests/test_coach_tendencies95.cpp
        tests/test_staff_loop13.cpp
        tests/test_seat16.cpp
        tests/test_person_page71.cpp
        tests/test_hall_of_fame119.cpp
        tests/test_just_hired99.cpp
        tests/test_negotiation.cpp
        tests/test_review_decisions.cpp
        tests/test_free_agency.cpp
        tests/test_trades.cpp
        tests/test_odds126.cpp
        tests/test_follow101.cpp
        tests/test_tx_history86.cpp
        tests/test_news_filters118.cpp
    )
    target_link_libraries(footballmgmt_tests PRIVATE footballmgmt doctest::doctest)
    # The coaching adapter's test builds sim Teams (sim_coaching.h); the library itself stays free of the sim.
    if(TARGET footballsim)
        target_sources(footballmgmt_tests PRIVATE tests/test_sim_coaching.cpp tests/test_sim_team.cpp tests/test_movement_league.cpp tests/test_sim_bridge.cpp tests/test_game_session.cpp tests/test_front.cpp tests/test_save_load.cpp tests/test_analytics14.cpp tests/test_hub.cpp tests/test_screen_views.cpp tests/test_screen_pages.cpp tests/test_camp_theme_session.cpp tests/test_m3_roster.cpp tests/test_m4_running.cpp tests/test_m5_people.cpp tests/test_staff_popup.cpp tests/test_m6_history.cpp tests/test_m7.cpp tests/test_m8.cpp)
        target_link_libraries(footballmgmt_tests PRIVATE footballsim footballmgmt_play footballcall)
    endif()
    if(MSVC)
        target_compile_options(footballmgmt_tests PRIVATE /W4 /permissive- /utf-8 /bigobj)
    endif()
    add_test(NAME footballmgmt_tests COMMAND footballmgmt_tests)
endif()
