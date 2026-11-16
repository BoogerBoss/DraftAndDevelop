include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(CUSTOMIZE_BUILD OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(debugview
    main.cpp
    scenarios.cpp
)
target_link_libraries(debugview PRIVATE footballsim raylib)

if(MSVC)
    target_compile_options(debugview PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(debugview PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_include_directories(debugview PRIVATE ${raylib_SOURCE_DIR}/src)
    # A window app: no console window when double-clicked.
    set_target_properties(debugview PROPERTIES WIN32_EXECUTABLE TRUE LINK_FLAGS "/ENTRY:mainCRTStartup")
endif()
