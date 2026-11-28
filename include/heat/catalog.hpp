#pragma once

#include <map>
#include <memory>
#include <string>

#include "heat/io_factory.hpp"
#include "heat/solver_factory.hpp"

namespace heat {

class Catalog {
public:
    void registerSolver(const std::string& name, std::unique_ptr<SolverFactory> factory);
    void registerReader(const std::string& name, std::unique_ptr<ReaderFactory> factory);
    void registerWriter(const std::string& name, std::unique_ptr<WriterFactory> factory);

    const SolverFactory& solver(const std::string& name) const;
    const ReaderFactory& reader(const std::string& name) const;
    const WriterFactory& writer(const std::string& name) const;

private:
    std::map<std::string, std::unique_ptr<SolverFactory>> solvers_;
    std::map<std::string, std::unique_ptr<ReaderFactory>> readers_;
    std::map<std::string, std::unique_ptr<WriterFactory>> writers_;
};

Catalog defaultCatalog();

}
