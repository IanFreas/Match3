cmake_minimum_required(VERSION 3.20)
project(Match3Terminal VERSION 1.0 LANGUAGES C)

# Enforce C23 Standard (Current as of May 2026)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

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
