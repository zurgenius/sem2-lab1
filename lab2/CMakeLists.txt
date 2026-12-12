add_library(lab2_core INTERFACE)
target_include_directories(lab2_core INTERFACE include)
target_link_libraries(lab2_core INTERFACE lab1_core)

add_executable(lab2_benchmark benchmarks/benchmark.cpp)
set_target_properties(lab2_benchmark PROPERTIES OUTPUT_NAME index_benchmark)
target_include_directories(lab2_benchmark PRIVATE "${PROJECT_SOURCE_DIR}/common")
target_link_libraries(lab2_benchmark PRIVATE lab2_core)

if(BUILD_TESTING)
    add_executable(lab2_tests tests/index/index.cpp tests/index/student_search.cpp)
    target_link_libraries(lab2_tests PRIVATE lab2_core GTest::gtest_main)
    gtest_discover_tests(lab2_tests)
endif()
