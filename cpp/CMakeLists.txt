
cmake_minimum_required(VERSION 3.20)

project(MatchCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

add_library(matchcore_engine
    src/order_book.cpp
    src/matching_engine.cpp
)

target_include_directories(
    matchcore_engine PUBLIC include
)

add_executable(matchcore
    src/main.cpp
)

target_link_libraries(
    matchcore PRIVATE matchcore_engine
)

add_executable(container_demo
    src/container_demo.cpp
)

target_link_libraries(
    container_demo PRIVATE matchcore_engine
)

add_executable(order_book_demo
    src/order_book_demo.cpp
)

target_link_libraries(
    order_book_demo PRIVATE matchcore_engine
)

add_executable(matching_demo
    src/matching_demo.cpp
)

target_link_libraries(
    matching_demo PRIVATE matchcore_engine
)

enable_testing()

add_executable(test_matching_engine
    tests/test_matching_engine.cpp
)

target_link_libraries(
    test_matching_engine PRIVATE matchcore_engine
)

add_test(
    NAME matching_engine_tests
    COMMAND test_matching_engine
)
add_executable(benchmark_cpp
    src/benchmark.cpp
)

target_link_libraries(
    benchmark_cpp PRIVATE matchcore_engine
)
add_executable(profile_cpp
    src/profile.cpp
)

target_link_libraries(
    profile_cpp PRIVATE matchcore_engine
)
add_executable(test_index_storage
    tests/test_index_storage.cpp
)

target_link_libraries(
    test_index_storage PRIVATE matchcore_engine
)

add_test(
    NAME index_storage_tests
    COMMAND test_index_storage
)


add_executable(benchmark_mixed_cpp
    src/benchmark_mixed.cpp
)

target_link_libraries(
    benchmark_mixed_cpp PRIVATE matchcore_engine
)
