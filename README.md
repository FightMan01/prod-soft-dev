# heat

Small steady-state heat conduction solver in C++17, written for the Production
Software Engineering design patterns assignment.

It solves -k * laplace(T) = q on a rectangular plate with fixed temperatures on
the four edges, using a 5-point finite difference stencil on a uniform grid.

## Build

Requires CMake 3.20 or newer, a C++17 compiler and network access on the first
configure (GoogleTest is fetched with FetchContent).

    cmake -S . -B build -G Ninja
    cmake --build build
    ctest --test-dir build

Drop `-G Ninja` to use the default generator. Pass `-DHEAT_BUILD_TESTS=OFF` to
skip GoogleTest and the test targets.

## Run

    ./build/heat examples/plate.asc
    ./build/heat examples/plate.asc --solver jacobi --format vtk --output plate.vtk
    ./build/heat examples/hot_spot.asc --solver jacobi --progress --output hot_spot.csv

Options:

| option | meaning | default |
| --- | --- | --- |
| `--solver jacobi\|cg` | solution method | `cg` |
| `--format csv\|vtk` | output format | `csv` |
| `--output <file>` | write to a file instead of stdout | stdout |
| `--tolerance <x>` | residual tolerance | `1e-8` |
| `--max-iterations <n>` | iteration limit | `20000` |
| `--progress` | print the residual every 100 iterations to stderr | off |

The summary line (iterations, residual) goes to stderr. The exit code is 0 when
the solver converged, 2 when it ran out of iterations, 1 on bad input.

### Input format

One `key value` pair per line, blank lines allowed, unspecified keys keep their
defaults.

    nx 21            nodes along x, boundary included (at least 3)
    ny 21            nodes along y
    width 1.0
    height 1.0
    conductivity 1.0
    source 0.0       volumetric heat source q
    left 0.0         fixed temperatures on the four edges
    right 100.0
    bottom 0.0
    top 0.0

Malformed input is reported with the line number. Values must be finite
decimal numbers.

### Output

`csv` writes `x,y,temperature` with one row per node. `vtk` writes a legacy
ASCII `STRUCTURED_POINTS` file that ParaView opens directly.

## Design patterns

Three patterns, each there because the program has a real second variant to
switch to.

### Strategy: solvers

`Solver` (`include/heat/solver.hpp`) is the strategy interface with a single
`solve(problem, temperature)` method. `JacobiSolver` and `CgSolver` are the two
concrete strategies. Jacobi is simple and needs thousands of iterations on the
sample plate; conjugate gradient needs about seventy. Callers only see
`Solver`, so the command line, the tests and the factory switch method without
any `if` on the algorithm. The tests run the same properties against both
strategies and compare their results.

### Observer: progress and residual history

`Observer` (`include/heat/observer.hpp`) receives `onIteration(iteration,
residual)`. A solver keeps a list of observers and notifies them after every
iteration, so the solvers do not know who is listening. `ResidualHistory`
records the convergence curve for tests, and the command line attaches a small
printer for `--progress`. Adding a log file or a convergence plot means writing
another observer, not touching the solvers.

### Factory: building by name

`makeSolver`, `makeReader` and `makeWriter` (`include/heat/factory.hpp`) turn
the strings from the command line into `Solver`, `ProblemReader` and
`ResultWriter` objects and reject unknown names with a message that lists the
valid ones. `main` depends only on the three interfaces and never names a
concrete class. The reader and writer interfaces are the second and third
families the factory serves: `AscReader` is the only input format today, while
`CsvWriter` and `VtkWriter` are interchangeable outputs.

## Layout

    include/heat/   public headers
    src/            library sources and main.cpp
    tests/          GoogleTest suites, one file per area
    examples/       sample input files

| file | role |
| --- | --- |
| `field.hpp` | grid of temperatures |
| `problem.hpp`, `problem.cpp` | plate description, validation, initial guess |
| `solver.hpp`, `solver.cpp` | Strategy interface, residual norm |
| `jacobi.*`, `cg.*` | concrete solvers |
| `observer.hpp` | Observer interface and `ResidualHistory` |
| `reader.hpp`, `asc_reader.cpp` | input parsing |
| `writer.hpp`, `csv_writer.cpp`, `vtk_writer.cpp` | output formats |
| `factory.hpp`, `factory.cpp` | Factory functions |
| `main.cpp` | command line program |

## Tests

`ctest` runs the GoogleTest suites (one per area: problem model, both solvers,
observers, reader errors, writers, factory, analytic properties) and two
command line smoke tests. The analytic tests check things with known answers:
uniform walls give a uniform field, the maximum principle holds without a
source, a symmetric source gives a symmetric field, and a quadratic profile has
zero residual under the discrete Laplacian.
