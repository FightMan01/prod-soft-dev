#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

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

namespace {

std::string failureOf(const std::string& text) {
    std::istringstream in(text);
    try {
        AscReader().read(in);
    } catch (const std::runtime_error& error) {
        return error.what();
    }
    return "";
}

}

TEST(AscReaderErrors, UnknownKeyIsRejected) {
    EXPECT_NE(failureOf("depth 3\n").find("unknown key depth"), std::string::npos);
}

TEST(AscReaderErrors, KeyWithoutValueIsRejected) {
    EXPECT_NE(failureOf("nx\n").find("missing value for nx"), std::string::npos);
}

TEST(AscReaderErrors, NonNumericValueIsRejected) {
    EXPECT_NE(failureOf("width wide\n").find("bad number for width"), std::string::npos);
}

TEST(AscReaderErrors, PartlyNumericValueIsRejected) {
    EXPECT_NE(failureOf("source 12abc\n").find("bad number for source"), std::string::npos);
}

TEST(AscReaderErrors, TrailingTextAfterValueIsRejected) {
    EXPECT_NE(failureOf("left 5 degrees\n").find("unexpected text"), std::string::npos);
}

TEST(AscReaderErrors, NegativeNodeCountIsRejected) {
    EXPECT_NE(failureOf("nx -4\n").find("nx must be a non-negative integer"), std::string::npos);
}

TEST(AscReaderErrors, FractionalNodeCountIsRejected) {
    EXPECT_NE(failureOf("ny 7.5\n").find("ny must be a non-negative integer"), std::string::npos);
}

TEST(AscReaderErrors, MessageNamesTheOffendingLine) {
    const std::string message = failureOf("nx 5\n\nbogus 1\nny 5\n");
    EXPECT_EQ(message.rfind("line 3:", 0), 0u);
}

TEST(AscReaderErrors, EmptyInputGivesDefaultProblem) {
    std::istringstream in("");
    Problem p = AscReader().read(in);
    Problem defaults;
    EXPECT_EQ(p.nx, defaults.nx);
    EXPECT_EQ(p.ny, defaults.ny);
}

TEST(AscReaderErrors, NanIsRejected) {
    EXPECT_NE(failureOf("width nan\n").find("bad number for width"), std::string::npos);
}

TEST(AscReaderErrors, InfinityIsRejected) {
    EXPECT_NE(failureOf("source inf\n").find("bad number for source"), std::string::npos);
    EXPECT_NE(failureOf("left -infinity\n").find("bad number for left"), std::string::npos);
}

TEST(AscReaderErrors, OverflowingValueIsRejected) {
    EXPECT_NE(failureOf("conductivity 1e999\n").find("bad number for conductivity"), std::string::npos);
}

TEST(AscReaderErrors, HexadecimalIsRejected) {
    EXPECT_NE(failureOf("nx 0x10\n").find("bad number for nx"), std::string::npos);
}

TEST(AscReader, StillAcceptsExponentNotation) {
    std::istringstream in("source 2.5e1\nleft -1E2\n");
    Problem p = AscReader().read(in);
    EXPECT_DOUBLE_EQ(p.source, 25.0);
    EXPECT_DOUBLE_EQ(p.boundary.left, -100.0);
}
