#include "heat/jacobi.hpp"

#include <utility>

namespace heat {

SolveResult JacobiSolver::solve(const Problem& p, Field& t) {
    p.validate();

    const double ix2 = 1.0 / (p.hx() * p.hx());
    const double iy2 = 1.0 / (p.hy() * p.hy());
    const double diag = 2.0 * (ix2 + iy2);
    const double rhs = p.source / p.conductivity;

    Field next = t;
    SolveResult result;
    result.residual = residualNorm(p, t);

    while (result.residual > settings_.tolerance && result.iterations < settings_.maxIterations) {
        for (std::size_t j = 1; j + 1 < p.ny; ++j) {
            for (std::size_t i = 1; i + 1 < p.nx; ++i) {
                next(i, j) = (ix2 * (t(i - 1, j) + t(i + 1, j)) +
                              iy2 * (t(i, j - 1) + t(i, j + 1)) + rhs) / diag;
            }
        }
        std::swap(t, next);
        ++result.iterations;
        result.residual = residualNorm(p, t);
        notify(result.iterations, result.residual);
    }

    result.converged = result.residual <= settings_.tolerance;
    return result;
}

}
