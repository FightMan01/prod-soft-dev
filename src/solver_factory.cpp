#include "heat/solver_factory.hpp"

#include "heat/cg.hpp"
#include "heat/jacobi.hpp"

namespace heat {

std::unique_ptr<Solver> JacobiSolverFactory::create(SolverSettings settings) const {
    return std::make_unique<JacobiSolver>(settings);
}

std::unique_ptr<Solver> CgSolverFactory::create(SolverSettings settings) const {
    return std::make_unique<CgSolver>(settings);
}

}
