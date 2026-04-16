cmake_minimum_required(VERSION 3.20)
project(Tarea2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(test_valid
        tests/valid/test_valid.cpp
)

target_include_directories(test_valid PRIVATE include)