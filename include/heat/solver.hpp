#pragma once

/**
 * @file solver.hpp
 * @brief Common solver interface (Strategy pattern) and shared result types.
 */

#include <algorithm>
#include <cstddef>
#include <vector>

#include "heat/field.hpp"
#include "heat/observer.hpp"
#include "heat/problem.hpp"

/**
 * @namespace heat
 * @brief Steady-state 2D heat conduction: problem model, solvers, input and output.
 */
namespace heat {

/**
 * @brief Stopping criteria shared by all solvers.
 */
struct SolverSettings {
    double tolerance = 1e-8;           ///< Stop once the residual norm is at or below this.
    std::size_t maxIterations = 20000; ///< Stop after this many iterations at the latest.
};

/**
 * @brief Outcome of a solve call.
 */
struct SolveResult {
    std::size_t iterations = 0; ///< Number of iterations performed.
    double residual = 0.0;      ///< Final residual norm, as computed by residualNorm().
    bool converged = false;     ///< True if the residual reached the tolerance.
};

/**
 * @brief Abstract iterative solver for the discretised heat equation (Strategy pattern).
 *
 * Concrete strategies are JacobiSolver and CgSolver. A solver also acts as the
 * subject of the Observer pattern: attached observers are notified after
 * every iteration. The solver does not own its observers.
 */
class Solver {
public:
    virtual ~Solver() = default;

    /**
     * @brief Solves the problem in place.
     * @param problem The problem to solve; it is validated first.
     * @param temperature Initial guess on input, solution on output. Must be
     *        problem.nx by problem.ny and hold the boundary values on its edges,
     *        for example from Problem::initialGuess(). Edge nodes are not changed.
     * @return Iteration count, final residual and whether the tolerance was met.
     * @throws std::invalid_argument If the problem fails Problem::validate().
     */
    virtual SolveResult solve(const Problem& problem, Field& temperature) = 0;

    /**
     * @brief Attaches an observer. It must outlive the solver or be removed first.
     * @param observer The observer to notify after each iteration.
     */
    void addObserver(Observer& observer) { observers_.push_back(&observer); }

    /**
     * @brief Detaches an observer. Does nothing if it was not attached.
     * @param observer The observer to stop notifying.
     */
    void removeObserver(Observer& observer) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), &observer), observers_.end());
    }

protected:
    /**
     * @brief Forwards one iteration's progress to every attached observer.
     * @param iteration Number of iterations done so far.
     * @param residual Residual norm after this iteration.
     */
    void notify(std::size_t iteration, double residual) {
        for (Observer* observer : observers_) {
            observer->onIteration(iteration, residual);
        }
    }

private:
    std::vector<Observer*> observers_;
};

/**
 * @brief Computes the 2-norm of the discrete residual over the interior nodes.
 *
 * For each interior node the residual is q / k + laplace(T), with the
 * Laplacian approximated by the 5-point stencil.
 *
 * @param problem The problem that defines the grid, source and conductivity.
 * @param temperature The field to check, problem.nx by problem.ny.
 * @return The Euclidean norm of the residual; zero for an exact discrete solution.
 */
double residualNorm(const Problem& problem, const Field& temperature);

}
