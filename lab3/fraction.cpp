#include "fraction.h"

#include <iostream>
#include <utility>

Fraction::Fraction(int num, int den) : num_(num),
                                       den_(den
                                                ? den
                                                : throw std::invalid_argument(
                                                    "Denominator should not be equal to 0")) {
}

namespace {
    int _gcd(int a, int b) {
        if (a < b) {
            std::swap(a, b);
        }
        if (b == 0) return -1;
        while (a % b != 0) {
            int mod = a % b;
            a = b;
            b = mod;
        }
        return b;
    }
}

Fraction Fraction::canonize() const {
    bool is_minus = false;
    if (num_ * den_ < 0) {
        is_minus = true;
    }
    int num = std::abs(num_);
    int den = std::abs(den_);
    int gcd = _gcd(num, den);
    Fraction canonized;
    if (gcd == -1) {
        canonized = Fraction(0, 1);
    } else {
        canonized = Fraction(num / gcd * (is_minus ? -1 : 1), den / gcd);
    }
    return canonized;
}

bool Fraction::operator==(const Fraction& other) const {
    Fraction left = this->canonize();
    Fraction right = other.canonize();
    return left.num_ == right.num_ && left.den_ == right.den_;
}

std::ostream& operator<<(std::ostream& os, const Fraction& fraction) {
    os << fraction.num_;
    if (fraction.den_ < 0) {
        os << "/(" << fraction.den_ << ")";
    } else if (fraction.den_ != 1) {
        os << "/" << fraction.den_;
    }
    return os;
}
