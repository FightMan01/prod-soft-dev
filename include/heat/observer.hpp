#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace heat {

class Observer {
public:
    virtual ~Observer() = default;

    virtual void onIteration(std::size_t iteration, double residual) = 0;
};

class ResidualHistory : public Observer {
public:
    void onIteration(std::size_t, double residual) override { entries_.push_back(residual); }

    const std::vector<double>& entries() const { return entries_; }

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
