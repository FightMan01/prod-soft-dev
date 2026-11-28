#include "heat/catalog.hpp"

#include <stdexcept>
#include <utility>

namespace heat {

namespace {

template <typename Factory>
const Factory& find(const std::map<std::string, std::unique_ptr<Factory>>& factories,
                    const std::string& kind, const std::string& name) {
    auto found = factories.find(name);
    if (found != factories.end()) {
        return *found->second;
    }
    std::string expected;
    for (const auto& entry : factories) {
        if (!expected.empty()) {
            expected += " or ";
        }
        expected += entry.first;
    }
    throw std::invalid_argument("unknown " + kind + ": " + name + " (expected " + expected + ")");
}

}

void Catalog::registerSolver(const std::string& name, std::unique_ptr<SolverFactory> factory) {
    solvers_[name] = std::move(factory);
}

void Catalog::registerReader(const std::string& name, std::unique_ptr<ReaderFactory> factory) {
    readers_[name] = std::move(factory);
}

void Catalog::registerWriter(const std::string& name, std::unique_ptr<WriterFactory> factory) {
    writers_[name] = std::move(factory);
}

const SolverFactory& Catalog::solver(const std::string& name) const {
    return find(solvers_, "solver", name);
}

const ReaderFactory& Catalog::reader(const std::string& name) const {
    return find(readers_, "input format", name);
}

const WriterFactory& Catalog::writer(const std::string& name) const {
    return find(writers_, "output format", name);
}

Catalog defaultCatalog() {
    Catalog catalog;
    catalog.registerSolver("jacobi", std::make_unique<JacobiSolverFactory>());
    catalog.registerSolver("cg", std::make_unique<CgSolverFactory>());
    catalog.registerReader("asc", std::make_unique<AscReaderFactory>());
    catalog.registerWriter("csv", std::make_unique<CsvWriterFactory>());
    catalog.registerWriter("vtk", std::make_unique<VtkWriterFactory>());
    return catalog;
}

}
