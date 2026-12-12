cmake_minimum_required(VERSION 3.20)
project(sem2_lab1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(LAB1_ENABLE_WERROR "Treat warnings as errors" OFF)
add_library(lab1_core INTERFACE)
target_include_directories(lab1_core INTERFACE include)
target_include_directories(lab1_core SYSTEM INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lab2/include")
target_compile_options(lab1_core INTERFACE -Wall -Wextra -Wpedantic)
if(LAB1_ENABLE_WERROR)
    target_compile_options(lab1_core INTERFACE -Werror)
endif()

add_executable(lab1_benchmark benchmarks/benchmark.cpp)
set_target_properties(lab1_benchmark PROPERTIES OUTPUT_NAME bst_benchmark)
target_link_libraries(lab1_benchmark PRIVATE lab1_core)

option(LAB1_BUILD_GUI "Build the Dear ImGui application" ON)
if(LAB1_BUILD_GUI)
    include(FetchContent)
    find_package(glfw3 3.3 REQUIRED)
    find_package(OpenGL REQUIRED)
    FetchContent_Declare(imgui URL https://github.com/ocornut/imgui/archive/refs/tags/v1.91.9b.tar.gz DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(imgui)
    add_executable(lab1_program src/main.cpp src/gui.cpp src/student_search_gui.cpp
        ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
    set_target_properties(lab1_program PROPERTIES OUTPUT_NAME program)
    target_include_directories(lab1_program PRIVATE ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
    target_link_libraries(lab1_program PRIVATE lab1_core glfw OpenGL::GL)
endif()

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    set(lab2_gtest "${CMAKE_CURRENT_SOURCE_DIR}/../../lab2/build/_deps/googletest-src")
    if(NOT DEFINED FETCHCONTENT_SOURCE_DIR_GOOGLETEST AND EXISTS "${lab2_gtest}/CMakeLists.txt")
        set(FETCHCONTENT_SOURCE_DIR_GOOGLETEST "${lab2_gtest}" CACHE PATH "Local GoogleTest source")
    endif()
    set(BUILD_GMOCK OFF CACHE BOOL "Build GoogleMock")
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
    FetchContent_MakeAvailable(googletest)

    add_executable(lab1_tests
        tests/binary_search_tree/constructors.cpp
        tests/binary_search_tree/basic_functions.cpp
        tests/binary_search_tree/higher_order_functions.cpp
        tests/binary_search_tree/balance_helpers.cpp
        tests/dictionary/tree_dictionary.cpp
        tests/index/index.cpp
        tests/index/student_search.cpp)
    set_target_properties(lab1_tests PROPERTIES OUTPUT_NAME tests_runner)
    target_link_libraries(lab1_tests PRIVATE lab1_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(lab1_tests)
endif()
