cmake_minimum_required(VERSION 3.20)
project(sem2_labs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(LAB1_ENABLE_WERROR "Treat warnings as errors" OFF)
option(LAB1_BUILD_GUI "Build the Dear ImGui application" ON)

include(CTest)
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

if(BUILD_TESTING)
    set(BUILD_GMOCK OFF CACHE BOOL "Build GoogleMock")
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
    FetchContent_MakeAvailable(googletest)
    include(GoogleTest)
endif()

add_subdirectory(lab1)
add_subdirectory(lab2)

if(LAB1_BUILD_GUI)
    find_package(glfw3 3.3 REQUIRED)
    find_package(OpenGL REQUIRED)
    FetchContent_Declare(imgui URL https://github.com/ocornut/imgui/archive/refs/tags/v1.91.9b.tar.gz)
    FetchContent_MakeAvailable(imgui)
    add_executable(labs_program
        main.cpp common/gui.cpp lab2/src/gui.cpp
        lab1/src/gui.cpp
        lab1/src/dictionary_panel.cpp
        lab1/src/tree_panel.cpp
        lab1/src/generation_form.cpp
        lab1/src/tree_canvas.cpp
        ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
    set_target_properties(labs_program PROPERTIES OUTPUT_NAME program)
    target_include_directories(labs_program PRIVATE common ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
    target_link_libraries(labs_program PRIVATE lab2_core glfw OpenGL::GL)
endif()
