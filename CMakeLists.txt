cmake_minimum_required(VERSION 3.16)
project(sort_pa1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Match assignment timing guidance (-O0)
set(CMAKE_CXX_FLAGS_DEBUG "-O0" CACHE STRING "" FORCE)

add_executable(sort_benchmark
    src/main.cpp
    src/input_gen.cpp
    src/quick_sort.cpp
    src/merge_sort.cpp
    src/heap_sort.cpp
    src/counting_sort.cpp
    src/radix_sort.cpp
)

target_include_directories(sort_benchmark PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

if(MSVC)
    target_compile_options(sort_benchmark PRIVATE /W4 /permissive-)
else()
    target_compile_options(sort_benchmark PRIVATE -Wall -Wextra -O0)
endif()

# IntelliSense / clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
