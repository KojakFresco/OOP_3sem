#pragma once

#include <iostream>

class Fraction final {
    int num_;
    int den_;
public:
    Fraction(int num = 0, int den = 1);
    [[nodiscard]] Fraction canonize() const;
    bool operator==(const Fraction&) const;
    friend std::ostream& operator<<(std::ostream&, const Fraction&);
};