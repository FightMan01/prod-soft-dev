#include "heat/problem.hpp"

#include <stdexcept>

namespace heat {

void Problem::validate() const {
    if (nx < 3 || ny < 3) {
        throw std::invalid_argument("grid needs at least 3 nodes in each direction");
    }
    if (!(width > 0.0) || !(height > 0.0)) {
        throw std::invalid_argument("domain size must be positive");
    }
    if (!(conductivity > 0.0)) {
        throw std::invalid_argument("conductivity must be positive");
    }
}

Field Problem::initialGuess() const {
    Field t(nx, ny, 0.0);
    for (std::size_t j = 0; j < ny; ++j) {
        t(0, j) = boundary.left;
        t(nx - 1, j) = boundary.right;
    }
    for (std::size_t i = 1; i + 1 < nx; ++i) {
        t(i, 0) = boundary.bottom;
        t(i, ny - 1) = boundary.top;
    }
    return t;
}

}
