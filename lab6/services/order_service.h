#pragma once

#include "order_query.h"

#include <map>
#include <string>

class OrderService final : public IOrderQuery {
    std::map<Id, Order> orders_;
    Id next_id_ = 1;

public:
    OrderService() = default;

    OrderService(OrderService const&) = delete;
    OrderService& operator=(OrderService const&) = delete;

    OrderService(OrderService&&) = default;
    OrderService& operator=(OrderService&&) = default;

    Id create(
        WeightGrams weight_g,
        Address origin_address,
        Address destination_address,
        std::string customer_name);

    std::optional<Order> findById(Id id) const override;

    [[nodiscard]] bool update(
        Id id,
        WeightGrams weight_g,
        Address origin_address,
        Address destination_address,
        std::string customer_name);

    [[nodiscard]] bool remove(Id id);
};
