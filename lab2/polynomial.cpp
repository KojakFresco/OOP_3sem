#include "polynomial.h"

#include <algorithm>
#include <cstddef>
#include <ostream>
#include <iostream>
#include <cmath>

constexpr double EPS = 1e-9;

namespace {
    [[nodiscard]] double* resize_array(double* arr, const std::size_t capacity) {
        const std::size_t new_capacity = capacity * 2;
        auto* new_arr = new double[new_capacity]();
        std::copy_n(arr, capacity, new_arr);
        delete[] arr;
        return new_arr;
    }
}

Polynomial::Polynomial(const double* coeffs_, const int degree_)
    : size(
          degree_ >= 0
              ? static_cast<std::size_t>(degree_) + 1
              : 0),
      degree(degree_) {
    if (degree_ < -1) {
        throw std::invalid_argument("Polynomial degree should be more or equal to -1");
    }
    if (size > 0 && coeffs_ != nullptr) {
        coeffs = new double[size];
        std::copy_n(coeffs_, size, coeffs);
    } else {
        coeffs = nullptr;
    }
}

Polynomial::Polynomial(const Polynomial& other) : size(other.size), degree(other.degree) {
    if (other.coeffs) {
        coeffs = new double[size];
        std::copy_n(other.coeffs, other.size, coeffs);
    } else {
        coeffs = nullptr;
    }
}

Polynomial::Polynomial(Polynomial&& other) noexcept : coeffs(other.coeffs), size(other.size),
                                                      degree(other.degree) {
    other.coeffs = nullptr;
    other.size = 0;
    other.degree = -1;
}

Polynomial::~Polynomial() {
    delete[] coeffs;
}

void swap(Polynomial& a, Polynomial& b) noexcept {
    using std::swap;
    swap(a.coeffs, b.coeffs);
    swap(a.degree, b.degree);
    swap(a.size, b.size);
}

Polynomial &Polynomial::operator=(Polynomial other) {
    swap(*this, other);
    return *this;
}

Polynomial &Polynomial::add(const Polynomial& other) {
    if (degree < other.degree) {
        auto* old_coeffs = new double[size];
        std::copy_n(coeffs, size, old_coeffs);
        const int old_deg = degree;
        *this = other;
        for (int i = 0; i <= old_deg; ++i) {
            coeffs[i] += old_coeffs[i];
        }
        delete[] old_coeffs;
    } else {
        for (int i = 0; i <= other.degree; ++i) {
            coeffs[i] += other.coeffs[i];
        }
    }

    return *this;
}

Polynomial &Polynomial::mul(const Polynomial& other) {
    if (other.degree == -1 || other.coeffs == nullptr) {
        *this = other;
        return *this;
    }
    if (this->degree == -1 || this->coeffs == nullptr) {
        return *this;
    }
    this->trim();
    const int new_deg = other.degree + this->degree;
    auto* new_coeffs = new double[new_deg + 1]();
    for (int i = 0; i <= this->degree; ++i) {
        for (int j = 0; j <= other.degree; ++j) {
            new_coeffs[i + j] += this->coeffs[i] * other.coeffs[j];
        }
    }
    std::swap(this->coeffs, new_coeffs);
    delete[] new_coeffs;
    this->size = new_deg + 1;
    this->degree = new_deg;

    return *this;
}

double Polynomial::evaluate(const double val) const {
    if (!coeffs || degree == -1) {
        return 0;
    }
    double res = 0;
    for (int i = degree; i >= 0; --i) {
        res *= val;
        res += coeffs[i];
    }
    return res;
}

double Polynomial::find_root(double a, double b) const {
    if (a >= b) {
        throw std::invalid_argument("Parameter a should be less than b");
    }
    if (this->evaluate(a) * this->evaluate(b) > 0 || degree == -1) return NAN;

    while ((b - a) / 2 > EPS) {
        const double c = (a + b) / 2;
        const double f_c = this->evaluate(c);
        const double f_a = this->evaluate(a);
        const double f_b = this->evaluate(b);

        if (std::abs(f_c) < EPS) return c;
        if (std::abs(f_a) < EPS) return a;
        if (std::abs(f_b) < EPS) return b;

        if (f_c * f_a < 0) {
            b = c;
        } else {
            a = c;
        }
    }

    return (b - a) / 2;
}

void Polynomial::print(std::ostream& os) const {
    if (!this->coeffs || this->degree == -1) {
        os << 0;
        return;
    }

    bool is_first = true;

    for (int i = 0; i <= degree; ++i) {
        if (std::abs(coeffs[i]) < EPS) continue;
        if (!is_first) {
            os << " + ";
        } else {
            is_first = false;
        }
        if (std::abs(coeffs[i] - 1) >= EPS || i == 0) {
            if (coeffs[i] < 0) {
                os << "(";
            }
            os << coeffs[i];
            if (coeffs[i] < 0) {
                os << ")";
            }
        }

        if (i >= 2) os << "x^" << i;
        else if (i == 1) os << "x";
    }
    os << std::endl;
}

Polynomial &Polynomial::trim() {
    if (!coeffs) {
        return *this;
    }
    while (degree != -1 && std::abs(coeffs[degree]) < EPS) {
        --degree;
    }
    const auto new_size = degree == -1 ? 0 : static_cast<std::size_t>(degree) + 1;

    if (new_size == size) {
        return *this;
    }

    if (new_size == 0) {
        delete[] coeffs;
        coeffs = nullptr;
        size = 0;
        return *this;
    }

    auto* new_coeffs = new double[new_size];
    std::copy_n(coeffs, new_size, new_coeffs);
    delete[] coeffs;
    coeffs = new_coeffs;
    size = new_size;

    return *this;
}
