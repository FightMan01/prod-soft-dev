#pragma once

#include <cstddef>

#include "heat/field.hpp"
#include "heat/problem.hpp"

namespace heat {

struct SolverSettings {
    double tolerance = 1e-8;
    std::size_t maxIterations = 20000;
};

struct SolveResult {
    std::size_t iterations = 0;
    double residual = 0.0;
    bool converged = false;
};

class Solver {
public:
    virtual ~Solver() = default;
    virtual SolveResult solve(const Problem& problem, Field& temperature) = 0;
};

double residualNorm(const Problem& problem, const Field& temperature);

}
