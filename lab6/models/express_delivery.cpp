#include "express_delivery.h"

#include <stdexcept>

namespace {
constexpr WeightGrams kMaxDronePayloadGrams = 5000;
constexpr std::chrono::minutes kExpressDispatchBuffer{10};
constexpr std::int64_t kExpressDurationDivisor = 2;
constexpr MoneyKopecks kExpressCostKopecksPerMeter = 10;
constexpr MoneyKopecks kExpressCostKopecksPerGram = 2;
}

bool ExpressDelivery::supportsWeight(WeightGrams order_weight_g) const noexcept {
    return order_weight_g >= 0 && order_weight_g <= kMaxDronePayloadGrams;
}

std::chrono::system_clock::time_point ExpressDelivery::calculateEstimatedArrival(
    std::chrono::minutes route_duration) const {
    if (route_duration < std::chrono::minutes::zero()) {
        throw std::invalid_argument("Route duration cannot be negative");
    }

    auto departure_time = getDepartureTime().value_or(getCreatedAt() + kExpressDispatchBuffer);
    auto estimated_duration = std::chrono::minutes(
        (route_duration.count() + kExpressDurationDivisor - 1) / kExpressDurationDivisor);
    return departure_time + estimated_duration;
}

MoneyKopecks ExpressDelivery::calculateCost(
    DistanceMeters route_distance_m,
    WeightGrams order_weight_g) const {
    if (route_distance_m < 0) {
        throw std::invalid_argument("Route distance cannot be negative");
    }
    if (!supportsWeight(order_weight_g)) {
        throw std::invalid_argument("Order weight exceeds the drone payload limit");
    }

    return route_distance_m * kExpressCostKopecksPerMeter
        + order_weight_g * kExpressCostKopecksPerGram;
}
