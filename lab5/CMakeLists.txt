add_executable(lab5_main main.cpp)

set_target_properties(lab5_main PROPERTIES OUTPUT_NAME "main")

add_library(Car car.cpp)
target_sources(Car PUBLIC
        FILE_SET HEADERS
        FILES car.h)

add_library(Criteria INTERFACE)
target_sources(Criteria INTERFACE
        FILE_SET HEADERS
        FILES criteria.h)

add_library(SpecificCriteria INTERFACE)
target_sources(SpecificCriteria INTERFACE
        FILE_SET HEADERS
        FILES specific_criteria.h)
target_link_libraries(SpecificCriteria INTERFACE Criteria)

add_library(Selection selection.cpp)
target_sources(Selection PUBLIC
        FILE_SET HEADERS
        FILES selection.h)

add_library(BinaryTree binary_tree.cpp)
target_sources(BinaryTree PUBLIC
        FILE_SET HEADERS
        FILES binary_tree.h)
target_link_libraries(BinaryTree PUBLIC Car Selection Criteria)

target_link_libraries(lab5_main PRIVATE Car BinaryTree Selection SpecificCriteria project_warnings)

add_executable(lab5_tests tests.cpp)
target_link_libraries(lab5_tests PRIVATE Selection SpecificCriteria Car BinaryTree GTest::gtest_main project_warnings)
gtest_discover_tests(lab5_tests)