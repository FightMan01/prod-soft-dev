#pragma once

/**
 * @file catalog.hpp
 * @brief Name-based registry of solver, reader and writer factories.
 */

#include <map>
#include <memory>
#include <string>

#include "heat/io_factory.hpp"
#include "heat/solver_factory.hpp"

namespace heat {

/**
 * @brief Maps names such as "cg" or "vtk" to the factory that builds them.
 *
 * The command line uses the catalog to turn option values into objects, so a
 * new variant only needs a factory and one register call.
 */
class Catalog {
public:
    /**
     * @brief Registers a solver factory, replacing any factory with the same name.
     * @param name Name used to look the factory up, e.g. "jacobi".
     * @param factory The factory; the catalog takes ownership.
     */
    void registerSolver(const std::string& name, std::unique_ptr<SolverFactory> factory);

    /**
     * @brief Registers a reader factory, replacing any factory with the same name.
     * @param name Name of the input format, e.g. "asc".
     * @param factory The factory; the catalog takes ownership.
     */
    void registerReader(const std::string& name, std::unique_ptr<ReaderFactory> factory);

    /**
     * @brief Registers a writer factory, replacing any factory with the same name.
     * @param name Name of the output format, e.g. "csv".
     * @param factory The factory; the catalog takes ownership.
     */
    void registerWriter(const std::string& name, std::unique_ptr<WriterFactory> factory);

    /**
     * @brief Looks up a solver factory.
     * @param name Registered solver name.
     * @return The factory, valid as long as the catalog lives.
     * @throws std::invalid_argument If no solver has this name; the message
     *         lists the registered names.
     */
    const SolverFactory& solver(const std::string& name) const;

    /**
     * @brief Looks up a reader factory.
     * @param name Registered input format name.
     * @return The factory, valid as long as the catalog lives.
     * @throws std::invalid_argument If no reader has this name.
     */
    const ReaderFactory& reader(const std::string& name) const;

    /**
     * @brief Looks up a writer factory.
     * @param name Registered output format name.
     * @return The factory, valid as long as the catalog lives.
     * @throws std::invalid_argument If no writer has this name.
     */
    const WriterFactory& writer(const std::string& name) const;

private:
    std::map<std::string, std::unique_ptr<SolverFactory>> solvers_;
    std::map<std::string, std::unique_ptr<ReaderFactory>> readers_;
    std::map<std::string, std::unique_ptr<WriterFactory>> writers_;
};

/**
 * @brief Builds the catalog with every built-in variant.
 * @return A catalog with solvers "jacobi" and "cg", reader "asc" and writers
 *         "csv" and "vtk".
 */
Catalog defaultCatalog();

}
