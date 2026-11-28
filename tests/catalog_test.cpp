#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

#include "heat/catalog.hpp"

using heat::Catalog;
using heat::Field;
using heat::Problem;

namespace {

Problem smallPlate() {
    Problem p;
    p.nx = 11;
    p.ny = 11;
    p.boundary.right = 100.0;
    return p;
}

std::string messageOf(const Catalog& catalog, const std::string& kind, const std::string& name) {
    try {
        if (kind == "solver") {
            catalog.solver(name);
        } else if (kind == "reader") {
            catalog.reader(name);
        } else {
            catalog.writer(name);
        }
    } catch (const std::invalid_argument& error) {
        return error.what();
    }
    return "";
}

class FixedSolver : public heat::Solver {
public:
    heat::SolveResult solve(const Problem&, Field&) override {
        heat::SolveResult result;
        result.iterations = 42;
        result.converged = true;
        return result;
    }
};

class FixedSolverFactory : public heat::SolverFactory {
public:
    std::unique_ptr<heat::Solver> create(heat::SolverSettings) const override {
        return std::make_unique<FixedSolver>();
    }
};

}

TEST(Catalog, DefaultSolversConvergeOnASmallPlate) {
    Catalog catalog = heat::defaultCatalog();
    for (const char* name : {"jacobi", "cg"}) {
        Problem p = smallPlate();
        Field t = p.initialGuess();
        EXPECT_TRUE(catalog.solver(name).create({})->solve(p, t).converged) << name;
        EXPECT_NEAR(t(5, 5), 25.0, 1e-4) << name;
    }
}

TEST(Catalog, DefaultReaderParsesInput) {
    Catalog catalog = heat::defaultCatalog();
    std::istringstream in("nx 6\nny 4\n");
    Problem p = catalog.reader("asc").create()->read(in);
    EXPECT_EQ(p.nx, 6u);
    EXPECT_EQ(p.ny, 4u);
}

TEST(Catalog, DefaultWritersProduceTheirFormats) {
    Catalog catalog = heat::defaultCatalog();
    Problem p = smallPlate();
    Field t(p.nx, p.ny);
    std::ostringstream csv;
    std::ostringstream vtk;
    catalog.writer("csv").create()->write(p, t, csv);
    catalog.writer("vtk").create()->write(p, t, vtk);
    EXPECT_EQ(csv.str().rfind("x,y,temperature", 0), 0u);
    EXPECT_EQ(vtk.str().rfind("# vtk DataFile", 0), 0u);
}

TEST(Catalog, UnknownNamesThrowAndListWhatIsAvailable) {
    Catalog catalog = heat::defaultCatalog();
    EXPECT_EQ(messageOf(catalog, "solver", "multigrid"), "unknown solver: multigrid (expected cg or jacobi)");
    EXPECT_EQ(messageOf(catalog, "reader", "json"), "unknown input format: json (expected asc)");
    EXPECT_EQ(messageOf(catalog, "writer", "png"), "unknown output format: png (expected csv or vtk)");
}

TEST(Catalog, EmptyCatalogRejectsEverything) {
    Catalog catalog;
    EXPECT_THROW(catalog.solver("cg"), std::invalid_argument);
    EXPECT_THROW(catalog.reader("asc"), std::invalid_argument);
    EXPECT_THROW(catalog.writer("csv"), std::invalid_argument);
}

TEST(Catalog, CustomFactoryIsFoundWithoutChangingLibraryCode) {
    Catalog catalog = heat::defaultCatalog();
    catalog.registerSolver("fixed", std::make_unique<FixedSolverFactory>());
    Problem p = smallPlate();
    Field t = p.initialGuess();
    EXPECT_EQ(catalog.solver("fixed").create({})->solve(p, t).iterations, 42u);
    EXPECT_NE(messageOf(catalog, "solver", "x").find("cg or fixed or jacobi"), std::string::npos);
}

TEST(Catalog, RegisteringANameAgainReplacesTheFactory) {
    Catalog catalog = heat::defaultCatalog();
    catalog.registerSolver("cg", std::make_unique<FixedSolverFactory>());
    Problem p = smallPlate();
    Field t = p.initialGuess();
    EXPECT_EQ(catalog.solver("cg").create({})->solve(p, t).iterations, 42u);
}
