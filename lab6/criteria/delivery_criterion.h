#pragma once

#include "delivery_search_data.h"

class IDeliveryCriterion {
public:
    virtual ~IDeliveryCriterion() = default;

    [[nodiscard]] virtual bool check(DeliverySearchData const& data) const = 0;
};
