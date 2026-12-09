#include "delivery.h"

#include <stdexcept>

Delivery::Delivery(Id id,
                   Id order_id,
                   Id route_id,
                   std::chrono::system_clock::time_point deadline)
    : id_(id),
      order_id_(order_id),
      route_id_(route_id),
      deadline_(deadline),
      created_at_(std::chrono::system_clock::now()) {}

void Delivery::setStatus(DeliveryStatus status) {
    if (status == DeliveryStatus::InTransit) {
        throw std::invalid_argument("Use start() to set the InTransit status");
    }
    if (status_ == DeliveryStatus::Delivered || status_ == DeliveryStatus::Cancelled) {
        throw std::logic_error("A completed or cancelled delivery cannot change status");
    }

    switch (status) {
        case DeliveryStatus::Created:
            if (status_ != DeliveryStatus::Created) {
                throw std::logic_error("A delivery cannot return to Created status");
            }
            break;
        case DeliveryStatus::Assigned:
            if (status_ != DeliveryStatus::Created) {
                throw std::logic_error("Only a newly created delivery can be assigned");
            }
            break;
        case DeliveryStatus::Delivered:
            if (status_ != DeliveryStatus::InTransit) {
                throw std::logic_error("Only an in-transit delivery can be delivered");
            }
            break;
        case DeliveryStatus::Cancelled:
            break;
        case DeliveryStatus::InTransit:
            break;
    }

    status_ = status;
}

void Delivery::start(std::chrono::system_clock::time_point departure_time) {
    if (status_ != DeliveryStatus::Created && status_ != DeliveryStatus::Assigned) {
        throw std::logic_error("Only a created or assigned delivery can start");
    }

    departure_time_ = departure_time;
    status_ = DeliveryStatus::InTransit;
}

Delivery::~Delivery() = default;
