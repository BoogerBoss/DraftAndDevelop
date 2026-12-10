cmake_minimum_required(VERSION 3.25)
project(Football LANGUAGES C CXX)

# Third-party CMake files (doctest, raylib) predate CMake 4's policy floor.
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compile a project's files in parallel, one per core (MSBuild alone builds projects side by side but each
# project's files one after another). Same output; only faster.
if(MSVC)
    add_compile_options(/MP)
endif()

add_subdirectory(sim)
add_subdirectory(tools/debugview)
add_subdirectory(tools/tune)

# Management (Topics 1-2): headless library + report tool. See docs/handoffs/topics-1-2-progress.md.
add_subdirectory(mgmt)
add_subdirectory(tools/league)
add_subdirectory(tools/leaguesim) # #74: league games through the sim (scoring and style stats)
add_subdirectory(tools/analytics) # #14 Part B: the analytics models' fit and soak (anfit)
add_subdirectory(commentary)       # #110: the commentary booth (text)

# The UI prototype (docs/handoffs/ui-prototype.md): a Dear ImGui window over the game session.
add_subdirectory(tools/proto)
