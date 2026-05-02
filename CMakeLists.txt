cmake_minimum_required(VERSION 3.20)
project(leetcode LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_executable(leetcode leetcode.cpp)
target_compile_definitions(leetcode PRIVATE LC_LOCAL)
target_compile_options(leetcode PRIVATE
    -g
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
)
target_link_options(leetcode PRIVATE
    -fsanitize=address,undefined
)

enable_testing()
add_subdirectory(tests)
