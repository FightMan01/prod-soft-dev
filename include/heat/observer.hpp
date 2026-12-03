#pragma once

/**
 * @file observer.hpp
 * @brief Observer interface for following solver progress, plus a residual recorder.
 */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace heat {

/**
 * @brief Receives a notification after every solver iteration (Observer pattern).
 *
 * Attach an observer with Solver::addObserver and detach it with
 * Solver::removeObserver.
 */
class Observer {
public:
    virtual ~Observer() = default;

    /**
     * @brief Called by the solver once per finished iteration.
     * @param iteration Number of iterations done so far, starting at 1.
     * @param residual Residual norm after this iteration.
     */
    virtual void onIteration(std::size_t iteration, double residual) = 0;
};

/**
 * @brief Observer that stores the residual of every iteration in order.
 */
class ResidualHistory : public Observer {
public:
    /**
     * @brief Appends the residual to the history.
     * @param iteration Ignored; the position in entries() gives the order.
     * @param residual Residual norm after the iteration.
     */
    void onIteration(std::size_t iteration, double residual) override {
        (void)iteration;
        entries_.push_back(residual);
    }

    /**
     * @brief All recorded residuals.
     * @return The residuals in the order the iterations ran.
     */
    const std::vector<double>& entries() const { return entries_; }

    /**
     * @brief The most recently recorded residual.
     * @return The residual of the last iteration.
     * @throws std::out_of_range If nothing has been recorded yet.
     */
    double last() const {
        if (entries_.empty()) {
            throw std::out_of_range("no residuals recorded");
        }
        return entries_.back();
    }

private:
    std::vector<double> entries_;
};

}
