#pragma once

#include <ostream>

#include "heat/field.hpp"
#include "heat/problem.hpp"

namespace heat {

class ResultWriter {
public:
    virtual ~ResultWriter() = default;
    virtual void write(const Problem& problem, const Field& temperature, std::ostream& out) = 0;
};

class CsvWriter : public ResultWriter {
public:
    void write(const Problem& problem, const Field& temperature, std::ostream& out) override;
};

class VtkWriter : public ResultWriter {
public:
    void write(const Problem& problem, const Field& temperature, std::ostream& out) override;
};

}
