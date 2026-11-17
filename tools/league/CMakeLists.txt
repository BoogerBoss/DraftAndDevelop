# League report tool: builds a league from data + seed, plays a season, writes Markdown / CSV / JSON
# reports and the self-contained viewer (docs/reports/index.html).
add_executable(league main.cpp reports.cpp)
target_link_libraries(league PRIVATE footballmgmt)
target_compile_definitions(league PRIVATE FLEAGUE_VIEWER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/viewer")
if(MSVC)
    target_compile_options(league PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(league PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
