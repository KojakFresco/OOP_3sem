add_executable(lab2_main main.cpp)

set_target_properties(lab2_main PROPERTIES OUTPUT_NAME "main")

add_library(Polynomial polynomial.cpp)
target_sources(Polynomial
        PUBLIC
            FILE_SET HEADERS
            FILES polynomial.h
)

target_link_libraries(lab2_main PRIVATE Polynomial)

add_executable(lab2_tests tests.cpp)
target_link_libraries(lab2_tests PRIVATE Polynomial GTest::gtest_main)
gtest_discover_tests(lab2_tests)
