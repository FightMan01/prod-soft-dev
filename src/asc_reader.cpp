#include "heat/reader.hpp"

#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>

namespace heat {

namespace {

[[noreturn]] void fail(std::size_t lineNumber, const std::string& message) {
    throw std::runtime_error("line " + std::to_string(lineNumber) + ": " + message);
}

double parseNumber(std::size_t lineNumber, const std::string& key, const std::string& text) {
    std::size_t used = 0;
    double value = 0.0;
    try {
        value = std::stod(text, &used);
    } catch (const std::exception&) {
        fail(lineNumber, "bad number for " + key + ": " + text);
    }
    if (used != text.size() || !std::isfinite(value) || text.find_first_of("xX") != std::string::npos) {
        fail(lineNumber, "bad number for " + key + ": " + text);
    }
    return value;
}

std::size_t parseCount(std::size_t lineNumber, const std::string& key, const std::string& text) {
    const double value = parseNumber(lineNumber, key, text);
    if (value < 0.0 || value != static_cast<double>(static_cast<std::size_t>(value))) {
        fail(lineNumber, key + " must be a non-negative integer: " + text);
    }
    return static_cast<std::size_t>(value);
}

}

Problem AscReader::read(std::istream& in) {
    Problem p;
    std::string line;
    std::size_t lineNumber = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        std::istringstream fields(line);
        std::string key;
        if (!(fields >> key)) {
            continue;
        }
        std::string text;
        if (!(fields >> text)) {
            fail(lineNumber, "missing value for " + key);
        }
        std::string extra;
        if (fields >> extra) {
            fail(lineNumber, "unexpected text after value: " + extra);
        }

        if (key == "nx") {
            p.nx = parseCount(lineNumber, key, text);
        } else if (key == "ny") {
            p.ny = parseCount(lineNumber, key, text);
        } else if (key == "width") {
            p.width = parseNumber(lineNumber, key, text);
        } else if (key == "height") {
            p.height = parseNumber(lineNumber, key, text);
        } else if (key == "conductivity") {
            p.conductivity = parseNumber(lineNumber, key, text);
        } else if (key == "source") {
            p.source = parseNumber(lineNumber, key, text);
        } else if (key == "left") {
            p.boundary.left = parseNumber(lineNumber, key, text);
        } else if (key == "right") {
            p.boundary.right = parseNumber(lineNumber, key, text);
        } else if (key == "bottom") {
            p.boundary.bottom = parseNumber(lineNumber, key, text);
        } else if (key == "top") {
            p.boundary.top = parseNumber(lineNumber, key, text);
        } else {
            fail(lineNumber, "unknown key " + key);
        }
    }
    return p;
}

}
