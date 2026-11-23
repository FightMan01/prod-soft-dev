#include <gtest/gtest.h>

#include <stdexcept>

#include "heat/cg.hpp"
#include "heat/jacobi.hpp"

using heat::CgSolver;
using heat::Field;
using heat::JacobiSolver;
using heat::Problem;
using heat::SolverSettings;

namespace {

Problem hotRightWall(std::size_t n) {
    Problem p;
    p.nx = n;
    p.ny = n;
    p.boundary.right = 100.0;
    return p;
}

}

TEST(Cg, SquarePlateCentreIsQuarterOfWallSum) {
    Problem p = hotRightWall(21);
    Field t = p.initialGuess();
    auto result = CgSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
    EXPECT_NEAR(t(10, 10), 25.0, 1e-4);
}

TEST(Cg, AgreesWithJacobiOnTheSamePlate) {
    Problem p = hotRightWall(15);
    p.boundary.top = 40.0;
    p.source = 12.0;
    Field viaCg = p.initialGuess();
    Field viaJacobi = p.initialGuess();
    CgSolver().solve(p, viaCg);
    JacobiSolver().solve(p, viaJacobi);
    for (std::size_t j = 0; j < p.ny; ++j) {
        for (std::size_t i = 0; i < p.nx; ++i) {
            EXPECT_NEAR(viaCg(i, j), viaJacobi(i, j), 1e-5);
        }
    }
}

TEST(Cg, NeedsFarFewerIterationsThanJacobi) {
    Problem p = hotRightWall(21);
    Field viaCg = p.initialGuess();
    Field viaJacobi = p.initialGuess();
    auto cg = CgSolver().solve(p, viaCg);
    auto jacobi = JacobiSolver().solve(p, viaJacobi);
    EXPECT_LT(cg.iterations * 10, jacobi.iterations);
}

TEST(Cg, HeatSourceRaisesInteriorAboveColdWalls) {
    Problem p;
    p.nx = 15;
    p.ny = 15;
    p.source = 50.0;
    Field t = p.initialGuess();
    auto result = CgSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
    for (std::size_t j = 1; j + 1 < p.ny; ++j) {
        for (std::size_t i = 1; i + 1 < p.nx; ++i) {
            EXPECT_GT(t(i, j), 0.0);
        }
    }
}

TEST(Cg, ReportsNonConvergenceWhenIterationBudgetIsTiny) {
    Problem p = hotRightWall(21);
    Field t = p.initialGuess();
    SolverSettings settings;
    settings.maxIterations = 3;
    auto result = CgSolver(settings).solve(p, t);
    EXPECT_FALSE(result.converged);
    EXPECT_EQ(result.iterations, 3u);
    EXPECT_GT(result.residual, settings.tolerance);
}

TEST(Cg, RejectsInvalidProblem) {
    Problem p = hotRightWall(21);
    p.conductivity = -1.0;
    Field t(p.nx, p.ny);
    EXPECT_THROW(CgSolver().solve(p, t), std::invalid_argument);
}

TEST(Cg, ConvergesOnNonSquareGrid) {
    Problem p;
    p.nx = 17;
    p.ny = 9;
    p.width = 2.0;
    p.height = 0.5;
    p.boundary.left = 10.0;
    p.boundary.right = 60.0;
    Field t = p.initialGuess();
    auto result = CgSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
    EXPECT_GT(t(15, 4), t(2, 4));
    for (double value : t.values()) {
        EXPECT_GE(value, 0.0);
        EXPECT_LE(value, 60.0);
    }
}
