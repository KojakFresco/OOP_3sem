#include "fraction.h"

#include <iostream>

int main() {
    Fraction frac{340, -890};
    std::cout << frac.canonize() << std::endl;
    return 0;
}
