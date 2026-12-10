
#include "console_menu.h"
#include "models/courier_delivery.h"
#include "models/express_delivery.h"
#include "criteria/estimated_arrival_before_criterion.h"
#include "criteria/max_order_weight_criterion.h"

#include <charconv>
#include <chrono>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

std::int64_t readCriterionInteger(std::istream& input, std::ostream& output,
                                  std::string const& prompt) {
    while (true) {
        output << prompt;
        std::string line;
        if (!std::getline(input, line)) {
            throw std::runtime_error("Не удалось прочитать параметр критерия");
        }

        std::size_t const first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            output << "Введите целое число.\n";
            continue;
        }
        std::size_t const last = line.find_last_not_of(" \t\r\n");
        std::string_view const value(line.data() + first, last - first + 1);
        std::int64_t result = 0;
        auto const [end, error] = std::from_chars(
            value.data(), value.data() + value.size(), result);
        if (error == std::errc{} && end == value.data() + value.size()) {
            return result;
        }
        output << "Введите целое число.\n";
    }
}

} // namespace

int main() {
    auto order_service = std::make_shared<OrderService>();
    auto route_service = std::make_shared<RouteService>();
    auto delivery_service = std::make_shared<DeliveryService>(order_service, route_service);

    delivery_service->registerType(
        "Курьерская",
        [](Id id, Id order_id, Id route_id, std::chrono::system_clock::time_point deadline) {
            return std::make_shared<CourierDelivery>(id, order_id, route_id, deadline);
        });
    delivery_service->registerType(
        "Экспресс",
        [](Id id, Id order_id, Id route_id, std::chrono::system_clock::time_point deadline) {
            return std::make_shared<ExpressDelivery>(id, order_id, route_id, deadline);
        });

    ConsoleMenu menu(order_service, route_service, delivery_service, std::cin, std::cout);
    menu.registerCriterion("Вес заказа не больше заданного", [](std::istream& input, std::ostream& output) {
        auto const max_weight = readCriterionInteger(input, output, "Максимальный вес заказа, г: ");
        return std::make_unique<MaxOrderWeightCriterion>(max_weight);
    });
    menu.registerCriterion("Расчётное прибытие раньше заданного времени",
        [](std::istream& input, std::ostream& output) {
            auto const minutes = readCriterionInteger(
                input, output, "Порог прибытия через сколько минут от текущего момента: ");
            auto const latest_arrival = std::chrono::system_clock::now()
                + std::chrono::minutes{minutes};
            return std::make_unique<EstimatedArrivalBeforeCriterion>(latest_arrival);
        });
    menu.run();
    return 0;
}
