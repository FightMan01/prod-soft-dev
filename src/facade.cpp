#include "heat/facade.hpp"

namespace heat {

SolveResult HeatFacade::run(std::istream& input, std::ostream& output, const RunOptions& options,
                            Observer* observer) const {
    auto reader = catalog_.reader("asc").create();
    auto solver = catalog_.solver(options.solver).create(options.settings);
    auto writer = catalog_.writer(options.format).create();

    Problem problem = reader->read(input);
    problem.validate();

    if (observer) {
        solver->addObserver(*observer);
    }

    Field temperature = problem.initialGuess();
    const SolveResult result = solver->solve(problem, temperature);
    writer->write(problem, temperature, output);
    return result;
}

}
