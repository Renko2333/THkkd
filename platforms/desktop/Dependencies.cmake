include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
set(versions "${THIRD_PARTY}/versions.properties")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${versions}")
file(STRINGS "${versions}" dependencies)
foreach(line IN LISTS dependencies)
    if(line MATCHES "^([A-Z0-9_]+)=(.+)$")
        set("${CMAKE_MATCH_1}" "${CMAKE_MATCH_2}")
    endif()
endforeach()

set(sdl_url "https://github.com/libsdl-org/SDL/releases/download/release-${SDL_VERSION}/SDL3-${SDL_VERSION}.zip")
set(ffmpeg_url "https://ffmpeg.org/releases/ffmpeg-${FFMPEG_VERSION}.tar.xz")
if(DEFINED ENV{THKKD_SDL_ARCHIVE})
    set(sdl_url "$ENV{THKKD_SDL_ARCHIVE}")
endif()
if(DEFINED ENV{THKKD_FFMPEG_ARCHIVE})
    set(ffmpeg_url "$ENV{THKKD_FFMPEG_ARCHIVE}")
endif()
FetchContent_Declare(SDL3 URL "${sdl_url}" URL_HASH "SHA256=${SDL_SHA256}")
FetchContent_Declare(ffmpeg URL "${ffmpeg_url}" URL_HASH "SHA256=${FFMPEG_SHA256}")
FetchContent_MakeAvailable(ffmpeg)

find_program(SH_EXECUTABLE sh REQUIRED)
string(TOLOWER "${CMAKE_SYSTEM_NAME}" desktop)
set(FFMPEG_ROOT "${ffmpeg_SOURCE_DIR}/desktop")
set(ffmpeg_build "${THIRD_PARTY}/ffmpeg/build.sh")
add_custom_command(
    OUTPUT "${FFMPEG_ROOT}/built"
    BYPRODUCTS "${FFMPEG_ROOT}/lib/libavformat.a" "${FFMPEG_ROOT}/lib/libavcodec.a"
               "${FFMPEG_ROOT}/lib/libswscale.a" "${FFMPEG_ROOT}/lib/libavutil.a"
    COMMAND "${SH_EXECUTABLE}" "${ffmpeg_build}" "${desktop}"
    COMMAND "${CMAKE_COMMAND}" -E touch "${FFMPEG_ROOT}/built"
    WORKING_DIRECTORY "${ffmpeg_SOURCE_DIR}"
    DEPENDS "${ffmpeg_build}" "${versions}"
    VERBATIM
)
add_custom_target(ffmpeg_libs DEPENDS "${FFMPEG_ROOT}/built")
