#include "delivery_service.h"
#include "../criteria/delivery_criterion.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

DeliveryService::DeliveryService(
    std::shared_ptr<IOrderQuery const> order_query,
    std::shared_ptr<IRouteQuery const> route_query)
    : order_query_(std::move(order_query)),
      route_query_(std::move(route_query)) {
    if (!order_query_ || !route_query_) {
        throw std::invalid_argument("Order and route query services must be provided");
    }
}

void DeliveryService::registerType(std::string type, Creator creator) {
    if (type.empty() || !creator) {
        throw std::invalid_argument("Delivery type and creator must be provided");
    }

    auto const inserted = creators_.emplace(std::move(type), std::move(creator)).second;
    if (!inserted) {
        throw std::logic_error("Delivery type is already registered");
    }
}

std::vector<std::string> DeliveryService::registeredTypes() const {
    std::vector<std::string> types;
    types.reserve(creators_.size());
    for (auto const& item : creators_) {
        types.push_back(item.first);
    }
    return types;
}

std::shared_ptr<Delivery> DeliveryService::makeDelivery(
    std::string const& type,
    Id id,
    Id order_id,
    Id route_id,
    std::chrono::system_clock::time_point deadline) const {
    auto const creator = creators_.find(type);
    if (creator == creators_.end()) {
        throw std::invalid_argument("Delivery type is not registered");
    }

    auto const order = order_query_->findById(order_id);
    if (!order) {
        throw std::invalid_argument("Order does not exist");
    }

    auto const route = route_query_->findById(route_id);
    if (!route) {
        throw std::invalid_argument("Route does not exist");
    }

    auto delivery = creator->second(id, order_id, route_id, deadline);
    if (!delivery) {
        throw std::logic_error("Delivery creator returned an empty object");
    }
    if (!delivery->supportsWeight(order->getWeightGrams())) {
        throw std::invalid_argument("Delivery type does not support the order weight");
    }

    return delivery;
}

std::optional<DeliverySearchData> DeliveryService::makeSearchData(
    Entry const& entry) const {
    auto const order = order_query_->findById(entry.delivery->getOrderId());
    if (!order) {
        return std::nullopt;
    }

    auto const route = route_query_->findById(entry.delivery->getRouteId());
    if (!route) {
        return std::nullopt;
    }

    return DeliverySearchData{
        .id = entry.delivery->getId(),
        .status = entry.delivery->getStatus(),
        .total_weight_g = order->getWeightGrams(),
        .route_distance_m = route->getDistanceMeters(),
        .origin_address = order->getOriginAddress(),
        .destination_address = order->getDestinationAddress(),
        .estimated_arrival = entry.delivery->calculateEstimatedArrival(route->getDuration())
    };
}

Id DeliveryService::create(
    std::string const& type,
    Id order_id,
    Id route_id,
    std::chrono::system_clock::time_point deadline) {
    if (next_id_ == std::numeric_limits<Id>::max()) {
        throw std::overflow_error("Delivery ID space is exhausted");
    }

    Id const id = next_id_;
    auto delivery = makeDelivery(type, id, order_id, route_id, deadline);
    auto const inserted = deliveries_.emplace(id, Entry{type, std::move(delivery)}).second;
    if (!inserted) {
        throw std::logic_error("Generated delivery ID already exists");
    }

    ++next_id_;
    return id;
}

std::weak_ptr<Delivery const> DeliveryService::findById(Id id) const {
    auto const iterator = deliveries_.find(id);
    if (iterator == deliveries_.end()) {
        return {};
    }

    return iterator->second.delivery;
}

std::vector<std::weak_ptr<Delivery const>> DeliveryService::select(
    IDeliveryCriterion const& criterion) const {
    std::vector<std::weak_ptr<Delivery const>> matching_deliveries;
    for (auto const& item: deliveries_) {
        auto const& entry = item.second;
        auto const data = makeSearchData(entry);
        if (data && criterion.check(*data)) {
            matching_deliveries.push_back(entry.delivery);
        }
    }

    return matching_deliveries;
}

std::size_t DeliveryService::count(IDeliveryCriterion const& criterion) const {
    std::size_t matching_count = 0;
    for (auto const& item: deliveries_) {
        auto const& entry = item.second;
        auto const data = makeSearchData(entry);
        if (data && criterion.check(*data)) {
            ++matching_count;
        }
    }

    return matching_count;
}

std::size_t DeliveryService::removeByCriterion(IDeliveryCriterion const& criterion) {
    std::size_t removed_count = 0;
    auto iterator = deliveries_.begin();
    while (iterator != deliveries_.end()) {
        auto const data = makeSearchData(iterator->second);
        if (data && criterion.check(*data)) {
            iterator = deliveries_.erase(iterator);
            ++removed_count;
        } else {
            ++iterator;
        }
    }

    return removed_count;
}

MoneyKopecks DeliveryService::sumCost(IDeliveryCriterion const& criterion) const {
    MoneyKopecks total_cost = 0;
    for (auto const& item: deliveries_) {
        auto const& entry = item.second;
        auto const data = makeSearchData(entry);
        if (!data || !criterion.check(*data)) {
            continue;
        }

        MoneyKopecks const cost = entry.delivery->calculateCost(
            data->route_distance_m,
            data->total_weight_g);
        if (cost < 0) {
            throw std::logic_error("Delivery cost cannot be negative");
        }
        if (total_cost > std::numeric_limits<MoneyKopecks>::max() - cost) {
            throw std::overflow_error("Total delivery cost exceeds the supported range");
        }
        total_cost += cost;
    }

    return total_cost;
}

std::optional<MoneyKopecks> DeliveryService::averageCost(
    IDeliveryCriterion const& criterion) const {
    auto const matching_count = count(criterion);
    if (matching_count == 0) {
        return std::nullopt;
    }

    MoneyKopecks const total_cost = sumCost(criterion);
    auto const divisor = static_cast<MoneyKopecks>(matching_count);
    MoneyKopecks average = total_cost / divisor;
    MoneyKopecks const remainder = total_cost % divisor;
    if (remainder >= (divisor + 1) / 2) {
        ++average;
    }

    return average;
}

std::vector<std::weak_ptr<Delivery const>> DeliveryService::topNByEstimatedArrival(
    std::size_t n) const {
    struct RankedDelivery {
        std::chrono::system_clock::time_point estimated_arrival;
        Id id;
        std::weak_ptr<Delivery const> delivery;
    };

    std::vector<RankedDelivery> ranked_deliveries;
    ranked_deliveries.reserve(deliveries_.size());

    for (auto const& [id, entry] : deliveries_) {
        auto const data = makeSearchData(entry);
        if (data) {
            ranked_deliveries.push_back({data->estimated_arrival, id, entry.delivery});
        }
    }

    std::ranges::sort(ranked_deliveries,
                      [](RankedDelivery const& left, RankedDelivery const& right) {
                          if (left.estimated_arrival == right.estimated_arrival) {
                              return left.id < right.id;
                          }
                          return left.estimated_arrival < right.estimated_arrival;
                      });

    if (ranked_deliveries.size() > n) {
        ranked_deliveries.resize(n);
    }

    std::vector<std::weak_ptr<Delivery const>> result;
    result.reserve(ranked_deliveries.size());
    for (RankedDelivery& ranked_delivery : ranked_deliveries) {
        result.push_back(std::move(ranked_delivery.delivery));
    }

    return result;
}

bool DeliveryService::update(
    Id id,
    Id order_id,
    Id route_id,
    std::chrono::system_clock::time_point deadline) {
    auto const iterator = deliveries_.find(id);
    if (iterator == deliveries_.end()
        || iterator->second.delivery->getStatus() != DeliveryStatus::Created) {
        return false;
    }

    auto updated_delivery = makeDelivery(
        iterator->second.type,
        id,
        order_id,
        route_id,
        deadline);
    iterator->second.delivery = std::move(updated_delivery);
    return true;
}

bool DeliveryService::remove(Id id) {
    return deliveries_.erase(id) != 0;
}
