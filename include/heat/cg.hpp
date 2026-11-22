#pragma once

#include "heat/solver.hpp"

namespace heat {

class CgSolver : public Solver {
public:
    explicit CgSolver(SolverSettings settings = {}) : settings_(settings) {}

    SolveResult solve(const Problem& problem, Field& temperature) override;

private:
    SolverSettings settings_;
};

}
