#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "heat/factory.hpp"

using heat::Field;
using heat::Problem;
using heat::SolverSettings;

TEST(Factory, JacobiAndCgSolveTheSameProblem) {
    Problem p;
    p.nx = 11;
    p.ny = 11;
    p.boundary.right = 100.0;
    Field viaJacobi = p.initialGuess();
    Field viaCg = p.initialGuess();
    EXPECT_TRUE(heat::makeSolver("jacobi")->solve(p, viaJacobi).converged);
    EXPECT_TRUE(heat::makeSolver("cg")->solve(p, viaCg).converged);
    EXPECT_NEAR(viaJacobi(5, 5), viaCg(5, 5), 1e-5);
}

TEST(Factory, PassesSettingsToTheSolver) {
    Problem p;
    p.nx = 21;
    p.ny = 21;
    p.boundary.right = 100.0;
    Field t = p.initialGuess();
    SolverSettings settings;
    settings.maxIterations = 2;
    auto result = heat::makeSolver("cg", settings)->solve(p, t);
    EXPECT_EQ(result.iterations, 2u);
    EXPECT_FALSE(result.converged);
}

TEST(Factory, RejectsUnknownSolver) {
    EXPECT_THROW(heat::makeSolver("multigrid"), std::invalid_argument);
}

TEST(Factory, ReaderParsesProblem) {
    std::istringstream in("nx 5\nny 7\n");
    Problem p = heat::makeReader("asc")->read(in);
    EXPECT_EQ(p.nx, 5u);
    EXPECT_EQ(p.ny, 7u);
}

TEST(Factory, RejectsUnknownReaderFormat) {
    EXPECT_THROW(heat::makeReader("json"), std::invalid_argument);
}

TEST(Factory, WritersProduceTheirOwnFormat) {
    Problem p;
    p.nx = 3;
    p.ny = 3;
    Field t(p.nx, p.ny);
    std::ostringstream csv;
    std::ostringstream vtk;
    heat::makeWriter("csv")->write(p, t, csv);
    heat::makeWriter("vtk")->write(p, t, vtk);
    EXPECT_EQ(csv.str().rfind("x,y,temperature", 0), 0u);
    EXPECT_EQ(vtk.str().rfind("# vtk DataFile", 0), 0u);
}

TEST(Factory, RejectsUnknownWriterFormat) {
    EXPECT_THROW(heat::makeWriter("png"), std::invalid_argument);
}
