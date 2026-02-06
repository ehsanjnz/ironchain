cmake_minimum_required(VERSION 3.20)
project(ironchain LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -fno-exceptions
)

add_library(ironchain_core
    src/kernel.cpp
)

target_include_directories(ironchain_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(ironchain_node
    src/main.cpp
)

target_link_libraries(ironchain_node PRIVATE ironchain_core)

enable_testing()

add_executable(test_kernel
    tests/test_kernel.cpp
)

target_link_libraries(test_kernel PRIVATE ironchain_core)

add_test(NAME kernel_tests COMMAND test_kernel)
