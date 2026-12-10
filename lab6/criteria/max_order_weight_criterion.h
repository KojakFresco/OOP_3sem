#pragma once

#include "delivery_criterion.h"

#include <stdexcept>

class MaxOrderWeightCriterion final : public IDeliveryCriterion {
    WeightGrams max_weight_g_;

public:
    explicit MaxOrderWeightCriterion(WeightGrams max_weight_g)
        : max_weight_g_(max_weight_g) {
        if (max_weight_g_ < 0) {
            throw std::invalid_argument("Maximum order weight cannot be negative");
        }
    }

    [[nodiscard]] bool check(DeliverySearchData const& data) const override {
        return data.total_weight_g <= max_weight_g_;
    }
};
