#include <iostream>

#include "polynomial.h"
#include "iostream"

int main() {
    double c1[] = {1.0, 2.0}; // 1 + 2x
    double c2[] = {0.0, 1.0, 1.0}; // x + x^2
    const Polynomial a(c1, 1);
    const Polynomial b(c2, 2);

    Polynomial s(a);
    s.add(b); // 1 + 3x + x^2
    s.print(std::cout);
    std::cout << s.evaluate(2.0) << std::endl; // 1 + 6 + 4 = 11

    double c3[] = {1.0, 0.0, 0.0, 0.0};
    Polynomial c(c3, 3);
    c.trim();

    Polynomial m(a);
    m.mul(b); // (1 + 2x)(x + x^2) = x + 3x^2 + 2x^3
    m.print(std::cout);

    return 0;
}
