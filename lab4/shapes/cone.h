#pragma once
#include <iostream>
#include <string>

#include "shape3d.h"

class Cone : public Shape3d {
    double r_;
    double h_;

protected:
    [[nodiscard]] std::string toString() const override;

    void read(std::istream& is) override;

public:
    Cone(double r, double h);

    [[nodiscard]] Shape3d* clone() const override;

    [[nodiscard]] double metric() const override;

    [[nodiscard]] double slantHeight() const;
};