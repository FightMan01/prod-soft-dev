#pragma once

/**
 * @file jacobi.hpp
 * @brief Jacobi iteration solver.
 */

#include "heat/solver.hpp"

namespace heat {

/**
 * @brief Solver strategy using plain Jacobi iteration.
 *
 * Simple and robust but slow: the iteration count grows roughly with the
 * square of the grid size.
 */
class JacobiSolver : public Solver {
public:
    /**
     * @brief Creates the solver.
     * @param settings Tolerance and iteration limit.
     */
    explicit JacobiSolver(SolverSettings settings = {}) : settings_(settings) {}

    /**
     * @brief Runs Jacobi sweeps until the residual meets the tolerance or the
     *        iteration limit is reached.
     * @param problem The problem to solve.
     * @param temperature Initial guess on input, solution on output.
     * @return Iteration count, final residual and convergence flag.
     * @throws std::invalid_argument If the problem fails Problem::validate().
     * @see Solver::solve
     */
    SolveResult solve(const Problem& problem, Field& temperature) override;

private:
    SolverSettings settings_;
};

}
