add_library(main SHARED host/Bridge.cpp host/Main.cpp)
target_compile_options(main PRIVATE -O2)
target_link_libraries(main PRIVATE thkkd_native android log)
