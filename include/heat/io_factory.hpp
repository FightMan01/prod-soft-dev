#pragma once

#include <memory>

#include "heat/reader.hpp"
#include "heat/writer.hpp"

namespace heat {

class ReaderFactory {
public:
    virtual ~ReaderFactory() = default;

    virtual std::unique_ptr<ProblemReader> create() const = 0;
};

class AscReaderFactory : public ReaderFactory {
public:
    std::unique_ptr<ProblemReader> create() const override;
};

class WriterFactory {
public:
    virtual ~WriterFactory() = default;

    virtual std::unique_ptr<ResultWriter> create() const = 0;
};

class CsvWriterFactory : public WriterFactory {
public:
    std::unique_ptr<ResultWriter> create() const override;
};

class VtkWriterFactory : public WriterFactory {
public:
    std::unique_ptr<ResultWriter> create() const override;
};

}
