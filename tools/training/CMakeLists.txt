find_package(Threads REQUIRED)
add_executable(training-catalog Generate.cpp)
target_link_libraries(training-catalog PRIVATE thkkd_core Threads::Threads)
target_include_directories(training-catalog PRIVATE "${PROJECT_SOURCE_DIR}/third_party/single_headers")
