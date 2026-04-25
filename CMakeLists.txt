cmake_minimum_required(VERSION 3.10)
project(oj_problem_025)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(main src/main.cpp)
set_target_properties(main PROPERTIES OUTPUT_NAME code RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
