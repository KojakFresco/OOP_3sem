#pragma once

#include "order_query.h"
#include "route_query.h"
#include "../models/delivery.h"
#include "../criteria/delivery_search_data.h"

#include <chrono>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class IDeliveryCriterion;

class DeliveryService final {
public:
    using Creator = std::function<std::shared_ptr<Delivery>(
        Id,
        Id,
        Id,
        std::chrono::system_clock::time_point)>;

private:
    struct Entry {
        std::string type;
        std::shared_ptr<Delivery> delivery;
    };

    std::shared_ptr<IOrderQuery const> order_query_;
    std::shared_ptr<IRouteQuery const> route_query_;
    std::map<Id, Entry> deliveries_;
    std::map<std::string, Creator> creators_;
    Id next_id_ = 1;

    std::shared_ptr<Delivery> makeDelivery(
        std::string const& type,
        Id id,
        Id order_id,
        Id route_id,
        std::chrono::system_clock::time_point deadline) const;

    std::optional<DeliverySearchData> makeSearchData(Entry const& entry) const;

public:
    DeliveryService(
        std::shared_ptr<IOrderQuery const> order_query,
        std::shared_ptr<IRouteQuery const> route_query);

    DeliveryService(DeliveryService const&) = delete;
    DeliveryService& operator=(DeliveryService const&) = delete;

    DeliveryService(DeliveryService&&) = default;
    DeliveryService& operator=(DeliveryService&&) = default;

    void registerType(std::string type, Creator creator);
    std::vector<std::string> registeredTypes() const;

    Id create(
        std::string const& type,
        Id order_id,
        Id route_id,
        std::chrono::system_clock::time_point deadline);

    std::weak_ptr<Delivery const> findById(Id id) const;

    std::vector<std::weak_ptr<Delivery const>> select(
        IDeliveryCriterion const& criterion) const;

    std::size_t count(IDeliveryCriterion const& criterion) const;

    [[nodiscard]] std::size_t removeByCriterion(IDeliveryCriterion const& criterion);

    MoneyKopecks sumCost(IDeliveryCriterion const& criterion) const;

    std::optional<MoneyKopecks> averageCost(IDeliveryCriterion const& criterion) const;

    std::vector<std::weak_ptr<Delivery const>> topNByEstimatedArrival(std::size_t n) const;

    [[nodiscard]] bool update(
        Id id,
        Id order_id,
        Id route_id,
        std::chrono::system_clock::time_point deadline);

    [[nodiscard]] bool remove(Id id);
};
