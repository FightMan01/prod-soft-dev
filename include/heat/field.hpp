#pragma once

/**
 * @file field.hpp
 * @brief Scalar values stored on the nodes of a structured 2D grid.
 */

#include <cstddef>
#include <vector>

namespace heat {

/**
 * @brief A scalar field on an nx by ny node grid, stored row by row.
 *
 * Node (i, j) lives at index j * nx + i, so i runs along x and j along y.
 * Boundary nodes are part of the field.
 */
class Field {
public:
    /**
     * @brief Creates a field and sets every node to the same value.
     * @param nx Number of nodes along x.
     * @param ny Number of nodes along y.
     * @param fill Initial value of every node.
     */
    Field(std::size_t nx, std::size_t ny, double fill = 0.0)
        : nx_(nx), ny_(ny), values_(nx * ny, fill) {}

    /**
     * @brief Number of nodes along x.
     * @return The node count in the x direction.
     */
    std::size_t nx() const { return nx_; }

    /**
     * @brief Number of nodes along y.
     * @return The node count in the y direction.
     */
    std::size_t ny() const { return ny_; }

    /**
     * @brief Total number of nodes.
     * @return nx * ny.
     */
    std::size_t size() const { return values_.size(); }

    /**
     * @brief Writable access to one node. Indices are not range checked.
     * @param i Node index along x, in [0, nx).
     * @param j Node index along y, in [0, ny).
     * @return Reference to the value at node (i, j).
     */
    double& operator()(std::size_t i, std::size_t j) { return values_[j * nx_ + i]; }

    /**
     * @brief Read access to one node. Indices are not range checked.
     * @param i Node index along x, in [0, nx).
     * @param j Node index along y, in [0, ny).
     * @return The value at node (i, j).
     */
    double operator()(std::size_t i, std::size_t j) const { return values_[j * nx_ + i]; }

    /**
     * @brief The underlying row-major storage.
     * @return Writable reference to all node values.
     */
    std::vector<double>& values() { return values_; }

    /**
     * @brief The underlying row-major storage.
     * @return Read-only reference to all node values.
     */
    const std::vector<double>& values() const { return values_; }

private:
    std::size_t nx_;
    std::size_t ny_;
    std::vector<double> values_;
};

}
