#include "cube.h"

#include <string>
#include <cmath>

Cube::Cube(double a) {
    if (a <= 0) {
        throw std::invalid_argument("Cube side must be greater than 0.");
    }
    a_ = a;
}

Shape3d* Cube::clone() const {
    return new Cube(*this);
}

double Cube::metric() const {
    return std::pow(a_, 3);
}

double Cube::edge() const {
    return a_;
}

std::string Cube::toString() const {
    return "Cube: a = " + std::to_string(a_);
}

void Cube::read(std::istream& is) {
    is >> a_;
}