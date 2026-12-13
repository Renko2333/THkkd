cmake_minimum_required(VERSION 3.22)
project(THkkd LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(thkkd_core STATIC
    src/runtime/host/GameHost.cpp
    src/runtime/host/GameRunner.cpp
    src/runtime/input/TouchControls.cpp
    src/runtime/replay/Replay.cpp
    src/runtime/render/NativeDisplayData.cpp
    src/runtime/render/NativeRenderLowered.cpp
    src/runtime/render/NativeRenderDialogue.cpp
)
target_include_directories(thkkd_core PUBLIC src)
target_compile_options(thkkd_core PRIVATE
    -O3 -fno-exceptions -fno-rtti -fno-fast-math -ffp-contract=off -fsigned-char
    -Wno-c++11-narrowing -Wno-switch
    -include "${CMAKE_CURRENT_SOURCE_DIR}/src/runtime/memory/RuntimeMemory.hpp"
)
set_source_files_properties(src/runtime/render/NativeRenderDialogue.cpp PROPERTIES COMPILE_OPTIONS -O1)

add_library(thkkd_resources STATIC
    src/runtime/resources/DxaArchive.cpp
    third_party/single_headers/miniz.c
)
target_include_directories(thkkd_resources PUBLIC src PRIVATE third_party/single_headers)
add_library(thkkd_storage STATIC src/runtime/storage/UserData.cpp)
target_include_directories(thkkd_storage PUBLIC src PRIVATE third_party/single_headers)
target_link_libraries(thkkd_storage PUBLIC thkkd_core thkkd_resources)

if(EMSCRIPTEN OR ANDROID)
    if(EMSCRIPTEN)
        set(FFMPEG_ARCH wasm32)
    else()
        set(FFMPEG_ARCH android/${ANDROID_ABI})
    endif()
    set(FFMPEG_ROOT "${PROJECT_SOURCE_DIR}/third_party/ffmpeg")
    add_library(thkkd_video STATIC src/runtime/media/WmvDecoder.cpp)
    target_include_directories(thkkd_video PUBLIC src PRIVATE "${FFMPEG_ROOT}/include")
    foreach(lib avformat avcodec swscale avutil)
        target_link_libraries(thkkd_video PRIVATE "${FFMPEG_ROOT}/${FFMPEG_ARCH}/lib/lib${lib}.a")
    endforeach()
endif()

if(EMSCRIPTEN)
    add_subdirectory(platforms/web)
elseif(ANDROID)
    add_subdirectory(platforms/android/app/src/main/cpp)
endif()
