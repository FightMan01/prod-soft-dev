#include <gtest/gtest.h>

#include <sstream>

#include "heat/reader.hpp"

using heat::AscReader;
using heat::Problem;

TEST(AscReader, ParsesEveryKey) {
    std::istringstream in(
        "nx 31\n"
        "ny 11\n"
        "width 3.0\n"
        "height 1.5\n"
        "conductivity 45.0\n"
        "source 120.0\n"
        "left 10\n"
        "right 90\n"
        "bottom 5\n"
        "top 15\n");
    Problem p = AscReader().read(in);
    EXPECT_EQ(p.nx, 31u);
    EXPECT_EQ(p.ny, 11u);
    EXPECT_DOUBLE_EQ(p.width, 3.0);
    EXPECT_DOUBLE_EQ(p.height, 1.5);
    EXPECT_DOUBLE_EQ(p.conductivity, 45.0);
    EXPECT_DOUBLE_EQ(p.source, 120.0);
    EXPECT_DOUBLE_EQ(p.boundary.left, 10.0);
    EXPECT_DOUBLE_EQ(p.boundary.right, 90.0);
    EXPECT_DOUBLE_EQ(p.boundary.bottom, 5.0);
    EXPECT_DOUBLE_EQ(p.boundary.top, 15.0);
}

TEST(AscReader, KeepsDefaultsForOmittedKeys) {
    std::istringstream in("nx 9\nright 50\n");
    Problem p = AscReader().read(in);
    Problem defaults;
    EXPECT_EQ(p.nx, 9u);
    EXPECT_EQ(p.ny, defaults.ny);
    EXPECT_DOUBLE_EQ(p.conductivity, defaults.conductivity);
    EXPECT_DOUBLE_EQ(p.boundary.right, 50.0);
    EXPECT_DOUBLE_EQ(p.boundary.left, defaults.boundary.left);
}

TEST(AscReader, SkipsBlankLines) {
    std::istringstream in("\nnx 7\n\n   \nny 5\n");
    Problem p = AscReader().read(in);
    EXPECT_EQ(p.nx, 7u);
    EXPECT_EQ(p.ny, 5u);
}
