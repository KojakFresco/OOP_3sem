#pragma once
#include "criteria.h"

class AllCriteria final : public Criteria {
public:
    [[nodiscard]] bool check(const Car&) const override {
        return true;
    }
};

class CarVariant9Criteria final : public Criteria {
    double lo_;
    double hi_;
    double max_consumption_;

public:
    CarVariant9Criteria(double lo, double hi, double max_consumption)
        : lo_(lo), hi_(hi), max_consumption_(max_consumption) {}

    [[nodiscard]] bool check(const Car& car) const override {
        return car.volume() >= lo_ && car.volume() < hi_ && car.consumption() < max_consumption_;
    }
};
