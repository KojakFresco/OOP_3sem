add_executable(lab6 main.cpp console_menu.cpp)
target_sources(lab6 PRIVATE
        services/delivery_service.cpp
        services/order_service.cpp
        services/route_service.cpp
)

set_target_properties(lab6 PROPERTIES OUTPUT_NAME "main")

add_library(Models
        models/order.cpp
        models/route.cpp
        models/delivery.cpp
        models/courier_delivery.cpp
        models/express_delivery.cpp
)
target_sources(Models INTERFACE
        FILE_SET HEADERS
        BASE_DIRS models
        FILES
            models/common.h
            models/delivery.h
            models/courier_delivery.h
            models/express_delivery.h
            models/order.h
            models/route.h
)

target_link_libraries(Models PRIVATE project_warnings)
target_link_libraries(lab6 PRIVATE Models project_warnings)

add_executable(lab6_tests
        tests/lab6_tests.cpp
        services/delivery_service.cpp
        services/order_service.cpp
        services/route_service.cpp
)
target_link_libraries(lab6_tests PRIVATE Models GTest::gtest_main project_warnings)
gtest_discover_tests(lab6_tests)

