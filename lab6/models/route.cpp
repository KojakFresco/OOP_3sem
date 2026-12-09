#include "route.h"

#include <stdexcept>
#include <utility>

Route::Route(Id id,
             Address origin_address,
             Address destination_address,
             DistanceMeters distance_m,
             std::chrono::minutes duration)
    : id_(id),
      origin_address_(std::move(origin_address)),
      destination_address_(std::move(destination_address)),
      distance_m_(distance_m),
      duration_(duration) {
    if (distance_m_ < 0) {
        throw std::invalid_argument("Route distance cannot be negative");
    }
    if (duration_ < std::chrono::minutes::zero()) {
        throw std::invalid_argument("Route duration cannot be negative");
    }
}
