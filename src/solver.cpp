#include "heat/solver.hpp"

#include <cmath>

namespace heat {

double residualNorm(const Problem& p, const Field& t) {
    const double ix2 = 1.0 / (p.hx() * p.hx());
    const double iy2 = 1.0 / (p.hy() * p.hy());
    const double rhs = p.source / p.conductivity;

    double sum = 0.0;
    for (std::size_t j = 1; j + 1 < p.ny; ++j) {
        for (std::size_t i = 1; i + 1 < p.nx; ++i) {
            const double lap = (t(i - 1, j) - 2.0 * t(i, j) + t(i + 1, j)) * ix2 +
                               (t(i, j - 1) - 2.0 * t(i, j) + t(i, j + 1)) * iy2;
            const double r = rhs + lap;
            sum += r * r;
        }
    }
    return std::sqrt(sum);
}

}
