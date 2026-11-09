#pragma once
#include <string>

#include "shape3d.h"

class Cube : public Shape3d {
    double a_;

protected:
    [[nodiscard]] std::string toString() const override;

    void read(std::istream& is) override;

public:
    Cube(double a);

    [[nodiscard]] Shape3d* clone() const override;

    [[nodiscard]] double metric() const override;

    [[nodiscard]] double edge() const;
};
