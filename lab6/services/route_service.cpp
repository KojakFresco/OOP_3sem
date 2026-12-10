#include "route_service.h"

#include <limits>
#include <stdexcept>
#include <utility>

Id RouteService::create(
    Address origin_address,
    Address destination_address,
    DistanceMeters distance_m,
    std::chrono::minutes duration) {
    if (next_id_ == std::numeric_limits<Id>::max()) {
        throw std::overflow_error("Route ID space is exhausted");
    }

    Id const id = next_id_;
    Route route{id,
                std::move(origin_address),
                std::move(destination_address),
                distance_m,
                duration};

    auto const inserted = routes_.emplace(id, std::move(route)).second;
    if (!inserted) {
        throw std::logic_error("Generated route ID already exists");
    }

    ++next_id_;
    return id;
}

std::optional<Route> RouteService::findById(Id id) const {
    auto const iterator = routes_.find(id);
    if (iterator == routes_.end()) {
        return std::nullopt;
    }

    return iterator->second;
}

bool RouteService::update(
    Id id,
    Address origin_address,
    Address destination_address,
    DistanceMeters distance_m,
    std::chrono::minutes duration) {
    auto const iterator = routes_.find(id);
    if (iterator == routes_.end()) {
        return false;
    }

    Route updated_route{id,
                        std::move(origin_address),
                        std::move(destination_address),
                        distance_m,
                        duration};
    iterator->second = std::move(updated_route);
    return true;
}

bool RouteService::remove(Id id) {
    return routes_.erase(id) != 0;
}
