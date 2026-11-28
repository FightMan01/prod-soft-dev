include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(heat_tests problem_test.cpp jacobi_test.cpp cg_test.cpp observer_test.cpp solver_observer_test.cpp reader_test.cpp writer_test.cpp factory_test.cpp analytic_test.cpp solver_factory_test.cpp catalog_test.cpp)
target_link_libraries(heat_tests PRIVATE heat_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(heat_tests)
