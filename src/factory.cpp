#include "heat/factory.hpp"

#include <stdexcept>

#include "heat/cg.hpp"
#include "heat/jacobi.hpp"

namespace heat {

std::unique_ptr<Solver> makeSolver(const std::string& name, SolverSettings settings) {
    if (name == "jacobi") {
        return std::make_unique<JacobiSolver>(settings);
    }
    if (name == "cg") {
        return std::make_unique<CgSolver>(settings);
    }
    throw std::invalid_argument("unknown solver: " + name + " (expected jacobi or cg)");
}

std::unique_ptr<ProblemReader> makeReader(const std::string& format) {
    if (format == "asc") {
        return std::make_unique<AscReader>();
    }
    throw std::invalid_argument("unknown input format: " + format + " (expected asc)");
}

std::unique_ptr<ResultWriter> makeWriter(const std::string& format) {
    if (format == "csv") {
        return std::make_unique<CsvWriter>();
    }
    if (format == "vtk") {
        return std::make_unique<VtkWriter>();
    }
    throw std::invalid_argument("unknown output format: " + format + " (expected csv or vtk)");
}

}
