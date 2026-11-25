#pragma once
#include "car.h"

#include <memory>
#include <ostream>

class Selection {
    std::unique_ptr<std::weak_ptr<Car>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
public:
    Selection();

    Selection(Selection const& other);
    Selection(Selection&& other) noexcept;

    ~Selection();

    void swap(Selection& other) noexcept;
    Selection& operator=(Selection other);

    void append(std::weak_ptr<Car> car);
    std::weak_ptr<Car> operator[](std::size_t index) const;

    friend std::ostream& operator<<(std::ostream& os, const Selection& sel);

    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] bool is_empty() const;
};
