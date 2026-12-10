#pragma once

#include "route_query.h"

#include <chrono>
#include <map>

class RouteService final : public IRouteQuery {
    std::map<Id, Route> routes_;
    Id next_id_ = 1;

public:
    RouteService() = default;

    RouteService(RouteService const&) = delete;
    RouteService& operator=(RouteService const&) = delete;

    RouteService(RouteService&&) = default;
    RouteService& operator=(RouteService&&) = default;

    Id create(
        Address origin_address,
        Address destination_address,
        DistanceMeters distance_m,
        std::chrono::minutes duration);

    std::optional<Route> findById(Id id) const override;

    [[nodiscard]] bool update(
        Id id,
        Address origin_address,
        Address destination_address,
        DistanceMeters distance_m,
        std::chrono::minutes duration);

    [[nodiscard]] bool remove(Id id);
};
