#include "courier_delivery.h"

#include <stdexcept>

namespace {
constexpr std::chrono::minutes kCourierDispatchBuffer{30};
constexpr MoneyKopecks kCourierCostKopecksPerMeter = 5;
constexpr MoneyKopecks kCourierCostKopecksPerGram = 1;
}

bool CourierDelivery::supportsWeight(WeightGrams order_weight_g) const noexcept {
    return order_weight_g >= 0;
}

std::chrono::system_clock::time_point CourierDelivery::calculateEstimatedArrival(
    std::chrono::minutes route_duration) const {
    if (route_duration < std::chrono::minutes::zero()) {
        throw std::invalid_argument("Route duration cannot be negative");
    }

    auto departure_time = getDepartureTime().value_or(getCreatedAt() + kCourierDispatchBuffer);
    return departure_time + route_duration;
}

MoneyKopecks CourierDelivery::calculateCost(
    DistanceMeters route_distance_m,
    WeightGrams order_weight_g) const {
    if (route_distance_m < 0) {
        throw std::invalid_argument("Route distance cannot be negative");
    }
    if (!supportsWeight(order_weight_g)) {
        throw std::invalid_argument("Order weight cannot be negative");
    }

    return route_distance_m * kCourierCostKopecksPerMeter
        + order_weight_g * kCourierCostKopecksPerGram;
}
