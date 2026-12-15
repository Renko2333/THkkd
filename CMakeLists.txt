cmake_minimum_required(VERSION 3.22)
project(THkkd LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(ANDROID)
    add_compile_options("$<$<CONFIG:Debug>:-fmacro-prefix-map=${PROJECT_SOURCE_DIR}/=>")
endif()

add_library(thkkd_core STATIC
    src/runtime/host/GameHost.cpp
    src/runtime/host/GameRunner.cpp
    src/runtime/input/TouchControls.cpp
    src/runtime/input/DirectMovement.cpp
    src/game/session/Session.cpp
    src/runtime/menu/Menu.cpp
    src/runtime/menu/MenuRenderer.cpp
    src/runtime/menu/Library.cpp
    src/runtime/menu/Settings.cpp
    src/runtime/training/Training.cpp
    src/runtime/render/NativeDisplayData.cpp
    src/runtime/render/NativeRenderLowered.cpp
    src/runtime/render/NativeRenderDialogue.cpp
)
target_include_directories(thkkd_core PUBLIC src)
target_compile_options(thkkd_core PRIVATE
    -O3 -fno-exceptions -fno-rtti -fno-fast-math -ffp-contract=off -fsigned-char
    -Wno-narrowing -Wno-switch
    -include "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/memory/RuntimeMemory.hpp"
)
set_source_files_properties(src/runtime/render/NativeRenderDialogue.cpp PROPERTIES COMPILE_OPTIONS -O1)

add_library(thkkd_resources STATIC
    src/runtime/resources/DxaArchive.cpp
    third_party/single_headers/miniz.c
)
target_include_directories(thkkd_resources PUBLIC src PRIVATE third_party/single_headers)
add_library(thkkd_storage OBJECT src/runtime/storage/UserData.cpp src/runtime/replay/Replay.cpp)
target_include_directories(thkkd_storage PUBLIC src PRIVATE third_party/single_headers)
target_link_libraries(thkkd_storage PUBLIC thkkd_resources)
target_link_libraries(thkkd_core PUBLIC thkkd_storage)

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

add_library(thkkd_video STATIC src/runtime/media/WmvDecoder.cpp)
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
