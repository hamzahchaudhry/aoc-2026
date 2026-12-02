cmake_minimum_required(VERSION 3.12)
project(aoc2026 LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(CURL REQUIRED)

add_compile_options(-Wall -Wextra -Wpedantic "$<$<CONFIG:Release>:-O2>")
set(CMAKE_C_FLAGS_DEBUG
    "${CMAKE_C_FLAGS_DEBUG} -Og -g3 -fsanitize=address,undefined -fno-omit-frame-pointer")

add_library(puzzle_input STATIC common/puzzle_input.c)
target_include_directories(puzzle_input PUBLIC common)
target_link_libraries(puzzle_input PRIVATE CURL::libcurl)

add_executable(day1 day1/day1.c)
target_link_libraries(day1 PRIVATE puzzle_input)

add_executable(day2 day2/day2.c)
target_link_libraries(day2 PRIVATE puzzle_input)
