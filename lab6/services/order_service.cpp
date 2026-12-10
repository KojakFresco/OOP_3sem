#include "order_service.h"

#include <limits>
#include <stdexcept>
#include <utility>

Id OrderService::create(
    WeightGrams weight_g,
    Address origin_address,
    Address destination_address,
    std::string customer_name) {
    if (next_id_ == std::numeric_limits<Id>::max()) {
        throw std::overflow_error("Order ID space is exhausted");
    }

    Id const id = next_id_;
    Order order{id,
                weight_g,
                std::move(origin_address),
                std::move(destination_address),
                std::move(customer_name)};

    auto const inserted = orders_.emplace(id, std::move(order)).second;
    if (!inserted) {
        throw std::logic_error("Generated order ID already exists");
    }

    ++next_id_;
    return id;
}

std::optional<Order> OrderService::findById(Id id) const {
    auto const iterator = orders_.find(id);
    if (iterator == orders_.end()) {
        return std::nullopt;
    }

    return iterator->second;
}

bool OrderService::update(
    Id id,
    WeightGrams weight_g,
    Address origin_address,
    Address destination_address,
    std::string customer_name) {
    auto const iterator = orders_.find(id);
    if (iterator == orders_.end()) {
        return false;
    }

    Order updated_order{id,
                        weight_g,
                        std::move(origin_address),
                        std::move(destination_address),
                        std::move(customer_name)};
    iterator->second = std::move(updated_order);
    return true;
}

bool OrderService::remove(Id id) {
    return orders_.erase(id) != 0;
}
