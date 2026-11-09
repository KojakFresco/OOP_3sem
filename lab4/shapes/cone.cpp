#include "cone.h"

#include <iostream>
#include <string>
#include <numbers>

Cone::Cone(double r, double h) {
    if (r <= 0 || h <= 0) {
        throw std::invalid_argument("Cone parameters must be greater than 0");
    }
    r_ = r;
    h_ = h;
}

Shape3d* Cone::clone() const {
    return new Cone(*this);
}

double Cone::metric() const {
    return std::numbers::pi * r_ * r_ * h_ / 3;
}

double Cone::slantHeight() const {
    return std::sqrt(r_ * r_ + h_ * h_);
}

std::string Cone::toString() const {
    return "Cone: r=" + std::to_string(r_) + " h=" + std::to_string(h_);
}

void Cone::read(std::istream& is) {
    is >> r_ >> h_;
}