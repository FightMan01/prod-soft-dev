#pragma once

#include <istream>

#include "heat/problem.hpp"

namespace heat {

class ProblemReader {
public:
    virtual ~ProblemReader() = default;

    virtual Problem read(std::istream& in) = 0;
};

class AscReader : public ProblemReader {
public:
    Problem read(std::istream& in) override;
};

}
