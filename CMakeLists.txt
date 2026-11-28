cmake_minimum_required(VERSION 3.20...3.31)
project(smart_vector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(smart_vector INTERFACE)

target_include_directories(smart_vector INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(smart_vector INTERFACE cxx_std_23)

add_executable(smart_vector_tests
    tests/main.cpp
)

target_link_libraries(smart_vector_tests PRIVATE smart_vector)

if(MSVC)
    target_compile_options(smart_vector_tests PRIVATE /W4)
else()
    target_compile_options(smart_vector_tests PRIVATE -Wall -Wextra -Wconversion -Wpedantic)
endif()