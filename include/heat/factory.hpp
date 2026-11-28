#pragma once

#include <memory>
#include <string>

#include "heat/reader.hpp"
#include "heat/solver.hpp"
#include "heat/writer.hpp"

namespace heat {

std::unique_ptr<Solver> makeSolver(const std::string& name, SolverSettings settings = {});
std::unique_ptr<ProblemReader> makeReader(const std::string& format);
std::unique_ptr<ResultWriter> makeWriter(const std::string& format);

}
