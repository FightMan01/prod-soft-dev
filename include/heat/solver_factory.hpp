#pragma once

/**
 * @file solver_factory.hpp
 * @brief Factory Method creators for solvers.
 */

#include <memory>

#include "heat/solver.hpp"

namespace heat {

/**
 * @brief Abstract creator of solvers (Factory Method pattern).
 *
 * A new solver type is added by writing a new factory and registering it in a
 * Catalog; no existing code has to change.
 */
class SolverFactory {
public:
    virtual ~SolverFactory() = default;

    /**
     * @brief Creates a new solver.
     * @param settings Tolerance and iteration limit for the solver.
     * @return A newly allocated solver owned by the caller.
     */
    virtual std::unique_ptr<Solver> create(SolverSettings settings) const = 0;
};

/**
 * @brief Creates JacobiSolver instances.
 */
class JacobiSolverFactory : public SolverFactory {
public:
    /**
     * @brief Creates a JacobiSolver.
     * @param settings Tolerance and iteration limit for the solver.
     * @return A new JacobiSolver.
     */
    std::unique_ptr<Solver> create(SolverSettings settings) const override;
};

/**
 * @brief Creates CgSolver instances.
 */
class CgSolverFactory : public SolverFactory {
public:
    /**
     * @brief Creates a CgSolver.
     * @param settings Tolerance and iteration limit for the solver.
     * @return A new CgSolver.
     */
    std::unique_ptr<Solver> create(SolverSettings settings) const override;
};

}
