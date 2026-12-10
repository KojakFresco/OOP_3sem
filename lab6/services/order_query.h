#pragma once

#include "../models/order.h"

#include <optional>

class IOrderQuery {
public:
    virtual ~IOrderQuery() = default;

    virtual std::optional<Order> findById(Id id) const = 0;
};
