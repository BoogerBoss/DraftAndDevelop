# The commentary booth (#110 layer C; docs/design/proposals/110-play-events-and-calls.md): turns the sim's play
# records and events into a two-person broadcast, as text. Pure C++, no Unreal. Reads the sim's public records
# (footballsim) and its line files (data/commentary/*.json, read by its own small JSON reader: no third-party code).
add_library(footballcall
    src/json.cpp
    src/words.cpp
    src/winprob.cpp
    src/rules.cpp
    src/fact_types.cpp
    src/booth.cpp
    src/broadcast.cpp
    src/names.cpp
    src/sifter.cpp
)
target_include_directories(footballcall PUBLIC include)
target_link_libraries(footballcall PUBLIC footballsim)
target_compile_definitions(footballcall PUBLIC FCALL_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../data/commentary")
if(MSVC)
    target_compile_options(footballcall PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(footballcall PRIVATE -Wall -Wextra -Wpedantic)
endif()

# The decision log and why-not (booth plan 2a, 2c): tools only, never in a game (Unreal doesn't compile it).
add_library(footballcall_log src/booth_log.cpp)
target_link_libraries(footballcall_log PUBLIC footballcall)
if(MSVC)
    target_compile_options(footballcall_log PRIVATE /W4 /permissive- /utf-8)
endif()

if(FOOTBALLSIM_BUILD_TESTS)
    add_executable(footballcall_tests
        tests/main.cpp
        tests/test_words.cpp
        tests/test_rules.cpp
        tests/test_booth.cpp
        tests/test_sifter.cpp
    )
    target_link_libraries(footballcall_tests PRIVATE footballcall doctest::doctest)
    if(MSVC)
        target_compile_options(footballcall_tests PRIVATE /W4 /permissive- /utf-8)
    endif()
endif()
