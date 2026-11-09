#include "sphere.h"

#include <numbers>

Sphere::Sphere(double r) {
    if (r <= 0) {
        throw std::invalid_argument("Sphere radius must be greater than 0.");
    }
    r_ = r;
}

std::string Sphere::toString() const {
    return "Sphere: r=" + std::to_string(r_);
}

void Sphere::read(std::istream& is) {
    is >> r_;
}

Shape3d* Sphere::clone() const {
    return new Sphere(r_);
}

double Sphere::metric() const {
    return r_ * r_ * r_ * std::numbers::pi * 4 / 3;
}

double Sphere::radius() const {
    return r_;
}
