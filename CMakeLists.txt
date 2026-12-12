cmake_minimum_required(VERSION 3.22)
project(THkkd LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(thkkd_core STATIC
    src/runtime/host/GameHost.cpp
    src/runtime/host/GameRunner.cpp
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
if(EMSCRIPTEN)
    add_subdirectory(platforms/web)
elseif(ANDROID)
    add_subdirectory(platforms/android/app/src/main/cpp)
endif()
