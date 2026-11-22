#include <gtest/gtest.h>

#include <stdexcept>

#include "heat/jacobi.hpp"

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

TEST(Jacobi, SquarePlateCentreIsQuarterOfWallSum) {
    Problem p = hotRightWall(21);
    Field t = p.initialGuess();
    auto result = JacobiSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
    EXPECT_NEAR(t(10, 10), 25.0, 1e-4);
}

TEST(Jacobi, ReproducesLinearProfileBetweenWalls) {
    Problem p;
    p.nx = 17;
    p.ny = 9;
    p.boundary.left = 20.0;
    p.boundary.right = 80.0;
    Field t = p.initialGuess();
    for (std::size_t i = 0; i < p.nx; ++i) {
        const double line = 20.0 + 60.0 * static_cast<double>(i) / static_cast<double>(p.nx - 1);
        t(i, 0) = line;
        t(i, p.ny - 1) = line;
    }
    auto result = JacobiSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
    for (std::size_t j = 0; j < p.ny; ++j) {
        for (std::size_t i = 0; i < p.nx; ++i) {
            const double line = 20.0 + 60.0 * static_cast<double>(i) / static_cast<double>(p.nx - 1);
            EXPECT_NEAR(t(i, j), line, 1e-5);
        }
    }
}

TEST(Jacobi, HeatSourceRaisesInteriorAboveColdWalls) {
    Problem p;
    p.nx = 15;
    p.ny = 15;
    p.source = 50.0;
    Field t = p.initialGuess();
    auto result = JacobiSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
    for (std::size_t j = 1; j + 1 < p.ny; ++j) {
        for (std::size_t i = 1; i + 1 < p.nx; ++i) {
            EXPECT_GT(t(i, j), 0.0);
        }
    }
    EXPECT_GT(t(7, 7), t(1, 1));
}

TEST(Jacobi, ReportsNonConvergenceWhenIterationBudgetIsTiny) {
    Problem p = hotRightWall(21);
    Field t = p.initialGuess();
    SolverSettings settings;
    settings.maxIterations = 5;
    auto result = JacobiSolver(settings).solve(p, t);
    EXPECT_FALSE(result.converged);
    EXPECT_EQ(result.iterations, 5u);
    EXPECT_GT(result.residual, settings.tolerance);
}

TEST(Jacobi, RejectsInvalidProblem) {
    Problem p = hotRightWall(21);
    p.conductivity = 0.0;
    Field t(p.nx, p.ny);
    EXPECT_THROW(JacobiSolver().solve(p, t), std::invalid_argument);
}
