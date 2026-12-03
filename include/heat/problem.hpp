#pragma once

/**
 * @file problem.hpp
 * @brief Description of a steady-state heat conduction problem on a rectangle.
 */

#include <cstddef>

#include "heat/field.hpp"

namespace heat {

/**
 * @brief Fixed (Dirichlet) temperatures on the four edges of the plate.
 */
struct Boundary {
    double left = 0.0;   ///< Temperature on the x = 0 edge.
    double right = 0.0;  ///< Temperature on the x = width edge.
    double bottom = 0.0; ///< Temperature on the y = 0 edge.
    double top = 0.0;    ///< Temperature on the y = height edge.
};

/**
 * @brief Input of the solver: -k * laplace(T) = q on a width by height plate.
 *
 * The plate is discretised with nx by ny nodes, boundary nodes included.
 * The left and right edge values also cover the four corner nodes.
 */
struct Problem {
    std::size_t nx = 0;         ///< Number of nodes along x, at least 3.
    std::size_t ny = 0;         ///< Number of nodes along y, at least 3.
    double width = 1.0;         ///< Plate size along x, must be positive.
    double height = 1.0;        ///< Plate size along y, must be positive.
    double conductivity = 1.0;  ///< Thermal conductivity k, must be positive.
    double source = 0.0;        ///< Uniform volumetric heat source q.
    Boundary boundary;          ///< Edge temperatures.

    /**
     * @brief Grid spacing along x.
     * @return width / (nx - 1). Only meaningful when nx >= 2.
     */
    double hx() const { return width / static_cast<double>(nx - 1); }

    /**
     * @brief Grid spacing along y.
     * @return height / (ny - 1). Only meaningful when ny >= 2.
     */
    double hy() const { return height / static_cast<double>(ny - 1); }

    /**
     * @brief Checks that the problem can be solved.
     * @throws std::invalid_argument If nx or ny is below 3, or width, height
     *         or conductivity is not a positive number (NaN included).
     */
    void validate() const;

    /**
     * @brief Builds the starting temperature field for a solver.
     * @return An nx by ny field with the boundary temperatures on the edges
     *         and zero in the interior.
     */
    Field initialGuess() const;
};

}
