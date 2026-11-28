#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "heat/catalog.hpp"
#include "heat/observer.hpp"

namespace {

struct Options {
    std::string inputPath;
    std::string outputPath;
    std::string solver = "cg";
    std::string format = "csv";
    heat::SolverSettings settings;
    bool progress = false;
};

class ProgressPrinter : public heat::Observer {
public:
    explicit ProgressPrinter(std::size_t every) : every_(every) {}

    void onIteration(std::size_t iteration, double residual) override {
        if (iteration % every_ == 0) {
            std::cerr << "iteration " << iteration << " residual " << residual << '\n';
        }
    }

private:
    std::size_t every_;
};

void printUsage(std::ostream& out) {
    out << "usage: heat <input.asc> [options]\n"
           "  --solver jacobi|cg      solver to use (default cg)\n"
           "  --format csv|vtk        output format (default csv)\n"
           "  --output <file>         write to a file instead of stdout\n"
           "  --tolerance <value>     residual tolerance (default 1e-8)\n"
           "  --max-iterations <n>    iteration limit (default 20000)\n"
           "  --progress              print residuals to stderr while solving\n"
           "  --help                  show this text\n";
}

std::string takeValue(int argc, char** argv, int& i) {
    if (i + 1 >= argc) {
        throw std::invalid_argument(std::string("missing value for ") + argv[i]);
    }
    return argv[++i];
}

Options parseArguments(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--solver") {
            options.solver = takeValue(argc, argv, i);
        } else if (arg == "--format") {
            options.format = takeValue(argc, argv, i);
        } else if (arg == "--output") {
            options.outputPath = takeValue(argc, argv, i);
        } else if (arg == "--tolerance") {
            options.settings.tolerance = std::stod(takeValue(argc, argv, i));
        } else if (arg == "--max-iterations") {
            options.settings.maxIterations = std::stoull(takeValue(argc, argv, i));
        } else if (arg == "--progress") {
            options.progress = true;
        } else if (!arg.empty() && arg[0] == '-') {
            throw std::invalid_argument("unknown option " + arg);
        } else if (options.inputPath.empty()) {
            options.inputPath = arg;
        } else {
            throw std::invalid_argument("unexpected argument " + arg);
        }
    }
    if (options.inputPath.empty()) {
        throw std::invalid_argument("no input file given");
    }
    return options;
}

}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            printUsage(std::cout);
            return EXIT_SUCCESS;
        }
    }

    try {
        const Options options = parseArguments(argc, argv);

        std::ifstream input(options.inputPath);
        if (!input) {
            throw std::runtime_error("cannot open " + options.inputPath);
        }

        const heat::Catalog catalog = heat::defaultCatalog();
        auto reader = catalog.reader("asc").create();
        auto solver = catalog.solver(options.solver).create(options.settings);
        auto writer = catalog.writer(options.format).create();

        heat::Problem problem = reader->read(input);
        problem.validate();

        ProgressPrinter printer(100);
        if (options.progress) {
            solver->addObserver(printer);
        }

        heat::Field temperature = problem.initialGuess();
        const heat::SolveResult result = solver->solve(problem, temperature);

        std::cerr << options.solver << ": " << result.iterations << " iterations, residual "
                  << result.residual << (result.converged ? "" : " (not converged)") << '\n';

        if (options.outputPath.empty()) {
            writer->write(problem, temperature, std::cout);
        } else {
            std::ofstream output(options.outputPath);
            if (!output) {
                throw std::runtime_error("cannot write " + options.outputPath);
            }
            writer->write(problem, temperature, output);
        }
        return result.converged ? EXIT_SUCCESS : 2;
    } catch (const std::exception& error) {
        std::cerr << "heat: " << error.what() << '\n';
        printUsage(std::cerr);
        return EXIT_FAILURE;
    }
}
