
cmake_minimum_required(VERSION 3.20)

project(MatchCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(matchcore src/main.cpp)

target_include_directories(matchcore PRIVATE include)

target_compile_options(matchcore PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
