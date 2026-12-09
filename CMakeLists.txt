cmake_minimum_required(VERSION 3.20)
project(OOP)

add_compile_options(-fsanitize=address -fno-omit-frame-pointer -static-libasan)
add_link_options(-fsanitize=address -static-libasan)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
        GoogleTest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(GoogleTest)

enable_testing()
include(GoogleTest)

add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
        -Wall
        -Wextra
        -Wpedantic
)

add_subdirectory(lab1)
add_subdirectory(lab2)
add_subdirectory(lab3)
add_subdirectory(lab4)
add_subdirectory(lab5)
add_subdirectory(lab6)