cmake_minimum_required(VERSION 3.20)
project(ironchain LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ironchain
  src/blockchain/Block.cpp
  src/blockchain/Blockchain.cpp
)

target_include_directories(ironchain
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_options(ironchain PRIVATE -Wall -Wextra -Wpedantic)
