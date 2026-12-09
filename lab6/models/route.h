#pragma once

#include "common.h"

#include <chrono>

class Route {
    Id id_;
    Address origin_address_;
    Address destination_address_;
    DistanceMeters distance_m_;
    std::chrono::minutes duration_;

public:
    Route(Id id,
          Address origin_address,
          Address destination_address,
          DistanceMeters distance_m,
          std::chrono::minutes duration);

    Id getId() const noexcept { return id_; }
    Address const& getOriginAddress() const noexcept { return origin_address_; }
    Address const& getDestinationAddress() const noexcept { return destination_address_; }
    DistanceMeters getDistanceMeters() const noexcept { return distance_m_; }
    std::chrono::minutes getDuration() const noexcept { return duration_; }
};
