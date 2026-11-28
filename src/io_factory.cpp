#include "heat/io_factory.hpp"

namespace heat {

std::unique_ptr<ProblemReader> AscReaderFactory::create() const {
    return std::make_unique<AscReader>();
}

std::unique_ptr<ResultWriter> CsvWriterFactory::create() const {
    return std::make_unique<CsvWriter>();
}

std::unique_ptr<ResultWriter> VtkWriterFactory::create() const {
    return std::make_unique<VtkWriter>();
}

}
