cmake_minimum_required(VERSION 3.20)
project(heat VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(HEAT_BUILD_TESTS "Build unit tests" ON)

add_library(heat_core src/problem.cpp src/solver.cpp src/jacobi.cpp src/cg.cpp src/asc_reader.cpp src/csv_writer.cpp src/vtk_writer.cpp src/solver_factory.cpp src/io_factory.cpp src/catalog.cpp src/facade.cpp)
target_include_directories(heat_core PUBLIC include)
target_compile_options(heat_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(heat src/main.cpp)
target_link_libraries(heat PRIVATE heat_core)
target_compile_options(heat PRIVATE -Wall -Wextra -Wpedantic)

find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
  add_custom_target(docs
    COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Generating API documentation with Doxygen")
endif()

if(HEAT_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
  add_test(NAME cli_plate COMMAND heat ${CMAKE_SOURCE_DIR}/examples/plate.asc --format vtk --output ${CMAKE_BINARY_DIR}/plate.vtk)
  add_test(NAME cli_rejects_unknown_solver COMMAND heat ${CMAKE_SOURCE_DIR}/examples/plate.asc --solver multigrid)
  set_tests_properties(cli_rejects_unknown_solver PROPERTIES WILL_FAIL TRUE)
endif()
