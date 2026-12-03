#pragma once

/**
 * @file io_factory.hpp
 * @brief Factory Method creators for problem readers and result writers.
 */

#include <memory>

#include "heat/reader.hpp"
#include "heat/writer.hpp"

namespace heat {

/**
 * @brief Abstract creator of problem readers (Factory Method pattern).
 */
class ReaderFactory {
public:
    virtual ~ReaderFactory() = default;

    /**
     * @brief Creates a new reader.
     * @return A newly allocated reader owned by the caller.
     */
    virtual std::unique_ptr<ProblemReader> create() const = 0;
};

/**
 * @brief Creates AscReader instances.
 */
class AscReaderFactory : public ReaderFactory {
public:
    /**
     * @brief Creates an AscReader.
     * @return A new AscReader.
     */
    std::unique_ptr<ProblemReader> create() const override;
};

/**
 * @brief Abstract creator of result writers (Factory Method pattern).
 */
class WriterFactory {
public:
    virtual ~WriterFactory() = default;

    /**
     * @brief Creates a new writer.
     * @return A newly allocated writer owned by the caller.
     */
    virtual std::unique_ptr<ResultWriter> create() const = 0;
};

/**
 * @brief Creates CsvWriter instances.
 */
class CsvWriterFactory : public WriterFactory {
public:
    /**
     * @brief Creates a CsvWriter.
     * @return A new CsvWriter.
     */
    std::unique_ptr<ResultWriter> create() const override;
};

/**
 * @brief Creates VtkWriter instances.
 */
class VtkWriterFactory : public WriterFactory {
public:
    /**
     * @brief Creates a VtkWriter.
     * @return A new VtkWriter.
     */
    std::unique_ptr<ResultWriter> create() const override;
};

}
