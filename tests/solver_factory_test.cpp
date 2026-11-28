#include <gtest/gtest.h>

#include "heat/solver_factory.hpp"

using heat::CgSolverFactory;
using heat::Field;
using heat::JacobiSolverFactory;
using heat::Problem;
using heat::SolverFactory;
using heat::SolverSettings;

namespace {

Problem smallPlate() {
    Problem p;
    p.nx = 11;
    p.ny = 11;
    p.boundary.right = 100.0;
    return p;
}

}

TEST(SolverFactory, JacobiFactoryBuildsAConvergingSolver) {
    Problem p = smallPlate();
    Field t = p.initialGuess();
    auto solver = JacobiSolverFactory().create({});
    EXPECT_TRUE(solver->solve(p, t).converged);
    EXPECT_NEAR(t(5, 5), 25.0, 1e-4);
}

TEST(SolverFactory, CgFactoryBuildsAConvergingSolver) {
    Problem p = smallPlate();
    Field t = p.initialGuess();
    auto solver = CgSolverFactory().create({});
    EXPECT_TRUE(solver->solve(p, t).converged);
    EXPECT_NEAR(t(5, 5), 25.0, 1e-4);
}

TEST(SolverFactory, PassesSettingsToTheSolver) {
    SolverSettings settings;
    settings.maxIterations = 2;
    Problem p = smallPlate();
    Field viaJacobi = p.initialGuess();
    Field viaCg = p.initialGuess();
    auto jacobi = JacobiSolverFactory().create(settings)->solve(p, viaJacobi);
    auto cg = CgSolverFactory().create(settings)->solve(p, viaCg);
    EXPECT_EQ(jacobi.iterations, 2u);
    EXPECT_FALSE(jacobi.converged);
    EXPECT_EQ(cg.iterations, 2u);
    EXPECT_FALSE(cg.converged);
}

TEST(SolverFactory, WorksThroughTheBaseInterface) {
    JacobiSolverFactory jacobi;
    CgSolverFactory cg;
    const SolverFactory& chosen = cg;
    Problem p = smallPlate();
    Field t = p.initialGuess();
    auto viaCg = chosen.create({})->solve(p, t);
    Field again = p.initialGuess();
    auto viaJacobi = static_cast<const SolverFactory&>(jacobi).create({})->solve(p, again);
    EXPECT_LT(viaCg.iterations, viaJacobi.iterations);
}
