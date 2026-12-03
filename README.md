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

### API documentation

Every public header in `include/heat` and the command line program in
`src/main.cpp` carry Doxygen comments. With Doxygen installed:

    cmake --build build --target docs

or run `doxygen` from the project root. The HTML ends up in
`build/docs/html/index.html`. The Doxyfile turns on warnings for undocumented
members and missing parameter docs; the current headers produce none.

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

## Design

```mermaid
flowchart LR
    main --> Facade["HeatFacade"]
    Facade --> Catalog
    Catalog --> RF["ReaderFactory"]
    Catalog --> SF["SolverFactory"]
    Catalog --> WF["WriterFactory"]
    RF --> AscReader
    SF --> Jacobi["JacobiSolver"]
    SF --> CG["CgSolver"]
    WF --> Csv["CsvWriter"]
    WF --> Vtk["VtkWriter"]
    Jacobi -. notifies .-> Observer
    CG -. notifies .-> Observer
```

| Pattern | Where | What it solves |
| --- | --- | --- |
| Strategy | `Solver`, `JacobiSolver`, `CgSolver` | the solution method is swappable without touching callers |
| Observer | `Observer`, `ResidualHistory`, `Solver::addObserver` | progress and convergence data without coupling solvers to output |
| Factory Method | `SolverFactory`, `ReaderFactory`, `WriterFactory`, `Catalog` | objects are built by name and new variants need no edits to existing code |
| Facade | `HeatFacade` | one `run` call hides reader, solver and writer wiring from the CLI |

Principles: program to an interface, open/closed (new solvers and formats are
registered, not edited in), dependency inversion (`main` and the facade see
only abstract types).

## Design patterns

Four patterns, each there because the program has a real second variant to
switch to or a real subsystem to hide.

### Strategy: solvers

`Solver` (`include/heat/solver.hpp`) is the strategy interface with a single
`solve(problem, temperature)` method. `JacobiSolver` and `CgSolver` are the two
concrete strategies. Jacobi is simple and needs thousands of iterations on the
sample plate; conjugate gradient needs about seventy. Callers only see
`Solver`, so the command line, the tests and the catalog switch method without
any `if` on the algorithm. The tests run the same properties against both
strategies and compare their results.

### Observer: progress and residual history

`Observer` (`include/heat/observer.hpp`) receives `onIteration(iteration,
residual)`. A solver keeps a list of observers and notifies them after every
iteration, so the solvers do not know who is listening. `ResidualHistory`
records the convergence curve for tests, and the command line attaches a small
printer for `--progress`. Observers attach with `addObserver` and detach with
`removeObserver`. Adding a log file or a convergence plot means writing another
observer, not touching the solvers.

### Factory Method: building by name

`SolverFactory`, `ReaderFactory` and `WriterFactory` are the abstract creators,
each with a virtual `create()` that returns a `Solver`, `ProblemReader` or
`ResultWriter`. The concrete creators are `JacobiSolverFactory`,
`CgSolverFactory`, `AscReaderFactory`, `CsvWriterFactory` and
`VtkWriterFactory`. `Catalog` (`include/heat/catalog.hpp`) maps the names from
the command line to creators and rejects unknown names with a message that
lists the valid ones; `defaultCatalog()` registers everything the program
ships with. `main` works only with the abstract creators and never names a
concrete class.

The design is open for extension and closed for modification. A new solver is a
new `Solver` subclass plus a new `SolverFactory` registered with
`catalog.registerSolver`, and no existing library code changes.
`tests/catalog_test.cpp` shows this with a factory defined inside the test.

### Facade: one entry point

`HeatFacade` (`include/heat/facade.hpp`) exposes `run(input, output, options,
observer)`. Behind it sit the catalog lookups, parsing, validation, the solve
and the output formatting. `main` only parses arguments, calls the facade and
turns the result into an exit code. Because the facade works on streams, its
tests in `tests/facade_test.cpp` run the whole pipeline in memory with no
files.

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
| `solver_factory.*` | solver creators (Factory Method) |
| `io_factory.*` | reader and writer creators (Factory Method) |
| `catalog.*` | name to creator registry, `defaultCatalog()` |
| `facade.*` | `HeatFacade`, the single entry point used by `main` |
| `main.cpp` | command line program |

## Tests

`ctest` runs the GoogleTest suites (one per area: problem model, both solvers,
observers, reader errors, writers, solver factories, catalog, facade, analytic
properties) and two
command line smoke tests. The analytic tests check things with known answers:
uniform walls give a uniform field, the maximum principle holds without a
source, a symmetric source gives a symmetric field, and a quadratic profile has
zero residual under the discrete Laplacian.
