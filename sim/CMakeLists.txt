cmake_minimum_required(VERSION 3.25)
project(FootballSim VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The sim library: pure C++, no Unreal. Keep it that way.
add_library(footballsim
    src/version.cpp
    src/ball.cpp
    src/contact.cpp
    src/coverage.cpp
    src/drill.cpp
    src/game.cpp
    src/passplay.cpp
    src/playbook.cpp
    src/playjson.cpp
    src/qbread.cpp
    src/gaprun.cpp
    src/routes.cpp
    src/protect.cpp
    src/pressure.cpp
    src/pocket.cpp
    src/userdef.cpp
    src/tackledrill.cpp
    src/kickplay.cpp
    src/energy.cpp
    src/injury.cpp
    src/momentum.cpp
    src/physics.cpp
    src/world.cpp
)
target_include_directories(footballsim PUBLIC include)
# The play library's default home (#138): the repo's data/ (plays/library.json, plays/formations.json).
target_compile_definitions(footballsim PRIVATE FSIM_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../data")

if(MSVC)
    target_compile_options(footballsim PRIVATE /W4 /permissive- /utf-8 /fp:precise)
else()
    target_compile_options(footballsim PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Tests
option(FOOTBALLSIM_BUILD_TESTS "Build the sim tests" ON)
if(FOOTBALLSIM_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(doctest
        URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.12.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    # doctest's own CMakeLists predates CMake 4; allow its old policy floor.
    set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
    FetchContent_MakeAvailable(doctest)

    enable_testing()
    add_executable(footballsim_tests
        tests/main.cpp
        tests/test_version.cpp
        tests/test_playbook.cpp
        tests/test_vec.cpp
        tests/test_rng.cpp
        tests/test_foul_by.cpp
        tests/test_short_quarters.cpp
        tests/test_input.cpp
        tests/test_world.cpp
        tests/test_userdef.cpp
        tests/test_contacts.cpp
        tests/test_links.cpp
        tests/test_balance.cpp
        tests/test_drill.cpp
        tests/test_runcheck.cpp
        tests/test_fronts.cpp
        tests/test_playaction.cpp
        tests/test_personnel2.cpp
        tests/test_goalline.cpp
        tests/test_consistency.cpp
        tests/test_screens.cpp
        tests/test_kicks.cpp
        tests/test_live_returns.cpp
        tests/test_energy.cpp
        tests/test_resilience.cpp
        tests/test_coaching.cpp
        tests/test_fastmode.cpp
        tests/test_packages.cpp
        tests/test_variants.cpp
        tests/test_qb_realism.cpp
        tests/test_ratings_wiring.cpp
        tests/test_movement_ratings.cpp
        tests/test_player_intelligence.cpp
        tests/test_coverage_actions.cpp
        tests/test_injuries.cpp
        tests/test_momentum.cpp
        tests/test_player_stats.cpp
        tests/test_play_record.cpp
        tests/test_events.cpp
        tests/test_clone.cpp
        tests/test_tendencies.cpp
    tests/test_special_teams.cpp
        tests/test_fall.cpp
        tests/test_capsules.cpp
        tests/test_184.cpp
        tests/test_passplay.cpp
        tests/test_coverage.cpp
        tests/test_game.cpp
        tests/test_pressure.cpp
        tests/test_contact.cpp
        tests/test_determinism.cpp
        tests/test_qbread.cpp
        tests/test_gaprun.cpp
        tests/test_routes.cpp
        tests/test_protect.cpp
        tests/test_a6.cpp
        tests/test_pocket.cpp
        tests/test_penalties.cpp
        tests/test_personnel.cpp
    )
    target_link_libraries(footballsim_tests PRIVATE footballsim doctest::doctest)
    if(MSVC)
        target_compile_options(footballsim_tests PRIVATE /W4 /permissive- /utf-8)
    endif()
    add_test(NAME footballsim_tests COMMAND footballsim_tests)
endif()
