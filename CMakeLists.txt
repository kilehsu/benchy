cmake_minimum_required(VERSION 3.23)

project(benchy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.10.0
)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(benchmark)

add_library(benchy_engine STATIC)

target_sources(benchy_engine
    PRIVATE
        src/engine.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES include/benchy/engine.hpp
)

target_link_libraries(benchy_engine PUBLIC
    benchmark::benchmark
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message("Building in debug mode")
    add_executable(debug)
    target_link_libraries(debug PRIVATE 
        benchy_engine
        benchmark::benchmark_main)
    target_sources(debug PRIVATE src/debug.cpp)
endif()