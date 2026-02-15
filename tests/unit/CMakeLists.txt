add_executable(unit_tests test_tridiag.cpp)

target_include_directories(unit_tests PUBLIC ${CMAKE_SOURCE_DIR}/include)