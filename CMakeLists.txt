cmake_minimum_required(VERSION 3.10)
project(problem_016_file_storage_bpt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code src/main.cpp)

target_compile_options(code PRIVATE -O2 -pipe -static -s)
