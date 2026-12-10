#pragma once

#include "../models/common.h"
#include "../models/delivery.h"

#include <chrono>

struct DeliverySearchData {
    Id id;
    DeliveryStatus status;
    WeightGrams total_weight_g;
    DistanceMeters route_distance_m;
    Address origin_address;
    Address destination_address;
    std::chrono::system_clock::time_point estimated_arrival;
};
