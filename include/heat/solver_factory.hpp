#pragma once

#include <memory>

#include "heat/solver.hpp"

namespace heat {

class SolverFactory {
public:
    virtual ~SolverFactory() = default;

    virtual std::unique_ptr<Solver> create(SolverSettings settings) const = 0;
};

class JacobiSolverFactory : public SolverFactory {
public:
    std::unique_ptr<Solver> create(SolverSettings settings) const override;
};

class CgSolverFactory : public SolverFactory {
public:
    std::unique_ptr<Solver> create(SolverSettings settings) const override;
};

}
