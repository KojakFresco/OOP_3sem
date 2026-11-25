#include "selection.h"

#include "car.h"

#include <ostream>

Selection::Selection() = default;

Selection::Selection(Selection const& other) {
    size_ = other.size_;
    capacity_ = other.capacity_;
    data_ = std::make_unique<std::weak_ptr<Car>[]>(capacity_);
    for (std::size_t i = 0; i < capacity_; ++i) {
        data_[i] = other.data_[i];
    }
}
Selection::Selection(Selection&& other) noexcept : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_){
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection::~Selection() = default;

void Selection::swap(Selection& other) noexcept {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(data_, other.data_);
}
Selection& Selection::operator=(Selection other) {
    swap(other);
    return *this;
}

void Selection::append(std::weak_ptr<Car> car) {
    if (size_ == capacity_) {
        std::size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
        auto new_data = std::make_unique<std::weak_ptr<Car>[]>(new_capacity);
        for (std::size_t i = 0; i < capacity_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }
    data_[size_++] = std::move(car);
}
std::weak_ptr<Car> Selection::operator[](std::size_t const index) const {
    return data_[index];
}

std::ostream& operator<<(std::ostream& os, const Selection& sel) {
    os << sel.size_ << "\n";
    for (std::size_t i = 0; i < sel.size_; ++i) {
        if (auto ptr = sel.data_[i].lock()) {
            os << *ptr << "\n";
        } else {
            os << "expired ptr\n";
        }
    }
    return os;
}

std::size_t Selection::size() const {
    return size_;
}
bool Selection::is_empty() const {
    return size_ == 0;
}