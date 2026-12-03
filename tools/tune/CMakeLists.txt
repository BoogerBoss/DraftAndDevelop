# Headless tuning runner: plays many drill reps per rating matchup and reports win rates.
add_executable(tune main.cpp booth.cpp coachsoak.cpp energysoak.cpp fastcheck.cpp hiddensoak.cpp impact.cpp paired.cpp pocketlab.cpp stability.cpp)
target_link_libraries(tune PRIVATE footballsim footballcall)
if(MSVC)
    target_compile_options(tune PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(tune PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
