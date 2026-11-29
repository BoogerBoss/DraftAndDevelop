# The UI prototype (docs/handoffs/ui-prototype.md): a Dear ImGui window over the game session
# (mgmt/include/footballmgmt/game_session.h). Throwaway: only the window is; the session and the sim bridge are what
# the Unreal UI will use. Dear ImGui and rlImGui (its raylib backend) come in as pinned release archives; raylib is
# the one tools/debugview already fetches.
include(FetchContent)
FetchContent_Declare(imgui
    URL https://github.com/ocornut/imgui/archive/refs/tags/v1.92.7.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR no-cmake # sources only
)
FetchContent_Declare(rlimgui
    URL https://github.com/raylib-extras/rlImGui/archive/refs/tags/Raylib_5_5.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR no-cmake
)
FetchContent_MakeAvailable(imgui rlimgui)

add_library(proto_imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)
target_include_directories(proto_imgui PUBLIC ${imgui_SOURCE_DIR} ${rlimgui_SOURCE_DIR} ${raylib_SOURCE_DIR}/src)
target_compile_definitions(proto_imgui PUBLIC NO_FONT_AWESOME)
target_link_libraries(proto_imgui PUBLIC raylib)

# The window
add_executable(proto main.cpp)
target_link_libraries(proto PRIVATE footballmgmt_play proto_imgui)

# Headless: the 20-season soak with the sim playing every game, and a session smoke run
add_executable(proto_cli cli.cpp)
target_link_libraries(proto_cli PRIVATE footballmgmt_play)

if(MSVC)
    foreach(t proto proto_cli)
        target_compile_options(${t} PRIVATE /W4 /permissive- /utf-8)
        target_compile_definitions(${t} PRIVATE _CRT_SECURE_NO_WARNINGS)
    endforeach()
    # A window app: no console window when double-clicked.
    set_target_properties(proto PROPERTIES WIN32_EXECUTABLE TRUE LINK_FLAGS "/ENTRY:mainCRTStartup")
endif()
