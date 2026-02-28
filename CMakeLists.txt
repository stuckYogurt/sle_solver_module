cmake_minimum_required(VERSION 3.28)
project(sle_solver_module)

set(CMAKE_CXX_STANDARD 17)

option(BUILD_TESTS "Build tests" OFF)

add_compile_options(-Wall -Wextra -Wpedantic -O2)

add_executable(sle_solver_module main.cpp)

target_include_directories(sle_solver_module PUBLIC include)


if (BUILD_TESTS)
    add_subdirectory(tests/unit)
endif()