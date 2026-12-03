/**
 * @file main.cpp
 * @brief Command line program: reads a problem file, solves it and writes the result.
 *
 * Exit code 0 when the solver converged, 2 when it hit the iteration limit
 * and 1 on bad arguments or bad input.
 */

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "heat/facade.hpp"
#include "heat/observer.hpp"

namespace {

/**
 * @brief Parsed command line arguments.
 */
struct Options {
    std::string inputPath;          ///< Problem file to read.
    std::string outputPath;         ///< Output file; empty means stdout.
    std::string solver = "cg";      ///< Value of --solver.
    std::string format = "csv";     ///< Value of --format.
    heat::SolverSettings settings;  ///< Values of --tolerance and --max-iterations.
    bool progress = false;          ///< True if --progress was given.
};

/**
 * @brief Observer that prints the residual to stderr every few iterations.
 */
class ProgressPrinter : public heat::Observer {
public:
    /**
     * @brief Creates the printer.
     * @param every Print on iterations that are a multiple of this; must not be 0.
     */
    explicit ProgressPrinter(std::size_t every) : every_(every) {}

    /**
     * @brief Prints the iteration number and residual if the iteration is due.
     * @param iteration Number of iterations done so far.
     * @param residual Residual norm after this iteration.
     */
    void onIteration(std::size_t iteration, double residual) override {
        if (iteration % every_ == 0) {
            std::cerr << "iteration " << iteration << " residual " << residual << '\n';
        }
    }

private:
    std::size_t every_;
};

/**
 * @brief Writes the usage text.
 * @param out Stream to write to.
 */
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

/**
 * @brief Returns the value that follows an option and moves past it.
 * @param argc Argument count from main.
 * @param argv Argument vector from main.
 * @param i Index of the option; advanced to the index of its value.
 * @return The option's value.
 * @throws std::invalid_argument If the option is the last argument.
 */
std::string takeValue(int argc, char** argv, int& i) {
    if (i + 1 >= argc) {
        throw std::invalid_argument(std::string("missing value for ") + argv[i]);
    }
    return argv[++i];
}

/**
 * @brief Parses the command line, except --help, which main handles first.
 * @param argc Argument count from main.
 * @param argv Argument vector from main.
 * @return The parsed options.
 * @throws std::invalid_argument On an unknown option, a missing value, an
 *         extra positional argument or a missing input file.
 * @throws std::logic_error If --tolerance or --max-iterations is not a number
 *         (std::invalid_argument or std::out_of_range from std::stod / std::stoull).
 */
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

/**
 * @brief Entry point of the heat command line program.
 * @param argc Argument count.
 * @param argv Arguments; see printUsage() for the options.
 * @return 0 if the solver converged, 2 if it did not, 1 on any error.
 */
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
        const heat::HeatFacade facade(catalog);

        heat::RunOptions run;
        run.solver = options.solver;
        run.format = options.format;
        run.settings = options.settings;

        ProgressPrinter printer(100);
        std::ostringstream rendered;
        const heat::SolveResult result =
            facade.run(input, rendered, run, options.progress ? &printer : nullptr);

        std::cerr << options.solver << ": " << result.iterations << " iterations, residual "
                  << result.residual << (result.converged ? "" : " (not converged)") << '\n';

        if (options.outputPath.empty()) {
            std::cout << rendered.str();
        } else {
            std::ofstream output(options.outputPath);
            if (!output) {
                throw std::runtime_error("cannot write " + options.outputPath);
            }
            output << rendered.str();
        }
        return result.converged ? EXIT_SUCCESS : 2;
    } catch (const std::exception& error) {
        std::cerr << "heat: " << error.what() << '\n';
        printUsage(std::cerr);
        return EXIT_FAILURE;
    }
}
