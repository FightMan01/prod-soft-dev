#include <gtest/gtest.h>

#include "heat/cg.hpp"
#include "heat/jacobi.hpp"

using heat::CgSolver;
using heat::Field;
using heat::JacobiSolver;
using heat::Problem;
using heat::ResidualHistory;

namespace {

Problem hotRightWall() {
    Problem p;
    p.nx = 15;
    p.ny = 15;
    p.boundary.right = 100.0;
    return p;
}

}

TEST(SolverObserver, JacobiReportsOneResidualPerIteration) {
    Problem p = hotRightWall();
    Field t = p.initialGuess();
    JacobiSolver solver;
    ResidualHistory history;
    solver.addObserver(history);
    auto result = solver.solve(p, t);
    EXPECT_EQ(history.entries().size(), result.iterations);
    EXPECT_DOUBLE_EQ(history.last(), result.residual);
}

TEST(SolverObserver, JacobiResidualsShrinkOverTheRun) {
    Problem p = hotRightWall();
    Field t = p.initialGuess();
    JacobiSolver solver;
    ResidualHistory history;
    solver.addObserver(history);
    solver.solve(p, t);
    EXPECT_LT(history.last(), history.entries().front());
}

TEST(SolverObserver, CgReportsResiduals) {
    Problem p = hotRightWall();
    Field t = p.initialGuess();
    CgSolver solver;
    ResidualHistory history;
    solver.addObserver(history);
    auto result = solver.solve(p, t);
    EXPECT_EQ(history.entries().size(), result.iterations);
    EXPECT_LE(history.last(), 1e-8);
}

TEST(SolverObserver, EveryRegisteredObserverIsNotified) {
    Problem p = hotRightWall();
    Field t = p.initialGuess();
    JacobiSolver solver;
    ResidualHistory first;
    ResidualHistory second;
    solver.addObserver(first);
    solver.addObserver(second);
    solver.solve(p, t);
    EXPECT_FALSE(first.entries().empty());
    EXPECT_EQ(first.entries(), second.entries());
}

TEST(SolverObserver, SolverWithoutObserversStillSolves) {
    Problem p = hotRightWall();
    Field t = p.initialGuess();
    auto result = CgSolver().solve(p, t);
    EXPECT_TRUE(result.converged);
}
