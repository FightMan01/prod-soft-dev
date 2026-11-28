#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include "heat/problem.hpp"

using heat::Field;
using heat::Problem;

TEST(Field, IndexesRowMajorByX) {
    Field f(4, 3);
    f(2, 1) = 7.5;
    EXPECT_EQ(f.values()[1 * 4 + 2], 7.5);
    EXPECT_EQ(f.size(), 12u);
}

TEST(Problem, SpacingFollowsNodeCount) {
    Problem p;
    p.nx = 11;
    p.ny = 5;
    p.width = 2.0;
    p.height = 1.0;
    EXPECT_DOUBLE_EQ(p.hx(), 0.2);
    EXPECT_DOUBLE_EQ(p.hy(), 0.25);
}

TEST(Problem, RejectsTinyGrid) {
    Problem p;
    p.nx = 2;
    p.ny = 10;
    EXPECT_THROW(p.validate(), std::invalid_argument);
}

TEST(Problem, RejectsNonPositiveConductivity) {
    Problem p;
    p.nx = 5;
    p.ny = 5;
    p.conductivity = 0.0;
    EXPECT_THROW(p.validate(), std::invalid_argument);
}

TEST(Problem, InitialGuessCarriesBoundaryValues) {
    Problem p;
    p.nx = 5;
    p.ny = 4;
    p.boundary = {10.0, 20.0, 30.0, 40.0};
    Field t = p.initialGuess();
    EXPECT_EQ(t(0, 2), 10.0);
    EXPECT_EQ(t(4, 2), 20.0);
    EXPECT_EQ(t(2, 0), 30.0);
    EXPECT_EQ(t(2, 3), 40.0);
    EXPECT_EQ(t(2, 2), 0.0);
}

TEST(Problem, RejectsNanDimensionsAndConductivity) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    Problem p;
    p.nx = 5;
    p.ny = 5;
    p.width = nan;
    EXPECT_THROW(p.validate(), std::invalid_argument);
    p.width = 1.0;
    p.height = nan;
    EXPECT_THROW(p.validate(), std::invalid_argument);
    p.height = 1.0;
    p.conductivity = nan;
    EXPECT_THROW(p.validate(), std::invalid_argument);
}
