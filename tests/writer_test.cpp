#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "heat/writer.hpp"

using heat::CsvWriter;
using heat::Field;
using heat::Problem;

namespace {

Problem tinyPlate() {
    Problem p;
    p.nx = 3;
    p.ny = 3;
    p.width = 2.0;
    p.height = 2.0;
    return p;
}

std::string render(const Problem& p, const Field& t) {
    std::ostringstream out;
    CsvWriter().write(p, t, out);
    return out.str();
}

std::size_t countLines(const std::string& text) {
    std::size_t lines = 0;
    for (char c : text) {
        if (c == '\n') {
            ++lines;
        }
    }
    return lines;
}

}

TEST(CsvWriter, StartsWithHeader) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    EXPECT_EQ(render(p, t).rfind("x,y,temperature\n", 0), 0u);
}

TEST(CsvWriter, WritesOneRowPerNode) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    EXPECT_EQ(countLines(render(p, t)), 1 + p.nx * p.ny);
}

TEST(CsvWriter, WritesCoordinatesAndValueOfKnownNode) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    t(2, 1) = 12.5;
    EXPECT_NE(render(p, t).find("\n2,1,12.5\n"), std::string::npos);
}

TEST(CsvWriter, RowsRunAlongXBeforeY) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    std::string text = render(p, t);
    EXPECT_EQ(text.find("x,y,temperature\n0,0,0\n1,0,0\n2,0,0\n0,1,0\n"), 0u);
}

namespace {

std::string renderVtk(const Problem& p, const Field& t) {
    std::ostringstream out;
    heat::VtkWriter().write(p, t, out);
    return out.str();
}

}

TEST(VtkWriter, DeclaresLegacyAsciiStructuredPoints) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    std::string text = renderVtk(p, t);
    EXPECT_EQ(text.rfind("# vtk DataFile Version 3.0\n", 0), 0u);
    EXPECT_NE(text.find("\nASCII\nDATASET STRUCTURED_POINTS\n"), std::string::npos);
}

TEST(VtkWriter, WritesDimensionsAndSpacing) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    std::string text = renderVtk(p, t);
    EXPECT_NE(text.find("DIMENSIONS 3 3 1\n"), std::string::npos);
    EXPECT_NE(text.find("SPACING 1 1 1\n"), std::string::npos);
    EXPECT_NE(text.find("POINT_DATA 9\n"), std::string::npos);
}

TEST(VtkWriter, ValuesFollowLookupTableInRowMajorOrder) {
    Problem p = tinyPlate();
    Field t(p.nx, p.ny);
    t(1, 0) = 7.5;
    t(0, 1) = 9.0;
    std::string text = renderVtk(p, t);
    EXPECT_NE(text.find("LOOKUP_TABLE default\n0\n7.5\n0\n9\n"), std::string::npos);
}
