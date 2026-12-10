#pragma once

#include "delivery_criterion.h"

class EstimatedArrivalBeforeCriterion final : public IDeliveryCriterion {
    std::chrono::system_clock::time_point latest_arrival_;

public:
    explicit EstimatedArrivalBeforeCriterion(
        std::chrono::system_clock::time_point latest_arrival)
        : latest_arrival_(latest_arrival) {}

    [[nodiscard]] bool check(DeliverySearchData const& data) const override {
        return data.estimated_arrival < latest_arrival_;
    }
};
