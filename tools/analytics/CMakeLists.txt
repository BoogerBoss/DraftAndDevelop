# #14 Part B: the analytics fit and soak tool (anfit). Plays franchise seasons through the sim bridge, fits
# data/analytics/models.json and writes the analytics soak and stabilization reports (docs/reports/analytics-*.md).
add_executable(anfit main.cpp)
target_link_libraries(anfit PRIVATE footballmgmt_play)
if(MSVC)
    target_compile_options(anfit PRIVATE /W4 /permissive- /utf-8 /fp:precise)
    target_compile_definitions(anfit PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
