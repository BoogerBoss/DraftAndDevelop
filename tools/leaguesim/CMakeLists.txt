# League games through the sim (#74, management queue item 13): links management and the sim through the header-only
# team adapter (mgmt/include/footballmgmt/sim_team.h).
add_executable(leaguesim main.cpp)
target_link_libraries(leaguesim PRIVATE footballmgmt footballsim footballmgmt_play footballcall footballcall_log)
if(MSVC)
    target_compile_options(leaguesim PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(leaguesim PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
