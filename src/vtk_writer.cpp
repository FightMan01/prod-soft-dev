#include <iomanip>

#include "heat/writer.hpp"

namespace heat {

void VtkWriter::write(const Problem& problem, const Field& temperature, std::ostream& out) {
    out << std::setprecision(10);
    out << "# vtk DataFile Version 3.0\n";
    out << "heat temperature field\n";
    out << "ASCII\n";
    out << "DATASET STRUCTURED_POINTS\n";
    out << "DIMENSIONS " << problem.nx << ' ' << problem.ny << " 1\n";
    out << "ORIGIN 0 0 0\n";
    out << "SPACING " << problem.hx() << ' ' << problem.hy() << " 1\n";
    out << "POINT_DATA " << problem.nx * problem.ny << '\n';
    out << "SCALARS temperature double 1\n";
    out << "LOOKUP_TABLE default\n";
    for (std::size_t j = 0; j < problem.ny; ++j) {
        for (std::size_t i = 0; i < problem.nx; ++i) {
            out << temperature(i, j) << '\n';
        }
    }
}

}
