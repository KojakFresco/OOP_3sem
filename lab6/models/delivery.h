#pragma once

#include "common.h"

#include <chrono>
#include <optional>

enum class DeliveryStatus {
    Created,
    Assigned,
    InTransit,
    Delivered,
    Cancelled
};

class Delivery {
    Id id_;
    Id order_id_;
    Id route_id_;
    std::chrono::system_clock::time_point deadline_;
    std::chrono::system_clock::time_point created_at_;
    std::optional<std::chrono::system_clock::time_point> departure_time_;
    DeliveryStatus status_ = DeliveryStatus::Created;

public:
    Delivery(Id id,
             Id order_id,
             Id route_id,
             std::chrono::system_clock::time_point deadline);

    virtual ~Delivery();

    Id getId() const noexcept { return id_; }
    Id getOrderId() const noexcept { return order_id_; }
    Id getRouteId() const noexcept { return route_id_; }
    std::chrono::system_clock::time_point getDeadline() const noexcept { return deadline_; }
    std::chrono::system_clock::time_point getCreatedAt() const noexcept { return created_at_; }

    std::optional<std::chrono::system_clock::time_point> getDepartureTime() const noexcept {
        return departure_time_;
    }

    DeliveryStatus getStatus() const noexcept { return status_; }
    void setStatus(DeliveryStatus status);
    void start(std::chrono::system_clock::time_point departure_time =
            std::chrono::system_clock::now());

    [[nodiscard]] virtual bool supportsWeight(WeightGrams order_weight_g) const noexcept = 0;

    virtual std::chrono::system_clock::time_point calculateEstimatedArrival(
        std::chrono::minutes route_duration) const = 0;

    virtual MoneyKopecks calculateCost(
        DistanceMeters route_distance_m,
        WeightGrams order_weight_g) const = 0;
};
