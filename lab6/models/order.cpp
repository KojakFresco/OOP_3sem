#include "order.h"

#include <stdexcept>
#include <utility>

Order::Order(Id id,
             WeightGrams weight_g,
             Address origin_address,
             Address destination_address,
             std::string customer_name)
    : id_(id),
      weight_g_(weight_g),
      origin_address_(std::move(origin_address)),
      destination_address_(std::move(destination_address)),
      customer_name_(std::move(customer_name)) {
    if (weight_g_ < 0) {
        throw std::invalid_argument("Order weight cannot be negative");
    }
}
