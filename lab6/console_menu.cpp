#include "console_menu.h"

#include "criteria/delivery_criterion.h"

#include <charconv>
#include <ctime>
#include <iomanip>
#include <iterator>
#include <stdexcept>
#include <string_view>
#include <utility>

ConsoleMenu::ConsoleMenu(
    std::shared_ptr<OrderService> order_service,
    std::shared_ptr<RouteService> route_service,
    std::shared_ptr<DeliveryService> delivery_service,
    std::istream& input,
    std::ostream& output)
    : order_service_(std::move(order_service)),
      route_service_(std::move(route_service)),
      delivery_service_(std::move(delivery_service)),
      input_(input),
      output_(output) {
    if (!order_service_ || !route_service_ || !delivery_service_) {
        throw std::invalid_argument("Console menu services must be provided");
    }
}

void ConsoleMenu::registerCriterion(std::string name, CriterionFactory factory) {
    if (name.empty() || !factory) {
        throw std::invalid_argument("Criterion name and factory must be provided");
    }
    if (!criterion_factories_.emplace(std::move(name), std::move(factory)).second) {
        throw std::logic_error("Criterion name is already registered");
    }
}

bool ConsoleMenu::readLine(std::string const& prompt, std::string& value) {
    output_ << prompt;
    return static_cast<bool>(std::getline(input_, value));
}

std::optional<std::int64_t> ConsoleMenu::readInteger(std::string const& prompt) {
    while (true) {
        std::string line;
        if (!readLine(prompt, line)) {
            return std::nullopt;
        }

        std::size_t const first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            output_ << "Введите целое число.\n";
            continue;
        }
        std::size_t const last = line.find_last_not_of(" \t\r\n");
        std::string_view const value(line.data() + first, last - first + 1);

        std::int64_t result = 0;
        auto const [end, error] = std::from_chars(value.data(), value.data() + value.size(), result);
        if (error == std::errc{} && end == value.data() + value.size()) {
            return result;
        }
        output_ << "Введите целое число.\n";
    }
}

std::optional<Id> ConsoleMenu::readId(std::string const& prompt) {
    while (true) {
        std::string line;
        if (!readLine(prompt, line)) {
            return std::nullopt;
        }

        std::size_t const first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            output_ << "Введите положительный ID.\n";
            continue;
        }
        std::size_t const last = line.find_last_not_of(" \t\r\n");
        std::string_view const value(line.data() + first, last - first + 1);

        Id result = 0;
        auto const [end, error] = std::from_chars(value.data(), value.data() + value.size(), result);
        if (error == std::errc{} && end == value.data() + value.size() && result != 0) {
            return result;
        }
        output_ << "Введите положительный ID.\n";
    }
}

std::optional<Address> ConsoleMenu::readAddress(std::string const& label) {
    Address address;
    if (!readLine(label + " — город: ", address.city)
        || !readLine(label + " — улица: ", address.street)
        || !readLine(label + " — дом: ", address.house)) {
        return std::nullopt;
    }
    return address;
}

std::unique_ptr<IDeliveryCriterion> ConsoleMenu::readCriterion() {
    if (criterion_factories_.empty()) {
        output_ << "Критерии поиска не зарегистрированы.\n";
        return nullptr;
    }

    output_ << "Критерии поиска:\n";
    std::size_t index = 1;
    for (auto const& item : criterion_factories_) {
        output_ << "  " << index++ << ". " << item.first << '\n';
    }
    auto const choice = readInteger("Выберите критерий (0 — назад): ");
    if (!choice || *choice == 0) {
        return nullptr;
    }
    if (*choice < 1 || static_cast<std::uint64_t>(*choice) > criterion_factories_.size()) {
        output_ << "Нет такого критерия.\n";
        return nullptr;
    }

    auto iterator = criterion_factories_.begin();
    std::advance(iterator, static_cast<std::ptrdiff_t>(*choice - 1));
    return iterator->second(input_, output_);
}

void ConsoleMenu::printMainMenu() const {
    output_ << "\n=== Логистика и доставка ===\n"
            << "1. Заказы\n"
            << "2. Маршруты\n"
            << "3. Доставки\n"
            << "4. Поиск и сводные операции\n"
            << "0. Выход\n";
}

void ConsoleMenu::run() {
    while (true) {
        printMainMenu();
        auto const choice = readInteger("Выберите раздел: ");
        if (!choice || *choice == 0) {
            return;
        }

        try {
            switch (*choice) {
                case 1:
                    ordersMenu();
                    break;
                case 2:
                    routesMenu();
                    break;
                case 3:
                    deliveriesMenu();
                    break;
                case 4:
                    deliveryQueriesMenu();
                    break;
                default:
                    output_ << "Нет такого пункта меню.\n";
                    break;
            }
        } catch (std::exception const& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void ConsoleMenu::ordersMenu() {
    while (true) {
        output_ << "\n--- Заказы ---\n"
                << "1. Создать\n"
                << "2. Найти по ID\n"
                << "3. Изменить\n"
                << "4. Удалить\n"
                << "0. Назад\n";
        auto const choice = readInteger("Выберите операцию: ");
        if (!choice || *choice == 0) {
            return;
        }
        try {
            switch (*choice) {
                case 1: createOrder(); break;
                case 2: findOrder(); break;
                case 3: updateOrder(); break;
                case 4: removeOrder(); break;
                default: output_ << "Нет такого пункта меню.\n"; break;
            }
        } catch (std::exception const& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void ConsoleMenu::routesMenu() {
    while (true) {
        output_ << "\n--- Маршруты ---\n"
                << "1. Создать\n"
                << "2. Найти по ID\n"
                << "3. Изменить\n"
                << "4. Удалить\n"
                << "0. Назад\n";
        auto const choice = readInteger("Выберите операцию: ");
        if (!choice || *choice == 0) {
            return;
        }
        try {
            switch (*choice) {
                case 1: createRoute(); break;
                case 2: findRoute(); break;
                case 3: updateRoute(); break;
                case 4: removeRoute(); break;
                default: output_ << "Нет такого пункта меню.\n"; break;
            }
        } catch (std::exception const& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void ConsoleMenu::deliveriesMenu() {
    while (true) {
        output_ << "\n--- Доставки ---\n"
                << "1. Создать\n"
                << "2. Найти по ID\n"
                << "3. Изменить\n"
                << "4. Удалить\n"
                << "0. Назад\n";
        auto const choice = readInteger("Выберите операцию: ");
        if (!choice || *choice == 0) {
            return;
        }
        try {
            switch (*choice) {
                case 1: createDelivery(); break;
                case 2: findDelivery(); break;
                case 3: updateDelivery(); break;
                case 4: removeDelivery(); break;
                default: output_ << "Нет такого пункта меню.\n"; break;
            }
        } catch (std::exception const& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void ConsoleMenu::deliveryQueriesMenu() {
    while (true) {
        output_ << "\n--- Поиск и сводные операции ---\n"
                << "1. Выбрать доставки по критерию\n"
                << "2. Посчитать доставки по критерию\n"
                << "3. Сумма стоимости по критерию\n"
                << "4. Средняя стоимость по критерию\n"
                << "5. Удалить доставки по критерию\n"
                << "6. Топ-N по раннему ETA\n"
                << "0. Назад\n";
        auto const choice = readInteger("Выберите операцию: ");
        if (!choice || *choice == 0) {
            return;
        }
        try {
            switch (*choice) {
                case 1: selectDeliveries(); break;
                case 2: countDeliveries(); break;
                case 3: sumDeliveryCosts(); break;
                case 4: averageDeliveryCost(); break;
                case 5: removeDeliveriesByCriterion(); break;
                case 6: printTopDeliveries(); break;
                default: output_ << "Нет такого пункта меню.\n"; break;
            }
        } catch (std::exception const& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void ConsoleMenu::createOrder() {
    auto const weight = readInteger("Вес заказа, г: ");
    if (!weight) return;
    auto const origin = readAddress("Адрес отправления");
    if (!origin) return;
    auto const destination = readAddress("Адрес доставки");
    if (!destination) return;
    std::string customer_name;
    if (!readLine("ФИО заказчика: ", customer_name)) return;

    Id const id = order_service_->create(*weight, *origin, *destination, std::move(customer_name));
    output_ << "Создан заказ с ID " << id << ".\n";
}

void ConsoleMenu::findOrder() {
    auto const id = readId("ID заказа: ");
    if (!id) return;
    auto const order = order_service_->findById(*id);
    if (!order) {
        output_ << "Заказ не найден.\n";
        return;
    }
    printOrder(*order);
}

void ConsoleMenu::updateOrder() {
    auto const id = readId("ID заказа: ");
    if (!id) return;
    auto const weight = readInteger("Новый вес, г: ");
    if (!weight) return;
    auto const origin = readAddress("Новый адрес отправления");
    if (!origin) return;
    auto const destination = readAddress("Новый адрес доставки");
    if (!destination) return;
    std::string customer_name;
    if (!readLine("Новое ФИО заказчика: ", customer_name)) return;

    if (order_service_->update(*id, *weight, *origin, *destination, std::move(customer_name))) {
        output_ << "Заказ обновлён.\n";
    } else {
        output_ << "Заказ не найден.\n";
    }
}

void ConsoleMenu::removeOrder() {
    auto const id = readId("ID заказа: ");
    if (!id) return;
    output_ << (order_service_->remove(*id) ? "Заказ удалён.\n" : "Заказ не найден.\n");
}

void ConsoleMenu::createRoute() {
    auto const origin = readAddress("Начальный адрес");
    if (!origin) return;
    auto const destination = readAddress("Конечный адрес");
    if (!destination) return;
    auto const distance = readInteger("Расстояние маршрута, м: ");
    if (!distance) return;
    auto const duration = readInteger("Время маршрута, мин: ");
    if (!duration) return;

    Id const id = route_service_->create(*origin, *destination, *distance,
                                         std::chrono::minutes{*duration});
    output_ << "Создан маршрут с ID " << id << ".\n";
}

void ConsoleMenu::findRoute() {
    auto const id = readId("ID маршрута: ");
    if (!id) return;
    auto const route = route_service_->findById(*id);
    if (!route) {
        output_ << "Маршрут не найден.\n";
        return;
    }
    printRoute(*route);
}

void ConsoleMenu::updateRoute() {
    auto const id = readId("ID маршрута: ");
    if (!id) return;
    auto const origin = readAddress("Новый начальный адрес");
    if (!origin) return;
    auto const destination = readAddress("Новый конечный адрес");
    if (!destination) return;
    auto const distance = readInteger("Новое расстояние, м: ");
    if (!distance) return;
    auto const duration = readInteger("Новое время, мин: ");
    if (!duration) return;

    if (route_service_->update(*id, *origin, *destination, *distance,
                               std::chrono::minutes{*duration})) {
        output_ << "Маршрут обновлён.\n";
    } else {
        output_ << "Маршрут не найден.\n";
    }
}

void ConsoleMenu::removeRoute() {
    auto const id = readId("ID маршрута: ");
    if (!id) return;
    output_ << (route_service_->remove(*id) ? "Маршрут удалён.\n" : "Маршрут не найден.\n");
}

void ConsoleMenu::createDelivery() {
    auto const types = delivery_service_->registeredTypes();
    if (types.empty()) {
        output_ << "Виды доставки не зарегистрированы.\n";
        return;
    }
    output_ << "Зарегистрированные виды доставки:\n";
    for (std::size_t index = 0; index < types.size(); ++index) {
        output_ << "  " << index + 1 << ". " << types[index] << '\n';
    }
    auto const type_choice = readInteger("Выберите вид доставки: ");
    if (!type_choice) return;
    if (*type_choice < 1 || static_cast<std::uint64_t>(*type_choice) > types.size()) {
        output_ << "Нет такого вида доставки.\n";
        return;
    }

    auto const order_id = readId("ID заказа: ");
    if (!order_id) return;
    auto const route_id = readId("ID маршрута: ");
    if (!route_id) return;
    auto const deadline_minutes = readInteger("Дедлайн через сколько минут от текущего момента: ");
    if (!deadline_minutes) return;

    auto const deadline = std::chrono::system_clock::now()
        + std::chrono::minutes{*deadline_minutes};
    std::string const& type = types[static_cast<std::size_t>(*type_choice - 1)];
    Id const id = delivery_service_->create(type, *order_id, *route_id, deadline);
    output_ << "Создана доставка с ID " << id << ".\n";
}

void ConsoleMenu::findDelivery() {
    auto const id = readId("ID доставки: ");
    if (!id) return;
    printDelivery(delivery_service_->findById(*id));
}

void ConsoleMenu::updateDelivery() {
    auto const id = readId("ID доставки: ");
    if (!id) return;
    auto const order_id = readId("Новый ID заказа: ");
    if (!order_id) return;
    auto const route_id = readId("Новый ID маршрута: ");
    if (!route_id) return;
    auto const deadline_minutes = readInteger("Новый дедлайн через сколько минут от текущего момента: ");
    if (!deadline_minutes) return;

    auto const deadline = std::chrono::system_clock::now()
        + std::chrono::minutes{*deadline_minutes};
    if (delivery_service_->update(*id, *order_id, *route_id, deadline)) {
        output_ << "Доставка обновлена.\n";
    } else {
        output_ << "Доставка не найдена или её уже нельзя изменить.\n";
    }
}

void ConsoleMenu::removeDelivery() {
    auto const id = readId("ID доставки: ");
    if (!id) return;
    output_ << (delivery_service_->remove(*id) ? "Доставка удалена.\n" : "Доставка не найдена.\n");
}

void ConsoleMenu::selectDeliveries() {
    auto criterion = readCriterion();
    if (!criterion) return;
    auto const deliveries = delivery_service_->select(*criterion);
    output_ << "Найдено доставок: " << deliveries.size() << '\n';
    for (auto const& delivery : deliveries) {
        printDelivery(delivery);
    }
}

void ConsoleMenu::countDeliveries() {
    auto criterion = readCriterion();
    if (!criterion) return;
    output_ << "Количество доставок: " << delivery_service_->count(*criterion) << '\n';
}

void ConsoleMenu::sumDeliveryCosts() {
    auto criterion = readCriterion();
    if (!criterion) return;
    output_ << "Сумма стоимости: ";
    printMoney(delivery_service_->sumCost(*criterion));
    output_ << '\n';
}

void ConsoleMenu::averageDeliveryCost() {
    auto criterion = readCriterion();
    if (!criterion) return;
    auto const average = delivery_service_->averageCost(*criterion);
    if (!average) {
        output_ << "Нет подходящих доставок для расчёта среднего.\n";
        return;
    }
    output_ << "Средняя стоимость: ";
    printMoney(*average);
    output_ << '\n';
}

void ConsoleMenu::removeDeliveriesByCriterion() {
    auto criterion = readCriterion();
    if (!criterion) return;
    output_ << "Удалено доставок: "
            << delivery_service_->removeByCriterion(*criterion) << '\n';
}

void ConsoleMenu::printTopDeliveries() {
    auto const count = readInteger("Сколько доставок вывести: ");
    if (!count) return;
    if (*count < 0) {
        output_ << "Количество не может быть отрицательным.\n";
        return;
    }
    auto const deliveries = delivery_service_->topNByEstimatedArrival(
        static_cast<std::size_t>(*count));
    output_ << "Топ доставок по раннему ETA: " << deliveries.size() << '\n';
    for (auto const& delivery : deliveries) {
        printDelivery(delivery);
    }
}

void ConsoleMenu::printOrder(Order const& order) const {
    output_ << "Заказ #" << order.getId() << '\n'
            << "  Вес: " << order.getWeightGrams() << " г\n"
            << "  Заказчик: " << order.getCustomerName() << '\n'
            << "  Отправление: ";
    printAddress(order.getOriginAddress());
    output_ << "  Доставка: ";
    printAddress(order.getDestinationAddress());
}

void ConsoleMenu::printRoute(Route const& route) const {
    output_ << "Маршрут #" << route.getId() << '\n'
            << "  Начало: ";
    printAddress(route.getOriginAddress());
    output_ << "  Конец: ";
    printAddress(route.getDestinationAddress());
    output_ << "  Расстояние: " << route.getDistanceMeters() << " м\n"
            << "  Время: " << route.getDuration().count() << " мин\n";
}

void ConsoleMenu::printDelivery(Delivery const& delivery) const {
    output_ << "Доставка #" << delivery.getId() << " (" << statusName(delivery.getStatus()) << ")\n"
            << "  Заказ: #" << delivery.getOrderId() << '\n'
            << "  Маршрут: #" << delivery.getRouteId() << '\n'
            << "  Дедлайн: ";
    printTime(delivery.getDeadline());
    output_ << '\n';

    auto const order = order_service_->findById(delivery.getOrderId());
    auto const route = route_service_->findById(delivery.getRouteId());
    if (!order || !route) {
        output_ << "  Связанный заказ или маршрут отсутствует.\n";
        return;
    }

    output_ << "  Расчётное прибытие: ";
    printTime(delivery.calculateEstimatedArrival(route->getDuration()));
    output_ << '\n' << "  Стоимость: ";
    printMoney(delivery.calculateCost(route->getDistanceMeters(), order->getWeightGrams()));
    output_ << '\n';
}

void ConsoleMenu::printDelivery(std::weak_ptr<Delivery const> const& delivery) const {
    auto const locked_delivery = delivery.lock();
    if (!locked_delivery) {
        output_ << "Доставка больше не существует.\n";
        return;
    }
    printDelivery(*locked_delivery);
}

void ConsoleMenu::printAddress(Address const& address) const {
    output_ << address.city << ", ул. " << address.street << ", д. " << address.house << '\n';
}

void ConsoleMenu::printTime(std::chrono::system_clock::time_point time) const {
    std::time_t const timestamp = std::chrono::system_clock::to_time_t(time);
    std::tm const* calendar_time = std::localtime(&timestamp);
    if (calendar_time == nullptr) {
        output_ << "<недоступно>";
        return;
    }
    output_ << std::put_time(calendar_time, "%Y-%m-%d %H:%M:%S");
}

void ConsoleMenu::printMoney(MoneyKopecks amount) const {
    MoneyKopecks const rubles = amount / 100;
    MoneyKopecks const kopecks = amount % 100;
    output_ << rubles << '.' << std::setw(2) << std::setfill('0') << kopecks
            << " руб." << std::setfill(' ');
}

std::string ConsoleMenu::statusName(DeliveryStatus status) const {
    switch (status) {
        case DeliveryStatus::Created: return "создана";
        case DeliveryStatus::Assigned: return "назначена";
        case DeliveryStatus::InTransit: return "в пути";
        case DeliveryStatus::Delivered: return "доставлена";
        case DeliveryStatus::Cancelled: return "отменена";
    }
    return "неизвестно";
}
