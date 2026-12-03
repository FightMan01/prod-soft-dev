#pragma once

/**
 * @file writer.hpp
 * @brief Writers that export a solved temperature field.
 */

#include <ostream>

#include "heat/field.hpp"
#include "heat/problem.hpp"

namespace heat {

/**
 * @brief Abstract result writer. Concrete writers are created through WriterFactory.
 */
class ResultWriter {
public:
    virtual ~ResultWriter() = default;

    /**
     * @brief Writes the temperature field.
     * @param problem The solved problem; gives the grid size and spacing.
     * @param temperature The field to write, problem.nx by problem.ny.
     * @param out Stream to write to.
     */
    virtual void write(const Problem& problem, const Field& temperature, std::ostream& out) = 0;
};

/**
 * @brief Writes CSV with an "x,y,temperature" header and one row per node.
 */
class CsvWriter : public ResultWriter {
public:
    /**
     * @brief Writes every node as "x,y,temperature", with y as the outer loop.
     * @param problem The solved problem; gives the grid size and spacing.
     * @param temperature The field to write, problem.nx by problem.ny.
     * @param out Stream to write to.
     */
    void write(const Problem& problem, const Field& temperature, std::ostream& out) override;
};

/**
 * @brief Writes a legacy ASCII VTK file (STRUCTURED_POINTS) that ParaView can open.
 */
class VtkWriter : public ResultWriter {
public:
    /**
     * @brief Writes the VTK header and the temperature as point data.
     * @param problem The solved problem; gives the grid size and spacing.
     * @param temperature The field to write, problem.nx by problem.ny.
     * @param out Stream to write to.
     */
    void write(const Problem& problem, const Field& temperature, std::ostream& out) override;
};

}
