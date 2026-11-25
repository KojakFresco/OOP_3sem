#pragma once
#include <string>
#include <ostream>

class Car {
    std::string brand_;
    std::string model_;
    double volume_;
    double consumption_;

    inline static std::size_t alive_count_ = 0;
public:
    explicit Car(double volume);
    Car(std::string brand, std::string model, double volume, double consumption);

    Car(Car const& other);
    Car(Car&& other) noexcept;

    ~Car();

    bool operator<(const Car& other) const noexcept;
    bool operator==(const Car& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Car& car);

    [[nodiscard]] std::string const& brand() const noexcept;
    [[nodiscard]] std::string const& model() const noexcept;
    [[nodiscard]] double volume() const noexcept;
    [[nodiscard]] double consumption() const noexcept;
    [[nodiscard]] static std::size_t alive_count() noexcept;
};
