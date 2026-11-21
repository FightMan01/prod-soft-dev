#pragma once

#include "heat/solver.hpp"

namespace heat {

class JacobiSolver : public Solver {
public:
    explicit JacobiSolver(SolverSettings settings = {}) : settings_(settings) {}

    SolveResult solve(const Problem& problem, Field& temperature) override;

private:
    SolverSettings settings_;
};

}
