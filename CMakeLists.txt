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

add_library(heat_core src/problem.cpp src/solver.cpp src/jacobi.cpp src/cg.cpp src/asc_reader.cpp src/csv_writer.cpp src/vtk_writer.cpp src/factory.cpp)
target_include_directories(heat_core PUBLIC include)
target_compile_options(heat_core PRIVATE -Wall -Wextra -Wpedantic)

if(HEAT_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
