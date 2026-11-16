cmake_minimum_required(VERSION 3.25)
project(Football LANGUAGES C CXX)

# Third-party CMake files (doctest, raylib) predate CMake 4's policy floor.
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(sim)
add_subdirectory(tools/debugview)
add_subdirectory(tools/tune)
