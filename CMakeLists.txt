cmake_minimum_required(VERSION 3.20)
project(expected_materialy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(example_1 example_1_podstawy.cpp)
add_executable(example_2 example_2_wiek.cpp)
add_executable(example_3 example_3_void.cpp)
add_executable(example_4 example_4_lancuchy.cpp)
