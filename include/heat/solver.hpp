#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

#include "heat/field.hpp"
#include "heat/observer.hpp"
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

    void addObserver(Observer& observer) { observers_.push_back(&observer); }

    void removeObserver(Observer& observer) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), &observer), observers_.end());
    }

protected:
    void notify(std::size_t iteration, double residual) {
        for (Observer* observer : observers_) {
            observer->onIteration(iteration, residual);
        }
    }

private:
    std::vector<Observer*> observers_;
};

double residualNorm(const Problem& problem, const Field& temperature);

}
