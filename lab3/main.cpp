#include "fraction.h"
#include "fraction_set.h"

#include <iostream>

int main() {
    Fraction frac{340, -890};
    FractionSet set = FractionSet();
    set.add(frac);
    set.add(Fraction(12, 18));
    std::cout << set << std::endl;
    set.remove(Fraction(12, 18));
    std::cout << set << std::endl;
    return 0;
}
