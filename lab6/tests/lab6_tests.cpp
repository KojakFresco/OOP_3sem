#include "../criteria/delivery_criterion.h"
#include "../criteria/estimated_arrival_before_criterion.h"
#include "../criteria/max_order_weight_criterion.h"
#include "../models/courier_delivery.h"
#include "../models/express_delivery.h"
#include "../services/delivery_service.h"
#include "../services/order_service.h"
#include "../services/route_service.h"

#include <gtest/gtest.h>

#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

Address makeAddress(std::string city, std::string street = "Main", std::string house = "1") {
    return Address{std::move(city), std::move(street), std::move(house)};
}

class DestinationCityCriterion final : public IDeliveryCriterion {
    std::string city_;

public:
    explicit DestinationCityCriterion(std::string city) : city_(std::move(city)) {}

    bool check(DeliverySearchData const& data) const override {
        return data.destination_address.city == city_;
    }
};

class DeliveryServiceTest : public ::testing::Test {
protected:
    std::shared_ptr<OrderService> orders = std::make_shared<OrderService>();
    std::shared_ptr<RouteService> routes = std::make_shared<RouteService>();
    std::shared_ptr<DeliveryService> deliveries =
        std::make_shared<DeliveryService>(orders, routes);

    Id order_id{};
    Id route_id{};

    void SetUp() override {
        deliveries->registerType(
            "Курьерская",
            [](Id id, Id linked_order_id, Id linked_route_id, auto deadline) {
                return std::make_shared<CourierDelivery>(
                    id, linked_order_id, linked_route_id, deadline);
            });
        deliveries->registerType(
            "Экспресс",
            [](Id id, Id linked_order_id, Id linked_route_id, auto deadline) {
                return std::make_shared<ExpressDelivery>(
                    id, linked_order_id, linked_route_id, deadline);
            });

        order_id = orders->create(
            1000, makeAddress("Москва"), makeAddress("Тверь"), "Иван Иванов");
        route_id = routes->create(
            makeAddress("Москва"), makeAddress("Тверь"), 100, std::chrono::minutes{20});
    }

    Id createDelivery(std::string const& type = "Курьерская",
                      Id linked_order_id = 0,
                      Id linked_route_id = 0) {
        return deliveries->create(
            type,
            linked_order_id == 0 ? order_id : linked_order_id,
            linked_route_id == 0 ? route_id : linked_route_id,
            std::chrono::system_clock::now() + std::chrono::hours{4});
    }
};

TEST(OrderServiceTest, CreateAndFindReturnsAllOrderFields) {
    OrderService service;
    Address const origin = makeAddress("Москва", "Арбат", "10");
    Address const destination = makeAddress("Казань", "Баумана", "5");

    Id const id = service.create(2500, origin, destination, "Анна Петрова");
    auto const order = service.findById(id);

    ASSERT_TRUE(order.has_value());
    EXPECT_EQ(order->getId(), id);
    EXPECT_EQ(order->getWeightGrams(), 2500);
    EXPECT_EQ(order->getOriginAddress(), origin);
    EXPECT_EQ(order->getDestinationAddress(), destination);
    EXPECT_EQ(order->getCustomerName(), "Анна Петрова");
}

TEST(OrderServiceTest, FindMissingOrderReturnsEmptyOptional) {
    EXPECT_FALSE(OrderService{}.findById(999).has_value());
}

TEST(OrderServiceTest, UpdateChangesExistingOrderAndReportsMissingId) {
    OrderService service;
    Id const id = service.create(1000, makeAddress("A"), makeAddress("B"), "Old name");

    EXPECT_TRUE(service.update(id, 1500, makeAddress("C"), makeAddress("D"), "New name"));
    EXPECT_FALSE(service.update(999, 1500, makeAddress("C"), makeAddress("D"), "New name"));
    auto const updated = service.findById(id);
    ASSERT_TRUE(updated.has_value());
    EXPECT_EQ(updated->getWeightGrams(), 1500);
    EXPECT_EQ(updated->getOriginAddress().city, "C");
    EXPECT_EQ(updated->getCustomerName(), "New name");
}

TEST(OrderServiceTest, RemoveExistingAndMissingOrder) {
    OrderService service;
    Id const id = service.create(500, makeAddress("A"), makeAddress("B"), "Name");

    EXPECT_TRUE(service.remove(id));
    EXPECT_FALSE(service.remove(id));
    EXPECT_FALSE(service.findById(id).has_value());
}

TEST(RouteServiceTest, CreateFindUpdateAndRemoveRoute) {
    RouteService service;
    Address const origin = makeAddress("Москва");
    Address const destination = makeAddress("Тверь");
    Id const id = service.create(origin, destination, 180000, std::chrono::minutes{150});

    auto const route = service.findById(id);
    ASSERT_TRUE(route.has_value());
    EXPECT_EQ(route->getOriginAddress(), origin);
    EXPECT_EQ(route->getDestinationAddress(), destination);
    EXPECT_EQ(route->getDistanceMeters(), 180000);
    EXPECT_EQ(route->getDuration(), std::chrono::minutes{150});

    EXPECT_TRUE(service.update(id, destination, origin, 190000, std::chrono::minutes{160}));
    EXPECT_FALSE(service.update(999, origin, destination, 1, std::chrono::minutes{1}));
    EXPECT_EQ(service.findById(id)->getDistanceMeters(), 190000);
    EXPECT_TRUE(service.remove(id));
    EXPECT_FALSE(service.remove(id));
    EXPECT_FALSE(service.findById(id).has_value());
}

TEST(RouteServiceTest, FindMissingRouteReturnsEmptyOptional) {
    EXPECT_FALSE(RouteService{}.findById(999).has_value());
}

TEST(DeliveryModelTest, CourierCalculatesCostAndEstimatedArrival) {
    CourierDelivery delivery(
        1, 2, 3, std::chrono::system_clock::now() + std::chrono::hours{3});
    auto const estimated_arrival = delivery.calculateEstimatedArrival(std::chrono::minutes{40});

    EXPECT_EQ(delivery.calculateCost(100, 1000), 1500);
    EXPECT_EQ(estimated_arrival,
              delivery.getCreatedAt() + std::chrono::minutes{70});
    EXPECT_TRUE(delivery.supportsWeight(500000));
    EXPECT_FALSE(delivery.supportsWeight(-1));
}

TEST(DeliveryModelTest, ExpressEnforcesDroneWeightAndRoundsDurationUp) {
    ExpressDelivery delivery(1, 2, 3, std::chrono::system_clock::now());
    auto const estimated_arrival = delivery.calculateEstimatedArrival(std::chrono::minutes{21});

    EXPECT_TRUE(delivery.supportsWeight(5000));
    EXPECT_FALSE(delivery.supportsWeight(5001));
    EXPECT_FALSE(delivery.supportsWeight(-1));
    EXPECT_EQ(delivery.calculateCost(100, 1000), 3000);
    EXPECT_EQ(estimated_arrival,
              delivery.getCreatedAt() + std::chrono::minutes{21});
}

TEST(DeliveryModelTest, StartingDeliverySetsDepartureAndTransitStatus) {
    CourierDelivery delivery(1, 2, 3, std::chrono::system_clock::now());
    auto const departure = delivery.getCreatedAt() + std::chrono::hours{1};

    delivery.start(departure);

    EXPECT_EQ(delivery.getStatus(), DeliveryStatus::InTransit);
    ASSERT_TRUE(delivery.getDepartureTime().has_value());
    EXPECT_EQ(*delivery.getDepartureTime(), departure);
    EXPECT_EQ(delivery.calculateEstimatedArrival(std::chrono::minutes{10}),
              departure + std::chrono::minutes{10});
}

TEST(DeliveryModelTest, StatusTransitionsRejectInvalidChanges) {
    CourierDelivery delivery(1, 2, 3, std::chrono::system_clock::now());

    EXPECT_THROW(delivery.setStatus(DeliveryStatus::InTransit), std::invalid_argument);
    delivery.setStatus(DeliveryStatus::Assigned);
    EXPECT_THROW(delivery.setStatus(DeliveryStatus::Created), std::logic_error);
    delivery.start();
    delivery.setStatus(DeliveryStatus::Delivered);
    EXPECT_THROW(delivery.setStatus(DeliveryStatus::Cancelled), std::logic_error);
}

TEST_F(DeliveryServiceTest, RegisteredTypesAreListedAndDuplicatesAreRejected) {
    EXPECT_EQ(deliveries->registeredTypes(),
              (std::vector<std::string>{"Курьерская", "Экспресс"}));
    EXPECT_THROW(
        deliveries->registerType(
            "Курьерская",
            [](Id id, Id linked_order_id, Id linked_route_id, auto deadline) {
                return std::make_shared<CourierDelivery>(
                    id, linked_order_id, linked_route_id, deadline);
            }),
        std::logic_error);
}

TEST_F(DeliveryServiceTest, CreateRejectsInvalidReferencesUnknownTypeAndUnsupportedWeight) {
    auto const deadline = std::chrono::system_clock::now() + std::chrono::hours{1};

    EXPECT_THROW(deliveries->create("missing", order_id, route_id, deadline),
                 std::invalid_argument);
    EXPECT_THROW(deliveries->create("Курьерская", 999, route_id, deadline),
                 std::invalid_argument);
    EXPECT_THROW(deliveries->create("Курьерская", order_id, 999, deadline),
                 std::invalid_argument);

    Id const heavy_order_id = orders->create(
        5001, makeAddress("Москва"), makeAddress("Тверь"), "Тяжёлый заказ");
    EXPECT_THROW(deliveries->create("Экспресс", heavy_order_id, route_id, deadline),
                 std::invalid_argument);

    EXPECT_EQ(createDelivery(), 1U);
}

TEST_F(DeliveryServiceTest, FindReturnsWeakReferenceAndRemoveExpiresIt) {
    Id const id = createDelivery();
    auto const weak_delivery = deliveries->findById(id);
    ASSERT_FALSE(weak_delivery.expired());
    ASSERT_NE(weak_delivery.lock(), nullptr);
    EXPECT_EQ(weak_delivery.lock()->getId(), id);

    EXPECT_TRUE(deliveries->remove(id));
    EXPECT_TRUE(weak_delivery.expired());
    EXPECT_TRUE(deliveries->findById(id).expired());
}

TEST_F(DeliveryServiceTest, UpdateOnlyChangesCreatedDeliveries) {
    Id const id = createDelivery();
    Id const second_order_id = orders->create(
        2000, makeAddress("A"), makeAddress("B"), "Second");
    auto const new_deadline = std::chrono::system_clock::now() + std::chrono::hours{8};

    EXPECT_TRUE(deliveries->update(id, second_order_id, route_id, new_deadline));
    auto updated = std::const_pointer_cast<Delivery>(deliveries->findById(id).lock());
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->getOrderId(), second_order_id);
    EXPECT_EQ(updated->getDeadline(), new_deadline);

    updated->setStatus(DeliveryStatus::Assigned);
    EXPECT_FALSE(deliveries->update(id, order_id, route_id, new_deadline));
}

TEST_F(DeliveryServiceTest, SelectAndCountApplyPolymorphicCriterion) {
    Id const light_delivery = createDelivery();
    Id const heavy_order_id = orders->create(
        3000, makeAddress("Москва"), makeAddress("Казань"), "Heavy");
    Id const heavy_delivery = createDelivery("Курьерская", heavy_order_id);
    MaxOrderWeightCriterion criterion(2000);

    auto const selected = deliveries->select(criterion);

    ASSERT_EQ(selected.size(), 1U);
    EXPECT_EQ(selected.front().lock()->getId(), light_delivery);
    EXPECT_EQ(deliveries->count(criterion), 1U);
    EXPECT_NE(light_delivery, heavy_delivery);
}

TEST_F(DeliveryServiceTest, SumAndAverageCostUseMatchingDeliveries) {
    createDelivery("Курьерская");
    createDelivery("Экспресс");
    MaxOrderWeightCriterion criterion(1000);

    EXPECT_EQ(deliveries->sumCost(criterion), 4500);
    ASSERT_TRUE(deliveries->averageCost(criterion).has_value());
    EXPECT_EQ(*deliveries->averageCost(criterion), 2250);
}

TEST_F(DeliveryServiceTest, AverageCostIsEmptyWhenNoDeliveryMatches) {
    createDelivery();
    MaxOrderWeightCriterion criterion(0);

    EXPECT_FALSE(deliveries->averageCost(criterion).has_value());
}

TEST_F(DeliveryServiceTest, RemoveByCriterionDeletesOnlyMatchingDeliveries) {
    Id const moscow_destination_id = createDelivery();
    Id const kazan_order_id = orders->create(
        1000, makeAddress("Москва"), makeAddress("Казань"), "Kazan");
    Id const kazan_destination_id = createDelivery("Курьерская", kazan_order_id);
    DestinationCityCriterion criterion("Казань");

    EXPECT_EQ(deliveries->removeByCriterion(criterion), 1U);
    EXPECT_FALSE(deliveries->findById(moscow_destination_id).expired());
    EXPECT_TRUE(deliveries->findById(kazan_destination_id).expired());
}

TEST_F(DeliveryServiceTest, TopNReturnsEarliestEstimatedArrivals) {
    Id const slow_route_id = routes->create(
        makeAddress("Москва"), makeAddress("Тверь"), 200, std::chrono::minutes{100});
    Id const slow_id = createDelivery("Курьерская", order_id, slow_route_id);
    Id const fast_id = createDelivery("Курьерская");
    Id const express_id = createDelivery("Экспресс");

    auto const top_two = deliveries->topNByEstimatedArrival(2);

    ASSERT_EQ(top_two.size(), 2U);
    EXPECT_EQ(top_two[0].lock()->getId(), express_id);
    EXPECT_EQ(top_two[1].lock()->getId(), fast_id);
    EXPECT_NE(top_two[0].lock()->getId(), slow_id);
    EXPECT_TRUE(deliveries->topNByEstimatedArrival(0).empty());
    EXPECT_EQ(deliveries->topNByEstimatedArrival(10).size(), 3U);
}

TEST_F(DeliveryServiceTest, ANewDeliveryTypeCanBeAddedWithoutChangingService) {
    class TestDelivery final : public Delivery {
    public:
        using Delivery::Delivery;

        bool supportsWeight(WeightGrams) const noexcept override { return true; }
        std::chrono::system_clock::time_point calculateEstimatedArrival(
            std::chrono::minutes duration) const override {
            return getCreatedAt() + duration;
        }
        MoneyKopecks calculateCost(DistanceMeters, WeightGrams) const override { return 42; }
    };

    deliveries->registerType(
        "Тестовый",
        [](Id id, Id linked_order_id, Id linked_route_id, auto deadline) {
            return std::make_shared<TestDelivery>(
                id, linked_order_id, linked_route_id, deadline);
        });
    Id const id = createDelivery("Тестовый");

    auto const delivery = deliveries->findById(id).lock();
    ASSERT_NE(delivery, nullptr);
    EXPECT_EQ(delivery->calculateCost(100, 1000), 42);
    EXPECT_EQ(deliveries->registeredTypes().size(), 3U);
}

TEST(DeliveryCriterionTest, EstimatedArrivalCriterionUsesStrictUpperBound) {
    DeliverySearchData const data{
        .id = 1,
        .status = DeliveryStatus::Created,
        .total_weight_g = 1000,
        .route_distance_m = 100,
        .origin_address = makeAddress("A"),
        .destination_address = makeAddress("B"),
        .estimated_arrival = std::chrono::system_clock::time_point{std::chrono::minutes{30}}
    };
    EstimatedArrivalBeforeCriterion criterion(data.estimated_arrival);

    EXPECT_FALSE(criterion.check(data));
    DeliverySearchData earlier_data = data;
    earlier_data.estimated_arrival -= std::chrono::minutes{1};
    EXPECT_TRUE(criterion.check(earlier_data));
}

} // namespace
