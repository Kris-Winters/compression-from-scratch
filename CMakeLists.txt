cmake_minimum_required(VERSION 3.20)
project(compression-from-scratch LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_executable(huffman algorithms/huffman/huffman.cpp)
add_executable(lz77 algorithms/lz77/lz77.cpp)
