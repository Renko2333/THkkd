find_package(Python3 3.9 REQUIRED COMPONENTS Interpreter)
set(version_file "${PROJECT_SOURCE_DIR}/version.properties")
set(icon "${PROJECT_SOURCE_DIR}/platforms/icon.png")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${version_file}")
file(STRINGS "${version_file}" version REGEX "^version=")
string(REPLACE "version=" "" version "${version}")
string(REPLACE "." "," numbers "${version}")
add_custom_command(
    OUTPUT icon.ico
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/resources.py" "${icon}"
    DEPENDS resources.py "${icon}"
    VERBATIM
)
add_executable(THkkd WIN32 Main.cpp Application.cpp Display.cpp Files.cpp icon.ico)
target_compile_definitions(THkkd PRIVATE THKKD_VERSION="${version}")
target_include_directories(THkkd PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(THkkd PRIVATE thkkd_native)
if(MINGW)
    configure_file(Windows.rc.in Windows.rc @ONLY)
    set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/Windows.rc" PROPERTIES OBJECT_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/icon.ico")
    target_sources(THkkd PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/Windows.rc")
    target_link_libraries(THkkd PRIVATE shell32 ole32 uuid)
    target_link_options(THkkd PRIVATE -static -Wl,--stack,16777216)
else()
    target_link_options(THkkd PRIVATE -static-libgcc -static-libstdc++)
endif()
target_link_options(THkkd PRIVATE "$<$<CONFIG:Release>:-s>")

set_target_properties(THkkd PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
configure_file("${THIRD_PARTY}/unifont/unifont.otf" "${CMAKE_BINARY_DIR}/bin/resources/unifont.otf" COPYONLY)
configure_file("${PROJECT_SOURCE_DIR}/resources/training.bin" "${CMAKE_BINARY_DIR}/bin/resources/training.bin" COPYONLY)
configure_file("${icon}" "${CMAKE_BINARY_DIR}/bin/resources/icon.png" COPYONLY)
