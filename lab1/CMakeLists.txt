add_executable(lab1_main main.cpp)

set_target_properties(lab1_main PROPERTIES OUTPUT_NAME "main")

add_library(ArrayOps array_ops.cpp)
target_sources(ArrayOps
        PUBLIC
            FILE_SET HEADERS
            FILES array_ops.h
)

target_link_libraries(lab1_main
        PRIVATE
        ArrayOps
)

add_executable(run_tests array_ops_tests.cpp)
target_link_libraries(run_tests PRIVATE ArrayOps GTest::gtest_main)
gtest_discover_tests(run_tests)