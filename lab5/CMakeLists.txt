cmake_minimum_required(VERSION 3.14)
project(lab_graph C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

FetchContent_MakeAvailable(googletest)

add_library(graph_lib
    src/graph.c
)

target_include_directories(graph_lib PUBLIC src)

add_executable(graph_app
    src/main.c
)

target_link_libraries(graph_app graph_lib)

enable_testing()

add_executable(graph_tests
    tests/graph_tests.cpp
)

target_link_libraries(graph_tests
    graph_lib
    gtest_main
)

include(GoogleTest)
gtest_discover_tests(graph_tests)

add_executable(graph_benchmark
    benchmark/benchmark.c
)

target_link_libraries(graph_benchmark
    graph_lib
)