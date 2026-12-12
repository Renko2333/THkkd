add_executable(thkkd cpp/Main.cpp)
target_link_libraries(thkkd PRIVATE thkkd_core)
target_link_options(thkkd PRIVATE
    -lidbfs.js
    -sEXPORTED_RUNTIME_METHODS=FS,IDBFS,HEAPU8,HEAP32,HEAPU32,HEAPF32,HEAPF64,UTF8ToString
)
add_executable(importer cpp/Importer.cpp)
target_link_libraries(importer PRIVATE thkkd_resources)
target_link_options(importer PRIVATE -sEXPORTED_RUNTIME_METHODS=FS,UTF8ToString)
foreach(target thkkd importer)
    set_target_properties(${target} PROPERTIES SUFFIX ".mjs")
    target_link_options(${target} PRIVATE
        --no-entry -O2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=8388608
        -sINITIAL_MEMORY=134217728 -sMAXIMUM_MEMORY=1073741824
        -sFILESYSTEM=1 -sMODULARIZE=1 -sEXPORT_ES6=1 -sENVIRONMENT=web,worker
    )
endforeach()
