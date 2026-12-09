#pragma once

#include "delivery.h"

class ExpressDelivery final : public Delivery {
public:
    using Delivery::Delivery;

    bool supportsWeight(WeightGrams order_weight_g) const noexcept override;

    std::chrono::system_clock::time_point calculateEstimatedArrival(
        std::chrono::minutes route_duration) const override;

    MoneyKopecks calculateCost(
        DistanceMeters route_distance_m,
        WeightGrams order_weight_g) const override;
};
