# League report tool: builds a league from data + seed, plays a season, writes Markdown / CSV / JSON
# reports and the self-contained viewer (docs/reports/index.html).
add_executable(league main.cpp reports.cpp franchise_reports.cpp viewer_build.cpp staff_effect.cpp)
target_link_libraries(league PRIVATE footballmgmt_play) # the sim engine for --staff-effect (#20 R3)
target_compile_definitions(league PRIVATE FLEAGUE_VIEWER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/viewer")
if(MSVC)
    target_compile_options(league PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(league PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# Report checks (run: ctest --test-dir build/all/tools/league -C Release). Each configuration is
# generated into the build folder, then checked against the JSON contract and, when Microsoft Edge is
# installed, opened tab by tab in headless Edge (check_viewer.py exits 2 without Edge -> skipped).
enable_testing()
find_package(Python3 COMPONENTS Interpreter)
foreach(cfg default-32 stage4-8)
    set(out ${CMAKE_BINARY_DIR}/league-ctest/${cfg})
    add_test(NAME league_generate_${cfg} COMMAND league --out ${out} --seed 2027 --config ${cfg})
    set_tests_properties(league_generate_${cfg} PROPERTIES FIXTURES_SETUP league_${cfg})
    if(Python3_FOUND)
        add_test(NAME league_check_contract_${cfg} COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/viewer/check_contract.py ${out}/json)
        set_tests_properties(league_check_contract_${cfg} PROPERTIES FIXTURES_REQUIRED league_${cfg})
        add_test(NAME league_check_viewer_${cfg} COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/viewer/check_viewer.py ${out}/index.html)
        set_tests_properties(league_check_viewer_${cfg} PROPERTIES FIXTURES_REQUIRED league_${cfg} SKIP_RETURN_CODE 2 TIMEOUT 900)
    else()
        message(STATUS "Python 3 not found: run tools/league/viewer/check_contract.py and check_viewer.py by hand (see docs/handoffs/topics-1-2-progress.md)")
    endif()
endforeach()