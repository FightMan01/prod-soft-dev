#include <iomanip>

#include "heat/writer.hpp"

namespace heat {

void CsvWriter::write(const Problem& problem, const Field& temperature, std::ostream& out) {
    out << std::setprecision(10);
    out << "x,y,temperature\n";
    for (std::size_t j = 0; j < problem.ny; ++j) {
        for (std::size_t i = 0; i < problem.nx; ++i) {
            out << i * problem.hx() << ',' << j * problem.hy() << ',' << temperature(i, j) << '\n';
        }
    }
}

}
