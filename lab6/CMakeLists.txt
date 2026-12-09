add_executable(lab6 main.cpp)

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

target_link_libraries(lab6 PRIVATE Models)

