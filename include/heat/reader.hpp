#pragma once

/**
 * @file reader.hpp
 * @brief Readers that turn an input stream into a Problem.
 */

#include <istream>

#include "heat/problem.hpp"

namespace heat {

/**
 * @brief Abstract problem reader. Concrete readers are created through ReaderFactory.
 */
class ProblemReader {
public:
    virtual ~ProblemReader() = default;

    /**
     * @brief Reads a problem description.
     * @param in Stream to read from, consumed to the end.
     * @return The parsed problem. It is not validated; call Problem::validate().
     * @throws std::runtime_error If the input is malformed.
     */
    virtual Problem read(std::istream& in) = 0;
};

/**
 * @brief Reads the plain text "key value" format, one pair per line.
 *
 * Known keys are nx, ny, width, height, conductivity, source, left, right,
 * bottom and top. Blank lines are skipped and missing keys keep the defaults
 * of Problem.
 */
class AscReader : public ProblemReader {
public:
    /**
     * @brief Parses the key-value format.
     * @param in Stream to read from, consumed to the end.
     * @return The parsed problem, not yet validated.
     * @throws std::runtime_error With the line number, if a key is unknown,
     *         a value is missing or followed by extra text, a value is not a
     *         finite decimal number, or nx or ny is not a non-negative integer.
     */
    Problem read(std::istream& in) override;
};

}
