set(THIRD_PARTY "${PROJECT_SOURCE_DIR}/third_party")
set(NATIVE "${PROJECT_SOURCE_DIR}/src/native")
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_TRAY OFF CACHE BOOL "" FORCE)
set(SDL_VULKAN OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)

add_subdirectory("${PROJECT_SOURCE_DIR}/platforms/android/app/build/dependencies/sdl" "${PROJECT_BINARY_DIR}/sdl")

set(FFMPEG_ROOT "${THIRD_PARTY}/ffmpeg/android/${ANDROID_ABI}")
add_library(main SHARED
    "${NATIVE}/NativeBackend.cpp"
    "${NATIVE}/audio/AudioEngine.cpp"
    "${NATIVE}/video/VideoDecoder.cpp"
    "${NATIVE}/text/TextAtlas.cpp"
    "${NATIVE}/graphics/GlesRenderer.cpp"
    host/TouchInput.cpp
    host/Bridge.cpp
    host/Main.cpp
)
target_include_directories(main PRIVATE
    "${THIRD_PARTY}/single_headers"
    "${FFMPEG_ROOT}/include"
)
target_compile_options(main PRIVATE
    -O2
    -Wno-deprecated-declarations
    $<$<COMPILE_LANGUAGE:CXX>:-std=c++17>
)

target_link_libraries(main PRIVATE
    thkkd_core thkkd_resources
    SDL3::SDL3
    "${FFMPEG_ROOT}/lib/libavformat.a"
    "${FFMPEG_ROOT}/lib/libavcodec.a"
    "${FFMPEG_ROOT}/lib/libswscale.a"
    "${FFMPEG_ROOT}/lib/libavutil.a"
    GLESv3
    EGL
    android
    log
    m
    z
)
