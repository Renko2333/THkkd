add_executable(thkkd cpp/Main.cpp)
target_link_libraries(thkkd PRIVATE thkkd_core)
option(THKKD_VERIFY "Build the replay comparison interface" OFF)
if(THKKD_VERIFY)
    target_compile_definitions(thkkd PRIVATE THKKD_VERIFY)
    target_include_directories(thkkd PRIVATE "${PROJECT_SOURCE_DIR}/tools/verification")
endif()
target_link_options(thkkd PRIVATE
    -lidbfs.js
    -sEXPORTED_RUNTIME_METHODS=FS,IDBFS,ccall,HEAPU8,HEAP32,HEAPU32,HEAPF32,HEAPF64,UTF8ToString
)
add_executable(importer cpp/Importer.cpp)
target_link_libraries(importer PRIVATE thkkd_resources)
add_executable(video cpp/Video.cpp)
target_link_libraries(video PRIVATE thkkd_video)
target_link_options(thkkd PRIVATE -sINITIAL_MEMORY=134217728)
target_link_options(importer PRIVATE -lworkerfs.js -sINITIAL_MEMORY=33554432 -sEXPORTED_RUNTIME_METHODS=FS,WORKERFS,UTF8ToString)
target_link_options(video PRIVATE -lworkerfs.js -sINITIAL_MEMORY=16777216 -sEXPORTED_RUNTIME_METHODS=FS,WORKERFS,HEAPU8,ccall)
foreach(target thkkd importer video)
    set_target_properties(${target} PROPERTIES SUFFIX ".mjs")
    target_link_options(${target} PRIVATE
        --no-entry -O2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=8388608
        -sMAXIMUM_MEMORY=1073741824
        -sFILESYSTEM=1 -sMODULARIZE=1 -sEXPORT_ES6=1 -sENVIRONMENT=web,worker
    )
endforeach()
