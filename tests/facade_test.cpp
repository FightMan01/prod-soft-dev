#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

#include "heat/facade.hpp"

namespace {

const char* kPlate =
    "nx 11\n"
    "ny 11\n"
    "left 0\n"
    "right 100\n"
    "bottom 0\n"
    "top 0\n";

}

TEST(HeatFacade, SolvesAndWritesCsv) {
    const heat::Catalog catalog = heat::defaultCatalog();
    const heat::HeatFacade facade(catalog);
    std::istringstream input(kPlate);
    std::ostringstream output;

    const heat::SolveResult result = facade.run(input, output, {});

    EXPECT_TRUE(result.converged);
    EXPECT_EQ(output.str().rfind("x,y,temperature", 0), 0u);
}

TEST(HeatFacade, VtkFormatIsHonoured) {
    const heat::Catalog catalog = heat::defaultCatalog();
    const heat::HeatFacade facade(catalog);
    std::istringstream input(kPlate);
    std::ostringstream output;
    heat::RunOptions options;
    options.format = "vtk";

    facade.run(input, output, options);

    EXPECT_NE(output.str().find("STRUCTURED_POINTS"), std::string::npos);
}

TEST(HeatFacade, ForwardsObserverToSolver) {
    const heat::Catalog catalog = heat::defaultCatalog();
    const heat::HeatFacade facade(catalog);
    std::istringstream input(kPlate);
    std::ostringstream output;
    heat::ResidualHistory history;

    const heat::SolveResult result = facade.run(input, output, {}, &history);

    EXPECT_EQ(history.entries().size(), result.iterations);
}

TEST(HeatFacade, UnknownSolverIsRejectedBeforeAnyOutput) {
    const heat::Catalog catalog = heat::defaultCatalog();
    const heat::HeatFacade facade(catalog);
    std::istringstream input(kPlate);
    std::ostringstream output;
    heat::RunOptions options;
    options.solver = "multigrid";

    EXPECT_THROW(facade.run(input, output, options), std::invalid_argument);
    EXPECT_TRUE(output.str().empty());
}

TEST(HeatFacade, BadInputProducesNoOutput) {
    const heat::Catalog catalog = heat::defaultCatalog();
    const heat::HeatFacade facade(catalog);
    std::istringstream input("nx banana\n");
    std::ostringstream output;

    EXPECT_THROW(facade.run(input, output, {}), std::exception);
    EXPECT_TRUE(output.str().empty());
}
