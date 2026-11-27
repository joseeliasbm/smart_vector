cmake_minimum_required(VERSION 3.28...3.31)
project(smart_vector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable( smart_vector
    tests/main.cpp
    src/smart_vector.cpp
)

target_include_directories(smart_vector PUBLIC include)