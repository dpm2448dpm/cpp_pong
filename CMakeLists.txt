cmake_minimum_required(VERSION 3.20)
project(pong LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(pong
    src/main.cpp
    src/game.cpp
)

# Tus headers (para #include "game.hpp")
target_include_directories(pong PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Raylib instalada en /usr/local
target_include_directories(pong PRIVATE /usr/local/include)
target_link_directories(pong PRIVATE /usr/local/lib)

# Link
target_link_libraries(pong PRIVATE raylib m pthread dl rt X11)

# Warnings
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(pong PRIVATE -Wall -Wextra -Wpedantic)
endif()