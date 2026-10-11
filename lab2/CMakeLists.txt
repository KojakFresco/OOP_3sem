cmake_minimum_required(VERSION 4.3)
project(lab2)

add_compile_options(-fsanitize=address -static-libasan)
add_link_options(-fsanitize=address -static-libasan)

set(CMAKE_CXX_STANDARD 20)

add_executable(main main.cpp)

add_library(Polynomial polynomial.cpp)
target_sources(Polynomial
        PUBLIC
            FILE_SET HEADERS
            FILES polynomial.h
)

target_link_libraries(main PRIVATE Polynomial)

include(FetchContent)
FetchContent_Declare(
        GoogleTest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(GoogleTest)

enable_testing()

add_executable(tests tests.cpp)
target_link_libraries(tests PRIVATE Polynomial GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)
