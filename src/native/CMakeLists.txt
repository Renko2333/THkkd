set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_TRAY OFF CACHE BOOL "" FORCE)
set(SDL_VULKAN OFF CACHE BOOL "" FORCE)
if(ANDROID)
    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
    add_subdirectory("${PROJECT_SOURCE_DIR}/platforms/android/app/build/dependencies/sdl" "${PROJECT_BINARY_DIR}/sdl")
else()
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SDL3)
endif()

add_library(thkkd_native STATIC
    application/NativeSession.cpp
    application/Installation.cpp
    application/ImportScreen.cpp
    NativeBackend.cpp
    audio/AudioEngine.cpp
    video/VideoStream.cpp
    text/TextAtlas.cpp
    graphics/GlRenderer.cpp
    input/TouchInput.cpp
)
target_include_directories(thkkd_native PRIVATE "${THIRD_PARTY}/single_headers")
target_compile_options(thkkd_native PRIVATE -O2 -Wno-deprecated-declarations)
target_link_libraries(thkkd_native PUBLIC thkkd_core thkkd_video SDL3::SDL3)
if(ANDROID)
    target_link_libraries(thkkd_native PUBLIC GLESv3 EGL m z)
else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(thkkd_native PUBLIC OpenGL::GL)
endif()
