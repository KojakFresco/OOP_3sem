#pragma once
#include "shape3d.h"

class Sphere : public Shape3d {
    double r_;

protected:
    [[nodiscard]] std::string toString() const override;

    void read(std::istream& is) override;

public:
    Sphere(double r);

    [[nodiscard]] Shape3d* clone() const override;

    [[nodiscard]] double metric() const override;

    [[nodiscard]] double radius() const;
};

