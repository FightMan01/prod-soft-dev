#include "heat/cg.hpp"

#include <cmath>

namespace heat {

namespace {

double interiorDot(const Problem& p, const Field& a, const Field& b) {
    double sum = 0.0;
    for (std::size_t j = 1; j + 1 < p.ny; ++j) {
        for (std::size_t i = 1; i + 1 < p.nx; ++i) {
            sum += a(i, j) * b(i, j);
        }
    }
    return sum;
}

}

SolveResult CgSolver::solve(const Problem& p, Field& t) {
    p.validate();

    const double ix2 = 1.0 / (p.hx() * p.hx());
    const double iy2 = 1.0 / (p.hy() * p.hy());
    const double diag = 2.0 * (ix2 + iy2);
    const double rhs = p.source / p.conductivity;

    Field r(p.nx, p.ny);
    for (std::size_t j = 1; j + 1 < p.ny; ++j) {
        for (std::size_t i = 1; i + 1 < p.nx; ++i) {
            r(i, j) = rhs - diag * t(i, j) + ix2 * (t(i - 1, j) + t(i + 1, j)) +
                      iy2 * (t(i, j - 1) + t(i, j + 1));
        }
    }

    Field dir = r;
    Field stiff(p.nx, p.ny);
    double rr = interiorDot(p, r, r);
    SolveResult result;
    const double tolerance = settings_.tolerance;

    while (std::sqrt(rr) > tolerance && result.iterations < settings_.maxIterations) {
        for (std::size_t j = 1; j + 1 < p.ny; ++j) {
            for (std::size_t i = 1; i + 1 < p.nx; ++i) {
                stiff(i, j) = diag * dir(i, j) - ix2 * (dir(i - 1, j) + dir(i + 1, j)) -
                              iy2 * (dir(i, j - 1) + dir(i, j + 1));
            }
        }
        const double alpha = rr / interiorDot(p, dir, stiff);
        for (std::size_t j = 1; j + 1 < p.ny; ++j) {
            for (std::size_t i = 1; i + 1 < p.nx; ++i) {
                t(i, j) += alpha * dir(i, j);
                r(i, j) -= alpha * stiff(i, j);
            }
        }
        const double rrNext = interiorDot(p, r, r);
        const double beta = rrNext / rr;
        for (std::size_t j = 1; j + 1 < p.ny; ++j) {
            for (std::size_t i = 1; i + 1 < p.nx; ++i) {
                dir(i, j) = r(i, j) + beta * dir(i, j);
            }
        }
        rr = rrNext;
        ++result.iterations;
        notify(result.iterations, std::sqrt(rr));
    }

    result.residual = residualNorm(p, t);
    result.converged = result.residual <= tolerance;
    return result;
}

}
