#pragma once

/**
 * @file cg.hpp
 * @brief Conjugate gradient solver.
 */

#include "heat/solver.hpp"

namespace heat {

/**
 * @brief Solver strategy using the conjugate gradient method.
 *
 * The 5-point system is symmetric positive definite, so CG converges in far
 * fewer iterations than Jacobi. This is the default solver.
 */
class CgSolver : public Solver {
public:
    /**
     * @brief Creates the solver.
     * @param settings Tolerance and iteration limit.
     */
    explicit CgSolver(SolverSettings settings = {}) : settings_(settings) {}

    /**
     * @brief Runs CG iterations until the residual meets the tolerance or the
     *        iteration limit is reached.
     *
     * Observers receive the residual tracked by the CG recurrence; the
     * returned residual is recomputed with residualNorm() at the end.
     *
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
