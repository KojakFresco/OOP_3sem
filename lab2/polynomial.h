#pragma once
#include <iosfwd>
#include <cstddef>

class Polynomial final {
    friend class PolynomialTestAccessor;
private:
    double* coeffs{};
    std::size_t size{};
    int degree{};
public:
    Polynomial(const double* coeffs_, int degree_);
    Polynomial(const Polynomial& other);
    Polynomial (Polynomial&& other) noexcept;
    ~Polynomial();

    friend void swap(Polynomial& a, Polynomial& b) noexcept;
    Polynomial& operator=(Polynomial other);

    Polynomial& add(const Polynomial& other);
    Polynomial& mul(const Polynomial& other);
    [[nodiscard]] double evaluate(double val) const;
    [[nodiscard]] double find_root(double a, double b) const;
    void print(std::ostream& os) const;
    Polynomial& trim();
};
