add_library(lab1_core INTERFACE)
target_include_directories(lab1_core INTERFACE include)
target_include_directories(lab1_core SYSTEM INTERFACE "${PROJECT_SOURCE_DIR}/common/dependencies")
target_compile_options(lab1_core INTERFACE -Wall -Wextra -Wpedantic)
if(LAB1_ENABLE_WERROR)
    target_compile_options(lab1_core INTERFACE -Werror)
endif()

add_executable(lab1_benchmark
    benchmarks/main.cpp
    benchmarks/run.cpp
    benchmarks/input.cpp
    benchmarks/measure.cpp
    benchmarks/experiments/dictionary.cpp
    benchmarks/experiments/standard_map.cpp
    benchmarks/experiments/avl.cpp
    benchmarks/experiments/barriers.cpp
    benchmarks/report.cpp)
target_include_directories(lab1_benchmark PRIVATE benchmarks)
set_target_properties(lab1_benchmark PROPERTIES
    OUTPUT_NAME bst_benchmark
    INTERPROCEDURAL_OPTIMIZATION FALSE
    INTERPROCEDURAL_OPTIMIZATION_RELEASE FALSE)
target_link_libraries(lab1_benchmark PRIVATE lab1_core)

if(BUILD_TESTING)
    add_executable(lab1_tests
        tests/binary_search_tree/constructors.cpp
        tests/binary_search_tree/basic_functions.cpp
        tests/binary_search_tree/higher_order_functions.cpp
        tests/binary_search_tree/balance_helpers.cpp
        tests/dictionary/tree_dictionary.cpp)
    target_link_libraries(lab1_tests PRIVATE lab1_core GTest::gtest_main)
    gtest_discover_tests(lab1_tests)
endif()
