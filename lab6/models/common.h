#pragma once

#include <cstdint>
#include <string>

using Id = std::uint64_t;
using WeightGrams = std::int64_t;
using DistanceMeters = std::int64_t;
using MoneyKopecks = std::int64_t;

struct Address {
    std::string city;
    std::string street;
    std::string house;

    bool operator==(Address const&) const = default;
};
