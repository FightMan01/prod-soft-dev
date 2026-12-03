#pragma once

/**
 * @file facade.hpp
 * @brief Single entry point that runs a whole read, solve and write cycle.
 */

#include <istream>
#include <ostream>
#include <string>

#include "heat/catalog.hpp"
#include "heat/observer.hpp"
#include "heat/solver.hpp"

namespace heat {

/**
 * @brief Choices for one HeatFacade::run call.
 */
struct RunOptions {
    std::string solver = "cg";   ///< Catalog name of the solver.
    std::string format = "csv";  ///< Catalog name of the output format.
    SolverSettings settings;     ///< Tolerance and iteration limit.
};

/**
 * @brief Hides the reader, solver and writer wiring behind one call (Facade pattern).
 */
class HeatFacade {
public:
    /**
     * @brief Creates the facade.
     * @param catalog Factories to build objects from. Not copied, so it must
     *        outlive the facade.
     */
    explicit HeatFacade(const Catalog& catalog) : catalog_(catalog) {}

    /**
     * @brief Reads a problem, solves it and writes the temperature field.
     *
     * The input is read with the "asc" reader. The output is written even
     * when the solver did not converge; check the returned result.
     *
     * @param input Problem description in the key-value format.
     * @param output Stream that receives the result in the chosen format.
     * @param options Solver, output format and stopping criteria.
     * @param observer Optional observer attached to the solver for the run;
     *        pass nullptr for none.
     * @return The solver result: iterations, residual and convergence flag.
     * @throws std::invalid_argument If a solver or format name is unknown or
     *         the problem fails Problem::validate().
     * @throws std::runtime_error If the input is malformed.
     */
    SolveResult run(std::istream& input, std::ostream& output, const RunOptions& options,
                    Observer* observer = nullptr) const;

private:
    const Catalog& catalog_;
};

}
