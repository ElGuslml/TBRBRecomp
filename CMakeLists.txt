# TBRBRecomp - static recompilation of The Beatles: Rock Band (Xbox 360), built on the ReXGlue SDK, drawn by the SDK's Xenos
# emulation or by NativeXRenderer (native_x_renderer/, a submodule).
#
# The SDK is the thirdparty/rexglue-sdk git submodule: ElGuslml/rexglue-sdk. Branch feat/sdk-0.13: upstream's v0.13.1
# with the changes these projects need, one commit each (local_docs/19-sdk-0.13.md while they are ported).

cmake_minimum_required(VERSION 3.25)
project(tbrb LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Same CPU baseline as the official SDK builds (its win-amd64 preset): x86-64-v2, i.e. SSE4.2 and
# POPCNT on top of the SSSE3/SSE4.1 the SDK code requires. Not -march=native, so the binaries run on
# any x86-64-v2 CPU.
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64)$")
    add_compile_options(-march=x86-64-v2)
endif()

# Build the SDK from the submodule.
set(REXSDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/rexglue-sdk" CACHE PATH
    "Path to the rexglue-sdk source tree" FORCE)
if(NOT EXISTS "${REXSDK_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "The ReXGlue SDK submodule (${REXSDK_DIR}) is missing. Run: "
        "git submodule sync && git submodule update --init --recursive --force")
endif()
add_subdirectory("${REXSDK_DIR}" rexglue-sdk)
rexglue_project(tbrb OUTPUT_DIR generated/default)

# NativeXRenderer is a Xenos graphics driver of its own on SDK 0.13 (native_x_renderer/docs/decisions.md, D195), served
# by a module of this executable and chosen with native_x_renderer.enabled (gpu.driver = native). The launcher writes
# the settings' names before SDK 0.13, which the SDK reads as aliases (its change 141; src/options.cpp loads its file).
option(TBRB_WITH_NATIVE_X_RENDERER "Build NativeXRenderer into the game" ON)
option(TBRB_WITH_LAUNCHER "Build The Beatles Rock Band Launcher" ON)

# The game's own code (src/): its patches and hooks, in an OBJECT library (never STATIC: an archive drops the
# REX_HOOK_RAW symbols). src/main.cpp stays on the executable.
set(TBRB_HOST_SOURCES
    src/ark.cpp
    src/audio_barrier.cpp
    src/autoplay.cpp
    src/controller_layout.cpp
    src/fence_stamps.cpp
    src/framerate.cpp
    src/gameplay.cpp
    src/gpu_wait.cpp
    src/highway.cpp
    src/ingame_menu.cpp
    src/intro.cpp
    src/options.cpp
    src/quit_prompt.cpp
    src/screen_fx.cpp
    src/screens.cpp
    src/settings.cpp
    src/startup.cpp
    src/vocals.cpp
    src/widescreen.cpp
)
if(TBRB_WITH_NATIVE_X_RENDERER)
    list(APPEND TBRB_HOST_SOURCES src/native_x_renderer_tbrb.cpp)
endif()
add_library(tbrb_common OBJECT ${TBRB_HOST_SOURCES})
rexglue_setup_host_library(tbrb_common)
# toml++ (the SDK's copy): src/options.cpp reads the launcher's options file key by key.
target_link_libraries(tbrb_common PRIVATE tomlplusplus)
# Game files: assets/ next to TBRBRecomp.exe (release layout) or, if absent, the repository's assets/.
target_compile_definitions(tbrb_common PRIVATE
    TBRB_DEFAULT_GAME_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/assets"
    TBRB_WITH_NATIVE_X_RENDERER=$<BOOL:${TBRB_WITH_NATIVE_X_RENDERER}>)

if(WIN32)
    add_executable(tbrb WIN32 src/main.cpp)
else()
    add_executable(tbrb src/main.cpp)
endif()
# The SDK's Steam helper (rexsteam.exe, kernel.online_steam) is left out: this game offers no online play.
rexglue_setup_target(tbrb EXCLUDE rexsteam)
target_link_libraries(tbrb PRIVATE tbrb_common)
target_compile_definitions(tbrb PRIVATE TBRB_WITH_NATIVE_X_RENDERER=$<BOOL:${TBRB_WITH_NATIVE_X_RENDERER}>)

# NativeXRenderer: the native renderer (native_x_renderer/README.md; the game's side: src/native_x_renderer_tbrb.cpp,
# hooks and profile).
if(TBRB_WITH_NATIVE_X_RENDERER)
    add_subdirectory(native_x_renderer)
    target_link_libraries(tbrb_common PRIVATE native_x_renderer)
    target_link_libraries(tbrb PRIVATE native_x_renderer)
    # NVIDIA's DLSS runtime next to the executable.
    native_x_renderer_copy_runtime(tbrb)
endif()

# The target and the app keep the short name "tbrb" (tbrb.toml, logs\tbrb_NNN.log); only the
# executable gets a descriptive name.
set_target_properties(tbrb PROPERTIES OUTPUT_NAME "TBRBRecomp")

# The Beatles Rock Band Launcher: the options, the first run from the player's ISO, the achievements and the updates, in a separate
# executable so that TBRBRecomp.exe starts right away (for example from Steam Big Picture); "Play" starts the game, and the
# launcher comes back when it closes. It writes tbrb_options.toml next to TBRBRecomp.exe. The launcher's code is the
# RecompLauncher submodule (recomp_launcher/, the same in every game); the game's own names, files and options are
# launcher/game.h and launcher/game.cpp, its colors launcher/palette.h, its art launcher/art/, its resources
# res/launcher.rc. RECOMP_LAUNCHER_DIR points elsewhere to try a working copy of it.
set(RECOMP_LAUNCHER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/recomp_launcher" CACHE PATH "The RecompLauncher tree")
if(NOT EXISTS "${RECOMP_LAUNCHER_DIR}/RecompLauncher.cmake")
    message(FATAL_ERROR "The RecompLauncher submodule (${RECOMP_LAUNCHER_DIR}) is missing: git submodule update --init")
endif()
if(WIN32 AND TBRB_WITH_LAUNCHER)
    include("${RECOMP_LAUNCHER_DIR}/RecompLauncher.cmake")
    recomp_launcher_add(tbrb_launcher
        OUTPUT_NAME "The Beatles Rock Band Launcher"
        GAME_DIR "${CMAKE_CURRENT_SOURCE_DIR}/launcher"
        RC "${CMAKE_CURRENT_SOURCE_DIR}/res/launcher.rc"
        SDK_DIR "${REXSDK_DIR}"
        INCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/res"
        DEFAULT_GAME_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    # The game reads which of the launchers' profiles it runs with (src/startup.cpp, ConfigureProfile).
    recomp_launcher_add_profiles(tbrb_common SDK_DIR "${REXSDK_DIR}")
    target_compile_definitions(tbrb_common PRIVATE TBRB_WITH_PROFILES=1)
endif()

# Windows resources: file properties (res/version.h) and the icon, res/icon.ico, when it exists. The
# executable's first icon is also the one SDL and the launcher use for their windows.
if(WIN32)
    target_sources(tbrb PRIVATE res/game.rc)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/res/icon.ico")
        target_compile_definitions(tbrb PRIVATE RECOMP_HAS_ICON)
        if(TARGET tbrb_launcher)
            target_compile_definitions(tbrb_launcher PRIVATE RECOMP_HAS_ICON)
        endif()
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/res/icon.ico")
    endif()
endif()
