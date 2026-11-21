#pragma once

#include <cstddef>

#include "heat/field.hpp"

namespace heat {

struct Boundary {
    double left = 0.0;
    double right = 0.0;
    double bottom = 0.0;
    double top = 0.0;
};

struct Problem {
    std::size_t nx = 0;
    std::size_t ny = 0;
    double width = 1.0;
    double height = 1.0;
    double conductivity = 1.0;
    double source = 0.0;
    Boundary boundary;

    double hx() const { return width / static_cast<double>(nx - 1); }
    double hy() const { return height / static_cast<double>(ny - 1); }

    void validate() const;
    Field initialGuess() const;
};

}
