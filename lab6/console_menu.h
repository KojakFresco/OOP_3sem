#pragma once

#include "services/delivery_service.h"
#include "services/order_service.h"
#include "services/route_service.h"
#include "models/common.h"
#include "models/delivery.h"
#include "models/order.h"
#include "models/route.h"

#include <chrono>
#include <cstdint>
#include <functional>
#include <istream>
#include <map>
#include <memory>
#include <optional>
#include <ostream>
#include <string>

class IDeliveryCriterion;

class ConsoleMenu final {
public:
    using CriterionFactory = std::function<std::unique_ptr<IDeliveryCriterion>(
        std::istream&,
        std::ostream&)>;

private:
    std::shared_ptr<OrderService> order_service_;
    std::shared_ptr<RouteService> route_service_;
    std::shared_ptr<DeliveryService> delivery_service_;
    std::istream& input_;
    std::ostream& output_;
    std::map<std::string, CriterionFactory> criterion_factories_;
    bool readLine(std::string const& prompt, std::string& value);
    std::optional<std::int64_t> readInteger(std::string const& prompt);
    std::optional<Id> readId(std::string const& prompt);
    std::optional<Address> readAddress(std::string const& label);
    std::unique_ptr<IDeliveryCriterion> readCriterion();

    void printMainMenu() const;
    void ordersMenu();
    void routesMenu();
    void deliveriesMenu();
    void deliveryQueriesMenu();

    void createOrder();
    void findOrder();
    void updateOrder();
    void removeOrder();
    void createRoute();
    void findRoute();
    void updateRoute();
    void removeRoute();
    void createDelivery();
    void findDelivery();
    void updateDelivery();
    void removeDelivery();
    void selectDeliveries();
    void countDeliveries();
    void sumDeliveryCosts();
    void averageDeliveryCost();
    void removeDeliveriesByCriterion();
    void printTopDeliveries();

    void printOrder(Order const& order) const;
    void printRoute(Route const& route) const;
    void printDelivery(Delivery const& delivery) const;
    void printDelivery(std::weak_ptr<Delivery const> const& delivery) const;
    void printAddress(Address const& address) const;
    void printTime(std::chrono::system_clock::time_point time) const;
    void printMoney(MoneyKopecks amount) const;
    std::string statusName(DeliveryStatus status) const;

public:
    ConsoleMenu(
        std::shared_ptr<OrderService> order_service,
        std::shared_ptr<RouteService> route_service,
        std::shared_ptr<DeliveryService> delivery_service,
        std::istream& input,
        std::ostream& output);

    void registerCriterion(std::string name, CriterionFactory factory);
    void run();
};
