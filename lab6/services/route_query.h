#pragma once

#include "../models/route.h"

#include <optional>

class IRouteQuery {
public:
    virtual ~IRouteQuery() = default;

    virtual std::optional<Route> findById(Id id) const = 0;
};
