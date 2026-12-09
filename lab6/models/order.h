#pragma once

#include "common.h"

#include <string>

class Order {
    Id id_;
    WeightGrams weight_g_;
    Address origin_address_;
    Address destination_address_;
    std::string customer_name_;

public:
    Order(Id id,
          WeightGrams weight_g,
          Address origin_address,
          Address destination_address,
          std::string customer_name);

    Id getId() const noexcept { return id_; }
    WeightGrams getWeightGrams() const noexcept { return weight_g_; }
    Address const& getOriginAddress() const noexcept { return origin_address_; }
    Address const& getDestinationAddress() const noexcept { return destination_address_; }
    std::string const& getCustomerName() const noexcept { return customer_name_; }
};
