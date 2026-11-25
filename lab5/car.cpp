#include "car.h"

#include <ostream>
#include <stdexcept>

Car::Car(double const volume) : volume_(volume), consumption_(0) {
    ++alive_count_;
}

Car::Car(std::string brand, std::string model, double const volume,
         double const consumption) : brand_(!brand.empty()
                                                ? std::move(brand)
                                                : throw std::invalid_argument("Car brand can't be an empty string")),
                                     model_(!model.empty()
                                                ? std::move(model)
                                                : throw std::invalid_argument("Car model can't be an empty string")),
                                     volume_(volume > 0
                                                 ? volume
                                                 : throw std::invalid_argument("Car volume must be a positive number")),
                                     consumption_(consumption > 0
                                                      ? consumption
                                                      : throw std::invalid_argument(
                                                          "Car consumption must be a positive number")) {
    ++alive_count_;
}

Car::Car(Car const& other) : brand_(other.brand_), model_(other.model_), volume_(other.volume_),
                             consumption_(other.consumption_) {
    ++alive_count_;
}

Car::Car(Car&& other) noexcept : brand_(std::move(other.brand_)), model_(std::move(other.model_)),
                                 volume_(other.volume_), consumption_(other.consumption_) {
    ++alive_count_;
}

Car::~Car() {
    --alive_count_;
}

bool Car::operator<(const Car& other) const noexcept {
    return volume_ < other.volume_;
}

bool Car::operator==(const Car& other) const noexcept {
    return volume_ == other.volume_;
}

std::ostream& operator<<(std::ostream& os, const Car& car) {
    os << car.brand_ << " " << car.model_ << " " << car.volume_ << " " << car.consumption_;
    return os;
}

std::string const& Car::brand() const noexcept {
    return brand_;
}

std::string const& Car::model() const noexcept {
    return model_;
}

double Car::volume() const noexcept {
    return volume_;
}

double Car::consumption() const noexcept {
    return consumption_;
}

std::size_t Car::alive_count() noexcept {
    return alive_count_;
}
