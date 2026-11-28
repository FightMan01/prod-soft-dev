#include <gtest/gtest.h>

#include <algorithm>

#include "heat/catalog.hpp"

using heat::Field;
using heat::Problem;

namespace {

std::unique_ptr<heat::Solver> solverNamed(const char* name) {
    return heat::defaultCatalog().solver(name).create({});
}

Problem plate(std::size_t nx, std::size_t ny) {
    Problem p;
    p.nx = nx;
    p.ny = ny;
    p.width = 3.0;
    p.height = 2.0;
    return p;
}

}

class AnalyticSolvers : public testing::TestWithParam<const char*> {};

TEST_P(AnalyticSolvers, UniformWallsGiveUniformField) {
    Problem p = plate(13, 9);
    p.boundary.left = p.boundary.right = p.boundary.bottom = p.boundary.top = 37.5;
    Field t = p.initialGuess();
    auto result = solverNamed(GetParam())->solve(p, t);
    EXPECT_TRUE(result.converged);
    for (double value : t.values()) {
        EXPECT_NEAR(value, 37.5, 1e-6);
    }
}

TEST_P(AnalyticSolvers, SourceFreePlateObeysMaximumPrinciple) {
    Problem p = plate(15, 11);
    p.boundary.left = 10.0;
    p.boundary.right = 90.0;
    p.boundary.bottom = 30.0;
    p.boundary.top = 55.0;
    Field t = p.initialGuess();
    EXPECT_TRUE(solverNamed(GetParam())->solve(p, t).converged);
    for (double value : t.values()) {
        EXPECT_GE(value, 10.0 - 1e-6);
        EXPECT_LE(value, 90.0 + 1e-6);
    }
}

TEST_P(AnalyticSolvers, SourceWithColdWallsIsSymmetricBothWays) {
    Problem p = plate(13, 11);
    p.source = 40.0;
    Field t = p.initialGuess();
    EXPECT_TRUE(solverNamed(GetParam())->solve(p, t).converged);
    for (std::size_t j = 0; j < p.ny; ++j) {
        for (std::size_t i = 0; i < p.nx; ++i) {
            EXPECT_NEAR(t(i, j), t(p.nx - 1 - i, j), 1e-5);
            EXPECT_NEAR(t(i, j), t(i, p.ny - 1 - j), 1e-5);
        }
    }
}

INSTANTIATE_TEST_SUITE_P(Strategies, AnalyticSolvers, testing::Values("jacobi", "cg"));

TEST(Analytic, QuadraticProfileHasZeroResidual) {
    Problem p = plate(21, 11);
    p.conductivity = 2.0;
    p.source = -4.0;
    Field t(p.nx, p.ny);
    for (std::size_t j = 0; j < p.ny; ++j) {
        for (std::size_t i = 0; i < p.nx; ++i) {
            const double x = i * p.hx();
            t(i, j) = x * x + 5.0;
        }
    }
    EXPECT_NEAR(heat::residualNorm(p, t), 0.0, 1e-9);
}

TEST(Analytic, WrongSourceLeavesResidual) {
    Problem p = plate(21, 11);
    p.source = 0.0;
    Field t(p.nx, p.ny);
    for (std::size_t j = 0; j < p.ny; ++j) {
        for (std::size_t i = 0; i < p.nx; ++i) {
            const double x = i * p.hx();
            t(i, j) = x * x;
        }
    }
    EXPECT_GT(heat::residualNorm(p, t), 1.0);
}
