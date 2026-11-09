#pragma once
#include <iostream>
#include <string>
#include <cmath>

class Shape3d {
protected:
    [[nodiscard]] virtual std::string toString() const = 0;

    virtual void read(std::istream& is) = 0;

public:
    virtual ~Shape3d() = default;

    [[nodiscard]] virtual double metric() const = 0;

    [[nodiscard]] virtual Shape3d* clone() const = 0;

    bool operator==(Shape3d const& other) const {
        return std::abs(metric() - other.metric()) < 10e-9;
    }

    virtual explicit operator double() const {
        return metric();
    }

    friend std::ostream& operator<<(std::ostream& os, const Shape3d& shape) {
        os << shape.toString();
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Shape3d& shape) {
        shape.read(is);
        return is;
    }
};
