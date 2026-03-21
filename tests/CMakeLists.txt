find_package(GTest REQUIRED)
include(GoogleTest)

set(LIBS GTest::gtest_main)

set(TEST_SOURCES
        test_matrix_types.cpp
        test_matrix_transform.cpp
        test_matrix_solvers.cpp
)
#add_compile_options(-Wall -Wextra -Wpedantic -O2)


if (BUILD_BENCHMARK)
    add_executable(benchDense Dense_CSR_benchmark.cpp)
    target_link_directories(benchDense PUBLIC ${PROJECT_SOURCE_DIR}/include)

    add_executable(benchIterative Iterative_methods_benchmark.cpp)
    target_link_directories(benchIterative PUBLIC ${PROJECT_SOURCE_DIR}/include)
endif ()

foreach(TEST_FILE IN LISTS TEST_SOURCES)
    get_filename_component(TEST_FILE_NAME ${TEST_FILE} NAME_WE)
    set(EXECUTABLE_NAME ${TEST_FILE_NAME})
    add_executable(${EXECUTABLE_NAME} ${TEST_FILE})
    target_link_directories(${EXECUTABLE_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include)
    target_link_libraries(${EXECUTABLE_NAME} PRIVATE ${LIBS})
    gtest_discover_tests(${EXECUTABLE_NAME})
endforeach()