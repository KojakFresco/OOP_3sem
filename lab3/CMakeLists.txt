add_executable(lab3_main main.cpp)

set_target_properties(lab3_main PROPERTIES OUTPUT_NAME "main")

add_library(Fraction fraction.cpp)
target_sources(Fraction
        PUBLIC
        FILE_SET HEADERS
        FILES fraction.h
)

add_library(FractionSet fraction_set.cpp)
target_sources(FractionSet
        PUBLIC
        FILE_SET HEADERS
        FILES fraction_set.h
)

target_link_libraries(lab3_main PRIVATE Fraction)
target_link_libraries(lab3_main PRIVATE FractionSet)

add_executable(fraction_tests tests/fraction_tests.cpp)
add_executable(set_tests tests/set_tests.cpp)
target_link_libraries(fraction_tests PRIVATE Fraction GTest::gtest_main)
target_link_libraries(set_tests PRIVATE FractionSet Fraction GTest::gtest_main)
gtest_discover_tests(fraction_tests set_tests)