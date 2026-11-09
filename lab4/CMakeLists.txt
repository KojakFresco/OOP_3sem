add_executable(lab4_main main.cpp)

set_target_properties(lab4_main PROPERTIES OUTPUT_NAME "main")

add_library(shape3d INTERFACE)
target_sources(shape3d INTERFACE
        FILE_SET HEADERS
        FILES shape3d.h
)

add_library(Shapes
        shapes/sphere.cpp
        shapes/cube.cpp
        shapes/cone.cpp
)
target_sources(Shapes PUBLIC
        FILE_SET HEADERS
        BASE_DIRS shapes
        FILES
            shapes/sphere.h
            shapes/cube.h
            shapes/cone.h
)
target_link_libraries(Shapes PUBLIC shape3d)

add_library(ShapeCollection
        shape_collection.cpp
)
target_sources(ShapeCollection PUBLIC
        FILE_SET HEADERS
        FILES shape_collection.h
)
target_link_libraries(ShapeCollection PUBLIC shape3d)

target_link_libraries(lab4_main PRIVATE Shapes project_warnings)

add_executable(shape_tests tests/shape_tests.cpp)
target_link_libraries(shape_tests PRIVATE ShapeCollection Shapes GTest::gtest_main)
gtest_discover_tests(shape_tests)
