cmake_minimum_required(VERSION 3.28)

project("MTRN2500 25T3 Assignment 01" CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED On)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/build)

include_directories(include)

add_subdirectory(src)
add_subdirectory(test)
