cmake_minimum_required(VERSION 3.22)
project(THkkd LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(THKKD_TRAINING_TOOLS "Build the offline training catalog generator" OFF)
if(MSVC)
    add_compile_options(/utf-8 /bigobj /fp:strict)
endif()

if(ANDROID)
    add_compile_options("$<$<CONFIG:Debug>:-fmacro-prefix-map=${PROJECT_SOURCE_DIR}/=>")
endif()

add_library(thkkd_simulation OBJECT
    src/simulation/BattleStep.cpp
    src/simulation/boss/Boss.cpp
    src/simulation/enemy/Damage.cpp
    src/simulation/item/Drops.cpp
    src/simulation/player/AnalogMotion.cpp
    src/simulation/player/Player.cpp
    src/simulation/enemy/Enemies.cpp
    src/simulation/projectile/Bubbles.cpp
    src/simulation/projectile/ProjectileLinks.cpp
    src/simulation/projectile/Projectiles.cpp
    src/simulation/stages/extra/Extra.cpp
    src/simulation/stages/extra/ExtraBoss.cpp
    src/simulation/stages/extra/ExtraMarisa.cpp
    src/simulation/stages/extra/ExtraNonspells.cpp
    src/simulation/stages/extra/ExtraReimu.cpp
    src/simulation/stages/extra/ExtraSanae.cpp
    src/simulation/stages/extra/SpaceTime.cpp
    src/simulation/stages/omniverse/LifeAndDeath.cpp
    src/simulation/stages/omniverse/Light.cpp
    src/simulation/stages/omniverse/Omniverse.cpp
    src/simulation/stages/omniverse/Origin.cpp
    src/simulation/stages/omniverse/Stars.cpp
    src/simulation/stages/omniverse/WhiteStar.cpp
    src/simulation/stages/stage1/Stage1.cpp
    src/simulation/stages/stage1/Stage1Boss.cpp
    src/simulation/stages/stage2/Stage2.cpp
    src/simulation/stages/stage2/Stage2Boss.cpp
    src/simulation/stages/stage3/Stage3.cpp
    src/simulation/stages/stage3/Stage3Boss.cpp
    src/simulation/stages/stage4/Stage4.cpp
    src/simulation/stages/stage4/Stage4Boss.cpp
    src/simulation/stages/stage5/Stage5.cpp
    src/simulation/stages/stage5/Stage5Boss.cpp
    src/simulation/stages/stage6/MarineBenefit.cpp
    src/simulation/stages/stage6/Stage6.cpp
    src/simulation/stages/stage6/Stage6Boss.cpp
)
target_include_directories(thkkd_simulation PUBLIC src)

add_library(thkkd_core STATIC
    src/game/session/SessionEvents.cpp
    src/game/session/Scenery.cpp
    src/game/session/GameHost.cpp
    src/resources/GameAssets.cpp
    src/game/session/GameRunner.cpp
    src/game/input/TouchControls.cpp
    src/game/session/Session.cpp
    src/game/session/Frame.cpp
    src/game/session/Start.cpp
    src/game/progression/Ending.cpp
    src/game/menu/Pause.cpp
    src/game/menu/Menu.cpp
    src/game/menu/MenuRenderer.cpp
    src/game/menu/Library.cpp
    src/game/menu/Settings.cpp
    src/game/training/Training.cpp
    src/game/training/Archive.cpp
    src/presentation/audio/MusicState.cpp
    src/presentation/audio/MusicController.cpp
    src/presentation/render/GameplayRenderer.cpp
    src/presentation/dialogue/Dialogue.cpp
)
target_include_directories(thkkd_core PUBLIC src PRIVATE third_party/single_headers)
if(NOT MSVC)
    set(THKKD_GAME_FLAGS
        -O3 -fno-exceptions -fno-rtti -fno-fast-math -ffp-contract=off -fsigned-char
        -Wno-narrowing -Wno-switch
    )
    target_compile_options(thkkd_simulation PRIVATE ${THKKD_GAME_FLAGS})
    target_compile_options(thkkd_core PRIVATE ${THKKD_GAME_FLAGS})
endif()

add_library(thkkd_resources STATIC
    src/resources/archive/ArchiveFile.cpp
    src/resources/archive/DxaArchive.cpp
    src/resources/archive/Import.cpp
    src/resources/image/Image.cpp
    third_party/single_headers/miniz.c
)
target_include_directories(thkkd_resources PUBLIC src PRIVATE third_party/single_headers)
add_library(thkkd_storage OBJECT
    src/storage/Preferences.cpp
    src/storage/ProgressStore.cpp
    src/storage/ReplayStore.cpp
    src/storage/UserData.cpp
    src/game/replay/Replay.cpp
    src/game/replay/Checkpoint.cpp
)
target_include_directories(thkkd_storage PUBLIC src PRIVATE third_party/single_headers)
target_link_libraries(thkkd_storage PUBLIC thkkd_resources)
target_link_libraries(thkkd_core PUBLIC thkkd_simulation thkkd_storage)

if(THKKD_TRAINING_TOOLS)
    add_subdirectory(tools/training)
    return()
endif()

set(THIRD_PARTY "${PROJECT_SOURCE_DIR}/third_party")
if(EMSCRIPTEN)
    set(FFMPEG_ROOT "${THIRD_PARTY}/ffmpeg/wasm32")
elseif(ANDROID)
    set(FFMPEG_ROOT "${THIRD_PARTY}/ffmpeg/android/${ANDROID_ABI}")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" OR MINGW)
    include(platforms/desktop/Dependencies.cmake)
else()
    message(FATAL_ERROR "Use Emscripten, Android NDK, Linux or MinGW-w64")
endif()

add_library(thkkd_video STATIC src/resources/video/WmvDecoder.cpp)
target_link_libraries(thkkd_video PRIVATE thkkd_resources)
target_include_directories(thkkd_video PUBLIC src PRIVATE "${THIRD_PARTY}/ffmpeg/include")
foreach(lib avformat avcodec swscale avutil)
    target_link_libraries(thkkd_video PRIVATE "${FFMPEG_ROOT}/lib/lib${lib}.a")
endforeach()
if(TARGET ffmpeg_libs)
    add_dependencies(thkkd_video ffmpeg_libs)
endif()
if(MINGW)
    target_link_libraries(thkkd_video PRIVATE bcrypt)
endif()

if(EMSCRIPTEN)
    add_subdirectory(platforms/web)
else()
    add_subdirectory(src/native)
    if(ANDROID)
        add_subdirectory(platforms/android/app/src/main/cpp)
    else()
        add_subdirectory(platforms/desktop)
    endif()
endif()
