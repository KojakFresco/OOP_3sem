#pragma once
#include "car.h"

class Criteria {
public:
    Criteria() = default;
    virtual ~Criteria() = default;

    [[nodiscard]] virtual bool check(const Car&) const = 0;
};
