#pragma once

#include <istream>
#include <ostream>
#include <string>

#include "heat/catalog.hpp"
#include "heat/observer.hpp"
#include "heat/solver.hpp"

namespace heat {

struct RunOptions {
    std::string solver = "cg";
    std::string format = "csv";
    SolverSettings settings;
};

class HeatFacade {
public:
    explicit HeatFacade(const Catalog& catalog) : catalog_(catalog) {}

    SolveResult run(std::istream& input, std::ostream& output, const RunOptions& options,
                    Observer* observer = nullptr) const;

private:
    const Catalog& catalog_;
};

}
