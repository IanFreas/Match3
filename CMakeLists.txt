cmake_minimum_required(VERSION 3.20)
project(Match3Terminal VERSION 1.0 LANGUAGES C)

# Force Clang/GCC to use C23, bypassing CMake's internal checks
add_compile_options(-std=c23)

# Add compiler warnings
if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

add_executable(match3 
    src/main.c 
    src/game.c 
    src/terminal.c
)

target_include_directories(match3 PRIVATE include)
